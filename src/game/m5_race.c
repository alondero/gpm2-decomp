#include "m5_race.h"
#include "m5_pcx.h"
#include "m5_ui.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int16_t race_record_read_s16(const uint8_t *record, int32_t offset);
static uint32_t race_record_read_u32(const uint8_t *record, int32_t offset);
static void race_record_write_s16(uint8_t *record, int32_t offset, int16_t value);
static void race_record_write_u32(uint8_t *record, int32_t offset, uint32_t value);
static uint8_t race_weather_step_count(uint8_t weather, gpm2_rng_t *rng,
                                         int32_t *changed_out, int32_t *rolls_out);

static void race_copy_c_string(uint8_t *dest, const char *src) {
    while ((*dest++ = (uint8_t)*src++) != 0u) {
    }
}

uint8_t gpm2_select_tyre_compound(int8_t weather_a, int8_t weather_b) {
    if (weather_a >= 2 || weather_b >= 2) {
        return 6u;
    }
    return 9u;
}

int32_t gpm2_calc_initial_fuel_load(int16_t laps_remaining, uint8_t current_lap, const uint8_t pit_laps[4], int8_t max_fuel) {
    int32_t laps = laps_remaining;
    int32_t i;
    int32_t result;
    for (i = 0; i < 4; i++) {
        if (pit_laps[i] != 0xffu) {
            int32_t delta = (int32_t)pit_laps[i] - (int32_t)current_lap;
            if (delta < laps && delta > 0) {
                laps = delta;
            }
        }
    }
    result = max_fuel;
    if (laps + 2 <= result) {
        result = laps + 2;
    }
    if (result < 1) {
        result = 0;
    }
    return result;
}

void gpm2_form_qualifying_grid(const gpm2_qual_entry_t *entries, int32_t count, gpm2_qual_grid_t *out) {
    int32_t i;
    int32_t j;
    int32_t slot;
    memset(out, 0, sizeof(*out));
    for (i = 0; i < count; i++) {
        out->order[i] = i;
    }
    for (i = 1; i < count; i++) {
        int32_t key = out->order[i];
        j = i - 1;
        while (j >= 0 && gpm2_lap_time_less(entries[key].lap, entries[out->order[j]].lap)) {
            out->order[j + 1] = out->order[j];
            j -= 1;
        }
        out->order[j + 1] = key;
    }
    if (count > 0) {
        const gpm2_lap_time_t *pole = &entries[out->order[0]].lap;
        out->cutoff = gpm2_qualifying_107_cutoff(pole->minute, pole->second, pole->millisecond);
    }
    slot = 0;
    for (i = 0; i < count; i++) {
        int32_t idx = out->order[i];
        out->dnq[idx] = 0;
        out->grid_slot[idx] = -1;
        if (count > 0 &&
            (gpm2_lap_time_less(out->cutoff, entries[idx].lap) || entries[idx].lap.minute >= 9999)) {
            out->dnq[idx] = 1;
        } else {
            out->grid_slot[idx] = slot;
            slot += 1;
        }
    }
    out->qualified_count = slot;
}


void gpm2_timing_table_reset(gpm2_timing_table_t *table) {
    memset(table, 0, sizeof(*table));
}

int32_t gpm2_timing_table_append(gpm2_timing_table_t *table, const gpm2_timing_record_t *record) {
    if (table->count >= GPM2_TIMING_TABLE_CAPACITY) {
        return 0;
    }
    table->records[table->count] = *record;
    table->count = (int16_t)(table->count + 1);
    return 1;
}

int32_t gpm2_timing_time_less(const gpm2_timing_record_t *first, const gpm2_timing_record_t *second) {
    if (first->selector != second->selector) {
        return first->selector < second->selector;
    }
    if (first->minute != second->minute) {
        return first->minute < second->minute;
    }
    if (first->second != second->second) {
        return first->second < second->second;
    }
    return first->millisecond < second->millisecond;
}

int32_t gpm2_timing_table_insert(gpm2_timing_table_t *table, const gpm2_timing_record_t *record,
                                 int32_t mode) {
    int32_t scan;
    int32_t insert_at = -1;
    if (table->count == 0) {
        return gpm2_timing_table_append(table, record);
    }

    if (table->count >= GPM2_TIMING_TABLE_CAPACITY) {
        return 0;
    }
    table->sentinel.hour = record->hour;
    table->sentinel.selector = 9999;
    table->sentinel.driver_id = record->driver_id;
    for (scan = 0; scan <= table->count; scan++) {
        gpm2_timing_record_t *existing = scan < table->count ? &table->records[scan] : &table->sentinel;
        int32_t before = 0;
        if (existing->hour == record->hour && gpm2_timing_time_less(record, existing)) {
            before = 1;
        } else if (existing->hour < record->hour) {
            before = 1;
        }
        if ((mode & GPM2_TIMING_MODE_SIMPLE_ORDERING) != 0) {
            before = gpm2_timing_time_less(record, existing);
        }
        if (before != 0) {
            insert_at = scan;
            break;
        }
        if (existing->driver_id == record->driver_id) {
            return 0;
        }
    }
    if (insert_at < 0) {
        return 0;
    }
    for (scan = table->count - 1; scan >= insert_at; scan--) {
        table->records[scan + 1] = table->records[scan];
    }
    table->records[insert_at] = *record;
    if ((mode & GPM2_TIMING_MODE_QUALIFYING) != 0) {
        table->records[insert_at].active_flag = 1;
    }
    table->count = (int16_t)(table->count + 1);

    {
        int32_t seen_driver = 0;
        for (scan = 0; scan < table->count; scan++) {
            if (table->records[scan].driver_id == record->driver_id) {
                if (seen_driver != 0) {
                    int32_t move;
                    for (move = scan + 1; move < table->count; move++) {
                        table->records[move - 1] = table->records[move];
                    }
                    table->count = (int16_t)(table->count - 1);
                    break;
                }
                seen_driver = 1;
            }
        }
    }
    return 1;
}

int32_t gpm2_performance_component_candidate(int32_t component, int32_t external_component_available) {
    if (component == 8 || component == 9 || component == 10 || component == 16) {
        return 0;
    }
    return external_component_available != 0;
}

int32_t gpm2_driver_performance_full(const gpm2_driver_performance_input_t *in) {
    int32_t score;
    int32_t team_delta;
    double team_adjustment;
    if (in->driver_present == 0u) {
        return 0;
    }
    score = gpm2_driver_performance_base(in->quickness, in->reliability, in->wet_weather,
        in->stamina, in->intelligence, in->experience, in->wet_flag);
    team_delta = 9 - (int32_t)in->team_quality;
    team_adjustment = sqrt((double)(team_delta * team_delta * team_delta));
    score += (int32_t)team_adjustment;
    if (in->car_build_season < (int16_t)in->current_season) {
        score -= 50;
    }
    if (in->player_controlled == 1u) {
        int32_t component;
        int32_t minimum = in->uninitialized_min_seed;
        uint32_t valid_mask = in->component_valid_mask &
            ~((1u << 8) | (1u << 9) | (1u << 10) | (1u << 16));
        for (component = 0; component < 19; component++) {
            if ((valid_mask & (1u << component)) != 0u &&
                (int32_t)in->component_condition[component] < minimum) {
                minimum = in->component_condition[component];
            }
        }
        if (minimum < 5) {
            score = 0;
        } else if (minimum < 40) {
            score -= 20;
        }
    }
    return gpm2_driver_performance_cap(score);
}

int32_t gpm2_calc_car_pace(const gpm2_car_pace_in_t *in, uint8_t *damage_heat_out, gpm2_rng_t *rng) {
    int32_t pace;
    if (in->session_mode == 5u) {
        if (in->current_lap == 0u && in->grid_pos > 5) {
            if (in->pace > 4000) {
                return 4000;
            }
        } else if (in->current_lap == 1u && (int32_t)in->lap_ref < (int32_t)in->grid_pos * 0x32 + 700) {
            return (int32_t)in->grid_pos * -100 + 10000;
        }
    }
    pace = in->pace;
    if (in->tc_disabled == 0u && in->tc_track_bit != 0u) {
        pace += (int32_t)in->tc_tech * 100 + 500;
    }
    pace += in->pace_mod;
    if (in->session_mode == 5u && in->pit_phase < 1) {
        pace -= 0x514;
    }
    if (in->session_mode == 5u && in->pit_phase == 1) {
        pace -= 800;
    }
    if (in->session_mode == 5u && in->pit_phase == 2 && in->current_lap > 2u) {
        pace -= 400;
    }
    if (in->corner_flag == 1) {
        switch (in->quickness) {
        case 0:
            pace -= 1000;
            break;
        case 1:
            pace -= 500;
            break;
        case 2:
            pace -= 200;
            break;
        case 3:
            pace -= 100;
            break;
        default:
            break;
        }
    }
    if (in->current_lap > 1u && (in->car_state == 0x71 || in->car_state == 0x72)) {
        pace += (int32_t)in->overtaking * 100;
    }
    if (in->morale == 0 && in->current_lap > 1u) {
        pace -= 500;
    }
    if (in->push_mode == 4) {
        pace += 500;
        if ((gpm2_msvc_rand(rng) * 1000) / 0x7fff == 0 && *damage_heat_out < 2u) {
            *damage_heat_out = 2u;
        }
    }
    if (pace < 3000) {
        pace = 4000;
    }
    return pace;
}

int32_t gpm2_race_base_tyre_wear(uint8_t *car,
                                 const gpm2_race_base_wear_in_t *in,
                                 gpm2_rng_t *rng,
                                 gpm2_race_base_wear_out_t *out) {
    int32_t base;
    int16_t rate;
    memset(out, 0, sizeof(*out));
    if (in == 0) {
        return -1;
    }
    base = in->invalid_type_seed;
    switch (in->tyre_type) {
    case 6:
        base = 1;
        if (in->wet_level == 0) {
            base = 0x14;
        }
        else if (in->wet_level == 1) {
            base = 3;
        }
        if (in->player_controlled != 0) {
            if (in->correct_weather_tyre != 6) {
                out->wrong_tyre_events++;
            }
        }
        else if (in->wet_level <= 1 && car != 0 && car[0x21] >= 5u) {
            race_record_write_s16(car, 0x78, 1);
        }
        break;
    case 7:
        base = 0x0a;
        break;
    case 8:
        base = 5;
        break;
    case 9:
        base = (in->session_mode == 2u) ? 6 : 3;
        break;
    case 10:
        base = 2;
        break;
    case 11:
        base = 1;
        break;
    default:
        break;
    }
    rate = in->wear_rate;
    if (rate < -90) {
        rate = 0xb4;
    }
    if (rate < 0) {
        rate = 0;
    }
    if (rate < 90) {
        if (((gpm2_msvc_rand(rng) * 3) / 0x7fff) == 0) {
            base--;
        }
        out->rand_calls++;
    }
    else if (rate > 90) {
        if (((gpm2_msvc_rand(rng) * 3) / 0x7fff) == 0) {
            base++;
        }
        out->rand_calls++;
    }
    return base;
}

void gpm2_race_component_table_view_load(const uint8_t *raw_table,
                                         gpm2_race_component_table_view_t *view) {
    int32_t index;
    memset(view, 0, sizeof(*view));
    view->byte_01 = raw_table[0x01];
    view->byte_02 = raw_table[0x02];
    view->byte_0b = raw_table[0x0b];
    view->byte_0c = raw_table[0x0c];
    view->byte_11 = raw_table[0x11];
    view->word_16 = race_record_read_s16(raw_table, 0x16);
    view->word_18 = race_record_read_s16(raw_table, 0x18);
    view->word_1a = race_record_read_s16(raw_table, 0x1a);
    view->word_2a = race_record_read_s16(raw_table, 0x2a);
    view->word_2c = race_record_read_s16(raw_table, 0x2c);
    view->flags_84 = (uint32_t)raw_table[0x84] | ((uint32_t)raw_table[0x85] << 8) |
                     ((uint32_t)raw_table[0x86] << 16) | ((uint32_t)raw_table[0x87] << 24);
    for (index = 0; index < 19; index++) {
        view->quality[index] = raw_table[index];
        view->condition[index] = race_record_read_s16(raw_table, 0x2e + index * 2);
        view->age[index] = raw_table[0x56 + index];
    }
}

void gpm2_race_component_table_view_store(uint8_t *raw_table,
                                          const gpm2_race_component_table_view_t *view) {
    int32_t index;
    raw_table[0x01] = view->byte_01;
    raw_table[0x02] = view->byte_02;
    raw_table[0x0b] = view->byte_0b;
    raw_table[0x0c] = view->byte_0c;
    raw_table[0x11] = view->byte_11;
    race_record_write_s16(raw_table, 0x16, view->word_16);
    race_record_write_s16(raw_table, 0x18, view->word_18);
    race_record_write_s16(raw_table, 0x1a, view->word_1a);
    race_record_write_s16(raw_table, 0x2a, view->word_2a);
    race_record_write_s16(raw_table, 0x2c, view->word_2c);
    raw_table[0x84] = (uint8_t)(view->flags_84 & 0xffu);
    raw_table[0x85] = (uint8_t)((view->flags_84 >> 8) & 0xffu);
    raw_table[0x86] = (uint8_t)((view->flags_84 >> 16) & 0xffu);
    raw_table[0x87] = (uint8_t)((view->flags_84 >> 24) & 0xffu);
    for (index = 0; index < 19; index++) {
        raw_table[index] = view->quality[index];
        race_record_write_s16(raw_table, 0x2e + index * 2, view->condition[index]);
        raw_table[0x56 + index] = view->age[index];
    }
}

uint8_t gpm2_race_component_quality_access(uint8_t *raw_table,
                                           int32_t component,
                                           uint8_t write_value,
                                           int32_t mode) {
    if (raw_table == 0 || component < 0 || component > 18) {
        return 0;
    }
    if (mode == 1) {
        raw_table[component] = write_value;
    }
    return raw_table[component];
}

int32_t gpm2_race_component_available(const uint8_t *raw_table, int32_t component) {
    if (raw_table == 0 || component < 0 || component > 18) {
        return 0;
    }
    if (component == 8 || component == 9 || component == 10 || component == 16) {
        return 0;
    }
    if (component == 17 && raw_table[17] == 0u) {
        return 0;
    }
    if (component == 15 && raw_table[15] == 5u) {
        return 0;
    }
    return 1;
}

uint32_t gpm2_race_component_availability_mask(const uint8_t *raw_table) {
    uint32_t mask = 0;
    int32_t component;
    for (component = 0; component < 19; component++) {
        if (gpm2_race_component_available(raw_table, component) != 0) {
            mask |= 1u << component;
        }
    }
    return mask;
}

void gpm2_race_wear_view_load(const uint8_t *raw_car, gpm2_race_car_wear_t *view) {
    uint32_t tyre;
    memset(view, 0, sizeof(*view));
    tyre = (uint32_t)raw_car[0x511] * 3u;
    view->state = race_record_read_s16(raw_car, 0x06);
    view->pit_phase = race_record_read_s16(raw_car, 0x1a);
    view->laps_target = race_record_read_s16(raw_car, 0x1e);
    view->current_lap = raw_car[0x21];
    view->stability_input = (int8_t)raw_car[0x72];
    view->stability = raw_car[0x5a1];
    view->wear_score = race_record_read_s16(raw_car, 0x5a4);
    view->tyre_life = (int8_t)raw_car[tyre + 0x519u];
    view->tyre_age = (int8_t)raw_car[tyre + 0x518u];
    view->fuel = (int8_t)raw_car[0x7e];
    view->fuel_mix = (int8_t)raw_car[0x70];
    view->tyre_type = raw_car[tyre + 0x517u];
    view->pit_desire = raw_car[0x50d];
    view->pit_schedule_position = race_record_read_s16(raw_car, 0x50e);
    view->damage = race_record_read_s16(raw_car, 0x78);
    view->byte_535 = raw_car[0x535];
}

void gpm2_race_wear_view_store(uint8_t *raw_car, const gpm2_race_car_wear_t *view) {
    uint32_t tyre = (uint32_t)raw_car[0x511] * 3u;
    race_record_write_s16(raw_car, 0x06, view->state);
    race_record_write_s16(raw_car, 0x1a, view->pit_phase);
    race_record_write_s16(raw_car, 0x1e, view->laps_target);
    raw_car[0x21] = view->current_lap;
    raw_car[0x72] = (uint8_t)view->stability_input;
    raw_car[0x5a1] = view->stability;
    race_record_write_s16(raw_car, 0x5a2, view->wear_score);
    raw_car[tyre + 0x519u] = (uint8_t)view->tyre_life;
    raw_car[tyre + 0x518u] = (uint8_t)view->tyre_age;
    raw_car[0x7e] = (uint8_t)view->fuel;
    raw_car[0x70] = (uint8_t)view->fuel_mix;
    raw_car[tyre + 0x517u] = view->tyre_type;
    raw_car[0x50d] = view->pit_desire;
    race_record_write_s16(raw_car, 0x50e, view->pit_schedule_position);
    race_record_write_s16(raw_car, 0x78, view->damage);
    raw_car[0x535] = view->byte_535;
}

void gpm2_race_component_wear_step(const gpm2_race_component_wear_in_t *in,
                                   gpm2_rng_t *rng,
                                   gpm2_race_component_wear_out_t *out) {
    int32_t comp;
    memset(out, 0, sizeof(*out));
    if (in == 0 || in->condition == 0) {
        return;
    }
    for (comp = 0; comp < 0x13; comp++) {
        int32_t amount = 0;
        if ((in->availability_mask & (1u << comp)) != 0u) {
            if (comp <= 7) {
                int32_t quality = in->component_quality != 0 ? in->component_quality[comp] : 0;
                if (((out->rand_calls++, gpm2_msvc_rand(rng)) * 5) / 0x7fff == 0) {
                    amount = 1;
                    if (((out->rand_calls++, gpm2_msvc_rand(rng)) * 0xe6) / 0x7fff < 100 - quality * 6) {
                        amount = 2;
                    }
                }
            }
            else if (comp >= 0xb &&
                     ((out->rand_calls++, gpm2_msvc_rand(rng)) * 0xd) / 0x7fff == 0) {
                amount = 1;
            }
            if (amount != 0) {
                out->components_worn++;
            }
            if ((int32_t)in->condition[comp] - amount <= 0) {
                if (in->is_player_team != 0u) {
                    in->condition[comp] = 0;
                    out->component_failures++;
                }
                else {
                    in->condition[comp] =
                        (int16_t)(((out->rand_calls++, gpm2_msvc_rand(rng)) * 0x32) / 0x7fff + 0x14);
                    out->component_refills++;
                }
            }
            else {
                in->condition[comp] = (int16_t)(in->condition[comp] - amount);
                if (in->is_player_team != 0u && in->condition[comp] < 0x19 &&
                    (comp <= 7 || comp >= 0xb)) {
                    out->low_condition_warnings++;
                }
            }
        }
        if (in->age != 0) {
            in->age[comp] = (uint8_t)(in->age[comp] + 1u);
        }
    }
}

void gpm2_race_component_wear_step_on_table(uint8_t *raw_table,
                                            uint8_t is_player_team,
                                            gpm2_rng_t *rng,
                                            gpm2_race_component_wear_out_t *out) {
    gpm2_race_component_table_view_t view;
    gpm2_race_component_wear_in_t input;
    if (raw_table == 0) {
        memset(out, 0, sizeof(*out));
        return;
    }
    gpm2_race_component_table_view_load(raw_table, &view);
    memset(&input, 0, sizeof(input));
    input.availability_mask = gpm2_race_component_availability_mask(raw_table);
    input.component_quality = view.quality;
    input.condition = view.condition;
    input.age = view.age;
    input.is_player_team = is_player_team;
    gpm2_race_component_wear_step(&input, rng, out);
    gpm2_race_component_table_view_store(raw_table, &view);
}

void gpm2_race_wear_service_tail(gpm2_race_car_wear_t *car,
                                 const gpm2_race_wear_service_tail_in_t *in,
                                 gpm2_rng_t *rng,
                                 gpm2_race_wear_service_tail_out_t *out) {
    memset(out, 0, sizeof(*out));
    if (car == 0 || in == 0) {
        return;
    }
    if (in->is_player_team == 0u) {
        uint8_t correct_tyre = gpm2_select_tyre_compound(in->weather_a, in->weather_b);
        if (car->tyre_type == 6u) {
            if (in->weather_b <= 1) {
                int32_t roll = ((out->rand_calls++, gpm2_msvc_rand(rng)) * 3) / 0x7fff;
                if (roll == 0) {
                    out->tyre_correction_events++;
                    if (car->current_lap < 5u) {
                        car->tyre_type = correct_tyre;
                    }
                    else {
                        car->damage = 1;
                        out->damage_writes++;
                    }
                }
            }
        }
        else {
            if (in->weather_b > 1) {
                int32_t roll = ((out->rand_calls++, gpm2_msvc_rand(rng)) * 3) / 0x7fff;
                if (roll == 0) {
                    out->tyre_correction_events++;
                    if (car->current_lap < 5u) {
                        car->tyre_type = correct_tyre;
                    }
                    else {
                        car->damage = 1;
                        out->damage_writes++;
                    }
                }
            }
            if (in->weather_b == 2) {
                int32_t roll = ((out->rand_calls++, gpm2_msvc_rand(rng)) * 3) / 0x7fff;
                if (roll == 1) {
                    car->damage = 0;
                    out->damage_writes++;
                }
            }
        }
        if (car->tyre_life <= 10) {
            car->damage = 1;
            out->damage_writes++;
        }
        if (car->fuel <= 2) {
            int32_t roll = ((out->rand_calls++, gpm2_msvc_rand(rng)) * 2) / 0x7fff;
            if (roll == 0) {
                car->damage = 1;
                out->damage_writes++;
            }
        }
        return;
    }

    if (car->tyre_life <= 10) {
        out->low_tyre_messages++;
    }
    if (car->fuel <= 2) {
        int32_t roll = ((out->rand_calls++, gpm2_msvc_rand(rng)) * 2) / 0x7fff;
        if (roll == 0) {
            out->low_fuel_messages++;
        }
    }
    if (in->player_spin_check == 1u) {
        out->spin_incidents++;
        out->spin_messages++;
    }
    else if (in->weather_b > 2) {
        int32_t roll = ((out->rand_calls++, gpm2_msvc_rand(rng)) * 5) / 0x7fff;
        if (roll == 0 && car->tyre_type != 6u) {
            out->spin_incidents++;
            out->spin_messages++;
        }
    }
}

void gpm2_race_incident_apply(gpm2_race_car_wear_t *car,
                              int32_t incident_code,
                              const gpm2_race_incident_context_t *context,
                              gpm2_rng_t *rng,
                              gpm2_race_incident_out_t *out) {
    int32_t roll;
    memset(out, 0, sizeof(*out));
    if (car == 0 || context == 0 || context->incident_bytes == 0) {
        return;
    }
    if (context->session_kind == 4u || car->state == 0x84) {
        return;
    }
    out->rand_calls++;
    roll = (gpm2_msvc_rand(rng) * ((int32_t)context->track_length - 4)) / 0x7fff;
    car->pit_schedule_position = (int16_t)(roll + 2);
    car->pit_desire = 100;
    context->incident_bytes[context->car_index] = (uint8_t)incident_code;
    out->applied = 1;
    out->message_events = 1;
}

int32_t gpm2_race_time4_greater(const int32_t first[4], const int32_t second[4]) {
    int32_t index;
    for (index = 0; index < 3; index++) {
        if (second[index] > first[index]) {
            return 1;
        }
        if (second[index] < first[index]) {
            return 0;
        }
    }
    return first[3] < second[3] ? 1 : 0;
}

int32_t gpm2_race_best_lap_sample_update(uint8_t *car,
                                         const gpm2_race_best_lap_sample_in_t *in,
                                         gpm2_race_best_lap_sample_out_t *out) {
    int32_t current_time[4];
    int32_t best_time[4];
    int32_t threshold;
    int32_t result;

    memset(out, 0, sizeof(*out));
    if (car == 0 || in == 0) {
        return -1;
    }
    current_time[0] = 0;
    current_time[1] = race_record_read_s16(car, 0x4e4);
    current_time[2] = race_record_read_s16(car, 0x4e6);
    current_time[3] = race_record_read_s16(car, 0x4e8);
    best_time[0] = 0;
    best_time[1] = race_record_read_s16(car, 0x4f4);
    best_time[2] = race_record_read_s16(car, 0x4f6);
    best_time[3] = race_record_read_s16(car, 0x4f8);
    result = gpm2_race_time4_greater(current_time, best_time);
    threshold = in->session_kind == 5u ? 2 : 0;
    if (race_record_read_s16(car, 0x1a) <= threshold) {
        result = 0;
    }
    out->compare_result = result;

    if (result == 1) {
        memcpy(car + 0x19a, car + 0x82, 0x118);
        memcpy(car + 0x3ca, car + 0x2b2, 0x118);
        out->copied = 1;
    }
    if ((in->network_flags & 8u) != 0u && race_record_read_s16(car, 0x1a) > 2) {
        out->network_events++;
    }
    race_record_write_s16(car, 0x80, 0);
    memset(car + 0x82, 0, 0x118);
    memset(car + 0x2b2, 0, 4);
    if ((in->network_flags & 7u) != 3u && in->focus_car == in->car_index) {
        out->focus_events++;
    }
    return 1;
}

int32_t gpm2_race_post_wear_score_update(uint8_t *car,
                                         const gpm2_race_post_wear_score_in_t *in,
                                         gpm2_race_post_wear_score_out_t *out) {
    static const int32_t tyre_weather_table[6][5] = {
        {50, 25, 1, 5, 8},
        {0, 0, 6, 8, 12},
        {1, 1, 7, 10, 15},
        {2, 2, 8, 12, 18},
        {3, 3, 9, 15, 21},
        {4, 4, 10, 18, 25}
    };
    int32_t score = 0;
    int32_t pressure = 0;
    int32_t active_offset;
    int32_t compound;
    int32_t condition;
    int32_t table_value;
    int32_t margin;
    int32_t fuel;
    int32_t weather;

    memset(out, 0, sizeof(*out));
    if (car == 0 || in == 0) {
        return -1;
    }
    if (race_record_read_s16(car, 0x22) == -1) {
        return 0;
    }
    weather = in->weather;
    if (weather < 0 || weather > 4) {
        return -1;
    }
    active_offset = (int32_t)car[0x511] * 3;
    compound = car[0x517 + active_offset];
    condition = (int8_t)car[0x519 + active_offset];
    if (compound < 6 || compound > 11) {
        return -1;
    }
    table_value = tyre_weather_table[compound - 6][weather];
    out->table_value = table_value;

    if (weather >= 2) {
        pressure += weather * 20000 + 4000;
        if (weather > in->driver_weather_byte) {
            int32_t delta = ((int32_t)weather - in->driver_weather_byte) * 25;
            score -= delta;
            if (compound != 6) {
                score -= delta * 200;
            }
        }
        pressure += table_value * 10000;
    }
    else {
        pressure += table_value * 500;
    }

    fuel = (int8_t)car[0x7e];
    margin = (int32_t)race_record_read_s16(car, 0x576) - in->position_reference + fuel * 2;
    if (fuel > 7) {
        margin += (fuel * 4 - 0x1c) * 25;
    }
    out->remaining_margin = margin;
    if (race_record_read_s16(car, 0x1a) < 5 && in->session_kind == 5u) {
        pressure += (5 - race_record_read_s16(car, 0x1a)) * 4000;
    }
    pressure += margin * 22;
    out->pressure = pressure;
    score -= pressure / 100;

    if (weather < 2) {
        if (condition < 0x0b) {
            score -= 0x7d0;
        }
        else if (condition < 0x1b) {
            score -= 0x3e8;
        }
        else if (condition < 0x25) {
            score -= 0x1f4;
        }
        else if (condition < 0x38) {
            score -= 0x12c;
        }
        else if (condition >= 0x62) {
            score -= 0x1f4;
        }
    }

    race_record_write_s16(car, 0x532, (int16_t)score);
    out->written = 1;
    out->score = score;
    return 1;
}

int32_t gpm2_race_event_queue_count(const int32_t *queue_count) {
    if (queue_count == 0) {
        return -1;
    }
    return *queue_count;
}

static uint32_t race_event_queue_read_u32(const uint8_t *record, int32_t offset) {
    return (uint32_t)record[offset] |
           ((uint32_t)record[offset + 1] << 8) |
           ((uint32_t)record[offset + 2] << 16) |
           ((uint32_t)record[offset + 3] << 24);
}

int32_t gpm2_race_event_queue_sync(const gpm2_race_event_queue_sync_in_t *in,
                                   gpm2_race_event_queue_sync_out_t *out) {
    uint8_t payload[GPM2_RACE_EVENT_QUEUE_SYNC_PAYLOAD_LIMIT];
    int32_t count;
    int32_t count_low;
    int32_t player;

    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (in == 0 || out == 0 || in->event_queue_count == 0) {
        return -1;
    }
    count = gpm2_race_event_queue_count(in->event_queue_count);
    out->count = count;
    if (count == 0 || in->freeze_word == 0 ||
        in->redraw_callback_695f00 == 0x513da0u) {
        return 0;
    }
    if (in->ui_records == 0 || in->ui_record_count < 1) {
        return -1;
    }
    if (race_event_queue_read_u32(in->ui_records, 0x20) == 0x513da0u) {
        return 0;
    }

    out->tail_entered = 1;
    if (in->ui_state == 0 || in->field_66d3ac == 0) {
        return -1;
    }
    count_low = (int32_t)(uint8_t)count;
    if (in->network_mode != 0 && in->network_secondary == 0) {
        out->network_loop_entered = 1;
        if (in->network_player_count > 1) {
            int32_t event_index;
            if (in->suffix_661140 == 0 || in->event_queue_capacity < 0 ||
                count_low > in->event_queue_capacity) {
                return -1;
            }
            if (count_low != 0) {
                if (in->event_queue == 0 || in->cars == 0 || in->car_count < 0) {
                    return -1;
                }
                for (event_index = 0; event_index < count_low; event_index++) {
                    int32_t car_index = (int32_t)in->event_queue[event_index * 3];
                    if (car_index < 0 || car_index >= in->car_count) {
                        return -1;
                    }
                }
            }
        }

        for (player = 1; player < in->network_player_count; player++) {
            int32_t event_index;
            int32_t payload_size = 1;
            int32_t matched = 0;
            size_t suffix_length;
            out->players_scanned++;
            payload[0] = (uint8_t)count;
            for (event_index = 0; event_index < count_low; event_index++) {
                int32_t car_index = (int32_t)in->event_queue[event_index * 3];
                const uint8_t *car = in->cars + (uint32_t)car_index * GPM2_RACE_CAR_RECORD_SIZE;
                int32_t car_player = race_record_read_s16(car, 0x24);
                out->event_reads++;
                if (car_player == player) {
                    if (payload_size + 12 > GPM2_RACE_EVENT_QUEUE_SYNC_PAYLOAD_LIMIT) {
                        return -1;
                    }
                    memcpy(payload + payload_size, in->event_queue + event_index * 3, 12);
                    payload_size += 12;
                    matched++;
                    out->matched_events++;
                }
            }
            suffix_length = strlen(in->suffix_661140);
            if (payload_size + (int32_t)suffix_length + 1 > GPM2_RACE_EVENT_QUEUE_SYNC_PAYLOAD_LIMIT) {
                return -1;
            }
            memcpy(payload + payload_size, in->suffix_661140, suffix_length + 1);
            payload_size += (int32_t)suffix_length + 1;
            if (matched != 0) {
                int32_t detail = out->send_calls;
                out->send_calls++;
                if (detail < GPM2_RACE_EVENT_QUEUE_SYNC_SEND_DETAILS) {
                    int32_t copy_size = payload_size;
                    if (copy_size > GPM2_RACE_EVENT_QUEUE_SYNC_PAYLOAD_DETAIL) {
                        copy_size = GPM2_RACE_EVENT_QUEUE_SYNC_PAYLOAD_DETAIL;
                    }
                    out->send_players[detail] = player;
                    out->send_matches[detail] = matched;
                    out->send_payload_sizes[detail] = payload_size;
                    out->send_leads[detail] = 0x3c;
                    out->send_arg2s[detail] = 0;
                    out->send_message_ids[detail] = 0xfd;
                    out->send_arg4s[detail] = 0;
                    memcpy(out->send_payloads[detail], payload, (size_t)copy_size);
                }
            }
        }
    }

    out->restore_calls = 1;
    out->restore_result = gpm2_ui_record_restore(0, in->ui_records,
                                                 in->ui_record_count,
                                                 in->ui_state);
    if (out->restore_result != 1) {
        return -1;
    }
    *in->field_66d3ac = 0;
    out->field66d3ac_writes = 1;
    out->helper5274b0_calls = 1;
    return 1;
}

int32_t gpm2_race_command_queue_count(const int32_t *queue_count) {
    if (queue_count == 0) {
        return -1;
    }
    return *queue_count;
}

int32_t gpm2_race_control_strip_busy_enter(uint32_t *busy_651108,
                                           uint32_t *deferred_66d1a8) {
    if (busy_651108 == 0 || deferred_66d1a8 == 0) {
        return -1;
    }
    *busy_651108 = 1;
    *deferred_66d1a8 = 0;
    return 1;
}

static void race_command_queue_write_u32(uint8_t *bytes, int32_t offset, uint32_t value) {
    bytes[offset] = (uint8_t)(value & 0xffu);
    bytes[offset + 1] = (uint8_t)((value >> 8) & 0xffu);
    bytes[offset + 2] = (uint8_t)((value >> 16) & 0xffu);
    bytes[offset + 3] = (uint8_t)((value >> 24) & 0xffu);
}

int32_t gpm2_race_command_queue_broadcast(const gpm2_race_command_queue_broadcast_in_t *in,
                                          gpm2_race_command_queue_broadcast_out_t *out) {
    int32_t count;
    int32_t index;
    int32_t offset;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
        out->lead = -1;
        out->arg2 = -1;
        out->message_id = -1;
        out->arg4 = -1;
        out->payload_size = -1;
    }
    if (in == 0 || out == 0 || in->command_queue_count == 0) {
        return -1;
    }
    if (in->network_mode == 0 || in->network_secondary != 0) {
        return 1;
    }
    count = gpm2_race_command_queue_count(in->command_queue_count);
    out->count = count;
    if (count > 0) {
        if (in->command_queue == 0 || count > in->command_queue_capacity ||
            count > GPM2_RACE_COMMAND_QUEUE_BROADCAST_MAX_ENTRIES) {
            return -1;
        }
    }
    race_command_queue_write_u32(out->payload, 0, (uint32_t)count);
    offset = 4;
    for (index = 0; index < count; index++) {
        const uint8_t *entry = in->command_queue + (size_t)index * 16u;
        race_command_queue_write_u32(out->payload, offset, race_event_queue_read_u32(entry, 0));
        race_command_queue_write_u32(out->payload, offset + 4, race_event_queue_read_u32(entry, 4));
        race_command_queue_write_u32(out->payload, offset + 8, race_event_queue_read_u32(entry, 8));
        offset += 12;
        out->entries_copied++;
    }
    out->send_calls = 1;
    out->lead = 0x42;
    out->arg2 = 0;
    out->message_id = 0xfd;
    out->arg4 = 0;
    out->payload_size = offset;
    return 1;
}

int32_t gpm2_race_event_queue_push(int32_t car_index,
                                   int32_t event_code,
                                   int32_t event_value,
                                   uint8_t is_player_team,
                                   uint32_t *queue,
                                   int32_t *queue_count) {
    uint32_t *entry;
    if (queue == 0 || queue_count == 0) {
        return 0;
    }
    if (event_code != 0x1c && event_code != 0x1b && is_player_team != 1u) {
        return 0;
    }
    entry = queue + (uint32_t)(*queue_count) * 3u;
    entry[0] = (uint32_t)car_index;
    entry[1] = (uint32_t)event_code;
    entry[2] = (uint32_t)event_value;
    (*queue_count)++;
    return 1;
}

void gpm2_race_component_table_fill_assessment_inputs(const gpm2_race_component_table_view_t *view,
                                                      gpm2_race_late_failure_in_t *late_in,
                                                      gpm2_race_reliability_assessment_in_t *reliability_in) {
    if (late_in != 0) {
        late_in->table_byte_01 = view->quality[1];
        late_in->table_byte_02 = view->quality[2];
        late_in->table_byte_0b = view->quality[0x0b];
        late_in->table_byte_0c = view->quality[0x0c];
        late_in->table_byte_11 = view->quality[0x11];
        late_in->table_word_2a = view->word_2a;
    }
    if (reliability_in != 0) {
        reliability_in->table_word_16 = view->word_16;
        reliability_in->table_word_18 = view->word_18;
        reliability_in->table_word_1a = view->word_1a;
        reliability_in->table_word_2c = view->word_2c;
    }
}

int32_t gpm2_race_component_failure_allowance_test(const uint8_t *raw_table,
                                                   int32_t threshold) {
    int32_t allowance;
    if (raw_table == 0) {
        return 0;
    }
    allowance = (int32_t)raw_table[2] * 25 + 0x294;
    if (race_record_read_s16(raw_table, 0x2a) == 6) {
        allowance += 10;
    }
    else if (race_record_read_s16(raw_table, 0x2a) == 5) {
        allowance += 20;
    }
    return allowance >= threshold ? 1 : 0;
}

int32_t gpm2_race_component_weighted_score_test(const uint8_t *raw_table,
                                                int16_t threshold_word) {
    int32_t score;
    int32_t limit;
    if (raw_table == 0) {
        return 0;
    }
    score = (int32_t)raw_table[1] * 14 +
            (int32_t)raw_table[0x11] * 10 +
            (int32_t)raw_table[0x0c] * 25 +
            (int32_t)raw_table[0x0b] * 18;
    limit = (int32_t)threshold_word - 0x258;
    return score >= limit ? 1 : 0;
}

int16_t gpm2_race_team_component_threshold_word(const uint8_t *team_record,
                                                const uint8_t *threshold_table) {
    if (team_record == 0 || threshold_table == 0) {
        return 0;
    }
    return race_record_read_s16(threshold_table, (int32_t)team_record[0] * 0x20);
}

void gpm2_race_late_failure_rolls(gpm2_race_car_wear_t *car,
                                  const gpm2_race_late_failure_in_t *in,
                                  gpm2_rng_t *rng,
                                  gpm2_race_late_failure_out_t *out) {
    int32_t first_limit;
    int32_t second_score;
    int32_t roll;

    memset(out, 0, sizeof(*out));
    if (car == 0 || in == 0) {
        return;
    }
    out->reliability_flags = in->reliability_flags;

    if (in->word_67d830 > 0x0b && car->current_lap > 0x2fu) {
        first_limit = (int32_t)in->table_byte_02 * 25 + 0x294;
        if (in->table_word_2a == 6) {
            first_limit += 10;
        }
        else if (in->table_word_2a == 5) {
            first_limit += 20;
        }
        if (first_limit < in->threshold_word) {
            int32_t incident = 0;
            if (in->team_control_byte == 0u) {
                out->rand_calls++;
                roll = (gpm2_msvc_rand(rng) * 120) / 0x7fff;
                incident = roll == 1;
            }
            else if (in->team_control_byte == 1u) {
                out->rand_calls++;
                roll = (gpm2_msvc_rand(rng) * 11) / 0x7fff;
                incident = roll == 1;
            }
            if (incident != 0) {
                gpm2_race_incident_out_t incident_out;
                gpm2_race_incident_apply(car, 9, in->incident_context, rng, &incident_out);
                out->rand_calls += incident_out.rand_calls;
                out->incident_applications += incident_out.applied;
                out->failure9_events++;
                out->incident_messages++;
                out->reliability_flags |= 0x20u;
            }
        }

        second_score = (int32_t)in->table_byte_01 * 14 +
                       (int32_t)in->table_byte_11 * 10 +
                       (int32_t)in->table_byte_0c * 25 +
                       (int32_t)in->table_byte_0b * 18;
        if ((int32_t)in->threshold_word - 600 > second_score) {
            int32_t incident = 0;
            if (in->team_control_byte == 0u) {
                out->rand_calls++;
                roll = (gpm2_msvc_rand(rng) * 120) / 0x7fff;
                incident = roll == 1;
            }
            else if (in->team_control_byte == 1u) {
                out->rand_calls++;
                roll = (gpm2_msvc_rand(rng) * 9) / 0x7fff;
                incident = roll == 1;
            }
            if (incident != 0) {
                gpm2_race_incident_out_t incident_out;
                gpm2_race_incident_apply(car, 0x47, in->incident_context, rng, &incident_out);
                out->rand_calls += incident_out.rand_calls;
                out->incident_applications += incident_out.applied;
                out->failure47_events++;
                out->incident_messages++;
                out->reliability_flags |= 0x40u;
            }
        }
    }

    if ((int32_t)car->current_lap == (int32_t)in->lap_trigger_source - 0x15 &&
        in->word_67d830 > 0x0e) {
        int32_t limit = (int32_t)in->table_byte_02 * 2 + 0x1a;
        out->rand_calls++;
        roll = (gpm2_msvc_rand(rng) * limit) / 0x7fff;
        if (roll == 1 && (int32_t)car->byte_535 == (int32_t)in->table_word_2a) {
            car->byte_535 = (uint8_t)(car->byte_535 - 1u);
            out->byte535_decrements++;
            out->lap_message_events++;
        }
    }
}

void gpm2_race_reliability_assessment(const gpm2_race_car_wear_t *car,
                                      const gpm2_race_reliability_assessment_in_t *in,
                                      gpm2_rng_t *rng,
                                      gpm2_race_reliability_assessment_out_t *out) {
    int32_t incident = 0;
    int32_t wear_word;

    memset(out, 0, sizeof(*out));
    if (car == 0 || in == 0) {
        return;
    }
    out->reliability_flags = in->reliability_flags;
    if (in->session_kind == 4u) {
        return;
    }

    if (in->table_word_16 == 0 || in->table_word_18 == 0) {
        incident = 0x11;
        out->reliability_flags |= 0x80u;
    }

    wear_word = in->table_word_1a;
    if (wear_word < -90) {
        wear_word = 180;
    }
    if (wear_word < 0) {
        wear_word = 0;
    }
    if (wear_word < 10) {
        out->reliability_flags |= 4u;
        incident = 0x0c;
    }
    else if (wear_word > 170) {
        out->reliability_flags |= 8u;
        incident = 0x0c;
    }

    if (in->table_word_2c > 80 || in->table_word_2c < 30) {
        out->reliability_flags |= 2u;
        incident = 0x0c;
    }
    if (car->fuel == 0) {
        out->reliability_flags |= 0x100u;
        incident = 2;
    }
    if (incident != 0) {
        gpm2_race_incident_out_t incident_out;
        gpm2_race_incident_apply((gpm2_race_car_wear_t *)car, incident, in->incident_context,
                                 rng, &incident_out);
        out->rand_calls += incident_out.rand_calls;
        out->incident_applications += incident_out.applied;
        out->incident_code = incident;
        out->incident_events = 1;
    }
}

void gpm2_lap_wear_and_failure_step(gpm2_race_car_wear_t *car, uint8_t session_mode, uint8_t wet_level, uint8_t is_player_team, int32_t base_tyre_wear, gpm2_rng_t *rng, gpm2_lap_wear_events_t *events) {
    int32_t wear = base_tyre_wear;
    int32_t c;
    int32_t comp;
    memset(events, 0, sizeof(*events));
    if (car->pit_phase == -1) {
        return;
    }
    c = (int32_t)car->stability_input - 0x17;
    if (c < 1) {
        if (c < 0) {
            c = 0x17 - (int32_t)car->stability_input;
            if (((events->rand_calls++, gpm2_msvc_rand(rng)) * 0x17) / 0x7fff < c) {
                wear >>= 1;
            }
            car->stability = (uint8_t)(car->stability - (uint8_t)(c / 12));
        } else if (car->stability < 0x65u) {
            if (car->stability < 100u) {
                car->stability = (uint8_t)(car->stability + 1u);
            }
        } else {
            car->stability = (uint8_t)(car->stability - 1u);
        }
    } else {
        if (((events->rand_calls++, gpm2_msvc_rand(rng)) * 0x17) / 0x7fff < c) {
            wear += 1;
        }
        car->stability = (uint8_t)(car->stability + (uint8_t)(c / 10) + 1u);
    }
    if (gpm2_select_tyre_compound((int8_t)wet_level, 0) != car->tyre_type) {
        events->wrong_tyres = 1;
    }
    car->wear_score = (int16_t)((int32_t)car->stability * 5 - 500 + car->wear_score);
    if (wet_level > 1u && car->stability > 0x5bu) {
        car->stability = (uint8_t)(car->stability - 1u);
    }
    if (car->stability > 0x77u) {
        events->incident_stability = 1;
    }
    if (car->stability < 0x51u) {
        events->spin = 1;
        car->state = 0xc;
    }
    if ((session_mode != 5u || car->current_lap > 1u) && car->pit_phase >= 0) {
        if ((int32_t)car->tyre_life < wear) {
            int32_t roll;
            car->tyre_life = 0;
            events->puncture = 1;
            roll = ((events->rand_calls++, gpm2_msvc_rand(rng)) *
                    ((int32_t)car->puncture_limit - 4)) / 0x7fff;
            car->pit_schedule_position = (int16_t)(roll + 2);
            car->pit_desire = 100;
        } else {
            car->tyre_life = (int8_t)(car->tyre_life - (int8_t)wear);
        }
        car->tyre_age = (int8_t)(car->tyre_age + 1);
        if (car->fuel > 0) {
            int32_t mix;
            car->fuel = (int8_t)(car->fuel - 1);
            mix = (int32_t)car->fuel_mix - 0x17;
            if (mix >= 1) {
                if (((events->rand_calls++, gpm2_msvc_rand(rng)) * 0x3c) / 0x7fff < mix) {
                    car->fuel = (int8_t)(car->fuel - 1);
                }
            } else if (mix < 0 &&
                       ((events->rand_calls++, gpm2_msvc_rand(rng)) * 0x3c) / 0x7fff < (int32_t)(0x17 - car->fuel_mix)) {
                car->fuel = (int8_t)(car->fuel + 1);
            }
            if (car->fuel < 2 && is_player_team != 0u) {
                events->low_fuel_warning = 1;
            }
        }
    }
    if (car->fuel < 1 && car->state != 0x84 && car->state != 0x85 && car->state != 0x86 &&
        (session_mode != 5u || (int16_t)car->current_lap < car->laps_target)) {
        car->fuel = 0;
        car->state = 0x82;
        events->out_of_fuel = 1;
    }
    for (comp = 0; comp < 0x13; comp++) {
        int32_t amount = 0;
        if ((car->wear_mask & (1u << comp)) == 0u) {
            continue;
        }
        if (comp < 8) {
            if (((events->rand_calls++, gpm2_msvc_rand(rng)) * 5) / 0x7fff == 0) {
                amount = 1;
                if (((events->rand_calls++, gpm2_msvc_rand(rng)) * 0xe6) / 0x7fff < (int32_t)car->comp_quality * -6 + 100) {
                    amount = 2;
                }
            }
        } else if (comp > 10 && ((events->rand_calls++, gpm2_msvc_rand(rng)) * 0xd) / 0x7fff == 0) {
            amount = 1;
        }
        if (car->condition[comp] == amount || car->condition[comp] - amount < 0) {
            if (is_player_team != 0u) {
                car->condition[comp] = 0;
                events->component_failures = (uint8_t)(events->component_failures + 1u);
            } else {
                car->condition[comp] =
                    (int16_t)(((events->rand_calls++, gpm2_msvc_rand(rng)) * 0x32) / 0x7fff + 0x14);
            }
        } else {
            car->condition[comp] = (int16_t)(car->condition[comp] - amount);
        }
    }
}

int32_t gpm2_lap_complete_fastest_check(gpm2_fastest_lap_state_t *state, uint8_t session_mode, int16_t pit_phase, gpm2_lap_time_t current_lap, int32_t driver_id) {
    state->telemetry_last_lap = current_lap;
    if (gpm2_lap_time_less(current_lap, state->car_best_lap) && current_lap.minute > 0) {
        state->car_best_lap = current_lap;
    }
    if (session_mode == 5u && pit_phase > 0 && current_lap.minute > 0 &&
        gpm2_lap_time_less(state->telemetry_last_lap, state->session_fastest)) {
        state->active_track_fastest = state->car_best_lap;
        state->session_fastest = state->car_best_lap;
        state->track_table_fastest = state->car_best_lap;
        state->active_driver = driver_id;
        state->session_driver = driver_id;
        state->track_driver = driver_id;
        return 1;
    }
    return 0;
}

void gpm2_process_race_results(const int16_t finish_drivers[20], const int16_t finish_teams[20], int32_t pole_driver, int32_t fl_driver, const uint16_t points_table[20], int16_t pole_pts, int16_t fl_pts, uint8_t races_in_season, gpm2_race_results_state_t *st) {
    int32_t i;
    int32_t last_driver = -1;
    for (i = 0; i < 20; i++) {
        int32_t pts;
        if (finish_teams[i] == -1) {
            continue;
        }
        last_driver = finish_drivers[i];
        pts = points_table[i];
        st->drivers[last_driver].race_pts = (int16_t)pts;
        if (pts != 0) {
            st->drivers[last_driver].pts_finishes = (int16_t)(st->drivers[last_driver].pts_finishes + 1);
            st->drivers[last_driver].season_pts = (int16_t)(st->drivers[last_driver].season_pts + pts);
            st->drivers[last_driver].career_pts = (int16_t)(st->drivers[last_driver].career_pts + pts);
            if (i < 0xd && finish_teams[i] != -1) {
                st->team_points[finish_teams[i]] =
                    (uint16_t)(st->team_points[finish_teams[i]] + (uint16_t)pts);
            }
        }
        st->drivers[last_driver].last_pts = (uint8_t)pts;
        gpm2_finance_transaction(&st->finances[st->drivers[last_driver].team], 8, pts * 10000);
    }
    gpm2_finance_transaction(&st->finances[st->drivers[pole_driver].team], 8, 10000);
    st->drivers[pole_driver].season_pts = (int16_t)(st->drivers[pole_driver].season_pts + pole_pts);
    if (last_driver >= 0) {
        st->drivers[last_driver].race_pts = (int16_t)(st->drivers[last_driver].race_pts + pole_pts);
        st->drivers[last_driver].last_pts = (uint8_t)(st->drivers[last_driver].last_pts + (uint8_t)pole_pts);
        st->drivers[last_driver].career_pts = (int16_t)(st->drivers[last_driver].career_pts + pole_pts);
    }
    st->team_points[st->drivers[pole_driver].team] =
        (uint16_t)(st->team_points[st->drivers[pole_driver].team] + (uint16_t)pole_pts);
    if (fl_driver >= 0) {
        st->drivers[fl_driver].season_pts = (int16_t)(st->drivers[fl_driver].season_pts + fl_pts);
        st->team_points[st->drivers[fl_driver].team] =
            (uint16_t)(st->team_points[st->drivers[fl_driver].team] + (uint16_t)fl_pts);
        st->drivers[fl_driver].fl_count = (int16_t)(st->drivers[fl_driver].fl_count + 1);
        st->drivers[fl_driver].race_pts = (int16_t)(st->drivers[fl_driver].race_pts + fl_pts);
        gpm2_finance_transaction(&st->finances[st->drivers[fl_driver].team], 8, 5000);
    }
    for (i = 0; i < 0x4e; i++) {
        if (st->drivers[i].pay_flag != 0u && st->drivers[i].team < 0xe && st->drivers[i].raced != 0xffu) {
            gpm2_finance_transaction(&st->finances[st->drivers[i].team], 30,
                                     (int32_t)(st->drivers[i].salary / races_in_season));
        }
    }
}

/* Wave 8: per-tick race timer cascade, weather arithmetic and terminal retirement
   severity, reconstructed from FUN_0048b350 (VA 0x0048b350). All multiplies and
   divisions reproduce the original signed 32-bit rand scaling evidence. */

int32_t gpm2_race_car_timer_step(gpm2_race_car_timer_t *timer, gpm2_rng_t *rng) {
    int32_t result = 0;
    int32_t lap_tenths = (int32_t)timer->lap_frac / 100;
    int32_t accum_tenths;
    int32_t jitter;
    lap_tenths += 1;
    if (lap_tenths < 10) {
        if (lap_tenths == 5) {
            result |= GPM2_TIMER_HALF_SECOND;
        }
        jitter = (gpm2_msvc_rand(rng) * 0x5a) / 0x7fff;
        timer->lap_frac = (int16_t)(lap_tenths * 100 + jitter);
        accum_tenths = (int32_t)timer->accum_frac / 100;
        accum_tenths += 1;
        if (accum_tenths > 9) {
            accum_tenths = 0;
            timer->accum_second = (int16_t)(timer->accum_second + 1);
            if (timer->accum_second >= 0x3c) {
                timer->accum_second = 0;
                timer->accum_minute = (int16_t)(timer->accum_minute + 1);
                if (timer->accum_minute >= 0x3c) {
                    timer->accum_minute = 0;
                    timer->accum_hour = (int16_t)(timer->accum_hour + 1);
                    if (timer->accum_hour >= 2) {
                        result |= GPM2_TIMER_SESSION_TIME_UP;
                    }
                }
            }
        }
        timer->accum_frac = (int16_t)(accum_tenths * 100 + jitter);
    }
    return result;
}


/* Wave 10: alternate per-tick clock cascade inside FUN_0048b350
 * (VA 0x0048c458..0x0048c536). Unlike the jittered lap-fraction path this
 * cascade increments the car+0x4e6 word by exactly one per tick with no
 * rand involvement, rolling at 0x3c into car+0x4e4 and again at 0x3c into
 * car+0x4e2. */
void gpm2_race_alt_clock_step(int16_t *w4e2, int16_t *w4e4, int16_t *w4e6) {
    *w4e6 = (int16_t)(*w4e6 + 1);
    if (*w4e6 >= 0x3c) {
        *w4e6 = 0;
        *w4e4 = (int16_t)(*w4e4 + 1);
        if (*w4e4 >= 0x3c) {
            *w4e4 = 0;
            *w4e2 = (int16_t)(*w4e2 + 1);
        }
    }
}

/* Wave 10: spin/off-track recovery counter arithmetic from FUN_0048b350.
 * State 0x83 (VA 0x0048d3f0..0x0048d49c) and state 0x80 both increment the
 * car+0xa phase word per tick, wrapping it to zero when it reaches 0x10,
 * then increment the car+0x6a tick byte. The state-specific exit thresholds
 * (byte > 0xb for spin state 0x83, byte > 0x13 plus the map-boundary and
 * track-tile checks for state 0x80) stay at the call sites because the
 * state-0x80 exits are inseparable from the collision/tile world state. */
int32_t gpm2_race_spin_recovery_tick(uint8_t *car,
                                     const gpm2_track_t *track,
                                     int32_t collision_hit,
                                     gpm2_race_spin_recovery_out_t *out) {
    int16_t heading;

    memset(out, 0, sizeof(*out));
    if (race_record_read_s16(car, 0x06) != 0x83) {
        return 0;
    }
    heading = (int16_t)(race_record_read_s16(car, 0x0a) + 1);
    race_record_write_s16(car, 0x0a, heading);
    if (heading >= 0x10) {
        heading = 0;
        race_record_write_s16(car, 0x0a, 0);
    }
    race_record_write_s16(car, 0x0a, heading);
    car[0x6a]++;
    if (car[0x6a] <= 0x0b) {
        return 1;
    }
    race_record_write_s16(car, 0x06, 8);
    race_record_write_s16(car, 0x62, 0);
    car[0x6a] = 0;
    out->exited = 1;
    if (track != 0) {
        int32_t row = ((int32_t)race_record_read_s16(car, 0x04) & ~1) >> 1;
        if (row >= 0 && row < track->trd_row_count) {
            race_record_write_s16(car, 0x0a, track->trd_rows[row].heading);
            race_record_write_s16(car, 0x00, track->trd_rows[row].x);
            race_record_write_s16(car, 0x02, track->trd_rows[row].y);
        }
    }
    if (collision_hit == 1) {
        race_record_write_s16(car, 0x06, 0x8c);
        race_record_write_s16(car, 0x62, 0);
        car[0x6a] = 0;
        out->terminal_collision = 1;
    }
    return 1;
}

int32_t gpm2_race_pitlane_movement_tick(uint8_t *car,
                                        const gpm2_race_pitlane_movement_in_t *in,
                                        gpm2_race_pitlane_movement_out_t *out) {
    int16_t ticks;
    int16_t lane;
    int16_t old_lane;
    memset(out, 0, sizeof(*out));
    if (in == 0 || in->rows == 0 || in->pitlane_len <= 0) {
        return -1;
    }
    if (race_record_read_s16(car, 0x64) != 0) {
        out->service_wait = 1;
        return 0;
    }
    old_lane = race_record_read_s16(car, 0x578);
    ticks = (int16_t)(race_record_read_s16(car, 0x57a) + 1);
    race_record_write_s16(car, 0x57a, ticks);
    lane = (int16_t)gpm2_race_pitlane_progress(ticks, in->pitlane_len);
    race_record_write_s16(car, 0x578, lane);
    if (in->multiplayer_enabled && in->collision_hit &&
        race_record_read_s16(car, 0x06) == 0x85 &&
        (race_record_read_s16(car, 0x04) < in->blocker_position ||
         (race_record_read_s16(car, 0x04) == in->blocker_position &&
          in->blocker_index < in->self_index))) {
        race_record_write_s16(car, 0x57a, (int16_t)(ticks - 1));
        race_record_write_s16(car, 0x578, old_lane);
        out->blocked_by_collision = 1;
        return 0;
    }
    if (lane < in->pitlane_len && lane >= 0 && lane < in->row_count) {
        race_record_write_s16(car, 0x00, (int16_t)(in->rows[lane].x - 4));
        race_record_write_s16(car, 0x02, (int16_t)(in->rows[lane].y - 4));
        race_record_write_s16(car, 0x0a, in->rows[lane].heading);
        out->position_updated = 1;
    }
    return 1;
}

int32_t gpm2_race_pit_arrival_check(uint8_t *car,
                                    const gpm2_race_pit_arrival_in_t *in,
                                    gpm2_rng_t *rng,
                                    gpm2_race_pit_arrival_out_t *out) {
    memset(out, 0, sizeof(*out));
    if (in == 0 || in->team_busy == 0 || in->incident_byte == 0) {
        return -1;
    }
    if (race_record_read_s16(car, 0x06) != 0x84 ||
        race_record_read_s16(car, 0x578) < in->pitbox_position) {
        return 0;
    }
    out->lap_events++;

    if (*in->team_busy == 1u) {
        race_record_write_s16(car, 0x06, 0x85);
        race_record_write_s16(car, 0x506, 0);
        *in->team_busy = 0;
        race_record_write_s16(car, 0x1a, -1);
        out->occupied_wait = 1;
        return 2;
    }

    if (in->session_mode == 5u) {
        if (race_record_read_s16(car, 0x78) == 2) {
            race_record_write_s16(car, 0x06, 0x82);
            *in->incident_byte = 0x0d;
            out->retired = 1;
            return 3;
        }
        *in->team_busy = 1;
        race_record_write_s16(car, 0x06, 0x85);
        if (race_record_read_s16(car, 0x78) == 3) {
            race_record_write_s16(car, 0x64, 0x23);
        }
        else {
            race_record_write_s16(car, 0x64, 0);
        }
        if (((gpm2_msvc_rand(rng) * 3) / 0x7fff) == 0) {
            out->commentary_events++;
        }
        out->rand_calls++;
        out->accepted_service = 1;
        {
            gpm2_race_pit_position_out_t position_out;
            gpm2_race_ai_service_out_t ai_out;
            gpm2_race_pit_service_positioning(car, in->lateral_delta, &position_out);
            out->positioned = 1;
            if (in->player_controlled != 0 && in->player_arrival != 0) {
                gpm2_race_player_arrival_out_t player_out;
                if (gpm2_race_player_pit_arrival_branch(car, in->player_arrival, &player_out) >= 0) {
                    out->player_branch_applied = 1;
                }
            }
            else if (in->ai_service != 0 &&
                     gpm2_race_ai_pit_service_setup(car, in->ai_service, &ai_out) == 1) {
                out->ai_service_applied = 1;
            }
        }
        return 1;
    }

    race_record_write_s16(car, 0x06, 0x8d);
    {
        gpm2_race_pit_position_out_t position_out;
        gpm2_race_ai_service_out_t ai_out;
        gpm2_race_pit_service_positioning(car, in->lateral_delta, &position_out);
        out->positioned = 1;
        if (in->player_controlled != 0 && in->player_arrival != 0) {
            gpm2_race_player_arrival_out_t player_out;
            if (gpm2_race_player_pit_arrival_branch(car, in->player_arrival, &player_out) >= 0) {
                out->player_branch_applied = 1;
            }
        }
        else if (in->ai_service != 0 &&
                 gpm2_race_ai_pit_service_setup(car, in->ai_service, &ai_out) == 1) {
            out->ai_service_applied = 1;
        }
    }
    return 4;
}

int32_t gpm2_race_player_pit_arrival_branch(uint8_t *car,
                                            const gpm2_race_player_arrival_in_t *in,
                                            gpm2_race_player_arrival_out_t *out) {
    memset(out, 0, sizeof(*out));
    if (in == 0 || in->team_control == 0) {
        return -1;
    }
    if (race_record_read_s16(car, 0x78) == 3) {
        out->damage_skipped = 1;
        return 0;
    }
    if (in->network_enabled != 0 && in->network_secondary == 0 &&
        in->interactive_available != 0) {
        int16_t ticks = (int16_t)(race_record_read_s16(car, 0x57a) - 1);
        int16_t lane = (int16_t)gpm2_race_pitlane_progress(ticks, in->pitlane_len);
        int16_t x;
        int16_t y;
        if (in->rows == 0 || lane < 0 || lane >= in->row_count) {
            return -1;
        }
        race_record_write_s16(car, 0x57a, ticks);
        race_record_write_s16(car, 0x578, lane);
        x = (int16_t)(in->rows[lane].x - 4);
        y = (int16_t)(in->rows[lane].y - 4);
        race_record_write_s16(car, 0x508, x);
        race_record_write_s16(car, 0x00, x);
        race_record_write_s16(car, 0x50a, y);
        race_record_write_s16(car, 0x02, y);
        *in->team_control = 0;
        race_record_write_s16(car, 0x06, 0x84);
        race_record_write_s16(car, 0x64, 0);
        out->interactive_wait = 1;
        return 2;
    }
    race_record_write_s16(car, 0x64, 0x96);
    out->noninteractive_service = 1;
    return 1;
}

int32_t gpm2_race_ai_pit_service_setup(uint8_t *car,
                                       const gpm2_race_ai_service_in_t *in,
                                       gpm2_race_ai_service_out_t *out) {
    uint32_t tyre_base;
    memset(out, 0, sizeof(*out));
    if (in == 0) {
        return -1;
    }
    tyre_base = (uint32_t)car[0x511] * 3u;
    car[tyre_base + 0x519u] = 100;
    race_record_write_s16(car, 0x64, 0x96);
    if (in->session_mode == 5u) {
        car[0x7e] = (uint8_t)in->race_fuel;
        race_record_write_s16(car, 0x512, in->stop_duration);
        race_record_write_s16(car, 0x64, in->converted_counter);
        out->service_events += 5;
        if (race_record_read_s16(car, 0x78) != 3) {
            out->service_events++;
        }
    }
    else {
        car[0x7e] = 0x1e;
    }
    car[tyre_base + 0x517u] = in->weather_tyre;
    return 1;
}

int32_t gpm2_race_pit_service_positioning(uint8_t *car,
                                          int32_t lateral_delta,
                                          gpm2_race_pit_position_out_t *out) {
    uint32_t packed = gpm2_race_lateral_move(
        race_record_read_s16(car, 0x00), race_record_read_s16(car, 0x02),
        race_record_read_s16(car, 0x0a), lateral_delta);
    int16_t x = (int16_t)packed;
    int16_t y = (int16_t)(packed >> 16);
    memset(out, 0, sizeof(*out));
    race_record_write_s16(car, 0x508, x);
    race_record_write_s16(car, 0x00, x);
    race_record_write_s16(car, 0x50a, y);
    race_record_write_s16(car, 0x02, y);
    out->x = x;
    out->y = y;
    return 1;
}

int32_t gpm2_race_pit_exit_tail(uint8_t *car,
                                const gpm2_race_pit_exit_in_t *in,
                                gpm2_rng_t *rng,
                                gpm2_race_pit_exit_out_t *out) {
    int32_t end_index;
    int32_t x;
    int32_t y;
    int32_t row;
    int16_t pos;
    memset(out, 0, sizeof(*out));
    if (in == 0 || in->rows == 0 || in->track == 0 || in->incident_byte == 0 ||
        in->pitlane_len <= 0 || in->track_scalar == 0) {
        return -1;
    }
    if (race_record_read_s16(car, 0x578) < in->pitlane_len) {
        return 0;
    }
    end_index = in->pitlane_len - 1;
    if (end_index >= in->row_count) {
        return -1;
    }
    x = (int32_t)in->rows[end_index].x - 4;
    y = (int32_t)in->rows[end_index].y - 4;
    out->inverse_x = x + 4;
    out->inverse_y = y + 4;
    race_record_write_s16(car, 0x06, 8);
    race_record_write_s16(car, 0x0e, 0);
    row = gpm2_track_position_from_pixel(in->track->trd_rows, in->track->trd_row_count, out->inverse_x, out->inverse_y);
    if (row < 0) {
        return -1;
    }
    pos = (int16_t)(row * 2);
    race_record_write_s16(car, 0x04, pos);
    race_record_write_s16(car, 0x1a, -1);
    if (car[0x21] == 0u && in->session_mode < 4u) {
        race_record_write_s16(car, 0x4e4, 0);
        race_record_write_s16(car, 0x4e6, 0);
        race_record_write_s16(car, 0x4e8, 0);
        race_record_write_s16(car, 0x4e2, 0);
    }
    race_record_write_s16(car, 0x530, 7000);
    car[0x536] = 0x80; car[0x537] = 0x3e; car[0x538] = 0; car[0x539] = 0;
    race_record_write_s16(car, 0x80, gpm2_race_pit_exit_scale(pos, in->track_scalar));
    out->exited = 1;

    if ((int8_t)car[0x7e] < 1) {
        if ((in->session_mode == 5u && (int16_t)car[0x21] < race_record_read_s16(car, 0x1e)) ||
            in->session_mode != 5u) {
            car[0x7e] = 0;
            race_record_write_s16(car, 0x06, 0x82);
            *in->incident_byte = 2;
            out->retired = 1;
        }
    }
    else {
        int32_t scale;
        if ((*in->incident_byte != 2u || (int8_t)car[0x7e] < 1) && *in->incident_byte != 0u) {
            car[0x50d] = 99;
        }
        *in->incident_byte = 0;
        scale = (int32_t)in->driver_byte_d * 0x14 + 0xb;
        if (((gpm2_msvc_rand(rng) * scale) / 0x7fff) == 0 && in->session_mode == 5u) {
            race_record_write_s16(car, 0x78, 3);
            out->damage_roll_event = 1;
        }
        out->rand_calls++;
    }
    if (in->session_mode == 5u) {
        if (((gpm2_msvc_rand(rng) * 3) / 0x7fff) == 0) {
            out->commentary_events++;
        }
        out->rand_calls++;
    }
    return 1;
}

int32_t gpm2_race_pit_service_countdown(uint8_t *car,
                                        const gpm2_race_pit_service_in_t *in,
                                        gpm2_rng_t *rng,
                                        gpm2_race_pit_service_out_t *out) {
    int16_t counter;
    int32_t lane;
    memset(out, 0, sizeof(*out));
    if (in == 0 || in->team_busy == 0 || in->incident_byte == 0) {
        return -1;
    }
    if (race_record_read_s16(car, 0x06) != 0x85 ||
        race_record_read_s16(car, 0x64) <= 0) {
        return 0;
    }
    counter = (int16_t)(race_record_read_s16(car, 0x64) - 1);
    race_record_write_s16(car, 0x64, counter);
    if (counter > 0) {
        return 0;
    }

    if (((gpm2_msvc_rand(rng) * 100) / 0x7fff) < 4 - (int32_t)in->driver_byte_d) {
        race_record_write_s16(car, 0x64, 0x32);
        out->rand_calls++;
        return 0;
    }
    out->rand_calls++;
    if (race_record_read_s16(car, 0x78) == 3) {
        out->damage_events++;
    }
    race_record_write_s16(car, 0x64, 0);
    *in->team_busy = 0;
    race_record_write_s16(car, 0x506, 0);
    race_record_write_s16(car, 0x78, 0);
    lane = race_record_read_s16(car, 0x578);
    if (in->rows != 0 && lane >= 0 && lane < in->row_count) {
        race_record_write_s16(car, 0x00, (int16_t)(in->rows[lane].x - 4));
        race_record_write_s16(car, 0x02, (int16_t)(in->rows[lane].y - 4));
    }
    out->released = 1;

    if ((int8_t)car[0x7e] < 1) {
        car[0x7e] = 0;
        race_record_write_s16(car, 0x06, 0x82);
        *in->incident_byte = 2;
        if (car[0x514] < 8u && in->session_mode == 5u) {
            car[0x514] = (uint8_t)(car[0x514] + 0x14u);
        }
        out->retired = 1;
        out->service_events++;
    }
    return 1;
}

int32_t gpm2_race_state80_tick(uint8_t *car,const uint8_t *tilemap,gpm2_race_state80_out_t *out){
 int16_t h; int32_t x,y,f,r; uint32_t packed; uint8_t tp,tm;
 memset(out,0,sizeof(*out)); if(race_record_read_s16(car,6)!=0x80)return 0;
 h=(int16_t)(race_record_read_s16(car,0x0a)+1); if(h>=16)h=0;
 race_record_write_s16(car,0x0a,race_record_read_s16(car,0x62));
 packed=gpm2_race_lateral_move(race_record_read_s16(car,0),race_record_read_s16(car,2),race_record_read_s16(car,0x62),1);
 race_record_write_s16(car,0x0a,h); car[0x6a]++;
 x=(int16_t)packed; y=(int16_t)(packed>>16); race_record_write_s16(car,0,(int16_t)x); race_record_write_s16(car,2,(int16_t)y); out->moved=1;
 tp=0; tm=0xff; gpm2_race_evade_tile_offsets(x,y,&f,&r);
 if(f>=0&&f<GPM2_RACE_TILEMAP_BYTES)tp=tilemap[f]; if(r>=0&&r<GPM2_RACE_TILEMAP_BYTES)tm=tilemap[r];
 if(gpm2_race_state80_exit(x,y,tp,tm,car[0x6a])){race_record_write_s16(car,6,0x8c);race_record_write_s16(car,0x62,0);car[0x6a]=0;out->exited=1;}
 return 1;
}

int32_t gpm2_race_mode4_predispatch(uint8_t *car,
                                    const gpm2_race_mode4_predispatch_in_t *in,
                                    gpm2_rng_t *rng,
                                    gpm2_race_mode4_predispatch_out_t *out) {
    memset(out, 0, sizeof(*out));
    if (in == 0 || rng == 0 || in->message_c8 == 0 ||
        in->message_c6 == 0 || in->message_c7 == 0) {
        return -1;
    }
    if (race_record_read_s16(car, 0x06) == 0x85) {
        out->state85_exit = 1;
        return 2;
    }

    if (in->car_prevent_byte == 0u && race_record_read_s16(car, 0x1a) == 0 &&
        *in->message_c8 == 0u) {
        int32_t roll = (gpm2_msvc_rand(rng) * 147) / 0x7fff;
        out->notification_rolls++;
        out->notification_roll = roll;
        if (roll == 0 && !in->message_busy) {
            out->notification_events++;
            *in->message_c8 = 1;
        }
    }

    if (race_record_read_s16(car, 0x04) > 0x2bc &&
        race_record_read_s16(car, 0x1a) > 0) {
        int32_t roll = (gpm2_msvc_rand(rng) * 11) / 0x7fff;
        out->maneuver_rolls++;
        out->maneuver_roll = roll;
        if (roll == 1) {
            int32_t x = race_record_read_s16(car, 0x00);
            int32_t y = race_record_read_s16(car, 0x02);
            int32_t heading = race_record_read_s16(car, 0x0a);
            uint32_t packed = gpm2_race_lateral_move(x, y, heading, 4);
            int32_t usable = 1;
            int32_t forward;
            int32_t rear;
            int32_t mx;
            int32_t my;
            uint8_t forward_tile = 0;
            uint8_t rear_tile = 0;
            out->maneuver = 1;
            out->maneuver_delta = 4;
            mx = (int16_t)packed;
            my = (int16_t)(packed >> 16);
            gpm2_race_evade_tile_offsets(mx, my, &forward, &rear);
            if (in->tilemap != 0) {
                if (forward >= 0 && forward < GPM2_RACE_TILEMAP_BYTES) {
                    forward_tile = in->tilemap[forward];
                }
                if (rear >= 0 && rear < GPM2_RACE_TILEMAP_BYTES) {
                    rear_tile = in->tilemap[rear];
                }
            }
            if (forward_tile < 0x60u || forward_tile > 0x75u ||
                rear_tile < 0x60u || rear_tile > 0x75u) {
                usable = 0;
            }
            if (!usable) {
                packed = gpm2_race_lateral_move(x, y, heading, -4);
                out->maneuver_delta = -4;
                mx = (int16_t)packed;
                my = (int16_t)(packed >> 16);
            }
            race_record_write_s16(car, 0x00, (int16_t)mx);
            race_record_write_s16(car, 0x02, (int16_t)my);
            race_record_write_s16(car, 0x6c, 0x73);

            if (*in->message_c6 == 0u) {
                int32_t commentary_roll = (gpm2_msvc_rand(rng) * 47) / 0x7fff;
                out->commentary8_rolls++;
                out->commentary8_roll = commentary_roll;
                if (commentary_roll == 0 && !in->message_busy) {
                    out->commentary8_events++;
                    *in->message_c6 = 1;
                }
            }
            if (!out->commentary8_events && *in->message_c7 == 0u) {
                int32_t commentary_roll = (gpm2_msvc_rand(rng) * 147) / 0x7fff;
                out->commentary10_rolls++;
                out->commentary10_roll = commentary_roll;
                if (commentary_roll == 0 && !in->message_busy) {
                    out->commentary10_events++;
                    *in->message_c7 = 1;
                }
            }
        }
    }
    return 1;
}

int32_t gpm2_race_replacement_seat_scan(const uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                        int32_t team_index,
                                        const uint8_t *replacement_table,
                                        gpm2_race_replacement_scan_out_t *out) {
    int32_t seat;
    memset(out, 0, sizeof(*out));
    out->selected_seat = -1;
    if (cars == 0 || replacement_table == 0 || team_index < 0) {
        return -1;
    }
    for (seat = 0; seat < 3; seat++) {
        int32_t car_index = team_index * 3 + seat;
        int32_t table_offset = team_index * 432 + seat * 144;
        int16_t allocation;
        out->scanned_seats++;
        if (car_index < 0 || car_index >= GPM2_RACE_CAR_COUNT ||
            cars[car_index][0x514] <= 8u) {
            continue;
        }
        allocation = (int16_t)((uint16_t)replacement_table[table_offset + 0x7a] |
                               ((uint16_t)replacement_table[table_offset + 0x7b] << 8));
        if (allocation >= 0 && allocation < 0xff) {
            out->selected_seat = seat;
        }
    }
    return 1;
}

int32_t gpm2_race_driver_name_table_select(int8_t encoded, int32_t *index_out, int32_t *stride_out) {
    int32_t value = encoded;
    if (index_out == 0 || stride_out == 0) return -1;
    if (value < 0) {
        *index_out = -value - 1;
        *stride_out = 20;
        return 1;
    }
    if (value > 0x4e) {
        *index_out = 0xff - value;
        *stride_out = 20;
        return 1;
    }
    *index_out = value;
    *stride_out = 21;
    return 0;
}

int32_t gpm2_race_driver_name_resolve(const uint8_t *driver_records,
                                      int16_t driver_index,
                                      const uint8_t *normal_names,
                                      const uint8_t *special_names,
                                      gpm2_race_driver_name_t *out) {
    int32_t encoded;
    int32_t table;
    const uint8_t *base;
    if (driver_records == 0 || out == 0 || driver_index < 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    out->driver_record_offset = (int32_t)driver_index * 174;
    encoded = (int8_t)driver_records[out->driver_record_offset];
    table = gpm2_race_driver_name_table_select((int8_t)encoded, &out->index, &out->stride);
    if (table < 0) {
        return -1;
    }
    out->table = table;
    out->offset = out->index * out->stride;
    base = table == 0 ? normal_names : special_names;
    if (base != 0) {
        out->name = base + out->offset;
    }
    return table;
}

int32_t gpm2_race_format_driver_message(char *output,
                                        uint32_t output_capacity,
                                        const char *format,
                                        const uint8_t *driver_name) {
    uint32_t written = 0;
    if (output == 0 || output_capacity == 0 || format == 0 || driver_name == 0) {
        return -1;
    }
    while (*format != '\0') {
        const char *insert = 0;
        uint32_t insert_len = 0;
        if (format[0] == '%' && format[1] == 's') {
            insert = (const char *)driver_name;
            format += 2;
        } else if (format[0] == '%' && format[1] == '%') {
            insert = "%";
            format += 2;
        } else {
            char one[2];
            one[0] = *format;
            one[1] = '\0';
            insert = one;
            format++;
            insert_len = 1;
            if (written + insert_len + 1 > output_capacity) {
                return -2;
            }
            output[written] = insert[0];
            written++;
            continue;
        }
        insert_len = (uint32_t)strlen(insert);
        if (written + insert_len + 1 > output_capacity) {
            return -2;
        }
        memcpy(output + written, insert, insert_len);
        written += insert_len;
    }
    output[written] = '\0';
    return (int32_t)written;
}

const char *gpm2_race_driver_surname(const char *name) {
    const char *space;
    if (name == 0) return 0;
    space = strrchr(name, ' ');
    if (space == 0) return name;
    return space + 1;
}

int32_t gpm2_race_car_number(const uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                             int32_t car_index,
                             const uint8_t *team_car_numbers) {
    uint8_t control;
    int32_t result;
    if (cars == 0 || team_car_numbers == 0 || car_index < 0 || car_index >= GPM2_RACE_CAR_COUNT) {
        return -1;
    }
    control = cars[car_index][0x26];
    result = team_car_numbers[control];
    if (control == 3) {
        if (car_index < 2) return -1;
        if (cars[car_index - 1][0x514] >= 8u) {
            result = team_car_numbers[1];
        } else if (cars[car_index - 2][0x514] >= 8u) {
            result = team_car_numbers[0];
        }
    }
    return result;
}

int32_t gpm2_race_ordering_message_info(int32_t kind,
                                        uint8_t session_mode,
                                        gpm2_race_ordering_message_info_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    if (kind == 0x67 || kind == 0x69 || kind == 0x6a || kind == 0x71) {
        out->prefix_candidate = 1;
        out->initial_gate_passed = 1;
    } else if (kind == 0x68) {
        out->initial_gate_passed = 1;
    } else if (session_mode == 5u) {
        out->initial_gate_passed = 1;
    }
    if (kind < 0x65 || kind > 0x79) return 1;
    out->in_message_switch = 1;
    out->appends_log = 1;
    switch (kind) {
    case 0x65: out->resource_id = 0x230b; out->parameter_form = GPM2_RACE_ORDERING_PARAM_NUMBER; break;
    case 0x66: out->resource_id = 0x230c; out->parameter_form = GPM2_RACE_ORDERING_PARAM_NUMBER; break;
    case 0x67: out->resource_id = 0x230e; out->parameter_form = GPM2_RACE_ORDERING_PARAM_SURNAME; break;
    case 0x68: out->resource_id = 0x230f; out->parameter_form = GPM2_RACE_ORDERING_PARAM_SURNAME; break;
    case 0x69: out->resource_id = 0x2310; out->parameter_form = GPM2_RACE_ORDERING_PARAM_SURNAME; break;
    case 0x6a: out->resource_id = 0x2311; out->parameter_form = GPM2_RACE_ORDERING_PARAM_SURNAME; break;
    case 0x6b: out->resource_id = 0x230f; out->parameter_form = GPM2_RACE_ORDERING_PARAM_SURNAME; break;
    case 0x6c: out->resource_id = 0x2313; out->parameter_form = GPM2_RACE_ORDERING_PARAM_SURNAME; break;
    case 0x6d:
    case 0x6e:
        out->resource_id = 0;
        out->parameter_form = GPM2_RACE_ORDERING_PARAM_NONE;
        out->appends_log = 0;
        break;
    case 0x6f: out->resource_id = 0x2314; out->parameter_form = GPM2_RACE_ORDERING_PARAM_SURNAME; break;
    case 0x70: out->resource_id = 0x2317; out->parameter_form = GPM2_RACE_ORDERING_PARAM_NUMBER; break;
    case 0x71: out->resource_id = 0x2318; out->parameter_form = GPM2_RACE_ORDERING_PARAM_SURNAME; break;
    case 0x72: out->resource_id = 0x2319; out->parameter_form = GPM2_RACE_ORDERING_PARAM_NUMBER; break;
    case 0x73: out->resource_id = 0x230d; out->parameter_form = GPM2_RACE_ORDERING_PARAM_NONE; break;
    case 0x74: out->resource_id = 0x231a; out->parameter_form = GPM2_RACE_ORDERING_PARAM_NUMBER_AND_TEXT; break;
    case 0x75: out->resource_id = 0x25e8; out->parameter_form = GPM2_RACE_ORDERING_PARAM_NUMBER; break;
    case 0x76: out->resource_id = 0x26bb; out->parameter_form = GPM2_RACE_ORDERING_PARAM_NUMBER; break;
    case 0x77: out->resource_id = 0x26ba; out->parameter_form = GPM2_RACE_ORDERING_PARAM_NUMBER; break;
    case 0x78: out->resource_id = 0x2747; out->parameter_form = GPM2_RACE_ORDERING_PARAM_NUMBER; break;
    case 0x79: out->resource_id = 0x2748; out->parameter_form = GPM2_RACE_ORDERING_PARAM_NUMBER; break;
    default: break;
    }
    return 1;
}

static int32_t race_radio_insert_piece(char *output,
                                       uint32_t capacity,
                                       uint32_t *written,
                                       const char *piece) {
    uint32_t length;
    if (piece == 0) return -1;
    length = (uint32_t)strlen(piece);
    if (*written + length + 1 > capacity) return -2;
    memcpy(output + *written, piece, length);
    *written += length;
    return 1;
}

static int32_t race_radio_format_message(char *output,
                                         uint32_t capacity,
                                         const char *format,
                                         const char *surname,
                                         int32_t number,
                                         const char *component_text,
                                         int32_t parameter_form) {
    uint32_t written = 0;
    if (output == 0 || capacity == 0 || format == 0) return -1;
    while (*format != '\0') {
        const char *piece = 0;
        char one[2];
        char number_text[32];
        one[0] = *format;
        one[1] = '\0';
        if (format[0] == '%' && format[1] == 's') {
            piece = parameter_form == GPM2_RACE_ORDERING_PARAM_NUMBER_AND_TEXT ? component_text : surname;
            format += 2;
        } else if (format[0] == '%' && format[1] == 'd') {
            char reverse[32];
            uint32_t value;
            uint32_t length = 0;
            uint32_t position = 0;
            if (number < 0) {
                number_text[position++] = '-';
                value = (uint32_t)(-(number + 1)) + 1u;
            } else {
                value = (uint32_t)number;
            }
            do {
                reverse[length++] = (char)('0' + (value % 10u));
                value /= 10u;
            } while (value != 0u);
            while (length != 0u) {
                number_text[position++] = reverse[--length];
            }
            number_text[position] = '\0';
            piece = number_text;
            format += 2;
        } else if (format[0] == '%' && format[1] == '%') {
            piece = "%";
            format += 2;
        } else {
            piece = one;
            format++;
        }
        if (race_radio_insert_piece(output, capacity, &written, piece) < 0) return -2;
    }
    output[written] = '\0';
    return (int32_t)written;
}

int32_t gpm2_race_ordering_message(int32_t car_index,
                                   int32_t kind,
                                   int32_t component_index,
                                   const gpm2_race_ordering_message_in_t *in,
                                   gpm2_race_ordering_message_out_t *out) {
    const uint8_t (*cars)[GPM2_RACE_CAR_RECORD_SIZE];
    const uint8_t *car;
    gpm2_race_ordering_message_info_t info;
    gpm2_race_driver_name_t resolved;
    const char *surname;
    const char *component_text;
    int16_t driver_index;

    if (in == 0 || out == 0 || in->cars_flat == 0 ||
        in->team_car_numbers == 0 || in->driver_records == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    if (gpm2_race_ordering_message_info(kind, in->session_mode, &info) < 0) return -1;
    out->initial_gate_passed = info.initial_gate_passed;
    out->prefix_candidate = info.prefix_candidate;
    out->in_message_switch = info.in_message_switch;
    out->resource_id = info.resource_id;
    out->parameter_form = info.parameter_form;
    out->appends_log = info.appends_log;
    component_text = in->component_text;
    if (info.parameter_form == GPM2_RACE_ORDERING_PARAM_NUMBER_AND_TEXT) {
        if (in->component_names == 0 || component_index < 0 || component_index >= 28) return -1;
        component_text = in->component_names[component_index];
    }

    cars = (const uint8_t (*)[GPM2_RACE_CAR_RECORD_SIZE])in->cars_flat;
    car = cars[car_index];
    out->car_number = gpm2_race_car_number(cars, car_index, in->team_car_numbers);
    driver_index = race_record_read_s16(car, 0x22);
    out->driver_index = driver_index;
    if (gpm2_race_driver_name_resolve(in->driver_records, driver_index,
                                      in->normal_driver_names, in->special_driver_names,
                                      &resolved) < 0 || resolved.name == 0) {
        return -1;
    }
    out->driver_name_table = resolved.table;
    out->driver_name_index = resolved.index;
    out->driver_name_offset = resolved.offset;
    surname = gpm2_race_driver_surname((const char *)resolved.name);
    if (surname == 0) return -1;

    if (!info.initial_gate_passed) return 1;

    if (info.prefix_candidate && in->reason_code != 0 && in->prefix_sent != 0) {
        gpm2_race_radio_prefix_in_t prefix_in;
        gpm2_race_radio_prefix_out_t prefix_out;
        prefix_in.session_mode = in->session_mode;
        prefix_in.team_flag = in->team_flag;
        prefix_in.fia_word = in->fia_word;
        if (gpm2_race_radio_trouble_prefix_step(in->reason_code, in->prefix_sent,
                                                &prefix_in, &prefix_out) < 0) {
            return -1;
        }
        out->prefix_entered = prefix_out.entered;
        out->reason_resource_id = prefix_out.reason_resource_id;
        out->fia_popup_events = prefix_out.fia_popup_events;
        out->prefix_sent_writes = prefix_out.prefix_sent_writes;
        if (prefix_out.entered && in->prefix_format != 0) {
            char prefix_message[152];
            int32_t prefix_bytes = race_radio_format_message(
                prefix_message, sizeof(prefix_message), in->prefix_format,
                surname, out->car_number, component_text,
                GPM2_RACE_ORDERING_PARAM_SURNAME);
            if (prefix_bytes >= 0 && in->reason_text != 0 &&
                (uint32_t)prefix_bytes + (uint32_t)strlen(in->reason_text) + 1u <= sizeof(prefix_message)) {
                if (gpm2_race_radio_reason_append(
                        (uint8_t *)prefix_message + prefix_bytes, in->reason_text) >= 0) {
                    prefix_bytes += (int32_t)strlen(in->reason_text);
                }
            }
            if (prefix_bytes >= 0 && prefix_out.fia_popup_events != 0 &&
                in->fia_resource_2404 != 0) {
                gpm2_race_fia_message_in_t fia_in;
                gpm2_race_fia_message_out_t fia_out;
                memset(&fia_in, 0, sizeof(fia_in));
                fia_in.network.state_57b2ee = in->fia_network_state_57b2ee;
                fia_in.network.state_57b2e6 = in->fia_network_state_57b2e6;
                fia_in.network.network_flags = in->fia_network_flags;
                fia_in.packet = in->fia_packet;
                fia_in.packet_capacity = in->fia_packet_capacity;
                if (gpm2_race_fia_message_step(in->fia_display_context,
                                               prefix_message,
                                               in->fia_resource_2404,
                                               0, &fia_in, &fia_out) < 0) {
                    return -2;
                }
                out->fia_network_send_events += fia_out.network_send_events;
                out->fia_local_display_events += fia_out.local_display_events;
                out->fia_packet_length = fia_out.packet_length;
            }
        }
    }

    if (info.in_message_switch && info.appends_log && in->message_format != 0) {
        char message[152];
        int32_t bytes = race_radio_format_message(
            message, sizeof(message), in->message_format,
            surname, out->car_number, component_text,
            info.parameter_form);
        if (bytes < 0) return -2;
        out->message_format_events++;
        out->message_bytes = bytes;
        if (in->radio_log != 0 && in->radio_position_word != 0) {
            gpm2_race_radio_log_out_t log_out;
            if (gpm2_race_radio_log_append(in->radio_log, message,
                                           in->radio_position_word, &log_out,
                                           in->redraw_enabled ? &in->redraw : 0) < 0) {
                return -1;
            }
            out->log_append_events++;
            out->redraw_row = log_out.redraw_row;
            out->redraw_step_invocations = log_out.redraw_step_invocations;
            out->redraw_network_send_events = log_out.redraw_network_send_events;
            out->redraw_clear_events = log_out.redraw_clear_events;
        }
    }
    return 1;
}

int32_t gpm2_race_radio_trouble_prefix_step(uint8_t *reason_code,
                                            uint8_t *prefix_sent,
                                            const gpm2_race_radio_prefix_in_t *in,
                                            gpm2_race_radio_prefix_out_t *out) {
    if (reason_code == 0 || prefix_sent == 0 || in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    if (in->session_mode == 5u || in->team_flag != 1u || *prefix_sent != 0u) {
        return 1;
    }
    out->entered = 1;
    out->format_events++;
    if (*reason_code == 0u) {
        *reason_code = 1;
        out->reason_code_writes++;
    }
    out->reason_append_events++;
    out->reason_resource_id = gpm2_race_radio_reason_resource(*reason_code);
    if (!(in->session_mode == 2u && in->fia_word == 0 && *reason_code == 2u)) {
        out->fia_popup_events++;
    }
    *prefix_sent = 1;
    out->prefix_sent_writes++;
    return 1;
}

int32_t gpm2_race_radio_reason_resource(int32_t reason_code) {
    if (reason_code >= 0x12 && reason_code <= 0x45) return 0x2332;
    switch (reason_code) {
    case 0x01: return 0x2324;
    case 0x02: return 0x2325;
    case 0x03: return 0x2328;
    case 0x04: return 0x2329;
    case 0x05: return 0x232a;
    case 0x06: return 0x232b;
    case 0x07: return 0x232c;
    case 0x08: return 0x232d;
    case 0x09: return 0x232e;
    case 0x0a: return 0x2357;
    case 0x0b: return 0x2326;
    case 0x0c: return 0x2327;
    case 0x0d: return 0x232f;
    case 0x0e: return 0x2330;
    case 0x0f: return 0x2331;
    case 0x10: return 0x2332;
    case 0x11: return 0x276e;
    case 0x46: return 0x2408;
    default: return 0x2332;
    }
}

int32_t gpm2_race_radio_reason_append(uint8_t *destination_end,
                                      const char *resource_text) {
    if (destination_end == 0 || resource_text == 0) return -1;
    race_copy_c_string(destination_end, resource_text);
    return 1;
}

int32_t gpm2_race_radio_log_append(uint8_t *log,
                                   const char *message,
                                   int16_t *position_word,
                                   gpm2_race_radio_log_out_t *out,
                                   const gpm2_race_radio_redraw_in_t *redraw_in) {
    int32_t row;
    if (log == 0 || message == 0 || position_word == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    for (row = 0; row < 10; row++) {
        race_copy_c_string(log + row * GPM2_RACE_RADIO_LOG_SLOT_SIZE,
                           (const char *)log + (row + 1) * GPM2_RACE_RADIO_LOG_SLOT_SIZE);
        out->shifted_rows++;
    }
    race_copy_c_string(log + 9 * GPM2_RACE_RADIO_LOG_SLOT_SIZE, message);
    out->appended = 1;
    *position_word = 9;
    out->redraw_events = 1;
    out->redraw_row = 9;
    if (redraw_in != 0) {
        gpm2_race_radio_redraw_in_t redraw_copy = *redraw_in;
        gpm2_race_radio_redraw_out_t redraw_out;
        redraw_copy.radio_log = log;
        if (gpm2_race_radio_redraw_step(0, 9, &redraw_copy, &redraw_out) < 0) {
            return -1;
        }
        out->redraw_step_invocations++;
        out->redraw_network_send_events = redraw_out.network_send_events;
        out->redraw_network_packet_length = redraw_out.network_packet_length;
        out->redraw_clear_events = redraw_out.clear_events;
        out->redraw_mode2_display_events = redraw_out.mode2_display_events;
    }
    return 1;
}

int32_t gpm2_race_fia_network_packet(uint8_t leading_byte,
                                     int32_t type_code,
                                     const char *first_text,
                                     const char *second_text,
                                     uint8_t trailing_byte,
                                     uint8_t *packet,
                                     uint32_t packet_capacity,
                                     const gpm2_race_fia_network_in_t *in,
                                     gpm2_race_fia_network_out_t *out) {
    uint32_t first_length;
    uint32_t second_length;
    uint32_t packet_length;
    if (first_text == 0 || second_text == 0 || in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    if (in->state_57b2ee == 0 || in->state_57b2e6 != 0 ||
        (in->network_flags & 8u) != 0u) {
        return 1;
    }
    out->gate_passed = 1;
    first_length = (uint32_t)strlen(first_text);
    second_length = (uint32_t)strlen(second_text);
    packet_length = first_length + second_length + 4u;
    out->packet_length = (int32_t)packet_length;
    out->type_code = type_code;
    out->message_code = 0x34;
    if (packet != 0) {
        if (packet_length > packet_capacity) return -2;
        packet[0] = leading_byte;
        packet[1] = trailing_byte;
        race_copy_c_string(packet + 2, first_text);
        race_copy_c_string(packet + 2 + first_length + 1u, second_text);
    }
    out->send_events++;
    return 1;
}

int32_t gpm2_race_fia_message_step(uint32_t display_context,
                                   const char *first_text,
                                   const char *second_text,
                                   uint32_t display_flags,
                                   const gpm2_race_fia_message_in_t *in,
                                   gpm2_race_fia_message_out_t *out) {
    gpm2_race_fia_network_out_t network_out;
    int32_t network_result;
    (void)display_context;
    if (first_text == 0 || second_text == 0 || in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    network_result = gpm2_race_fia_network_packet(
        0, 0xfe, first_text, second_text, (uint8_t)display_flags,
        in->packet, in->packet_capacity, &in->network, &network_out);
    if (network_result >= 0) {
        out->network_send_events = network_out.send_events;
        out->network_type_code = network_out.type_code;
        out->packet_length = network_out.packet_length;
        if (network_out.send_events != 0) {
            out->packet_trailing_byte = (uint8_t)display_flags;
        }
    }
    out->local_display_events++;
    return network_result < 0 ? network_result : 1;
}

int32_t gpm2_race_radio_redraw_text(const char *text,
                                    const gpm2_race_radio_redraw_text_in_t *in,
                                    gpm2_race_radio_redraw_text_out_t *out) {
    if (text == 0 || in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    if (in->screen_pointer != 0x481250u || in->draw_mode_byte != 0x0bu) {
        return 1;
    }
    out->gate_passed = 1;
    out->clear_events++;
    if (in->session_mode == 2u) {
        out->mode2_display_events++;
    }
    out->text_draw_events++;
    out->final_draw_events++;
    return 1;
}

int32_t gpm2_race_radio_redraw_step(int32_t mode,
                                    int32_t row_or_resource,
                                    const gpm2_race_radio_redraw_in_t *in,
                                    gpm2_race_radio_redraw_out_t *out) {
    int32_t bytes = 0;
    gpm2_race_radio_redraw_text_out_t redraw_out;
    (void)row_or_resource;
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    if (in->enable_word == 0) return 1;
    out->active = 1;
    if (in->control_byte != 0) {
        *in->control_byte = 0x0b;
        out->control_byte_writes++;
    }
    if (in->text_output == 0 || in->text_output_capacity == 0) return -1;

    if (mode == 1) {
        const uint8_t (*cars)[GPM2_RACE_CAR_RECORD_SIZE];
        if (in->resource_text == 0 || in->cars_flat == 0 || in->team_car_numbers == 0) return -1;
        cars = (const uint8_t (*)[GPM2_RACE_CAR_RECORD_SIZE])in->cars_flat;
        out->car_number = gpm2_race_car_number(cars, in->number_car_index, in->team_car_numbers);
        if (out->car_number < 0) return -1;
        bytes = race_radio_format_message(
            (char *)in->text_output, in->text_output_capacity, "%d: %s",
            in->resource_text, out->car_number, 0,
            GPM2_RACE_ORDERING_PARAM_SURNAME);
        if (bytes < 0) return -2;
        out->resource_format_events++;
    } else {
        const uint8_t *row;
        uint32_t length;
        if (in->radio_log == 0 || row_or_resource < 0 ||
            row_or_resource >= GPM2_RACE_RADIO_LOG_SLOTS) {
            return -1;
        }
        row = in->radio_log + row_or_resource * GPM2_RACE_RADIO_LOG_SLOT_SIZE;
        length = (uint32_t)strlen((const char *)row);
        if (length + 1u > in->text_output_capacity) return -2;
        race_copy_c_string(in->text_output, (const char *)row);
        bytes = (int32_t)length;
        out->row_copy_events++;
    }
    out->text_bytes = bytes;

    if (in->network.state_57b2ee != 0 && in->network.state_57b2e6 == 0 &&
        (in->network.network_flags & 8u) == 0u) {
        out->network_send_events++;
        out->network_packet_length = bytes + 1;
        out->network_message_code = 0x36;
        out->network_type_code = 2;
        out->network_subtype_code = 0xfd;
    }

    if (gpm2_race_radio_redraw_text((const char *)in->text_output,
                                    &in->redraw, &redraw_out) < 0) {
        return -1;
    }
    out->redraw_invocations++;
    out->clear_events = redraw_out.clear_events;
    out->mode2_display_events = redraw_out.mode2_display_events;
    out->text_draw_events = redraw_out.text_draw_events;
    out->final_draw_events = redraw_out.final_draw_events;
    return 1;
}

void gpm2_race_ui_queue_push(uint32_t *queue, uint8_t *count, int32_t a, int32_t b, int32_t c, int32_t d) {
    if (queue == 0 || count == 0) return;
    if (a == 0) {
        memset(queue, 0, 0x140);
        *count = 0;
        return;
    }
    queue[(int32_t)*count * 4] = (uint32_t)a;
    queue[(int32_t)*count * 4 + 1] = (uint32_t)b;
    queue[(int32_t)*count * 4 + 2] = (uint32_t)c;
    queue[(int32_t)*count * 4 + 3] = (uint32_t)d;
    (*count)++;
    if (*count >= 20) *count = 0;
}

uint8_t gpm2_race_driver_value_adjustment(const int16_t *selector_table, int16_t selector, const uint8_t *adjustment_table) {
    int16_t index;
    if (selector_table == 0 || adjustment_table == 0) {
        return 0;
    }
    index = selector_table[selector];
    return adjustment_table[(int32_t)index * 148];
}

int32_t gpm2_race_scaled_skill_value(uint8_t lookup_value, uint8_t adjustment_byte) {
    return ((int32_t)adjustment_byte + 1) * (int32_t)lookup_value / 100;
}

int32_t gpm2_race_replacement_car_reset(uint8_t *car, int32_t helper_result) {
    car[0x7f] = (uint8_t)helper_result;
    if ((int32_t)car[0x510] + (int32_t)(int8_t)car[0x7e] >
        (int32_t)(int8_t)car[0x7f]) {
        car[0x7e] = car[0x7f];
        car[0x510] = 0;
        return 1;
    }
    return 0;
}

static void race_state8c_format_driver_message(uint8_t *car,
                                                const gpm2_race_state8c_in_t *in,
                                                int32_t resource_id,
                                                const char *format,
                                                gpm2_race_state8c_out_t *out) {
    gpm2_race_driver_name_t resolved;
    int16_t driver_index = race_record_read_s16(car, 0x22);
    out->message_format_events++;
    out->message_resource_id = resource_id;
    if (gpm2_race_driver_name_resolve(in->driver_records, driver_index,
                                      in->normal_driver_names, in->special_driver_names,
                                      &resolved) < 0) {
        return;
    }
    out->message_name_table = resolved.table;
    out->message_name_index = resolved.index;
    out->message_name_stride = resolved.stride;
    out->message_name_offset = resolved.offset;
    if (format != 0 && resolved.name != 0 &&
        in->driver_message_buffer != 0 && in->driver_message_buffer_size != 0) {
        int32_t bytes = gpm2_race_format_driver_message(
            in->driver_message_buffer, in->driver_message_buffer_size,
            format, resolved.name);
        if (bytes >= 0) {
            out->message_bytes = bytes;
        }
    }
}

static void race_state8c_ordering_event(uint8_t *car,
                                        const gpm2_race_state8c_in_t *in,
                                        gpm2_race_state8c_out_t *out,
                                        int32_t kind) {
    const char *format = 0;
    (void)car;
    out->ordering_message_kind = kind;
    if (in == 0 || in->cars_flat == 0 || in->team_car_numbers == 0 ||
        in->driver_records == 0 || in->radio_reason_codes == 0 ||
        in->radio_prefix_sent == 0 || in->radio_log == 0 ||
        in->radio_position_word == 0) {
        return;
    }
    if (kind == 0x67) format = in->format_resource_230e;
    else if (kind == 0x71) format = in->format_resource_2318;
    if (format == 0) return;
    {
        gpm2_race_ordering_message_in_t radio_in;
        gpm2_race_ordering_message_out_t radio_out;
        memset(&radio_in, 0, sizeof(radio_in));
        radio_in.cars_flat = in->cars_flat;
        radio_in.team_car_numbers = in->team_car_numbers;
        radio_in.driver_records = in->driver_records;
        radio_in.normal_driver_names = in->normal_driver_names;
        radio_in.special_driver_names = in->special_driver_names;
        radio_in.reason_code = in->radio_reason_codes + in->car_index;
        radio_in.prefix_sent = in->radio_prefix_sent + in->car_index;
        radio_in.team_flag = in->substitution_team_flag;
        radio_in.session_mode = in->session_mode;
        radio_in.fia_word = in->radio_fia_word;
        radio_in.fia_display_context = in->radio_fia_display_context;
        radio_in.fia_resource_2404 = in->radio_fia_resource_2404;
        radio_in.fia_network_state_57b2ee = in->radio_fia_network_state_57b2ee;
        radio_in.fia_network_state_57b2e6 = in->radio_fia_network_state_57b2e6;
        radio_in.fia_network_flags = in->radio_fia_network_flags;
        radio_in.fia_packet = in->radio_fia_packet;
        radio_in.fia_packet_capacity = in->radio_fia_packet_capacity;
        radio_in.prefix_format = in->format_resource_242d;
        radio_in.reason_text = in->radio_reason_text;
        radio_in.message_format = format;
        radio_in.radio_log = in->radio_log;
        radio_in.radio_position_word = in->radio_position_word;
        if (gpm2_race_ordering_message(in->car_index, kind, 0, &radio_in, &radio_out) < 0) {
            return;
        }
        out->radio_dispatch_events++;
        out->radio_car_number = radio_out.car_number;
        out->radio_prefix_events += radio_out.prefix_entered;
        out->radio_reason_resource_id = radio_out.reason_resource_id;
        out->radio_fia_popup_events += radio_out.fia_popup_events;
        out->radio_fia_network_send_events += radio_out.fia_network_send_events;
        out->radio_fia_local_display_events += radio_out.fia_local_display_events;
        out->radio_fia_packet_length = radio_out.fia_packet_length;
        out->radio_message_format_events += radio_out.message_format_events;
        out->radio_message_bytes = radio_out.message_bytes;
        out->radio_log_append_events += radio_out.log_append_events;
        out->radio_redraw_row = radio_out.redraw_row;
    }
}

static void race_state8c_event_queue_push(const gpm2_race_state8c_in_t *in,
                                          int32_t event_code) {
    if (in->substitution_event_queue != 0 && in->substitution_event_count != 0) {
        (void)gpm2_race_event_queue_push(
            in->car_index, event_code, 0, in->player_team,
            in->substitution_event_queue, in->substitution_event_count);
    }
}

static void race_state8c_write_retirement(uint8_t *car, uint8_t session_mode) {
    race_record_write_s16(car, 0x06, 0x82);
    car[0x514] = (uint8_t)(car[0x514] + 0x14u);
    if (session_mode != 5u) {
        race_record_write_s16(car, 0x06, 0x8e);
    }
}

int32_t gpm2_race_state8c_timeout_step(uint8_t *car,
                                       const gpm2_race_state8c_in_t *in,
                                       gpm2_rng_t *rng,
                                       gpm2_race_state8c_out_t *out) {
    int16_t before;
    int16_t team_index;
    memset(out, 0, sizeof(*out));
    if (race_record_read_s16(car, 0x06) != 0x8c) {
        return 0;
    }
    before = race_record_read_s16(car, 0x62);
    out->counter_before = before;
    race_record_write_s16(car, 0x62, (int16_t)(before + 1));
    out->counter_after = (int16_t)(before + 1);
    if (before < 9) {
        return 1;
    }
    out->timeout = 1;
    race_record_write_s16(car, 0x06, 0x82);
    if (in != 0 && in->incident_byte != 0 && *in->incident_byte == 0u) {
        *in->incident_byte = 0x0c;
        out->incident_events++;
    }
    team_index = race_record_read_s16(car, 0x24);
    if (in != 0 && in->team_records != 0 && team_index >= 0 && team_index < GPM2_RACE_TEAM_COUNT) {
        in->team_records[(int32_t)team_index * 0xe78 + 0xdd] = 1;
        out->team_record_writes++;
    }
    if (rng != 0 && in != 0) {
        int32_t severity_a = 0;
        int32_t severity_b = 0;
        int32_t catastrophic = 0;
        int32_t severe = gpm2_race_retirement_severity(
            in->driver_byte_0x12, in->car_check_result, in->session_mode,
            in->player_team, rng, &severity_a, &severity_b, &catastrophic);
        out->severity_random_rolls += severe ? 5 : 1;
        if (!severe) {
            int32_t roll = (gpm2_msvc_rand(rng) * 6) / 0x7fff;
            out->replacement_random_rolls++;
            out->replacement_roll = roll;
            if (roll == 1 && (in->network_flags & 8u) == 0u &&
                in->session_mode != 4u) {
                int32_t control_byte = car[0x26];
                int32_t offset = control_byte * 144 + (int32_t)team_index * 432 + 0x7a;
                out->replacement_triggered = 1;
                out->replacement_write_offset = offset;
                if (in->replacement_table != 0 && offset >= 0) {
                    in->replacement_table[offset] = 0xff;
                    in->replacement_table[offset + 1] = 0xff;
                    out->replacement_table_writes++;
                }
                if (in->replacement_counter_word != 0 && in->replacement_table != 0) {
                    if (*in->replacement_counter_word == 3 && in->cars_flat != 0) {
                        gpm2_race_replacement_scan_out_t scan;
                        const uint8_t (*scan_cars)[GPM2_RACE_CAR_RECORD_SIZE] =
                            (const uint8_t (*)[GPM2_RACE_CAR_RECORD_SIZE])in->cars_flat;
                        out->replacement_scan_runs++;
                        if (gpm2_race_replacement_seat_scan(scan_cars, team_index,
                                                            in->replacement_table,
                                                            &scan) < 0) {
                            return -1;
                        }
                        out->replacement_selected_seat = scan.selected_seat;
                        if (scan.selected_seat < 0) {
                            race_state8c_write_retirement(car, in->session_mode);
                            out->replacement_missing_retirements++;
                            out->replacement_missing_ordering_events++;
                            race_state8c_ordering_event(car, in, out, 0x67);
                            if (in->substitution_team_flag == 1u &&
                                in->session_mode != 5u &&
                                (in->network_flags & 8u) == 0u) {
                                out->replacement_missing_queue19_events++;
                                race_state8c_event_queue_push(in, 0x19);
                            }
                        }
                        else {
                            int32_t entry_base = (int32_t)team_index * 432;
                            int32_t source = entry_base + scan.selected_seat * 144;
                            int32_t destination = entry_base + (int32_t)car[0x26] * 144;
                            (*in->replacement_counter_word)--;
                            out->replacement_counter_writes++;
                            memmove(in->replacement_table + destination,
                                    in->replacement_table + source, 0x90);
                            out->substitution_copy_events++;
                            in->replacement_table[source + 0x7a] = 0xff;
                            in->replacement_table[source + 0x7b] = 0xff;
                            out->substitution_table_writes++;
                            int32_t reset_value = 0;
                            if (in->driver_value_lookup != 0) {
                                reset_value = gpm2_race_scaled_skill_value(
                                    in->driver_value_lookup[in->replacement_table[destination + 0x0a]],
                                    in->driver_value_adjustment);
                            }
                            gpm2_race_replacement_car_reset(car, reset_value);
                            car[0x7e] = 0;
                            out->substitution_fuel_writes++;
                            race_state8c_format_driver_message(
                                car, in, 0x240c, in->format_resource_240c, out);
                            out->substitution_format_events++;
                            out->substitution_name_table = out->message_name_table;
                            out->substitution_name_index = out->message_name_index;
                            out->substitution_name_stride = out->message_name_stride;
                            out->substitution_ordering_events++;
                            race_state8c_ordering_event(car, in, out, 0x67);
                            if (in->substitution_team_flag == 1u &&
                                in->session_mode != 5u &&
                                (in->network_flags & 8u) == 0u) {
                                out->substitution_queue18_events++;
                                race_state8c_event_queue_push(in, 0x18);
                            }
                            out->substitution_tail_events++;
                        }
                        if (in->substitution_ui_queue != 0 && in->substitution_ui_count != 0) {
                            gpm2_race_ui_queue_push(in->substitution_ui_queue,
                                                    in->substitution_ui_count,
                                                    2, team_index, 0, 0);
                        }
                    }
                    else if (*in->replacement_counter_word != 3) {
                        out->replacement_no_spare_format_events++;
                        race_state8c_format_driver_message(
                            car, in, 0x2306, in->format_resource_2306, out);
                        out->replacement_no_spare_ordering_events++;
                        race_state8c_ordering_event(car, in, out, 0x67);
                        if (in->substitution_team_flag == 1u &&
                            in->session_mode != 5u &&
                            (in->network_flags & 8u) == 0u) {
                            out->replacement_no_spare_queue10_events++;
                            race_state8c_event_queue_push(in, 0x0a);
                        }
                        race_state8c_write_retirement(car, in->session_mode);
                        out->replacement_no_spare_retirements++;
                    }
                }
            }
        }
        if (severe) {
            int16_t driver_index = race_record_read_s16(car, 0x22);
            out->severe = 1;
            out->severity_a = severity_a;
            out->severity_b = severity_b;
            out->catastrophic = catastrophic;
            if (in->driver_records != 0 && driver_index >= 0) {
                uint8_t *driver_record = in->driver_records + (int32_t)driver_index * 174;
                driver_record[0x58] = (uint8_t)severity_a;
                driver_record[0x59] = (uint8_t)severity_b;
                out->driver_injury_writes += 2;
            }
            out->severe_ui_queue_events++;
            if (in->substitution_ui_queue != 0 && in->substitution_ui_count != 0) {
                gpm2_race_ui_queue_push(in->substitution_ui_queue,
                                        in->substitution_ui_count,
                                        1, driver_index, severity_a, severity_b - 1);
            }
            car[0x514] = (uint8_t)(car[0x514] + 0x14u);
            out->participation_retirements++;
            race_record_write_s16(car, 0x06, 0x82);
            if (in->session_mode != 5u) {
                race_record_write_s16(car, 0x06, 0x8e);
            }
            race_state8c_format_driver_message(
                car, in, 0x2305, in->format_resource_2305, out);
            out->severe_ordering_events++;
            race_state8c_ordering_event(car, in, out, 0x71);
            if ((in->network_flags & 8u) == 0u && in->substitution_team_flag == 1u) {
                out->severe_queue17_events++;
                race_state8c_event_queue_push(in, 0x17);
            }
        }
    }
    out->unrecovered_tail = 1;
    return 2;
}

int32_t gpm2_race_pit_swerve_check(uint8_t *car,
                                   const gpm2_race_pit_swerve_in_t *in,
                                   gpm2_race_pit_swerve_out_t *out) {
    int16_t state;
    uint8_t tyre_condition;

    memset(out, 0, sizeof(*out));
    if (in == 0 || in->incident_byte == 0) {
        return -1;
    }
    state = race_record_read_s16(car, 0x06);
    if (car[0x50d] != 100u ||
        (uint16_t)race_record_read_s16(car, 0x50e) >
            (uint16_t)race_record_read_s16(car, 0x04) ||
        state == 0x8f || state == 0x8c || state == 0x80) {
        return 0;
    }

    car[0x6a] = 0;
    race_record_write_s16(car, 0x06, 0x80);
    race_record_write_s16(car, 0x62, race_record_read_s16(car, 0x0a));
    out->ordering_events++;
    if (*in->incident_byte == 0u) {
        *in->incident_byte = 0x0c;
    }
    if (in->player_team != 0u) {
        out->player_team_events++;
    }

    tyre_condition = car[(uint32_t)car[0x511] * 3u + 0x519u];
    if (tyre_condition < 1u || *in->incident_byte == 3u || *in->incident_byte == 6u) {
        out->service_reason = 5;
    }
    else if (*in->incident_byte == 0x47u) {
        out->service_reason = 4;
    }
    else {
        out->service_reason = 2;
    }
    out->service_events++;
    return 1;
}

int32_t gpm2_race_network_mode_signal_step(int32_t mode_flags,
                                           uint32_t listener_active,
                                           uint32_t session_active,
                                           gpm2_race_network_mode_signal_out_t *out) {
    int32_t callback_mode;
    if (out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    callback_mode = (mode_flags & 2) != 0 ? 2 : 4;
    mode_flags &= ~2;
    out->callback_mode = callback_mode;
    if (mode_flags == 0) {
        if (listener_active != 0) {
            out->listener_callback_events = 1;
        }
    } else if (mode_flags == 1) {
        if (session_active != 0) {
            out->session_callback_events = 1;
        }
    }
    return 1;
}

int32_t gpm2_race_menu_shutdown_step(int32_t flags,
                                     const gpm2_race_menu_shutdown_in_t *in,
                                     gpm2_race_menu_shutdown_out_t *out) {
    uint32_t index;
    if (in == 0 || in->menu_state_717608 == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    out->screen_handler_calls = 1;
    if (in->sound_active_690a04 != 0) {
        out->sound_refresh_events = 1;
    }
    for (index = 0; index < in->subscreen_count_71760c; index++) {
        out->subscreen_close_events++;
    }
    out->network_mode_events = 1;
    if (in->callback_present_6b741c != 0) {
        out->callback_events = 1;
    }
    if ((flags & 4) == 0) {
        out->sized_menu_events = 1;
    }
    *in->menu_state_717608 = 0;
    out->menu_state_clear_writes = 1;
    return 1;
}

int32_t gpm2_race_network_close_step(const gpm2_race_network_close_in_t *in,
                                     gpm2_race_network_close_out_t *out) {
    if (in == 0 || in->listener_715068 == 0 || in->session_state_715060 == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    *in->listener_715068 = 0;
    out->listener_clear_writes = 1;
    out->imported_close_calls = 1;
    if (in->voice_active_71b1cc != 0) {
        out->voice_close_events = 1;
    }
    if (in->session_active_71506c != 0) {
        out->session_close_events = 1;
    } else {
        *in->session_state_715060 = 0;
        out->session_clear_writes = 1;
    }
    return 1;
}

int32_t gpm2_race_menu_forward_step(int32_t arg,
                                    gpm2_race_menu_forward_out_t *out) {
    if (out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    out->forwarded_calls = 1;
    out->forwarded_arg = arg;
    return 1;
}

int32_t gpm2_race_flagged_action_dispatch(int32_t first_arg,
                                          int32_t second_arg,
                                          int16_t selector_word,
                                          gpm2_race_flagged_dispatch_out_t *out) {
    if (out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    out->selected_target = selector_word != 0 ? 0x52c5d0 : 0x482880;
    out->dispatch_calls = 1;
    out->first_arg = first_arg;
    out->second_arg = second_arg;
    return 1;
}

int32_t gpm2_race_shutdown_flag_step(const gpm2_race_shutdown_flags_in_t *in,
                                     gpm2_race_shutdown_flags_out_t *out) {
    if (in == 0 || in->dword_66d3b8 == 0 || in->dword_638cf4 == 0 ||
        in->word_66e508 == 0 || in->handler_695f00 == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    *in->dword_66d3b8 = 0;
    out->zero_writes = 1;
    if (*in->dword_638cf4 == 0) {
        *in->dword_638cf4 = (*in->word_66e508 & 0x0100u) != 0 ? 1u : 0u;
        out->shutdown_selector_writes = 1;
    }
    *in->word_66e508 = (uint16_t)(*in->word_66e508 & 0xfeffu);
    out->flag_clear_writes = 1;
    out->close_events = 1;
    if (*in->handler_695f00 == 0x481250u) {
        out->rebind_events = 1;
    }
    return 1;
}

int32_t gpm2_race_interactive_shutdown_step(uint16_t *word_66e508,
                                            gpm2_race_interactive_shutdown_out_t *out) {
    if (word_66e508 == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    if ((*word_66e508 & 8u) == 0) {
        out->close_events = 1;
        out->menu_events = 1;
    }
    return 1;
}

int32_t gpm2_race_car_reposition(uint8_t *car,
                                 int16_t base_position,
                                 int32_t subtract_position,
                                 const uint8_t *track_rows,
                                 gpm2_race_car_reposition_out_t *out) {
    int32_t position;
    int32_t row_offset;
    int16_t x;
    int16_t y;
    if (car == 0 || track_rows == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    position = (int16_t)(base_position - subtract_position);
    row_offset = (position & -2) * 7;
    x = (int16_t)(race_record_read_s16(track_rows, row_offset) - 4);
    y = (int16_t)(race_record_read_s16(track_rows, row_offset + 2) - 4);
    race_record_write_s16(car, 0x04, (int16_t)position);
    race_record_write_s16(car, 0x28, 0);
    race_record_write_s16(car, 0x7a, 0);
    race_record_write_s16(car, 0x06, 8);
    race_record_write_s16(car, 0x1a, -1);
    race_record_write_s16(car, 0x00, x);
    race_record_write_s16(car, 0x02, y);
    out->position_written = position;
    out->row_offset = row_offset;
    out->x_written = x;
    out->y_written = y;
    out->downstream_calls = 1;
    return 1;
}

int32_t gpm2_race_select_display_car(int32_t group_index,
                                     int32_t selector,
                                     const uint8_t *cars_flat,
                                     int16_t current_car) {
    int32_t candidate;
    int32_t scan;
    if (cars_flat == 0) {
        return -1;
    }
    candidate = group_index + selector * 3;
    if (candidate >= 0 && candidate < GPM2_RACE_CAR_COUNT) {
        const uint8_t *car = cars_flat + (uint32_t)candidate * GPM2_RACE_CAR_RECORD_SIZE;
        if (race_record_read_s16(car, 0x06) != 0x8e && car[0x514] < 8) {
            return candidate;
        }
    }
    for (scan = 0; scan < GPM2_RACE_CAR_COUNT; scan++) {
        const uint8_t *car = cars_flat + (uint32_t)scan * GPM2_RACE_CAR_RECORD_SIZE;
        if (race_record_read_s16(car, 0x24) == selector &&
            car[0x26] == (uint8_t)group_index &&
            race_record_read_s16(car, 0x06) != 0x8e) {
            return scan;
        }
    }
    return current_car;
}

void gpm2_race_reset_byte_67dbcc(uint8_t *value) {
    *value = 0;
}

void gpm2_race_reset_dword_66e50c(uint32_t *value) {
    *value = 0;
}

void gpm2_race_reset_dword_66d3a8(uint32_t *value) {
    *value = 0;
}

int32_t gpm2_race_safety_car_step(int32_t limit,
                                  const gpm2_race_safety_car_in_t *in,
                                  gpm2_rng_t *rng,
                                  gpm2_race_safety_car_out_t *out) {
    int32_t counter;
    int32_t selected;
    int32_t driver_index;
    if (in == 0 || in->counter_dword == 0 || in->last_car_dword == 0 ||
        in->stage_byte == 0 || in->cars_flat == 0 || in->driver_records == 0 ||
        rng == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    counter = *in->counter_dword;
    out->counter_after = counter;
    if (in->display_blocker != 0) {
        return 1;
    }
    out->initial_gate_passed = 1;
    out->random_rolls = 1;
    out->random_roll = (gpm2_msvc_rand(rng) * 7) / 0x7fff;
    if (out->random_roll != 0) {
        return 1;
    }
    if (counter < limit) {
        selected = gpm2_race_order0_active_car(in->cars_flat, counter, in->session_kind);
        out->ordering_scan_calls = 1;
        out->ordering_scan_result = selected;
        if (selected == *in->last_car_dword) {
            out->repeated_car = 1;
            *in->last_car_dword = -1;
            *in->counter_dword = limit;
            *in->stage_byte = 2;
            out->terminal_writes = 1;
            out->counter_after = limit;
            return 1;
        }
        *in->last_car_dword = selected;
        driver_index = race_record_read_s16(in->cars_flat + selected * GPM2_RACE_CAR_RECORD_SIZE, 0x22);
        out->personality = (int8_t)in->driver_records[driver_index * 174];
        out->commentary_events = 1;
        out->commentary_args[0] = 0x48;
        out->commentary_args[1] = 0;
        out->commentary_args[2] = 4;
        out->commentary_args[3] = counter;
        out->commentary_args[4] = out->personality;
        counter++;
        *in->counter_dword = counter;
        out->counter_after = counter;
        return 1;
    }
    *in->counter_dword = limit;
    *in->stage_byte = 2;
    out->terminal_writes = 1;
    out->counter_after = limit;
    return 1;
}

int32_t gpm2_race_safety_commentary_tick(int32_t threshold,
                                         const gpm2_race_safety_tick_in_t *in,
                                         gpm2_rng_t *rng,
                                         gpm2_race_safety_tick_out_t *out) {
    int32_t counter;
    int32_t driver_index;
    if (in == 0 || in->counter_dword == 0 || in->driver_index_words == 0 ||
        in->driver_records == 0 || rng == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    counter = *in->counter_dword;
    out->counter_after = counter;
    if (counter >= threshold || in->display_blocker != 0) {
        return 1;
    }
    out->initial_gate_passed = 1;
    out->random_rolls = 1;
    out->random_roll = (gpm2_msvc_rand(rng) * 7) / 0x7fff;
    if (out->random_roll != 0) {
        return 1;
    }
    if (counter == 0) {
        driver_index = race_record_read_s16(in->driver_index_words, 0);
    } else {
        driver_index = race_record_read_s16(in->driver_index_words, counter * 26);
    }
    out->driver_index = driver_index;
    out->personality = (int8_t)in->driver_records[driver_index * 174];
    out->commentary_events = 1;
    out->commentary_args[0] = 0x48;
    out->commentary_args[1] = 0;
    if (counter == 0) {
        out->commentary_args[2] = 2;
        out->commentary_args[3] = out->personality;
    } else {
        out->commentary_args[2] = 4;
        out->commentary_args[3] = counter;
        out->commentary_args[4] = out->personality;
    }
    counter++;
    *in->counter_dword = counter;
    out->counter_after = counter;
    return 1;
}

int32_t gpm2_race_frame_order_sort(const uint8_t *cars_flat,
                                   uint8_t session_kind,
                                   int16_t order_words[GPM2_RACE_GRID_SLOTS],
                                   gpm2_race_frame_order_sort_out_t *out) {
    int32_t indexes[GPM2_RACE_CAR_COUNT];
    int32_t keys[GPM2_RACE_CAR_COUNT];
    int32_t car_index;
    int32_t pass;
    int32_t slot;
    if (cars_flat == 0 || order_words == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    for (car_index = 0; car_index < GPM2_RACE_CAR_COUNT; car_index++) {
        const uint8_t *car = cars_flat + (uint32_t)car_index * GPM2_RACE_CAR_RECORD_SIZE;
        uint8_t participation = car[0x514];
        indexes[car_index] = car_index;
        out->scanned_cars++;
        if (participation == session_kind ||
            participation == (uint32_t)session_kind + 0x14u) {
            keys[car_index] = race_record_read_s16(car, 0x04);
            out->active_cars++;
        } else {
            keys[car_index] = -3;
        }
    }
    for (pass = 0; pass < 0x26; pass++) {
        for (slot = 0; slot < 0x26; slot++) {
            out->comparisons++;
            if (keys[slot + 1] > keys[slot]) {
                int32_t temporary = keys[slot + 1];
                keys[slot + 1] = keys[slot];
                keys[slot] = temporary;
                temporary = indexes[slot + 1];
                indexes[slot + 1] = indexes[slot];
                indexes[slot] = temporary;
                out->swaps++;
            }
        }
    }
    for (slot = 0; slot < GPM2_RACE_GRID_SLOTS; slot++) {
        order_words[slot] = (int16_t)indexes[slot];
        out->order_writes++;
    }
    return 1;
}

int32_t gpm2_race_order0_active_car(const uint8_t *cars_flat,
                                    int32_t selector,
                                    uint8_t session_kind) {
    int32_t car_index;
    if (cars_flat == 0) {
        return -1;
    }
    for (car_index = 0; car_index < GPM2_RACE_CAR_COUNT; car_index++) {
        const uint8_t *car = cars_flat + (uint32_t)car_index * GPM2_RACE_CAR_RECORD_SIZE;
        uint8_t participation;
        if (race_record_read_s16(car, 0x0c) != selector) {
            continue;
        }
        participation = car[0x514];
        if (participation == session_kind ||
            participation == (uint32_t)session_kind + 0x14u) {
            return car_index;
        }
    }
    return 0;
}

int32_t gpm2_race_zero_roll_helper(const gpm2_race_zero_roll_in_t *in,
                                   gpm2_rng_t *rng,
                                   gpm2_race_zero_roll_out_t *out) {
    int32_t retired_values[GPM2_RACE_CAR_COUNT];
    int32_t car_index;
    if (in == 0 || in->cars_flat == 0 || in->driver_records == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    memset(retired_values, 0, sizeof(retired_values));
    for (car_index = 0; car_index < GPM2_RACE_CAR_COUNT; car_index++) {
        const uint8_t *car = in->cars_flat + (uint32_t)car_index * GPM2_RACE_CAR_RECORD_SIZE;
        uint8_t participation = car[0x514];
        int16_t state;
        out->scanned_cars++;
        if (participation != 5u && participation != 0x19u) {
            continue;
        }
        out->participants++;
        state = race_record_read_s16(car, 0x06);
        if (state == 0x82) {
            int32_t driver_index = race_record_read_s16(car, 0x22);
            retired_values[out->retired_count++] =
                (int8_t)in->driver_records[driver_index * 174];
        } else {
            out->active_count++;
        }
    }
    if (out->retired_count <= 1) {
        return 1;
    }
    out->helper_events = 1;
    if (out->retired_count <= 7) {
        out->helper_form = 1;
        out->helper_value = out->retired_count;
        return 1;
    }
    if (rng == 0) {
        return -1;
    }
    out->random_rolls++;
    if ((gpm2_msvc_rand(rng) * 3) / 0x7fff != 0) {
        out->helper_form = 2;
        out->helper_value = out->active_count;
        return 1;
    }
    out->random_rolls++;
    {
        int32_t value_index = (gpm2_msvc_rand(rng) * 3) / 0x7fff;
        out->helper_form = 3;
        out->helper_value = value_index;
        out->helper_values[0] = retired_values[value_index];
        out->helper_values[1] = retired_values[value_index + 1];
        out->helper_values[2] = retired_values[value_index + 2];
    }
    return 1;
}

int32_t gpm2_race_frame_select_car(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                   const int16_t *order_words,
                                   uint8_t *visited_bytes,
                                   int32_t scan_index,
                                   int32_t scan_count,
                                   const uint8_t *driver_records,
                                   const gpm2_race_driver_speed_in_t *driver_speed_in,
                                   gpm2_rng_t *rng,
                                   gpm2_race_frame_select_out_t *out) {
    int32_t car_index;
    uint8_t *car;
    int16_t state;
    memset(out, 0, sizeof(*out));
    out->car_index = -1;
    if (cars == 0 || order_words == 0 || visited_bytes == 0 ||
        scan_index < 0 || scan_index >= scan_count) {
        return 0;
    }
    car_index = order_words[scan_index];
    out->car_index = car_index;
    if (car_index < 0 || car_index >= GPM2_RACE_CAR_COUNT) {
        return 0;
    }
    if ((int8_t)visited_bytes[car_index] == 1) {
        return 0;
    }
    visited_bytes[car_index] = 1;
    out->visited_writes++;
    car = cars[car_index];
    if (car[0x514] >= 8u) {
        return 0;
    }
    state = race_record_read_s16(car, 0x06);
    if (state == 0x87 || state == 0x82 || state == 0x8d ||
        state == 0x13 || state == 0x8e) {
        return 0;
    }
    if (car_index == 0) {
        int32_t roll;
        if (rng == 0) {
            return -1;
        }
        roll = (gpm2_msvc_rand(rng) * 20000) / 0x7fff;
        out->zero_random_rolls++;
        if (roll == 0) {
            gpm2_race_zero_roll_in_t zero_in;
            gpm2_race_zero_roll_out_t zero_out;
            int32_t zero_result;
            out->zero_random_events++;
            memset(&zero_in, 0, sizeof(zero_in));
            zero_in.cars_flat = (const uint8_t *)cars;
            zero_in.driver_records = driver_records;
            zero_result = gpm2_race_zero_roll_helper(&zero_in, rng, &zero_out);
            if (zero_result < 0) {
                return -1;
            }
            out->zero_helper_events += zero_out.helper_events;
            out->zero_helper_form = zero_out.helper_form;
            out->zero_helper_value = zero_out.helper_value;
        }
    }
    if (driver_speed_in != 0) {
        if (gpm2_race_driver_speed_step(cars, car_index, driver_speed_in,
                                        &out->driver_speed) < 0) {
            return -1;
        }
        out->driver_speed_steps++;
    }
    out->driver_helper_calls++;
    out->selected = 1;
    return 1;
}

int32_t gpm2_race_frame_tick(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                             int32_t car_count,
                             uint8_t session_kind,
                             const gpm2_race_frame_tick_in_t *in,
                             gpm2_rng_t *rng,
                             gpm2_race_frame_tick_out_t *out) {
    int32_t scan_count;
    int32_t scan_index;
    memset(out, 0, sizeof(*out));
    if (cars == 0 || in == 0 || in->order_words == 0 || in->visited_bytes == 0) {
        return -1;
    }
    if (in->frame_clock != 0) {
        if (in->frame_clock->tick_word == 0) {
            return -1;
        }
        *in->frame_clock->tick_word = (int16_t)(*in->frame_clock->tick_word + 1);
        out->clock_tick_increments++;
    }
    memset(in->visited_bytes, 0, GPM2_RACE_CAR_COUNT);
    scan_count = session_kind == 5u ? GPM2_RACE_GRID_SLOTS : car_count;
    if (session_kind == 4u && in->safety_counter_dword != 0 &&
        in->safety_driver_index_words != 0 && in->driver_records != 0) {
        gpm2_race_safety_tick_in_t safety_in;
        gpm2_race_safety_tick_out_t safety_out;
        int32_t safety_result;
        if (in->safety_counter_dword == 0 || in->safety_driver_index_words == 0 ||
            in->driver_records == 0) {
            return -1;
        }
        memset(&safety_in, 0, sizeof(safety_in));
        safety_in.counter_dword = in->safety_counter_dword;
        safety_in.display_blocker = in->display_blocker;
        safety_in.driver_index_words = in->safety_driver_index_words;
        safety_in.driver_records = in->driver_records;
        safety_result = gpm2_race_safety_commentary_tick(15, &safety_in, rng, &safety_out);
        if (safety_result < 0) {
            return -1;
        }
        out->safety_commentary_ticks++;
        out->safety_commentary_events += safety_out.commentary_events;
    }
    if (session_kind == 5u && in->safety_stage_byte != 0 && !in->message_busy &&
        in->active_car_count > 5 && (int8_t)*in->safety_stage_byte < 2) {
        int32_t stale = in->active_car_count - 3;
        if (stale > 15) stale = 15;
        if (*in->safety_stage_byte == 0u) {
            int32_t roll = (gpm2_msvc_rand(rng) * 200) / 0x7fff;
            out->safety_random_rolls++;
            if (roll == 0) {
                if (in->safety_clear_dword != 0) *in->safety_clear_dword = 0;
                *in->safety_stage_byte = 1;
                out->safety_stage_writes++;
            }
        }
        if (*in->safety_stage_byte == 1u && !out->safety_stage_writes) {
            gpm2_race_safety_car_in_t safety_in;
            gpm2_race_safety_car_out_t safety_out;
            int32_t safety_result;
            if (in->safety_counter_dword == 0 || in->safety_last_car_dword == 0 ||
                in->driver_records == 0) {
                return -1;
            }
            memset(&safety_in, 0, sizeof(safety_in));
            safety_in.counter_dword = in->safety_counter_dword;
            safety_in.display_blocker = in->display_blocker;
            safety_in.last_car_dword = in->safety_last_car_dword;
            safety_in.stage_byte = in->safety_stage_byte;
            safety_in.cars_flat = (const uint8_t *)cars;
            safety_in.driver_records = in->driver_records;
            safety_in.session_kind = session_kind;
            safety_result = gpm2_race_safety_car_step(stale, &safety_in, rng, &safety_out);
            if (safety_result < 0) {
                return -1;
            }
            out->safety_helper_calls++;
            out->safety_car_steps++;
            out->safety_car_commentary_events += safety_out.commentary_events;
            out->safety_car_terminal_writes += safety_out.terminal_writes;
        }
    }
    if (in->frame_order_sort_enabled) {
        gpm2_race_frame_order_sort_out_t order_sort;
        if (gpm2_race_frame_order_sort((const uint8_t *)cars, session_kind,
                                       in->order_words, &order_sort) < 0) {
            return -1;
        }
        out->frame_order_sorts = 1;
        out->frame_order_active_cars = order_sort.active_cars;
        out->frame_order_swaps = order_sort.swaps;
    }
    if (session_kind != 5u && in->pre_scan_stale_car_index >= 0 &&
        in->pre_scan_stale_car_index < GPM2_RACE_CAR_COUNT) {
        for (scan_index = 0; scan_index < scan_count; scan_index++) {
            race_record_write_s16(cars[in->pre_scan_stale_car_index], 0x0c,
                                  (int16_t)scan_index);
            out->pre_scan_index_writes++;
        }
    }
    for (scan_index = 0; scan_index < scan_count; scan_index++) {
        gpm2_race_frame_select_out_t select_out;
        gpm2_race_state_tick_out_t state_out;
        int32_t select_result;
        int32_t tick_result;
        out->scanned_slots++;
        select_result = gpm2_race_frame_select_car(cars, in->order_words,
                                                   in->visited_bytes,
                                                   scan_index, scan_count,
                                                   in->driver_records,
                                                   in->driver_speed_in,
                                                   rng, &select_out);
        if (select_result < 0) {
            return -1;
        }
        out->select_zero_random_rolls += select_out.zero_random_rolls;
        out->zero_helper_events += select_out.zero_helper_events;
        out->driver_speed_steps += select_out.driver_speed_steps;
        out->driver_helper_calls += select_out.driver_helper_calls;
        if (!select_out.selected) {
            out->skipped_cars++;
            continue;
        }
        out->selected_cars++;
        {
            uint8_t *car = cars[select_out.car_index];
            int16_t hour = race_record_read_s16(car, 0x4e2);
            int16_t minute = race_record_read_s16(car, 0x4e4);
            int16_t second = race_record_read_s16(car, 0x4e6);
            int16_t fraction = race_record_read_s16(car, 0x4e8);
            int16_t state = race_record_read_s16(car, 0x06);
            uint8_t lap_counter = car[0x21];
            gpm2_race_lap_clock_out_t lap_clock;
            gpm2_race_lap_clock_step(&hour, &minute, &second, &fraction,
                                     &state, &lap_counter, session_kind,
                                     &lap_clock);
            race_record_write_s16(car, 0x4e2, hour);
            race_record_write_s16(car, 0x4e4, minute);
            race_record_write_s16(car, 0x4e6, second);
            race_record_write_s16(car, 0x4e8, fraction);
            race_record_write_s16(car, 0x06, state);
            car[0x21] = lap_counter;
            out->lap_clock_steps++;
            out->lap_clock_half_seconds += lap_clock.half_second;
            if (lap_clock.retire_reason != GPM2_LAP_CLOCK_CONTINUE) {
                car[0x514] = (uint8_t)(car[0x514] + 0x14u);
                if (in->lap_clock_incident_bytes != 0) {
                    in->lap_clock_incident_bytes[select_out.car_index] =
                        (uint8_t)lap_clock.retire_reason;
                }
                out->lap_clock_retirements++;
                out->lap_clock_message_events++;
                if (in->lap_clock_network_active) {
                    out->lap_clock_network_events++;
                }
                out->timer_retired_cars++;
                continue;
            }
        }
        {
            uint8_t *car = cars[select_out.car_index];
            int16_t lap_fraction = race_record_read_s16(car, 0x4e8);
            int16_t accum_hour = race_record_read_s16(car, 0x4ea);
            int16_t accum_minute = race_record_read_s16(car, 0x4ec);
            int16_t accum_second = race_record_read_s16(car, 0x4ee);
            int16_t accum_fraction = race_record_read_s16(car, 0x4f0);
            gpm2_race_session_timer_out_t session_timer;
            gpm2_race_session_timer_jitter_step(&lap_fraction, &accum_hour,
                                                &accum_minute, &accum_second,
                                                &accum_fraction, rng,
                                                &session_timer);
            race_record_write_s16(car, 0x4e8, lap_fraction);
            race_record_write_s16(car, 0x4ea, accum_hour);
            race_record_write_s16(car, 0x4ec, accum_minute);
            race_record_write_s16(car, 0x4ee, accum_second);
            race_record_write_s16(car, 0x4f0, accum_fraction);
            out->session_timer_steps++;
            if (session_timer.session_time_up) {
                int32_t freeze_index;
                out->session_time_ups++;
                if (in->session_time_up_hour_word != 0) {
                    *in->session_time_up_hour_word = accum_hour;
                }
                for (freeze_index = 0; freeze_index < GPM2_RACE_CAR_COUNT; freeze_index++) {
                    uint8_t *freeze_car = cars[freeze_index];
                    int16_t freeze_state;
                    if (freeze_car[0x514] >= 8u) {
                        continue;
                    }
                    freeze_state = race_record_read_s16(freeze_car, 0x06);
                    if (freeze_state == 0x87 || freeze_state == 0x82 ||
                        freeze_state == 0x8d || freeze_state == 0x13 ||
                        freeze_state == 0x8e) {
                        continue;
                    }
                    race_record_write_s16(freeze_car, 0x08, freeze_state);
                    race_record_write_s16(freeze_car, 0x06, 0x87);
                }
            }
        }
        if (session_kind == 4u && in->normal_in != 0 &&
            in->normal_in->mode4_predispatch != 0) {
            gpm2_race_mode4_predispatch_out_t mode4_out;
            int32_t mode4_result = gpm2_race_mode4_predispatch(
                cars[select_out.car_index], in->normal_in->mode4_predispatch,
                rng, &mode4_out);
            if (mode4_result < 0) {
                return -1;
            }
            out->mode4_predispatch_steps++;
            if (mode4_result == 2) {
                out->mode4_state85_exits++;
                continue;
            }
        }
        if (race_record_read_s16(cars[select_out.car_index], 0x06) != 0x8f &&
            in->normal_in != 0 && in->normal_in->pit_swerve != 0) {
            gpm2_race_pit_swerve_out_t swerve_out;
            int32_t swerve_result = gpm2_race_pit_swerve_check(
                cars[select_out.car_index], in->normal_in->pit_swerve, &swerve_out);
            if (swerve_result < 0) {
                return -1;
            }
            out->pit_swerve_checks++;
            if (swerve_result == 1) {
                out->pit_swerve_entries++;
            }
        }
        {
            gpm2_race_normal_tick_in_t normal_copy;
            const gpm2_race_normal_tick_in_t *state_normal_in = in->normal_in;
            if (in->normal_in != 0) {
                normal_copy = *in->normal_in;
                normal_copy.lap_clock_enabled = 0;
                normal_copy.mode4_predispatch = 0;
                normal_copy.pit_swerve = 0;
                state_normal_in = &normal_copy;
            }
            tick_result = gpm2_race_car_state_tick(cars, select_out.car_index,
                                                   in->track, in->tilemap,
                                                   in->threshold, in->driver_byte_0xc,
                                                   state_normal_in, rng, &state_out);
        }
        if (tick_result < 0) {
            return -1;
        }
        if (state_out.action >= 0 && state_out.action < 8) {
            out->action_counts[state_out.action]++;
        }
    }
    if (in->frame_clock != 0) {
        gpm2_race_frame_clock_out_t clock_out;
        int32_t clock_result = gpm2_race_frame_clock_tail(session_kind,
                                                          in->frame_clock,
                                                          rng, &clock_out);
        int32_t copy_index;
        if (clock_result < 0) {
            return -1;
        }
        out->clock_periodic_helper_calls = clock_out.periodic_helper_calls;
        out->clock_minute_rollovers = clock_out.minute_rollovers;
        out->clock_backup_events = clock_out.backup_events;
        out->clock_race_control_clears = clock_out.race_control_clears;
        out->clock_weather_display_steps = clock_out.weather_display_steps;
        out->clock_weather_display_commentary_events =
            clock_out.weather_display_commentary_events;
        out->clock_weather_display_commentary_form =
            clock_out.weather_display_commentary_form;
        out->clock_weather_random_rolls = clock_out.weather_random_rolls;
        out->clock_weather_changes = clock_out.weather_changes;
        out->clock_weather_network_messages = clock_out.weather_network_messages;
        out->clock_weather_mirror_writes = clock_out.weather_mirror_writes;
        out->clock_weather_config_events = clock_out.weather_config_events;
        out->clock_weather_commentary_events = clock_out.weather_commentary_events;
        for (copy_index = 0; copy_index < 4; copy_index++) {
            out->clock_weather_commentary_forms[copy_index] =
                clock_out.weather_commentary_forms[copy_index];
        }
        out->clock_weather_refresh_events = clock_out.weather_refresh_events;
    }
    if (in->frame_tail != 0) {
        gpm2_race_frame_tail_out_t tail_out;
        int32_t tail_result = gpm2_race_frame_tail_step(in->frame_tail, &tail_out);
        int32_t copy_index;
        if (tail_result < 0) {
            return -1;
        }
        out->tail_screen_gate_reads = tail_out.screen_gate_reads;
        out->tail_shutdown_flag_steps = tail_out.shutdown_flag_steps;
        out->tail_network_player_scans = tail_out.network_player_scans;
        out->tail_player_disconnect_events = tail_out.player_disconnect_events;
        out->tail_player_message_events = tail_out.player_message_events;
        out->tail_checked_player_index = tail_out.checked_player_index;
        out->tail_marked_slot_index = tail_out.marked_slot_index;
        for (copy_index = 0; copy_index < 3; copy_index++) {
            out->tail_player_message_args[copy_index] =
                tail_out.player_message_args[copy_index];
        }
        out->tail_presenter_events = tail_out.presenter_events;
        out->tail_inactive_gate_reads = tail_out.inactive_gate_reads;
        out->tail_inactive_primary_events = tail_out.inactive_primary_events;
        out->tail_inactive_fallback_events = tail_out.inactive_fallback_events;
        out->tail_final_ui_events = tail_out.final_ui_events;
        out->tail_final_ui_lookup_result = tail_out.final_ui_lookup_result;
        out->tail_interactive_shutdown_steps = tail_out.interactive_shutdown_steps;
        out->tail_interactive_close_events = tail_out.interactive_close_events;
        out->tail_interactive_menu_events = tail_out.interactive_menu_events;
    }
    return out->selected_cars;
}

int32_t gpm2_race_seed_frame_car_order(uint16_t network_flags,
                                       uint8_t session_kind,
                                       int32_t car_count,
                                       int16_t *order_words) {
    int32_t index;
    if (order_words == 0) {
        return -1;
    }
    if ((network_flags & 8u) == 0u && session_kind == 5u) {
        return 0;
    }
    for (index = 0; index < car_count && index < GPM2_RACE_CAR_COUNT; index++) {
        order_words[index] = (int8_t)index;
    }
    return 1;
}

void gpm2_race_count_active_cars(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                 int32_t car_count,
                                 uint16_t *active_word,
                                 uint16_t *copied_word,
                                 uint8_t *marker_byte,
                                 gpm2_race_active_count_out_t *out) {
    int32_t index;
    memset(out, 0, sizeof(*out));
    if (cars == 0 || active_word == 0 || copied_word == 0 || marker_byte == 0) {
        return;
    }
    *active_word = 0;
    *marker_byte = 0;
    for (index = 0; index < car_count && index < GPM2_RACE_CAR_COUNT; index++) {
        uint8_t *car = cars[index];
        int16_t state;
        out->scanned_cars++;
        if (car[0x514] >= 8u) {
            continue;
        }
        state = race_record_read_s16(car, 0x06);
        if (state == 0x87 || state == 0x82 || state == 0x8d ||
            state == 0x13 || state == 0x8e) {
            continue;
        }
        if (race_record_read_s16(car, 0x6c) == 1000) {
            (*marker_byte)++;
            out->overtake_markers++;
        }
        (*active_word)++;
        out->active_count++;
    }
    *copied_word = *active_word;
}

int32_t gpm2_race_car_state_tick(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                 int32_t self_index,
                                 const gpm2_track_t *track,
                                 const uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES],
                                 int16_t threshold,
                                 int32_t driver_byte_0xc,
                                 const gpm2_race_normal_tick_in_t *normal_in,
                                 gpm2_rng_t *rng,
                                 gpm2_race_state_tick_out_t *out) {
    int16_t state;
    uint8_t *car;

    memset(out, 0, sizeof(*out));
    if (cars == 0 || self_index < 0 || self_index >= GPM2_RACE_CAR_COUNT) {
        return -1;
    }
    car = cars[self_index];
    if (normal_in != 0 && normal_in->lap_clock_enabled) {
        int16_t hour = race_record_read_s16(car, 0x4e2);
        int16_t minute = race_record_read_s16(car, 0x4e4);
        int16_t second = race_record_read_s16(car, 0x4e6);
        int16_t fraction = race_record_read_s16(car, 0x4e8);
        uint8_t lap_counter = car[0x21];
        state = race_record_read_s16(car, 0x06);
        gpm2_race_lap_clock_step(&hour, &minute, &second, &fraction, &state,
                                 &lap_counter, normal_in->lap_clock_session_mode,
                                 &out->lap_clock);
        race_record_write_s16(car, 0x4e2, hour);
        race_record_write_s16(car, 0x4e4, minute);
        race_record_write_s16(car, 0x4e6, second);
        race_record_write_s16(car, 0x4e8, fraction);
        race_record_write_s16(car, 0x06, state);
        car[0x21] = lap_counter;
        out->lap_clock_applied = 1;
        if (out->lap_clock.retire_reason != GPM2_LAP_CLOCK_CONTINUE) {
            car[0x514] = (uint8_t)(car[0x514] + 0x14u);
            if (normal_in->lap_clock_incident_bytes != 0) {
                normal_in->lap_clock_incident_bytes[self_index] =
                    (uint8_t)out->lap_clock.retire_reason;
            }
            out->lap_clock_message_events++;
            if (normal_in->lap_clock_network_active) {
                gpm2_race_action_forward_in_t action_in;
                memset(&action_in, 0, sizeof(action_in));
                action_in.network_mode = (uint32_t)normal_in->lap_clock_network_active;
                action_in.freeze_word = normal_in->lap_clock_action_freeze_word;
                action_in.session_kind = normal_in->lap_clock_session_mode;
                action_in.network_flags = normal_in->lap_clock_action_network_flags;
                out->lap_clock_network_events++;
                (void)gpm2_race_action_forward(1, self_index, 0x70,
                                               race_record_read_s16(car, 0x06),
                                               car[0x514], &action_in,
                                               &out->lap_clock_action);
            }
            out->action = GPM2_RACE_STATE_TICK_LAP_CLOCK_RETIRED;
            return 5;
        }
    }
    if (normal_in != 0 && normal_in->lap_clock_enabled) {
        int16_t lap_fraction = race_record_read_s16(car, 0x4e8);
        int16_t accum_hour = race_record_read_s16(car, 0x4ea);
        int16_t accum_minute = race_record_read_s16(car, 0x4ec);
        int16_t accum_second = race_record_read_s16(car, 0x4ee);
        int16_t accum_fraction = race_record_read_s16(car, 0x4f0);
        gpm2_race_session_timer_jitter_step(&lap_fraction, &accum_hour,
                                            &accum_minute, &accum_second,
                                            &accum_fraction, rng,
                                            &out->session_timer);
        race_record_write_s16(car, 0x4e8, lap_fraction);
        race_record_write_s16(car, 0x4ea, accum_hour);
        race_record_write_s16(car, 0x4ec, accum_minute);
        race_record_write_s16(car, 0x4ee, accum_second);
        race_record_write_s16(car, 0x4f0, accum_fraction);
        out->session_timer_applied = 1;
        if (out->session_timer.session_time_up) {
            int32_t freeze_index;
            if (normal_in->session_time_up_hour_word != 0) {
                *normal_in->session_time_up_hour_word = accum_hour;
            }
            for (freeze_index = 0; freeze_index < GPM2_RACE_CAR_COUNT; freeze_index++) {
                uint8_t *freeze_car = cars[freeze_index];
                int16_t freeze_state;
                if (freeze_car[0x514] >= 8u) {
                    continue;
                }
                freeze_state = race_record_read_s16(freeze_car, 0x06);
                if (freeze_state == 0x87 || freeze_state == 0x82 || freeze_state == 0x8d ||
                    freeze_state == 0x13 || freeze_state == 0x8e) {
                    continue;
                }
                race_record_write_s16(freeze_car, 0x08, freeze_state);
                race_record_write_s16(freeze_car, 0x06, 0x87);
            }
        }
    }
    if (normal_in != 0 && normal_in->mode4_predispatch != 0) {
        int32_t mode4_result = gpm2_race_mode4_predispatch(
            car, normal_in->mode4_predispatch, rng, &out->mode4);
        if (mode4_result < 0) {
            return -1;
        }
        out->mode4_applied = 1;
        if (mode4_result == 2) {
            return 0;
        }
    }
    if (normal_in != 0 && normal_in->pit_swerve != 0) {
        int32_t swerve_result = gpm2_race_pit_swerve_check(car, normal_in->pit_swerve,
                                                           &out->pit_swerve);
        if (swerve_result < 0) {
            return -1;
        }
        if (swerve_result == 1) {
            out->pit_swerve_entered = 1;
        }
    }
    state = race_record_read_s16(car, 0x06);
    if (state == 0x83) {
        out->action = GPM2_RACE_STATE_TICK_SPIN;
        if (!gpm2_race_spin_recovery_tick(car, track, 0, &out->spin)) {
            return -1;
        }
        if (out->spin.exited && track != 0 && normal_in != 0 &&
            normal_in->interaction_car_count > 0) {
            int16_t hit_index = 0;
            int32_t hit = gpm2_race_collision_scan_probe(
                cars, normal_in->interaction_car_count, self_index,
                race_record_read_s16(car, 0x00), race_record_read_s16(car, 0x02),
                &hit_index);
            if (hit == 1) {
                race_record_write_s16(car, 0x06, 0x8c);
                race_record_write_s16(car, 0x62, 0);
                car[0x6a] = 0;
                out->spin.terminal_collision = 1;
            }
        }
        return 2;
    }
    if (state == 0x80) {
        out->action = GPM2_RACE_STATE_TICK_OFFLINE;
        if (!gpm2_race_state80_tick(car, tilemap, &out->offline)) {
            return -1;
        }
        return 3;
    }
    if (state == 0x8c) {
        int32_t crash_result;
        out->action = GPM2_RACE_STATE_TICK_CRASH_STATE;
        gpm2_race_state8c_in_t crash_in;
        const gpm2_race_state8c_in_t *crash_in_ptr = 0;
        if (normal_in != 0 && normal_in->state8c != 0) {
            crash_in = *normal_in->state8c;
            crash_in.cars_flat = (const uint8_t *)cars;
            crash_in.car_index = self_index;
            crash_in_ptr = &crash_in;
        }
        crash_result = gpm2_race_state8c_timeout_step(
            car, crash_in_ptr, rng, &out->state8c);
        if (crash_result < 0) {
            return -1;
        }
        return 6;
    }
    if (state == 0x84 || state == 0x85) {
        int32_t movement_result = 1;
        out->action = GPM2_RACE_STATE_TICK_PIT;
        if (normal_in == 0 || normal_in->pitlane_movement == 0) {
            return -1;
        }
        movement_result = gpm2_race_pitlane_movement_tick(
            car, normal_in->pitlane_movement, &out->pitlane_movement);
        if (movement_result < 0) {
            return -1;
        }
        {
            int32_t handled_branch = 0;
            if (state == 0x85 && race_record_read_s16(car, 0x64) > 0) {
                handled_branch = 1;
                if (normal_in->pit_service != 0) {
                    int32_t service_result = gpm2_race_pit_service_countdown(
                        car, normal_in->pit_service, rng, &out->pit_service);
                    if (service_result < 0) {
                        return -1;
                    }
                }
            }
            else if (state == 0x84 && normal_in->pit_arrival != 0 &&
                     race_record_read_s16(car, 0x578) >= normal_in->pit_arrival->pitbox_position) {
                int32_t arrival_result;
                handled_branch = 1;
                arrival_result = gpm2_race_pit_arrival_check(
                    car, normal_in->pit_arrival, rng, &out->pit_arrival);
                if (arrival_result < 0) {
                    return -1;
                }
            }
            if (!handled_branch && normal_in->pit_exit != 0) {
                int32_t exit_result = gpm2_race_pit_exit_tail(
                    car, normal_in->pit_exit, rng, &out->pit_exit);
                if (exit_result < 0) {
                    return -1;
                }
            }
        }
        return 4;
    }
    if (state != 8) {
        return 0;
    }
    out->action = GPM2_RACE_STATE_TICK_NORMAL;
    return gpm2_race_normal_driving_position_tick(cars, self_index, track, tilemap,
                                                  threshold, driver_byte_0xc,
                                                  normal_in, rng, &out->normal);
}

void gpm2_race_recovery_counters(int16_t *phase, uint8_t *ticks) {
    *phase = (int16_t)(*phase + 1);
    if (*phase >= 0x10) {
        *phase = 0;
    }
    *ticks = (uint8_t)(*ticks + 1u);
}

/* Wave 10: slow-lap retirement gate inside FUN_0048b350 (VA 0x0048c795).
 * When the car+0x4e4 minute word exceeds 4 the car state is forced to 0x82
 * and the retirement severity byte car+0x514 is increased by 0x14
 * (VA 0x0048c7dd..0x0048c804, byte-wide addition). */
int32_t gpm2_race_slow_lap_retirement(int16_t minutes) {
    return minutes > 4;
}

uint8_t gpm2_race_retirement_severity_add(uint8_t severity) {
    return (uint8_t)(severity + 0x14u);
}

static uint8_t race_weather_step_count(uint8_t weather, gpm2_rng_t *rng,
                                       int32_t *changed_out, int32_t *rolls_out) {
    int32_t roll;
    *changed_out = 0;
    *rolls_out = 0;
    if ((int8_t)weather <= 0) {
        return weather;
    }
    roll = (gpm2_msvc_rand(rng) * 3) / 0x7fff;
    (*rolls_out)++;
    if (roll == 1) {
        weather = (uint8_t)(weather + 1u);
        if (weather > 4u) {
            weather = 1u;
        }
        *changed_out = 1;
    } else {
        roll = (gpm2_msvc_rand(rng) * 3) / 0x7fff;
        (*rolls_out)++;
        if (roll == 1) {
            weather = (uint8_t)(weather - 1u);
            if ((int8_t)weather < 1) {
                weather = 4u;
            }
            *changed_out = 1;
        }
    }
    return weather;
}

uint8_t gpm2_race_weather_step(uint8_t weather, gpm2_rng_t *rng, int32_t *changed_out) {
    int32_t rolls;
    return race_weather_step_count(weather, rng, changed_out, &rolls);
}

int32_t gpm2_race_frame_clock_tail(uint8_t session_kind,
                                   const gpm2_race_frame_clock_in_t *in,
                                   gpm2_rng_t *rng,
                                   gpm2_race_frame_clock_out_t *out) {
    uint16_t tick;
    int32_t network_both;
    int32_t network_send;
    memset(out, 0, sizeof(*out));
    if (in == 0 || in->tick_word == 0 || in->minute_word == 0 ||
        in->minute_reset_word == 0 || in->weather_counter_byte == 0 ||
        in->weather_target_byte == 0 || in->weather_display_byte == 0 ||
        in->race_control_byte == 0 || in->weather_mirror_dword == 0) {
        return -1;
    }
    tick = (uint16_t)*in->tick_word;
    if ((int32_t)(tick % 50u) == 0) {
        out->periodic_helper_calls++;
    }
    network_both = in->network_a != 0u && in->network_b != 0u;
    network_send = in->network_a != 0u && in->network_b == 0u &&
                   (in->network_mode_word & 8u) == 0u;
    if ((int32_t)tick >= 600) {
        *in->tick_word = 0;
        *in->minute_reset_word = 0;
        *in->minute_word = (int16_t)(*in->minute_word + 1);
        out->minute_rollovers++;
        if (*in->minute_word % 5 == 0) {
            if (in->network_a != 0u && in->network_b == 0u) {
                out->backup_events++;
            }
            if (session_kind == 5u && (int8_t)*in->race_control_byte == 2) {
                *in->race_control_byte = 0;
                out->race_control_clears++;
            }
            if (!network_both) {
                int8_t display = (int8_t)*in->weather_display_byte;
                int8_t target = (int8_t)*in->weather_target_byte;
                if (display < target) {
                    display = (int8_t)(display + 1);
                    *in->weather_display_byte = (uint8_t)display;
                    out->weather_display_steps++;
                    if (display > 3) {
                        out->weather_display_commentary_events++;
                        out->weather_display_commentary_form = 5;
                    }
                } else if (display > target) {
                    display = (int8_t)(display - 1);
                    *in->weather_display_byte = (uint8_t)display;
                    out->weather_display_steps++;
                }
                {
                    gpm2_race_screen_redraw_out_t redraw;
                    gpm2_race_screen_redraw_step(1, &redraw);
                    out->weather_refresh_events += redraw.downstream_events;
                }
                if (network_send) {
                    out->weather_network_messages++;
                }
            }
        }
    }
    if (!network_both) {
        *in->weather_counter_byte = (uint8_t)(*in->weather_counter_byte + 1u);
        if (*in->weather_counter_byte >= in->weather_volatility) {
            *in->weather_counter_byte = 0;
            if ((int8_t)*in->weather_target_byte > 0) {
                int32_t changed = 0;
                int32_t rolls = 0;
                uint8_t target = race_weather_step_count(*in->weather_target_byte,
                                                         rng, &changed, &rolls);
                *in->weather_target_byte = target;
                out->weather_random_rolls += rolls;
                if (changed) {
                    int32_t form;
                    out->weather_changes++;
                    if (network_send) {
                        out->weather_network_messages++;
                    }
                    *in->weather_mirror_dword = (int8_t)target;
                    out->weather_mirror_writes++;
                    out->weather_config_events++;
                    if (target == 1u) {
                        form = 2;
                    } else if ((int8_t)*in->weather_display_byte < 2) {
                        form = 1;
                    } else if ((int8_t)*in->weather_display_byte > (int8_t)target) {
                        form = 4;
                    } else {
                        form = 3;
                    }
                    if (target != 0u && out->weather_commentary_events < 4) {
                        out->weather_commentary_forms[out->weather_commentary_events] = form;
                        out->weather_commentary_events++;
                    }
                    {
                        gpm2_race_screen_redraw_out_t redraw;
                        gpm2_race_screen_redraw_step(1, &redraw);
                        out->weather_refresh_events += redraw.downstream_events;
                    }
                }
            }
        }
    }
    return 1;
}

int32_t gpm2_race_frame_screen_count(const uint8_t *screen_count_byte) {
    if (screen_count_byte == 0) {
        return -1;
    }
    return *screen_count_byte;
}

int32_t gpm2_race_screen_slot_remove(int32_t remove_index, uint8_t *count_byte,
                                     uint8_t slot_bytes[],
                                     gpm2_race_screen_slot_remove_out_t *out) {
    int32_t scan, write = 0;
    if (!count_byte || !slot_bytes || !out) return -1;
    memset(out, 0, sizeof(*out));
    if (*count_byte == 0) return 1;
    for (scan = 0; scan < *count_byte; scan++) {
        if (scan != remove_index) {
            slot_bytes[write++] = slot_bytes[scan];
            out->copied_slots++;
        }
    }
    (*count_byte)--;
    out->count_writes = 1;
    return 1;
}

void gpm2_empty_00410f40(void) {
}

void gpm2_empty_00409c40(void) {
}

void gpm2_empty_00407550(void) {
}

void gpm2_reset_byte_715084(uint8_t *value) {
    if (value != 0) *value = 0;
}

int32_t gpm2_race_ui_record_lookup(int32_t key, const uint8_t *records) {
    int32_t index;
    if (records == 0) {
        return -1;
    }
    for (index = 0; index < 7; index++) {
        int32_t offset = index * (int32_t)GPM2_UI_RECORD_STRIDE;
        uint32_t active = (uint32_t)records[offset + 8] |
                          ((uint32_t)records[offset + 9] << 8) |
                          ((uint32_t)records[offset + 10] << 16) |
                          ((uint32_t)records[offset + 11] << 24);
        uint32_t record_key = (uint32_t)records[offset] |
                              ((uint32_t)records[offset + 1] << 8) |
                              ((uint32_t)records[offset + 2] << 16) |
                              ((uint32_t)records[offset + 3] << 24);
        if (active != 0u && record_key == (uint32_t)key) {
            return index;
        }
    }
    return -1;
}

int32_t gpm2_race_ui_repaint_step(const gpm2_race_ui_repaint_in_t *in,
                                  gpm2_race_ui_repaint_out_t *out) {
    if (in == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    out->rect_queries = 1;
    out->rect_args[0] = in->window_handle;
    out->rect_args[1] = 1;
    out->geometry_events = 1;
    out->geometry_args[0] = in->current_record;
    out->geometry_args[1] = in->rect_left;
    out->geometry_args[2] = in->rect_top;
    out->geometry_args[3] = in->rect_right - in->rect_left;
    out->geometry_args[4] = in->rect_bottom - in->rect_top;
    out->geometry_args[5] = 0;
    return 1;
}

int32_t gpm2_display_pair_helper(gpm2_display_pair_out_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    out->boundary_events = 2;
    out->args[0][0] = 0x1a;
    out->args[0][1] = 6;
    out->args[0][2] = 0x82;
    out->args[0][3] = 0xe;
    out->args[1][0] = 0xa6;
    out->args[1][1] = 6;
    out->args[1][2] = 0x7f;
    out->args[1][3] = 0xe;
    return 1;
}

int32_t gpm2_race_display_status_step(const gpm2_race_display_status_in_t *in,
                                      gpm2_race_display_status_out_t *out) {
    const uint8_t *record;
    const uint8_t *splits;
    int16_t first_value;
    int simple_first;
    if (in == 0 || in->car_records == 0 || in->split_table == 0 ||
        in->mode_byte == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    record = in->car_records + (int32_t)in->display_car * 1542;
    splits = in->split_table + (int32_t)in->display_car * 14;
    out->rectangle_events = 2;
    out->rectangle_args[0][0] = 0x1c;
    out->rectangle_args[0][1] = 0xb8;
    out->rectangle_args[0][2] = 0x82;
    out->rectangle_args[0][3] = 0xc;
    out->rectangle_args[0][4] = 0x28;
    out->rectangle_args[1][0] = 0xa8;
    out->rectangle_args[1][1] = 0xb8;
    out->rectangle_args[1][2] = 0x78;
    out->rectangle_args[1][3] = 0xc;
    out->rectangle_args[1][4] = 0x28;
    *in->mode_byte = 0x0a;

    out->resource_events = 2;
    first_value = race_record_read_s16(record, 0x4e4);
    simple_first = in->display_car >= in->compare_car || first_value == 9999;
    if (simple_first) {
        out->first_resource_id = 0x1c05;
    } else if (race_record_read_s16(record, 0x1a) < 1) {
        out->first_resource_id = 0x2671;
    } else {
        out->first_resource_id = 0x1c06;
        out->first_numeric_count = 3;
        out->first_numeric_values[0] = race_record_read_s16(splits, 0);
        out->first_numeric_values[1] = race_record_read_s16(splits, 2);
        out->first_numeric_values[2] = race_record_read_s16(splits, 4);
    }
    out->format_events = 1;

    if (race_record_read_s16(record, 0x4f4) == 9999) {
        out->second_resource_id = 0x1c08;
    } else {
        out->second_resource_id = 0x1c07;
        out->second_numeric_count = 3;
        out->second_numeric_values[0] = race_record_read_s16(record, 0x4f4);
        out->second_numeric_values[1] = race_record_read_s16(record, 0x4f6);
        out->second_numeric_values[2] = race_record_read_s16(record, 0x4f8);
    }
    out->format_events = 2;
    out->text_events = 2;
    out->text_args[0][1] = 0xab;
    out->text_args[0][2] = 0xb7;
    out->text_args[1][1] = 0x1f;
    out->text_args[1][2] = 0xb7;
    return 1;
}

int32_t gpm2_race_ui_zero_display_step(const gpm2_race_ui_zero_display_in_t *in,
                                       gpm2_race_ui_zero_display_out_t *out) {
    uint8_t selector;
    if (in == 0 || in->mode_byte == 0 || in->selector_table == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    out->lookup_events = 1;
    out->lookup_args[0] = in->selector_word;
    out->lookup_args[1] = in->group_word;
    out->bounded_result = in->lookup_result - 1;
    if (in->mode_word == 0) {
        return 1;
    }
    out->rectangle_events = 2;
    out->rectangle_args[0][0] = 0x1a;
    out->rectangle_args[0][1] = 6;
    out->rectangle_args[0][2] = 0x82;
    out->rectangle_args[0][3] = 0xe;
    out->rectangle_args[0][4] = 0xe;
    out->rectangle_args[1][0] = 0xa6;
    out->rectangle_args[1][1] = 6;
    out->rectangle_args[1][2] = 0x7f;
    out->rectangle_args[1][3] = 0xe;
    out->rectangle_args[1][4] = 0xb9;
    *in->mode_byte = 0xdc;
    out->format_events = 1;
    out->format_input = out->bounded_result;
    out->string_format_events = 1;
    out->text_events = 2;
    out->text_args[0][0] = 1;
    out->text_args[0][1] = 0x1c;
    out->text_args[0][2] = 5;
    out->text_args[0][3] = 0;
    selector = in->selector_table[(int32_t)in->selector_word * 3704];
    out->selector_byte = selector;
    out->selected_string_offset = (uint32_t)selector * 20u;
    out->text_args[1][0] = (int32_t)out->selected_string_offset;
    out->text_args[1][1] = 0xa8;
    out->text_args[1][2] = 5;
    out->text_args[1][3] = 0;
    if (in->status != 0) {
        gpm2_race_display_status_out_t status_out;
        if (gpm2_race_display_status_step(in->status, &status_out) < 0) {
            return -1;
        }
    }
    out->final_events = 1;
    return 1;
}

int32_t gpm2_race_ui_final_step(int32_t first_arg,
                                int32_t second_arg,
                                const gpm2_race_ui_final_in_t *in,
                                gpm2_race_ui_final_out_t *out) {
    int32_t lookup;
    if (in == 0 || in->ui_records == 0 || in->current_record_dword == 0 ||
        out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    lookup = gpm2_race_ui_record_lookup(7, in->ui_records);
    out->lookup_events = 1;
    out->lookup_result = lookup;
    if (lookup != -1) {
        uint32_t current;
        int32_t offset;
        out->validation_events = 1;
        if (in->validation != 0) {
            gpm2_race_ui_validation_out_t validation_out;
            (void)gpm2_race_ui_validation_step(lookup, in->validation,
                                               &validation_out);
        }
        current = *in->current_record_dword;
        offset = (int32_t)current * (int32_t)GPM2_UI_RECORD_STRIDE;
        if (race_record_read_u32(in->ui_records, offset + 8) != 0u &&
            race_record_read_u32(in->ui_records, offset + 0xc) != 0u) {
            out->forward_events = 1;
            out->forward_args[0] = first_arg;
            out->forward_args[1] = second_arg;
            out->forward_args[2] = 1;
            if (second_arg == 0) {
                out->zero_second_helper_events = 2;
                if (in->zero_display != 0) {
                    gpm2_race_ui_zero_display_out_t display_out;
                    if (gpm2_race_ui_zero_display_step(in->zero_display,
                                                       &display_out) < 0) {
                        return -1;
                    }
                    out->zero_display_events = display_out.final_events;
                }
                if (in->repaint != 0) {
                    gpm2_race_ui_repaint_out_t repaint_out;
                    if (gpm2_race_ui_repaint_step(in->repaint,
                                                  &repaint_out) < 0) {
                        return -1;
                    }
                    out->repaint_geometry_events = repaint_out.geometry_events;
                }
            }
        }
        out->activation_events = 1;
        if (in->activation != 0) {
            gpm2_race_ui_activation_out_t activation_out;
            (void)gpm2_race_ui_activation_step(in->activation,
                                               &activation_out);
        }
    }
    if (in->network_a == 2u && in->network_b == 0u &&
        (in->word_66d40a != 0 || in->mode_byte == 5u)) {
        int32_t counter = 4;
        int32_t previous = counter;
        counter--;
        out->network_countdowns = 1;
        if (previous == 0) {
            out->network_message_events = 1;
            out->network_message_args[0] = 0;
            out->network_message_args[1] = first_arg;
            out->network_message_args[2] = 0x6a;
            out->network_message_args[3] = 0;
            out->network_message_args[4] = 0;
        }
    }
    return 1;
}

int32_t gpm2_race_ui_validation_step(int32_t index,
                                     const gpm2_race_ui_validation_in_t *in,
                                     gpm2_race_ui_validation_out_t *out) {
    uint8_t entry;
    int32_t record_offset;
    if (in == 0 || in->count_byte == 0 || in->current_record_dword == 0 ||
        in->window_dword == 0 || in->state1_dword == 0 ||
        in->state2_dword == 0 || in->state3_dword == 0 ||
        in->active_table == 0 || in->record_table == 0 ||
        in->window_table == 0 || in->state1_table == 0 ||
        in->state2_table == 0 || in->ui_records == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    if (*in->count_byte == 10u || index == -1) {
        if (*in->count_byte == 10u) {
            out->full_events = 1;
            out->full_import_arg = 0x10;
        }
        return -1;
    }
    entry = *in->count_byte;
    in->window_table[entry] = *in->window_dword;
    in->state1_table[entry] = *in->state1_dword;
    in->state2_table[entry] = *in->state2_dword;
    in->active_table[entry] = *in->state3_dword;
    in->record_table[entry] = *in->current_record_dword;
    out->history_writes = 5;
    *in->current_record_dword = (uint32_t)index;
    record_offset = index * (int32_t)GPM2_UI_RECORD_STRIDE;
    *in->window_dword = race_record_read_u32(in->ui_records,
                                             record_offset + 0x0c);
    *in->state1_dword = race_record_read_u32(in->ui_records,
                                             record_offset + 0x5546);
    *in->state2_dword = race_record_read_u32(in->ui_records,
                                             record_offset + 0x5542);
    *in->state3_dword = race_record_read_u32(in->ui_records,
                                             record_offset + 0x554a);
    out->final_events = 1;
    out->final_arg = index;
    (*in->count_byte)++;
    return index;
}

int32_t gpm2_race_ui_record_action_step(const gpm2_race_ui_record_action_in_t *in,
                                        gpm2_race_ui_record_action_out_t *out) {
    int32_t offset;
    uint32_t key;
    int32_t lookup;
    int32_t mode;
    if (in == 0 || in->ui_records == 0 || in->clear_dword == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    if (in->record_index == 0) {
        return 1;
    }
    if (in->record_index < 0) {
        return -1;
    }
    offset = in->record_index * (int32_t)GPM2_UI_RECORD_STRIDE;
    out->prepare_events = 1;
    out->prepare_arg = (int32_t)race_record_read_u32(in->ui_records, offset + 0x5546);
    out->close_events = 2;
    out->close_args[0] = (int32_t)race_record_read_u32(in->ui_records, offset + 0x554e);
    race_record_write_u32(in->ui_records, offset + 0x554e, 0);
    race_record_write_u32(in->ui_records, offset + 0x554a, 0);
    out->window_close_arg = (int32_t)race_record_read_u32(in->ui_records, offset + 0x0c);
    race_record_write_u32(in->ui_records, offset + 0x08, 0);
    race_record_write_u32(in->ui_records, offset + 0x0c, 0);

    key = race_record_read_u32(in->ui_records, offset + 0);
    mode = -1;
    if (key == 1u) {
        *in->clear_dword = 0;
        out->clear_events = 1;
        mode = 4;
    } else if (key == 3u) {
        lookup = gpm2_race_ui_record_lookup(7, in->ui_records);
        out->lookup_events = 1;
        out->lookup_key = 7;
        if (lookup >= 0) {
            int32_t lookup_offset = lookup * (int32_t)GPM2_UI_RECORD_STRIDE;
            if (race_record_read_u32(in->ui_records, lookup_offset + 0x0c) != 0u &&
                race_record_read_u32(in->ui_records, lookup_offset + 0x08) != 0u) {
                out->gate_events = 1;
                out->gate_index = lookup;
            }
        }
        mode = 1;
    } else if (key == 5u) {
        mode = 3;
    } else if (key == 6u) {
        mode = 2;
    } else if (key == 7u) {
        lookup = gpm2_race_ui_record_lookup(3, in->ui_records);
        out->lookup_events = 1;
        out->lookup_key = 3;
        if (lookup >= 0) {
            int32_t lookup_offset = lookup * (int32_t)GPM2_UI_RECORD_STRIDE;
            if (race_record_read_u32(in->ui_records, lookup_offset + 0x0c) != 0u &&
                race_record_read_u32(in->ui_records, lookup_offset + 0x08) != 0u) {
                out->gate_events = 1;
                out->gate_index = lookup;
            }
        }
        mode = 5;
    }
    if (mode >= 0) {
        out->screen_events = 1;
        out->screen_args[0] = 0;
        out->screen_args[1] = 0;
        out->screen_args[2] = 0xe;
        out->screen_args[3] = mode;
        out->screen_args[4] = 0;
    }
    out->final_close_events = 1;
    out->final_close_arg = 0;
    if (in->special_dword == 0x481250u && key >= 1u && key <= 6u) {
        out->special_events = 1;
        out->special_args[0] = 0xff;
        out->special_args[1] = 1;
    }
    return 1;
}

int32_t gpm2_race_ui_record_gate_step(int32_t record_index,
                                      const uint8_t *ui_records,
                                      const gpm2_race_ui_record_action_in_t *action,
                                      gpm2_race_ui_record_gate_out_t *out) {
    int32_t offset;
    if (ui_records == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    if (record_index < 0) return 1;
    offset = record_index * (int32_t)GPM2_UI_RECORD_STRIDE;
    if (race_record_read_u32(ui_records, offset + 0x0c) == 0u ||
        race_record_read_u32(ui_records, offset + 0x08) == 0u) {
        return 1;
    }
    out->forward_events = 1;
    out->forward_arg = record_index;
    if (action != 0) {
        gpm2_race_ui_record_action_out_t action_out;
        if (gpm2_race_ui_record_action_step(action, &action_out) < 0) {
            return -1;
        }
        out->action_events = 1;
    }
    return 1;
}

int32_t gpm2_race_ui_record_close_step(const gpm2_race_ui_record_close_in_t *in,
                                       gpm2_race_ui_record_close_out_t *out) {
    int32_t offset;
    uint32_t active;
    uint32_t window;
    if (in == 0 || in->ui_records == 0 || in->transient_handle == 0 ||
        in->record_index < 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    offset = in->record_index * (int32_t)GPM2_UI_RECORD_STRIDE;
    active = race_record_read_u32(in->ui_records, offset + 0x08);
    window = race_record_read_u32(in->ui_records, offset + 0x0c);
    if (window == 0u || active == 0u) {
        return 1;
    }
    if (*in->transient_handle != 0u && in->transient_companion != 0u) {
        out->transient_events = 2;
        out->transient_args[0][0] = (int32_t)*in->transient_handle;
        out->transient_args[0][1] = -4;
        out->transient_args[0][2] = (int32_t)in->transient_extra;
        out->transient_args[1][0] = (int32_t)*in->transient_handle;
        out->transient_args[1][1] = 0x112;
        out->transient_args[1][2] = 0xf060;
        out->transient_args[1][3] = 0;
        *in->transient_handle = 0;
    }
    out->close_events = 2;
    out->close_args[0] = (int32_t)window;
    out->close_args[1] = (int32_t)window;
    out->final_events = 1;
    out->final_arg = in->record_index;
    return 1;
}

int32_t gpm2_race_ui_activation_step(const gpm2_race_ui_activation_in_t *in,
                                     gpm2_race_ui_activation_out_t *out) {
    uint8_t entry;
    uint32_t candidate;
    if (in == 0 || in->count_byte == 0 || in->current_record_dword == 0 ||
        in->window_dword == 0 || in->state1_dword == 0 ||
        in->state2_dword == 0 || in->state3_dword == 0 ||
        in->active_table == 0 || in->record_table == 0 ||
        in->window_table == 0 || in->state1_table == 0 ||
        in->state2_table == 0 || in->ui_records == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    if (*in->count_byte == 0) {
        out->empty_events = 1;
        out->empty_import_arg = 0x30;
        return (int32_t)*in->current_record_dword;
    }
    (*in->count_byte)--;
    entry = *in->count_byte;
    if (in->active_table[entry] == 0u) {
        out->inactive_events = 1;
        out->inactive_import_arg = 0;
        return (int32_t)*in->current_record_dword;
    }
    candidate = in->record_table[entry];
    if ((int32_t)candidate < 0) {
        return -1;
    }
    out->probe_events = 1;
    {
        int32_t record_offset = (int32_t)candidate * (int32_t)GPM2_UI_RECORD_STRIDE;
        out->probe_arg = (uint32_t)in->ui_records[record_offset + 0x0c] |
                         ((uint32_t)in->ui_records[record_offset + 0x0d] << 8) |
                         ((uint32_t)in->ui_records[record_offset + 0x0e] << 16) |
                         ((uint32_t)in->ui_records[record_offset + 0x0f] << 24);
    }
    if (in->probe_result == 0 && candidate != 0u) {
        out->invalid_events = 1;
        out->invalid_arg = 0;
        if (in->record_close != 0) {
            gpm2_race_ui_record_close_out_t close_out;
            if (gpm2_race_ui_record_close_step(in->record_close, &close_out) < 0) {
                return -1;
            }
            out->record_close_events = close_out.close_events;
        }
        return (int32_t)*in->current_record_dword;
    }
    *in->current_record_dword = candidate;
    *in->window_dword = in->window_table[entry];
    *in->state1_dword = in->state1_table[entry];
    *in->state2_dword = in->state2_table[entry];
    *in->state3_dword = in->active_table[entry];
    out->restore_events = 1;
    out->final_events = 1;
    out->final_arg = (int32_t)candidate;
    return (int32_t)candidate;
}

int32_t gpm2_race_ui_middle_step(const gpm2_race_ui_middle_in_t *in,
                                 gpm2_race_ui_middle_out_t *out) {
    int32_t offset;
    uint8_t flags;
    int32_t width;
    int32_t height;
    if (in == 0 || in->ui_records == 0 || in->callback_table == 0 ||
        in->record_index < 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    out->rect_queries = 1;
    out->rect_args[0] = in->window_handle;
    out->rect_args[1] = 1;
    offset = in->record_index * (int32_t)GPM2_UI_RECORD_STRIDE;
    flags = in->ui_records[offset + 0xc4];
    if ((flags & 4u) != 0u) {
        out->menu_forward_events = 1;
        out->menu_forward_arg = 0;
        return 1;
    }
    width = in->rect_right - in->rect_left;
    height = in->rect_bottom - in->rect_top;
    if ((flags & 1u) != 0u) {
        if (in->callback_table[in->record_index] != 0u) {
            out->callback_events = 1;
            out->callback_index = in->record_index;
        }
        if ((flags & 8u) == 0u) {
            return 1;
        }
    }
    out->geometry_events = 1;
    out->geometry_args[0] = in->record_index;
    out->geometry_args[1] = 0;
    out->geometry_args[2] = 0;
    out->geometry_args[3] = width;
    out->geometry_args[4] = height;
    out->geometry_args[5] = 0;
    return 1;
}

int32_t gpm2_race_ui_activate_step(int32_t index, const uint8_t *records,
                                   int32_t validation_result,
                                   const gpm2_race_ui_validation_in_t *validation,
                                   const gpm2_race_ui_middle_in_t *middle,
                                   const gpm2_race_ui_activation_in_t *activation,
                                   gpm2_race_ui_activate_out_t *out) {
    int32_t offset;
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    if (records == 0 || index < 0) return 1;
    offset = index * (int32_t)GPM2_UI_RECORD_STRIDE;
    if ((uint32_t)(records[offset+0xc] | (records[offset+0xd]<<8) |
                   (records[offset+0xe]<<16) | (records[offset+0xf]<<24)) == 0u ||
        (uint32_t)(records[offset+8] | (records[offset+9]<<8) |
                   (records[offset+0xa]<<16) | (records[offset+0xb]<<24)) == 0u) {
        return 1;
    }
    out->validation_events = 1;
    if (validation != 0) {
        gpm2_race_ui_validation_out_t validation_out;
        validation_result = gpm2_race_ui_validation_step(index, validation,
                                                         &validation_out);
    }
    out->middle_events = 1;
    if (middle != 0) {
        gpm2_race_ui_middle_out_t middle_out;
        if (gpm2_race_ui_middle_step(middle, &middle_out) < 0) {
            return -1;
        }
        out->middle_geometry_events = middle_out.geometry_events;
    }
    if (validation_result != -1) {
        out->activation_events = 1;
        if (activation != 0) {
            gpm2_race_ui_activation_out_t activation_out;
            out->activation_result = gpm2_race_ui_activation_step(activation,
                                                                  &activation_out);
        }
    }
    return 1;
}

int32_t gpm2_race_player_disconnect_step(int32_t player_index,
                                         uint32_t network_a,
                                         gpm2_race_player_disconnect_out_t *out) {
    if (out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    if (network_a == 0u) {
        return 1;
    }
    out->network_events = 1;
    out->packet_dwords[0] = 5;
    out->packet_dwords[1] = player_index;
    out->boundary_args[0] = 0x1d;
    out->boundary_args[1] = 0;
    out->boundary_args[2] = 0xfb;
    out->boundary_args[3] = 0;
    out->boundary_args[4] = 0;
    out->boundary_args[5] = 8;
    return 1;
}

int32_t gpm2_race_inactive_screen_gate(const uint32_t *dword_66d3a8) {
    if (dword_66d3a8 == 0) {
        return -1;
    }
    return (int32_t)*dword_66d3a8;
}

int32_t gpm2_race_ui_result_forward(int32_t arg,
                                    gpm2_race_ui_forward_out_t *out) {
    if (out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    out->downstream_events = 1;
    out->forwarded_arg = arg;
    return 1;
}

int32_t gpm2_race_screen_redraw_step(int32_t arg,
                                     gpm2_race_screen_redraw_out_t *out) {
    if (out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    out->downstream_events = 1;
    out->first_arg = 1;
    out->second_arg = arg;
    return 1;
}

int32_t gpm2_callback_query(const gpm2_callback_query_in_t *in,
                            gpm2_callback_query_out_t *out) {
    if (in == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    if (in->window_handle != 0u) {
        out->imported_calls = 1;
        out->imported_args[0] = in->window_handle;
        out->imported_args[1] = 0x68;
        out->imported_args[2] = 1;
    }
    out->byte_reads = 1;
    return in->result_byte == 0 ? 1 : 0;
}

int32_t gpm2_race_network_alternate_screen_step(const gpm2_race_network_alternate_in_t *in,
                                                gpm2_race_network_alternate_out_t *out) {
    int32_t record_offset;
    if (in == 0 || in->display_word == 0 || in->team_records == 0 ||
        in->selector_word == 0 || in->group_word == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    *in->display_word = (int16_t)in->display_value;
    out->display_copy_events = 1;
    record_offset = (int32_t)in->display_value * 1542;
    *in->selector_word = race_record_read_s16(in->team_records,
                                              record_offset + 0x24);
    *in->group_word = in->team_records[record_offset + 0x26];
    out->record_reads = 2;
    out->helper_events = 1;
    out->pair_events = 1;
    out->pair_args[0] = 1;
    out->pair_args[1] = 1;
    out->imported_events = 1;
    out->imported_args[0] = in->window_handle;
    out->imported_args[1] = 0x3b21;
    out->imported_args[2] = 0x6dace0;
    out->imported_args[3] = 0xff;
    out->text_events = 1;
    out->text_args[0] = 0x6dace0;
    out->text_args[1] = 1;
    out->text_args[2] = 0;
    out->redraw_events = 1;
    out->display_events = 1;
    out->display_args[0] = 0x37;
    out->display_args[1] = 0;
    out->display_args[2] = 0xfc;
    out->display_args[3] = 0;
    out->display_args[4] = 0x645d00;
    out->display_args[5] = 2;
    return 1;
}

int32_t gpm2_race_bit_blocked_screen_step(const gpm2_race_bit_blocked_screen_in_t *in,
                                          gpm2_race_bit_blocked_screen_out_t *out) {
    int32_t translated;
    if (in == 0 || in->clear_dword == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    *in->clear_dword = 0;
    out->initial_clears = 1;
    if (in->network_a != 0u && in->network_b != 0u) {
        out->network_forward_events = 1;
        out->network_forward_arg = in->network_word;
    }
    if (in->network_a != 0u) {
        if (in->refresh_byte != 0 || in->inactive_gate_dword == 0u) {
            out->network_close_events = 1;
            out->network_inactive_events = 1;
        } else {
            if (in->network_tail_byte == 0) {
                return -1;
            }
            *in->network_tail_byte = 1;
            out->network_alternate_events = 1;
            if (in->network_alternate != 0) {
                gpm2_race_network_alternate_out_t alternate_out;
                if (gpm2_race_network_alternate_screen_step(in->network_alternate,
                                                            &alternate_out) < 0) {
                    return -1;
                }
            }
        }
        return 1;
    }
    if (in->mode_byte == 5u && in->refresh_byte != 0) {
        out->presenter_events = 1;
        return 1;
    }
    translated = in->translate_result;
    if ((in->flags_word & 8u) == 0u &&
        (in->mode_byte == 4u || in->mode_byte == 5u) &&
        in->refresh_byte == 0) {
        out->translate_calls++;
        if (translated == 0) {
            if (in->display_word == 0) {
                return -1;
            }
            *in->display_word = (int16_t)in->display_value;
            out->display_copy_events = 1;
            out->display_helper_events = 1;
            out->display_zero_events = 1;
            return 1;
        }
    }
    out->translate_calls++;
    if (translated == 0 || in->refresh_byte != 0) {
        out->network_inactive_events++;
        return 1;
    }
    if (in->final_byte_a == 0 || in->final_byte_b == 0 ||
        in->selector_dword == 0) {
        return -1;
    }
    *in->final_byte_a = 1;
    *in->final_byte_b = 0;
    *in->selector_dword = (uint32_t)translated;
    out->final_message_events = 1;
    out->final_message_args[0] = translated;
    out->final_message_args[1] = 0;
    out->final_message_args[2] = 1;
    return 1;
}

int32_t gpm2_callback_scheduler_step(uint32_t callback,
                                     uint32_t post_flag,
                                     const gpm2_callback_scheduler_in_t *in,
                                     gpm2_callback_scheduler_out_t *out) {
    int32_t query_result;
    if (in == 0 || in->query == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    out->pre_events = 1;
    {
        gpm2_callback_query_out_t query_out;
        query_result = gpm2_callback_query(in->query, &query_out);
        if (query_result < 0) {
            return -1;
        }
    }
    out->query_events = 1;
    out->query_result = query_result;
    if (query_result != 0) {
        out->deferred_events = 1;
        out->deferred_callback = callback;
    } else {
        out->direct_events = 1;
        out->direct_callback = callback;
    }
    if (post_flag != 0u) {
        out->post_events = 1;
    }
    return 1;
}

int32_t gpm2_race_player_message_prepare(int32_t player_index,
                                         int32_t second_arg,
                                         int32_t third_arg,
                                         const gpm2_race_player_message_prepare_in_t *in,
                                         gpm2_race_player_message_prepare_out_t *out) {
    int32_t selected;
    int32_t record_offset;
    if (in == 0 || in->cars_flat == 0 || in->team_records == 0 ||
        in->player_dword == 0 || in->group_dword == 0 ||
        in->display_dword == 0 || in->mirror_player_dword == 0 ||
        in->mirror_second_dword == 0 || in->mirror_third_dword == 0 ||
        in->team_byte_dword == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    *in->player_dword = (uint32_t)player_index;
    out->group_queries = 1;
    out->group_query_args[0] = player_index;
    out->group_query_args[1] = second_arg;
    *in->group_dword = (uint32_t)in->group_result;
    out->display_selects = 1;
    out->display_select_args[0] = second_arg;
    out->display_select_args[1] = player_index;
    selected = gpm2_race_select_display_car(second_arg, player_index,
                                            in->cars_flat, in->current_car);
    out->selected_display = selected;
    *in->display_dword = (uint32_t)selected;
    out->activation_events = 1;
    out->activation_arg = selected;
    *in->mirror_player_dword = (uint32_t)player_index;
    *in->mirror_second_dword = (uint32_t)second_arg;
    *in->mirror_third_dword = (uint32_t)third_arg;
    if (selected < 0) {
        return -1;
    }
    record_offset = selected * 1542;
    *in->team_byte_dword = in->team_records[record_offset + 0x511];
    return 1;
}

int32_t gpm2_race_player_message_step(int32_t player_index,
                                      int32_t second_arg,
                                      int32_t third_arg,
                                      const gpm2_race_player_message_step_in_t *in,
                                      gpm2_race_player_message_step_out_t *out) {
    int16_t flags;
    if (in == 0 || in->control_dword_a == 0 || in->control_dword_b == 0 ||
        in->control_byte == 0 || in->flag_table == 0 || out == 0 ||
        player_index < 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    if (in->screen_word == 0 && in->mode_word == 0) {
        out->inactive_skips = 1;
        return 1;
    }
    *in->control_dword_a = 0;
    *in->control_dword_b = 0;
    *in->control_byte = 0;
    out->control_writes = 3;
    flags = race_record_read_s16(in->flag_table, player_index * 87);
    out->flag_reads = 1;
    if ((flags & 1) != 0) {
        out->bit_blocked_events = 1;
        if (in->bit_blocked_screen != 0) {
            gpm2_race_bit_blocked_screen_out_t screen_out;
            if (gpm2_race_bit_blocked_screen_step(in->bit_blocked_screen,
                                                  &screen_out) < 0) {
                return -1;
            }
        }
        return 1;
    }
    out->forward_events = 1;
    out->forward_args[0] = player_index;
    out->forward_args[1] = second_arg;
    out->forward_args[2] = third_arg;
    if (in->prepare != 0) {
        gpm2_race_player_message_prepare_out_t prepare_out;
        if (gpm2_race_player_message_prepare(player_index, second_arg,
                                              third_arg, in->prepare,
                                              &prepare_out) < 0) {
            return -1;
        }
    }
    out->callback_queries = 1;
    {
        int32_t query_result = in->callback_query_result;
        if (in->callback_query != 0) {
            gpm2_callback_query_out_t query_out;
            query_result = gpm2_callback_query(in->callback_query, &query_out);
            if (query_result < 0) {
                return -1;
            }
        }
        if (query_result != 0) {
            out->indirect_dispatches = 1;
            if (in->callback_query != 0) {
                gpm2_callback_scheduler_in_t scheduler_in;
                gpm2_callback_scheduler_out_t scheduler_out;
                memset(&scheduler_in, 0, sizeof(scheduler_in));
                scheduler_in.query = in->callback_query;
                if (gpm2_callback_scheduler_step(0x513690, 0,
                                                 &scheduler_in,
                                                 &scheduler_out) < 0) {
                    return -1;
                }
                out->callback_queries += scheduler_out.query_events;
            }
        } else {
            out->direct_dispatches = 1;
        }
    }
    return 1;
}

int32_t gpm2_race_inactive_screen_step(const gpm2_race_inactive_screen_in_t *in,
                                       gpm2_race_inactive_screen_out_t *out) {
    int32_t selected;
    if (in == 0 || in->cars_flat == 0 || in->display_car_word == 0 ||
        in->group_word == 0 || in->selector_word == 0 ||
        in->copied_dword == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    selected = gpm2_race_select_display_car((int32_t)in->group_value,
                                            (int32_t)in->selector_value,
                                            in->cars_flat, in->current_car);
    out->display_selects = 1;
    out->selected_car = selected;
    *in->display_car_word = (int16_t)selected;
    *in->group_word = (int16_t)in->group_value;
    *in->selector_word = (int16_t)in->selector_value;
    *in->copied_dword = in->copied_value;
    out->first_helper_events = 1;
    out->second_helper_events = 1;
    if (in->mode_word != 0) {
        out->mode_nonzero_events = 1;
    } else {
        out->mode_zero_events = 1;
    }
    if ((int8_t)in->refresh_byte != 0) {
        out->final_helper_events = 1;
    }
    return 1;
}

int32_t gpm2_race_frame_presenter_step(const gpm2_race_frame_presenter_in_t *in,
                                       gpm2_race_frame_presenter_out_t *out) {
    int32_t screen_count;
    if (in == 0 || in->screen_count_byte == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    screen_count = gpm2_race_frame_screen_count(in->screen_count_byte);
    out->screen_gate_reads++;
    if (screen_count == 0) {
        if (in->inactive_screen != 0) {
            gpm2_race_inactive_screen_out_t inactive_out;
            if (gpm2_race_inactive_screen_step(in->inactive_screen,
                                               &inactive_out) < 0) {
                return -1;
            }
        }
        out->inactive_events++;
        return 1;
    }
    if (in->slot_player_bytes == 0 || in->team_records == 0) {
        return -1;
    }
    {
        int32_t slot_index = in->slot_player_bytes[0];
        int32_t record_offset = slot_index * 1542;
        int32_t player_index = race_record_read_s16(in->team_records,
                                                    record_offset + 0x24);
        out->player_message_events++;
        out->player_message_args[0] = player_index;
        out->player_message_args[1] = in->team_records[record_offset + 0x26];
        out->player_message_args[2] = 1;
        if (in->player_message != 0) {
            gpm2_race_player_message_step_out_t message_out;
            if (gpm2_race_player_message_step(player_index,
                                               in->team_records[record_offset + 0x26],
                                               1,
                                               in->player_message,
                                               &message_out) < 0) {
                return -1;
            }
        }
    }
    {
        gpm2_race_screen_slot_remove_out_t removal;
        if (gpm2_race_screen_slot_remove(0, (uint8_t *)in->screen_count_byte,
                                         (uint8_t *)in->slot_player_bytes,
                                         &removal) < 0) {
            return -1;
        }
        out->presenter_reset_events++;
    }
    return 1;
}

int32_t gpm2_race_frame_tail_step(const gpm2_race_frame_tail_in_t *in,
                                  gpm2_race_frame_tail_out_t *out) {
    int32_t screen_count;
    if (in == 0 || in->screen_count_byte == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    screen_count = gpm2_race_frame_screen_count(in->screen_count_byte);
    out->screen_gate_reads++;
    if (screen_count > 0) {
        if (in->word_66d40a != 0 || in->word_67d9d6 != 0) {
            gpm2_race_shutdown_flags_out_t shutdown_out;
            if (in->shutdown_flags == 0 ||
                gpm2_race_shutdown_flag_step(in->shutdown_flags, &shutdown_out) < 0) {
                return -1;
            }
            out->shutdown_flag_steps++;
            out->shutdown_close_events += shutdown_out.close_events;
            out->shutdown_rebind_events += shutdown_out.rebind_events;
            if (in->network_a == 0u) {
                gpm2_race_frame_presenter_in_t presenter_in;
                gpm2_race_frame_presenter_out_t presenter_out;
                memset(&presenter_in, 0, sizeof(presenter_in));
                presenter_in.screen_count_byte = in->screen_count_byte;
                presenter_in.slot_player_bytes = in->slot_player_bytes;
                presenter_in.team_records = in->team_records;
                presenter_in.inactive_screen = in->inactive_screen;
                presenter_in.player_message = in->player_message;
                if (gpm2_race_frame_presenter_step(&presenter_in, &presenter_out) < 0) {
                    return -1;
                }
                out->presenter_events++;
                return 1;
            }
            if (in->slot_player_bytes == 0 || in->team_records == 0) {
                return -1;
            }
            screen_count = gpm2_race_frame_screen_count(in->screen_count_byte);
            out->screen_gate_reads++;
            if (screen_count > 0) {
                int32_t slot_index = in->slot_player_bytes[0];
                int32_t record_offset = slot_index * 1542;
                int32_t player_index = race_record_read_s16(in->team_records,
                                                            record_offset + 0x24);
                out->network_player_scans++;
                out->checked_player_index = player_index;
                if (player_index >= 0 && player_index < 4) {
                    gpm2_race_player_disconnect_out_t disconnect;
                    if (gpm2_race_player_disconnect_step(player_index, in->network_a,
                                                         &disconnect) < 0) {
                        return -1;
                    }
                    out->player_disconnect_events += disconnect.network_events;
                    out->player_message_events++;
                    out->player_message_args[0] = player_index;
                    out->player_message_args[1] = in->team_records[record_offset + 0x26];
                    out->player_message_args[2] = 1;
                    out->marked_slot_index = slot_index;
                }
            }
        }
        return 1;
    }
    out->inactive_gate_reads++;
    {
        int32_t inactive_gate = in->inactive_gate_result;
        if (in->inactive_gate_dword != 0) {
            inactive_gate = gpm2_race_inactive_screen_gate(in->inactive_gate_dword);
        }
        if (inactive_gate > 0) {
        out->inactive_primary_events++;
        } else {
            out->inactive_fallback_events++;
        }
    }
    if (in->word_66d40a != 0) {
        out->final_ui_lookup_result = in->ui_records != 0 ?
            gpm2_race_ui_record_lookup(1, in->ui_records) : -1;
        out->final_ui_events += 3;
        if (in->final_ui != 0) {
            gpm2_race_ui_final_out_t final_out;
            if (gpm2_race_ui_final_step(0, in->word_645d00,
                                        in->final_ui, &final_out) < 0) {
                return -1;
            }
        }
    } else if (in->word_67d9d6 == 0) {
        gpm2_race_interactive_shutdown_out_t interactive;
        if (in->word_66e508 == 0 ||
            gpm2_race_interactive_shutdown_step(in->word_66e508, &interactive) < 0) {
            return -1;
        }
        out->interactive_shutdown_steps++;
        out->interactive_close_events += interactive.close_events;
        out->interactive_menu_events += interactive.menu_events;
    }
    return 1;
}

int32_t gpm2_race_retirement_severity(int32_t driver_byte_0x12, int32_t car_check_result,
                                      uint8_t session_mode, uint8_t player_team,
                                      gpm2_rng_t *rng, int32_t *severity_a_out,
                                      int32_t *severity_b_out, int32_t *catastrophic_out) {
    int32_t threshold = 10 - driver_byte_0x12 * 2;
    int32_t a;
    int32_t b;
    *catastrophic_out = 0;
    if ((gpm2_msvc_rand(rng) * 300) / 0x7fff >= threshold) {
        return 0;
    }
    if (car_check_result != 1) {
        return 0;
    }
    if (session_mode != 5u) {
        return 0;
    }
    a = (gpm2_msvc_rand(rng) * 7) / 0x7fff + 1;
    b = (gpm2_msvc_rand(rng) * a) / 0x7fff + (gpm2_msvc_rand(rng) * a) / 0x7fff + 2;
    if ((gpm2_msvc_rand(rng) * 100) / 0x7fff == 1 && player_team == 1u) {
        a = 100;
        b = 100;
        *catastrophic_out = 1;
    }
    *severity_a_out = a;
    *severity_b_out = b;
    return 1;
}

/* Wave 11: race movement integration arithmetic. All track-table contents
   are inputs; what is reconstructed here is the indexing and advancement
   arithmetic recovered from oracle bytes. */

int32_t gpm2_race_movement_speed_delta(int32_t pace) {
    int32_t product = (int32_t)((uint32_t)pace * 0x6e0u);
    return product / 36000;
}

int32_t gpm2_race_movement_dead_scale(int32_t pace) {
    int32_t product = (int32_t)((uint32_t)pace * 0x6e0u);
    return product / 3600000;
}

int16_t gpm2_race_movement_accumulate(int32_t pace, int16_t accum) {
    int32_t sum = (int32_t)accum + gpm2_race_movement_speed_delta(pace);
    int16_t stored = (int16_t)sum;
    if (stored < 0) {
        stored = 0;
    }
    return stored;
}

uint32_t gpm2_race_track_row_offset(int32_t pos) {
    return ((uint32_t)pos & 0xfffffffeu) * 7u;
}

void gpm2_race_movement_step(const gpm2_race_movement_step_in_t *in,
                             gpm2_race_movement_step_out_t *out) {
    int16_t pos = in->pos;
    memset(out, 0, sizeof(*out));
    out->accum = (int16_t)(in->accum - in->threshold);
    pos = (int16_t)(pos + 2);
    if (pos == in->sector1) {
        out->sector_crossed = 1;
    } else if (pos == in->sector2) {
        out->sector_crossed = 2;
    }
    out->speed_class = in->speed_old;
    out->braking = 0;
    if (pos < in->track_len) {
        out->speed_class = in->speed_new;
        if (in->speed_new < in->speed_old) {
            out->braking = 1;
        } else {
            out->braking = 0;
            if (in->lap_phase > 0) {
                out->aggression_byte_valid = 1;
                out->aggression_byte = (uint8_t)((4 - in->driver_byte_0xc) * 4);
            }
        }
    }
    if (pos >= in->track_len) {
        pos = (int16_t)(pos - in->track_len);
        pos = (int16_t)(pos + 2);
        out->lap_crossed = 1;
    }
    out->pos = pos;
}

int16_t gpm2_race_blocked_speed_clamp(int16_t accum, int16_t threshold) {
    if ((int32_t)threshold * 2 < (int32_t)accum) {
        int16_t v = (int16_t)(threshold - 0x1e);
        if (v < 0) {
            v = 0;
        }
        return v;
    }
    return accum;
}

void gpm2_race_collision_probe(int32_t heading, int32_t x, int32_t y,
                               int32_t *out_x, int32_t *out_y) {
    static const uint8_t class_of[16] = {
        0, 0, 1, 2, 2, 2, 3, 4, 4, 4, 5, 6, 6, 6, 7, 8
    };
    int32_t cls = (uint32_t)heading <= 0xfu ? class_of[heading] : -1;
    switch (cls) {
    case 0:
        y += 3;
        break;
    case 1:
        x -= 3;
        y += 3;
        break;
    case 2:
        x -= 3;
        break;
    case 3:
        x -= 3;
        y -= 3;
        break;
    case 4:
        y -= 3;
        break;
    case 5:
        y -= 3;
        x -= 3;
        break;
    case 6:
        x += 3;
        break;
    case 7:
        y += 3;
        x += 3;
        break;
    case 8:
        y += 3;
        break;
    default:
        break;
    }
    if (x < 0) {
        x = 0;
    }
    if (y < 0) {
        y = 0;
    }
    if (x > 0x27e) {
        x = 0x27e;
    }
    if (y > 0x1b7) {
        y = 0x1b7;
    }
    *out_x = x;
    *out_y = y;
}

int32_t gpm2_race_collision_skip_state(int16_t state) {
    return state == 0x0f || state == 0x87 || state == 0x82 || state == 0x8d ||
           state == 0x85 || state == 0x13 || state == 0x8e;
}

void gpm2_race_overtake_crash_resolution(int32_t driver_byte, gpm2_rng_t *rng,
                                         gpm2_race_overtake_crash_t *out) {
    int32_t roll;
    memset(out, 0, sizeof(*out));
    roll = (gpm2_msvc_rand(rng) * 250) / 0x7fff;
    if (roll >= 4 - driver_byte) {
        return;
    }
    out->crash = 1;
    out->incident_self = (gpm2_msvc_rand(rng) * 3) / 0x7fff + 10;
    if ((gpm2_msvc_rand(rng) * 3) / 0x7fff == 0) {
        out->both_crash = 1;
        out->incident_other = (gpm2_msvc_rand(rng) * 3) / 0x7fff + 10;
        out->incident_self_second = (gpm2_msvc_rand(rng) * 3) / 0x7fff + 10;
    }
}

int32_t gpm2_race_pit_decide(uint8_t *desire, int16_t *entry_pos,
                             int32_t driver_byte_0xd, int16_t track_len,
                             gpm2_rng_t *rng) {
    int32_t roll = (gpm2_msvc_rand(rng) * 100) / 0x7fff;
    if (roll >= (int32_t)(uint32_t)*desire) {
        return 0;
    }
    if (*desire >= 100u) {
        return 0;
    }
    if (driver_byte_0xd > (gpm2_msvc_rand(rng) * 6) / 0x7fff) {
        return 0;
    }
    *desire = 100;
    *entry_pos = (int16_t)((gpm2_msvc_rand(rng) * ((int32_t)track_len - 4)) / 0x7fff + 2);
    return 1;
}

uint8_t gpm2_race_pit_desire_clamp(uint8_t desire, int32_t driver_byte_0xf) {
    if ((int32_t)(uint32_t)desire < 4 - driver_byte_0xf) {
        return (uint8_t)(4 - driver_byte_0xf);
    }
    return desire;
}

uint16_t gpm2_race_pitlane_progress(int16_t counter, int32_t pitlane_len) {
    uint32_t product = (uint32_t)(int32_t)counter * (uint32_t)pitlane_len;
    return (uint16_t)(product / 0xbeu);
}

int32_t gpm2_race_pitstop_delay_roll(int32_t driver_byte_0xd, gpm2_rng_t *rng) {
    return (gpm2_msvc_rand(rng) * 100) / 0x7fff < 4 - driver_byte_0xd;
}

int16_t gpm2_race_pit_exit_scale(int16_t pos, int32_t track_scalar) {
    return (int16_t)(((int32_t)pos * 0xdc) / track_scalar);
}

int32_t gpm2_race_tile_offline(uint8_t tile) {
    return tile < 0x60u || tile > 0x75u;
}

int32_t gpm2_race_state80_exit(int32_t pos, int32_t lane, uint8_t tile_plus,
                               uint8_t tile_minus, uint8_t ticks) {
    if (lane < 5 || lane > 0x1c2) {
        return 1;
    }
    if (pos < 5 || pos > 0x276) {
        return 1;
    }
    if (tile_plus < 0x60u) {
        return 1;
    }
    if (tile_minus > 0x75u) {
        return 1;
    }
    if (ticks >= 0x14u) {
        return 1;
    }
    return 0;
}

int32_t gpm2_race_proximity_test(int32_t x1, int32_t y1, int32_t x2, int32_t y2,
                                 int32_t radius, int32_t *max_delta) {
    int32_t dx;
    int32_t dy;
    if (x2 < x1) {
        dx = x1 - x2;
    } else {
        dx = x2 - x1;
    }
    if (y1 > y2) {
        dy = y1 - y2;
    } else {
        dy = y2 - y1;
    }
    *max_delta = dx;
    if (dy > dx) {
        *max_delta = dy;
    }
    return radius >= dx && radius >= dy;
}

uint32_t gpm2_race_lateral_move(int32_t x, int32_t y, int32_t heading, int32_t delta) {
    static const uint8_t class_of[16] = {
        0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7
    };
    if ((uint32_t)heading <= 0xfu) {
        switch (class_of[heading]) {
        case 0:
            x -= delta;
            break;
        case 1:
            y -= delta;
            x -= delta;
            break;
        case 2:
            y -= delta;
            break;
        case 3:
            x += delta;
            y -= delta;
            break;
        case 4:
            x += delta;
            break;
        case 5:
            y += delta;
            x += delta;
            break;
        case 6:
            y += delta;
            break;
        default:
            x -= delta;
            y += delta;
            break;
        }
    }
    if (x < 3) {
        x = 3;
    }
    if (y < 3) {
        y = 3;
    }
    if (x >= 0x27d) {
        x = 0x27c;
    }
    if (y >= 0x1b8) {
        y = 0x1b7;
    }
    return (uint32_t)(uint16_t)x | ((uint32_t)(uint16_t)y << 16);
}

static int32_t gpm2_track_pixel_scan_offset(const gpm2_track_geometry_row_t *rows,
                                            int32_t count, int32_t x, int32_t y,
                                            int32_t lo, int32_t hi) {
    int32_t row;
    int32_t dx;
    int32_t dy;
    for (row = 0; row < count; row++) {
        for (dx = lo; dx < hi; dx++) {
            for (dy = lo; dy < hi; dy++) {
                if ((int32_t)rows[row].x == x + dx &&
                    (int32_t)rows[row].y == y + dy) {
                    return row;
                }
            }
        }
    }
    return -1;
}

int32_t gpm2_track_position_from_pixel(const gpm2_track_geometry_row_t *rows,
                                       int32_t count, int32_t x, int32_t y) {
    int32_t row;
    int32_t found;
    for (row = 0; row < count; row++) {
        if ((int32_t)rows[row].x == x && (int32_t)rows[row].y == y) {
            return row;
        }
    }
    found = gpm2_track_pixel_scan_offset(rows, count, x, y, -1, 2);
    if (found >= 0) {
        return found;
    }
    found = gpm2_track_pixel_scan_offset(rows, count, x, y, -4, 6);
    if (found >= 0) {
        return found;
    }
    return gpm2_track_pixel_scan_offset(rows, count, x, y, -14, 16);
}

void gpm2_race_collision_test_candidate(const gpm2_race_collision_candidate_in_t *in,
                                        gpm2_rng_t *rng,
                                        gpm2_race_collision_candidate_out_t *out) {
    memset(out, 0, sizeof(*out));
    if (in->other_participation >= 8u ||
        gpm2_race_collision_skip_state(in->other_state) ||
        in->other_index == in->self_index ||
        in->other_byte_0x18 != 0u) {
        return;
    }
    out->eligible = 1;
    out->proximity_hit = gpm2_race_proximity_test(in->other_x, in->other_y,
                                                  in->target_x, in->target_y,
                                                  9, &out->max_delta);
    if (out->proximity_hit != 1) {
        return;
    }
    if (in->other_pos > in->self_pos) {
        out->gap = (int32_t)in->other_pos - (int32_t)in->self_pos;
    } else {
        out->gap = (int32_t)in->self_pos - (int32_t)in->other_pos;
    }
    out->gap_relevant = out->gap <= 0x1f4 || in->self_pos <= 0x32 || in->other_pos <= 0x32;
    if (!out->gap_relevant) {
        return;
    }
    if (in->session_mode != 5u && in->interaction_flag == 0) {
        out->scan_abort = 1;
        return;
    }
    if (in->session_mode == 5u && in->other_order < in->self_order) {
        out->collision = 1;
        out->collision_reason = GPM2_COLLISION_REASON_ORDER;
        return;
    }
    if (in->other_pos <= in->self_pos) {
        return;
    }
    out->avoidance_roll = (gpm2_msvc_rand(rng) * 0x39) / 0x7fff;
    out->avoidance_roll_valid = 1;
    if (in->other_driver_byte_0x34 < out->avoidance_roll &&
        in->other_lap_byte >= 2u &&
        in->other_byte_0x16 != 2u &&
        out->gap > 0x10) {
        out->collision = 1;
        out->collision_reason = GPM2_COLLISION_REASON_AVOIDANCE;
    }
}

int16_t gpm2_race_collision_reposition_pos(int16_t self_pos, int16_t other_old_pos,
                                           int16_t track_len, int16_t wrap_scalar,
                                           int32_t *lap_complete) {
    int16_t pos = (int16_t)(self_pos + 0x12);
    *lap_complete = 0;
    if (pos < 0xc8 && (int32_t)track_len - 0x1f4 < (int32_t)other_old_pos) {
        *lap_complete = 1;
    }
    if ((int32_t)pos >= (int32_t)wrap_scalar * 2) {
        pos = (int16_t)((int32_t)pos - (int32_t)wrap_scalar * 2 + 2);
    }
    return pos;
}

void gpm2_race_evade_tile_offsets(int32_t x, int32_t y,
                                  int32_t *forward_index, int32_t *rear_index) {
    *forward_index = (y * 5 + 0xf) * 0x80 + x + 3;
    *rear_index = (y * 5 - 0xf) * 0x80 + x - 3;
}

int32_t gpm2_race_collision_evade_choice(int32_t x, int32_t y, int32_t heading,
                                         uint8_t plus_forward, uint8_t plus_rear,
                                         uint8_t minus_forward, uint8_t minus_rear,
                                         uint32_t *packed_xy, int32_t *chosen_delta) {
    uint32_t plus_xy = gpm2_race_lateral_move(x, y, heading, 7);
    uint32_t minus_xy = gpm2_race_lateral_move(x, y, heading, -7);
    int32_t plus_valid = !gpm2_race_tile_offline(plus_forward) &&
                         !gpm2_race_tile_offline(plus_rear);
    int32_t minus_valid = !gpm2_race_tile_offline(minus_forward) &&
                          !gpm2_race_tile_offline(minus_rear);
    if (plus_valid) {
        *packed_xy = plus_xy;
        *chosen_delta = 7;
        return 1;
    }
    if (minus_valid) {
        *packed_xy = minus_xy;
        *chosen_delta = -7;
        return 1;
    }
    *packed_xy = plus_xy;
    *chosen_delta = 0;
    return 0;
}

void gpm2_race_lap_clock_step(int16_t *hour, int16_t *minute, int16_t *second,
                              int16_t *fraction, int16_t *state,
                              uint8_t *lap_counter, uint8_t session_mode,
                              gpm2_race_lap_clock_out_t *out) {
    memset(out, 0, sizeof(*out));
    *fraction = (int16_t)((int32_t)*fraction / 100);
    *fraction = (int16_t)(*fraction + 1);
    if (*fraction < 10) {
        if (*fraction == 5) {
            out->half_second = 1;
        }
        return;
    }
    out->fraction_rolled = 1;
    *fraction = 0;
    if (*state == 0x8f) {
        if (!(*fraction < 2 && *second == 0)) {
            *state = 0x82;
            out->retire_reason = GPM2_LAP_CLOCK_RETIRE_STATE8F;
            return;
        }
    }
    *second = (int16_t)(*second + 1);
    if (*second < 0x3c) {
        return;
    }
    out->second_rolled = 1;
    *second = 0;
    *minute = (int16_t)(*minute + 1);
    if (*minute >= 0x3c) {
        out->minute_rolled = 1;
        *minute = 0;
        *hour = (int16_t)(*hour + 1);
    }
    if (*minute > 0 && *lap_counter == 0u && session_mode == 5u) {
        *lap_counter = 1u;
        *state = 0x82;
        out->retire_reason = GPM2_LAP_CLOCK_RETIRE_MODE5_FIRST_LAP;
        return;
    }
    if (*minute > 4) {
        *state = 0x82;
        out->retire_reason = GPM2_LAP_CLOCK_RETIRE_SLOW;
    }
}

void gpm2_race_session_timer_jitter_step(int16_t *lap_fraction,
                                         int16_t *accum_hour,
                                         int16_t *accum_minute,
                                         int16_t *accum_second,
                                         int16_t *accum_fraction,
                                         gpm2_rng_t *rng,
                                         gpm2_race_session_timer_out_t *out) {
    int32_t jitter;
    int32_t accum_tenths;
    memset(out, 0, sizeof(*out));
    if (*lap_fraction == 5) {
        out->half_second = 1;
    }
    jitter = (gpm2_msvc_rand(rng) * 0x5a) / 0x7fff;
    out->jitter = jitter;
    *lap_fraction = (int16_t)((int32_t)*lap_fraction * 100 + jitter);

    accum_tenths = (int32_t)*accum_fraction / 100;
    accum_tenths++;
    if (accum_tenths >= 10) {
        accum_tenths = 0;
        out->accum_fraction_rolled = 1;
        *accum_second = (int16_t)(*accum_second + 1);
        if (*accum_second >= 0x3c) {
            *accum_second = 0;
            out->accum_second_rolled = 1;
            *accum_minute = (int16_t)(*accum_minute + 1);
            if (*accum_minute >= 0x3c) {
                *accum_minute = 0;
                out->accum_minute_rolled = 1;
                *accum_hour = (int16_t)(*accum_hour + 1);
                if (*accum_hour >= 2) {
                    out->session_time_up = 1;
                }
            }
        }
    }
    *accum_fraction = (int16_t)(accum_tenths * 100 + jitter);
}

static int16_t race_record_read_s16(const uint8_t *record, int32_t offset) {
    return (int16_t)((uint16_t)record[offset] | ((uint16_t)record[offset + 1] << 8));
}

static uint32_t race_record_read_u32(const uint8_t *record, int32_t offset) {
    return (uint32_t)record[offset] |
           ((uint32_t)record[offset + 1] << 8) |
           ((uint32_t)record[offset + 2] << 16) |
           ((uint32_t)record[offset + 3] << 24);
}

static void race_record_write_s16(uint8_t *record, int32_t offset, int16_t value) {
    record[offset] = (uint8_t)((uint16_t)value & 0xffu);
    record[offset + 1] = (uint8_t)(((uint16_t)value >> 8) & 0xffu);
}

static void race_record_write_u32(uint8_t *record, int32_t offset, uint32_t value) {
    record[offset] = (uint8_t)(value & 0xffu);
    record[offset + 1] = (uint8_t)((value >> 8) & 0xffu);
    record[offset + 2] = (uint8_t)((value >> 16) & 0xffu);
    record[offset + 3] = (uint8_t)((value >> 24) & 0xffu);
}

static uint32_t race_u32_bits(int32_t value) {
    uint32_t result;
    memcpy(&result, &value, sizeof(result));
    return result;
}

static int32_t race_s32_bits(uint32_t value) {
    int32_t result;
    memcpy(&result, &value, sizeof(result));
    return result;
}

static int32_t race_add32(int32_t first, int32_t second) {
    return race_s32_bits(race_u32_bits(first) + race_u32_bits(second));
}

static int32_t race_sub32(int32_t first, int32_t second) {
    return race_s32_bits(race_u32_bits(first) - race_u32_bits(second));
}

static int32_t race_mul32(int32_t first, int32_t second) {
    return race_s32_bits(race_u32_bits(first) * race_u32_bits(second));
}

static int32_t race_sar32(int32_t value, int32_t shift) {
    int64_t wide = value;
    int64_t divisor = (int64_t)1 << shift;
    if (wide >= 0) {
        return (int32_t)(wide >> shift);
    }
    return (int32_t)((wide - (divisor - 1)) / divisor);
}

static int32_t race_record_read_s32(const uint8_t *record, int32_t offset) {
    uint32_t value = (uint32_t)record[offset] |
                     ((uint32_t)record[offset + 1] << 8) |
                     ((uint32_t)record[offset + 2] << 16) |
                     ((uint32_t)record[offset + 3] << 24);
    return race_s32_bits(value);
}

static void race_record_write_s32(uint8_t *record, int32_t offset, int32_t value) {
    uint32_t bits = race_u32_bits(value);
    record[offset] = (uint8_t)(bits & 0xffu);
    record[offset + 1] = (uint8_t)((bits >> 8) & 0xffu);
    record[offset + 2] = (uint8_t)((bits >> 16) & 0xffu);
    record[offset + 3] = (uint8_t)((bits >> 24) & 0xffu);
}

static int32_t race_speed_curve_start(const uint8_t *car, int32_t index) {
    return race_record_read_s32(car, 0x53c + index * 8);
}

static int32_t race_speed_curve_end(const uint8_t *car, int32_t index) {
    return race_record_read_s32(car, 0x540 + index * 8);
}

static int32_t race_speed_interpolate(const uint8_t *car, int32_t index, int32_t accumulator) {
    int32_t start = race_speed_curve_start(car, index);
    int32_t span = race_sub32(race_speed_curve_end(car, index), start);
    int32_t product = race_mul32(span, accumulator);
    uint32_t quotient = race_u32_bits(product) / 0x3e80u;
    return race_add32(start, race_s32_bits(quotient));
}

static int32_t race_speed_rescale(const uint8_t *car, int32_t index, int32_t value) {
    int32_t start = race_speed_curve_start(car, index);
    int32_t span = race_sub32(race_speed_curve_end(car, index), start);
    int32_t product = race_mul32(race_sub32(value, start), 0x3e80);
    return product / span;
}

int32_t gpm2_race_driver_speed_step(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                    int32_t car_index,
                                    const gpm2_race_driver_speed_in_t *in,
                                    gpm2_race_driver_speed_out_t *out) {
    uint8_t *car;
    const uint8_t *setup_record;
    int32_t setup_offset;
    int32_t team_index;
    int32_t position;
    int32_t speed_limit;
    int32_t accumulator;
    int32_t pace;
    int32_t selector = 0;
    int32_t curve_index;
    int32_t interpolation;
    int32_t start;

    if (cars == 0 || in == 0 || in->setup_records == 0 || in->team_records == 0 ||
        in->track_rows == 0 || out == 0 || car_index < 0 || car_index >= GPM2_RACE_CAR_COUNT) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    car = cars[car_index];
    team_index = race_record_read_s16(car, 0x24);
    setup_offset = (int32_t)car[0x26] * 144 + team_index * 432;
    setup_record = in->setup_records + setup_offset;
    out->setup_record_offset = setup_offset;

    position = race_record_read_s16(car, 0x04);
    speed_limit = race_record_read_s16(in->track_rows, (position & -2) * 7 + 8);
    out->position_speed_limit = speed_limit;
    if (race_record_read_s16(car, 0x7a) == 1) {
        speed_limit = race_sub32(speed_limit, race_record_read_s16(car, 0x5a2));
    }

    accumulator = race_record_read_s32(car, 0x536);
    out->accumulator_initial = accumulator;
    if (in->session_kind == 5u && race_record_read_s16(car, 0x1a) <= 1 &&
        position < race_sar32(in->track_length, 1)) {
        int32_t ordering_index = gpm2_race_order0_active_car((const uint8_t *)cars, 0, in->session_kind);
        int32_t boost = race_mul32(race_record_read_s16(cars[ordering_index], 0x53a), 4);
        accumulator = race_add32(accumulator, boost);
        speed_limit = race_record_read_s16(in->track_rows, 8);
        out->ordering_scan_calls = 1;
        out->ordering_scan_result = ordering_index;
        out->ordering_boost = boost;
    }
    out->active_speed_limit = speed_limit;

    pace = race_record_read_s16(car, 0x53a);
    accumulator = race_add32(accumulator, pace);
    out->accumulator_after_pace = accumulator;

    out->team_control = in->team_records[team_index * 0xe78 + 6];
    if (out->team_control == 1) {
        selector = race_record_read_s16(setup_record, 0x2a);
        out->setup_selector = selector;
        if (selector == 6) {
            accumulator = race_sub32(accumulator, race_sar32(pace, 2));
        } else if (selector == 5) {
            accumulator = race_sub32(accumulator, race_sar32(pace, 1));
        } else if (selector == 4) {
            accumulator = race_sub32(accumulator,
                                     race_add32(race_sar32(pace, 4), race_sar32(pace, 1)));
            if (in->flag_6ac4d1 == 0u) {
                accumulator = race_sub32(accumulator, race_sar32(pace, 2));
            }
        }
    }

    if (accumulator > 0x36b0) {
        if (car[0x534] < car[0x535]) {
            car[0x534] = (uint8_t)(car[0x534] + 1u);
            accumulator = 0x1f40;
            if (out->team_control == 1) {
                if (in->flag_6ac4d1 == 0u) {
                    if (selector == 5) {
                        accumulator = 0x7d0;
                    } else if (selector == 4) {
                        accumulator = 0x3e8;
                    }
                } else if (selector == 4) {
                    accumulator = 0xfa0;
                }
            }
        } else if (accumulator > 0x3e80) {
            accumulator = 0x3e80;
        }
    }

    curve_index = car[0x534];
    out->curve_index_initial = curve_index;
    interpolation = race_speed_interpolate(car, curve_index, accumulator);
    out->interpolation_initial = interpolation;
    if (interpolation > speed_limit) {
        start = race_speed_curve_start(car, curve_index);
        if (start < speed_limit) {
            if (interpolation > 0x2bc) {
                interpolation = race_sub32(interpolation, 0x2bc);
            }
            while (curve_index > 0 && race_speed_curve_start(car, curve_index) > interpolation) {
                curve_index--;
            }
            car[0x534] = (uint8_t)curve_index;
            accumulator = race_speed_rescale(car, curve_index, interpolation);
        } else {
            while (curve_index > 0 && race_speed_curve_start(car, curve_index) > speed_limit) {
                curve_index--;
            }
            car[0x534] = (uint8_t)curve_index;
            if (accumulator == 0) {
                accumulator = 1;
            } else {
                accumulator = race_speed_rescale(car, curve_index, speed_limit);
            }
            if (accumulator < 0x3e8) {
                accumulator = 0x3e8;
            }
        }
    }
    out->curve_index_final = curve_index;
    out->accumulator_final = accumulator;
    race_record_write_s32(car, 0x536, accumulator);

    interpolation = race_speed_interpolate(car, curve_index, accumulator);
    out->interpolation_final = interpolation;
    race_record_write_s16(car, 0x530, (int16_t)(uint16_t)race_u32_bits(interpolation));
    out->speed_word_writes = 1;
    return 1;
}

int32_t gpm2_race_collision_scan_probe(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                       int32_t car_count,
                                       int32_t self_index,
                                       int32_t x,
                                       int32_t y,
                                       int16_t *last_collision_index) {
    const uint8_t *self_car;
    int32_t scan_x;
    int32_t scan_y;
    int32_t scan_max_delta;
    int32_t i;
    int32_t state;

    if (self_index < 0 || self_index >= GPM2_RACE_CAR_COUNT) {
        return -1;
    }
    self_car = cars[self_index];
    state = race_record_read_s16(self_car, 0x06);
    if (state == 0x8c || state == 0x80) {
        return 0;
    }
    gpm2_race_collision_probe(race_record_read_s16(self_car, 0x0a), x, y, &scan_x, &scan_y);

    for (i = 0; i < car_count && i < GPM2_RACE_CAR_COUNT; i++) {
        const uint8_t *candidate = cars[i];
        if (candidate[0x514] >= 8u || i == self_index || candidate[0x18] != 0u ||
            gpm2_race_collision_skip_state(race_record_read_s16(candidate, 0x06))) {
            continue;
        }
        if (gpm2_race_proximity_test(race_record_read_s16(candidate, 0x00),
                                     race_record_read_s16(candidate, 0x02),
                                     scan_x, scan_y, 5, &scan_max_delta)) {
            if (last_collision_index != 0) {
                *last_collision_index = (int16_t)i;
            }
            return 1;
        }
    }
    return 0;
}


static int32_t race_track_row_index(const gpm2_track_t *track, int32_t position) {
    int32_t row_index;

    if (position < 0) {
        return -1;
    }
    row_index = (int32_t)((uint32_t)position & 0xfffffffeu) / 2;
    if (row_index < 0 || row_index >= track->trd_row_count || row_index >= GPM2_TRD_MAX_ROWS) {
        return -1;
    }
    return row_index;
}

static uint8_t race_collision_tile(const gpm2_race_collision_scan_in_t *scan, int32_t index) {
    if (scan->tilemap == 0 || index < 0 || index >= GPM2_RACE_TILEMAP_BYTES) {
        return 0;
    }
    return scan->tilemap[index];
}

static int32_t race_collision_rand_scaled(gpm2_rng_t *rng, int32_t scale) {
    return (gpm2_msvc_rand(rng) * scale) / 0x7fff;
}

int32_t gpm2_race_collision_scan_positions(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                           int32_t self_index,
                                           int32_t target_x,
                                           int32_t target_y,
                                           const gpm2_race_collision_scan_in_t *scan,
                                           gpm2_rng_t *rng,
                                           gpm2_race_collision_scan_out_t *out) {
    uint8_t *self_car;
    int32_t index;

    memset(out, 0, sizeof(*out));
    if (scan == 0 || rng == 0 || scan->driver_collision_bytes == 0 ||
        scan->zero_flags == 0 || scan->last_collision_index == 0 ||
        self_index < 0 || self_index >= scan->car_count || scan->car_count > GPM2_RACE_CAR_COUNT) {
        return -1;
    }
    self_car = cars[self_index];

    for (index = 0; index < scan->car_count; index++) {
        uint8_t *other = cars[index];
        gpm2_race_collision_candidate_in_t candidate;
        gpm2_race_collision_candidate_out_t candidate_out;
        int16_t driver_index = race_record_read_s16(other, 0x22);
        int32_t driver_byte = 0;
        int32_t needs_evade = 0;
        int16_t other_pos;

        out->scanned++;
        if (driver_index >= 0 && driver_index < scan->driver_count) {
            driver_byte = scan->driver_collision_bytes[driver_index];
        }
        memset(&candidate, 0, sizeof(candidate));
        candidate.self_index = self_index;
        candidate.other_index = index;
        candidate.target_x = target_x;
        candidate.target_y = target_y;
        candidate.other_x = race_record_read_s16(other, 0x00);
        candidate.other_y = race_record_read_s16(other, 0x02);
        candidate.self_pos = race_record_read_s16(self_car, 0x04);
        candidate.other_pos = race_record_read_s16(other, 0x04);
        candidate.self_order = race_record_read_s16(self_car, 0x0c);
        candidate.other_order = race_record_read_s16(other, 0x0c);
        candidate.other_participation = other[0x514];
        candidate.other_state = race_record_read_s16(other, 0x06);
        candidate.other_byte_0x18 = other[0x18];
        candidate.other_lap_byte = other[0x21];
        candidate.other_byte_0x16 = other[0x16];
        candidate.other_driver_byte_0x34 = driver_byte;
        candidate.session_mode = scan->session_mode;
        candidate.interaction_flag = scan->interaction_flag;
        gpm2_race_collision_test_candidate(&candidate, rng, &candidate_out);
        if (candidate_out.avoidance_roll_valid) {
            out->avoidance_rolls++;
        }

        if (!candidate_out.eligible || !candidate_out.proximity_hit) {
            continue;
        }
        out->proximity_hits++;
        if (!candidate_out.gap_relevant) {
            continue;
        }
        if (candidate_out.scan_abort) {
            out->scan_abort = 1;
            out->scan_abort_index = index;
            return 0;
        }
        if (candidate_out.collision) {
            *scan->last_collision_index = (int16_t)index;
            out->collision_index = index;
            out->collision_reason = candidate_out.collision_reason;
            return 1;
        }
        if (candidate.other_pos <= candidate.self_pos) {
            continue;
        }

        out->contact_evaluations++;
        if (scan->interaction_flag != 0) {
            int32_t lap_completion_due;
            int16_t new_pos;
            int32_t row_index;
            int16_t marker;

            if (scan->track == 0) {
                return -1;
            }
            other_pos = race_record_read_s16(other, 0x04);
            new_pos = gpm2_race_collision_reposition_pos(candidate.self_pos, other_pos,
                                                         scan->track_length, scan->wrap_scalar,
                                                         &lap_completion_due);
            race_record_write_s16(other, 0x04, new_pos);
            out->repositioned++;
            if (lap_completion_due) {
                out->lap_completion_events++;
                if (scan->lap_completion_hook != 0) {
                    scan->lap_completion_hook(index, scan->lap_completion_user);
                }
            }
            row_index = race_track_row_index(scan->track, new_pos);
            if (row_index < 0) {
                return -1;
            }
            race_record_write_s16(other, 0x00, scan->track->trd_rows[row_index].x);
            race_record_write_s16(other, 0x02, scan->track->trd_rows[row_index].y);
            marker = race_record_read_s16(other, 0x6c);
            if (marker == 0x72 || marker == 0x71 || marker == 1000) {
                needs_evade = 1;
            }
        }

        if (!needs_evade) {
            if (scan->session_mode == 5u) {
                int32_t roll = race_collision_rand_scaled(rng, 0x33);
                out->contact_commentary_rolls++;
                if (roll == 0 && self_car[0x21] > 10u &&
                    scan->zero_flags[self_index] == 0 && scan->zero_flags[index] == 0) {
                    out->contact_commentary_events++;
                }
            }
            continue;
        }

        {
            int32_t x = race_record_read_s16(other, 0x00);
            int32_t y = race_record_read_s16(other, 0x02);
            int32_t heading = race_record_read_s16(other, 0x0a);
            uint32_t plus_xy = gpm2_race_lateral_move(x, y, heading, 7);
            uint32_t minus_xy = gpm2_race_lateral_move(x, y, heading, -7);
            int16_t plus_x = (int16_t)(plus_xy & 0xffffu);
            int16_t plus_y = (int16_t)((plus_xy >> 16) & 0xffffu);
            int16_t minus_x = (int16_t)(minus_xy & 0xffffu);
            int16_t minus_y = (int16_t)((minus_xy >> 16) & 0xffffu);
            int32_t plus_forward;
            int32_t plus_rear;
            int32_t minus_forward;
            int32_t minus_rear;
            uint32_t packed_xy;
            int32_t chosen_delta;
            int32_t usable;

            gpm2_race_evade_tile_offsets(plus_x, plus_y, &plus_forward, &plus_rear);
            gpm2_race_evade_tile_offsets(minus_x, minus_y, &minus_forward, &minus_rear);
            usable = gpm2_race_collision_evade_choice(x, y, heading,
                                                      race_collision_tile(scan, plus_forward),
                                                      race_collision_tile(scan, plus_rear),
                                                      race_collision_tile(scan, minus_forward),
                                                      race_collision_tile(scan, minus_rear),
                                                      &packed_xy, &chosen_delta);
            (void)chosen_delta;
            if (!usable) {
                *scan->last_collision_index = (int16_t)index;
                out->collision_index = index;
                out->collision_reason = GPM2_COLLISION_REASON_NO_EVASION;
                return 1;
            }
            if (other[0x16] == 1u) {
                int32_t damage_roll;

                *scan->last_collision_index = (int16_t)index;
                out->collision_index = index;
                out->collision_reason = GPM2_COLLISION_REASON_INCIDENT;
                damage_roll = race_collision_rand_scaled(rng, 100);
                out->incident_rolls++;
                if (damage_roll == 0) {
                    race_record_write_s16(other, 0x78, 3);
                    out->damage_events++;
                }
                return 1;
            }

            race_record_write_s16(other, 0x00, (int16_t)(packed_xy & 0xffffu));
            race_record_write_s16(other, 0x02, (int16_t)((packed_xy >> 16) & 0xffffu));
            race_record_write_s16(other, 0x6c, 0x73);
            if (other[0x534] != 0) {
                other[0x534]--;
            }
            out->evasions++;

            {
                int16_t message_index = *scan->last_collision_index;
                if (message_index >= 0 && message_index < scan->car_count) {
                    uint8_t *message_car = cars[message_index];
                    if (race_record_read_s16(message_car, 0x0c) > 5 &&
                        scan->zero_flags[message_index] == 0) {
                        int32_t roll = race_collision_rand_scaled(rng, 0x1f);
                        int16_t message_state;
                        out->post_evasion_rolls++;
                        message_state = race_record_read_s16(message_car, 0x06);
                        if (roll == 0 && message_state != 0x84 && message_state != 0x85 &&
                            message_car[0x21] > 10u) {
                            out->post_evasion_events++;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

int32_t gpm2_race_movement_position_step_on_track(uint8_t *car,
                                                  const gpm2_track_t *track,
                                                  int16_t threshold,
                                                  int32_t driver_byte_0xc,
                                                  gpm2_race_movement_step_out_t *out) {
    int16_t pos = race_record_read_s16(car, 0x04);
    int16_t accum = race_record_read_s16(car, 0x0e);
    int16_t advanced_pos = (int16_t)(pos + 2);
    int16_t wrapped_pos = advanced_pos;
    int32_t old_row;
    int32_t advanced_row = -1;
    int32_t heading_row;
    gpm2_race_movement_step_in_t in;

    if (accum < threshold) {
        return 0;
    }
    if (advanced_pos >= track->track_length) {
        wrapped_pos = (int16_t)(advanced_pos - track->track_length + 2);
    }
    old_row = race_track_row_index(track, pos);
    if (advanced_pos < track->track_length) {
        advanced_row = race_track_row_index(track, advanced_pos);
    }
    heading_row = race_track_row_index(track, wrapped_pos);
    if (old_row < 0 || heading_row < 0 ||
        (advanced_pos < track->track_length && advanced_row < 0)) {
        return 0;
    }

    memset(&in, 0, sizeof(in));
    in.pos = pos;
    in.accum = accum;
    in.threshold = threshold;
    in.track_len = track->track_length;
    in.sector1 = (int16_t)track->sector1_position;
    in.sector2 = (int16_t)track->sector2_position;
    in.speed_old = track->trd_rows[old_row].word4;
    in.speed_new = advanced_row >= 0 ? track->trd_rows[advanced_row].word4 : in.speed_old;
    in.lap_phase = race_record_read_s16(car, 0x1a);
    in.driver_byte_0xc = driver_byte_0xc;
    gpm2_race_movement_step(&in, out);

    race_record_write_s16(car, 0x0e, out->accum);
    race_record_write_s16(car, 0x04, out->pos);
    if (!out->lap_crossed) {
        race_record_write_s16(car, 0x28, out->speed_class);
        race_record_write_s16(car, 0x7a, (int16_t)(out->braking != 0));
        if (out->aggression_byte_valid) {
            car[0x2a] = out->aggression_byte;
        }
    }
    if (race_record_read_s16(car, 0x6c) != 1000) {
        race_record_write_s16(car, 0x0a, track->trd_rows[heading_row].heading);
    }
    return 1;
}

int32_t gpm2_race_build_track_init_scan(const gpm2_track_t *track,
                                        const uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES],
                                        gpm2_race_track_init_scan_t *out) {
    static const uint8_t speed_bytes[5] = { 0xb4, 0xb8, 0xbb, 0xbf, 0xc2 };
    int32_t position;
    int32_t sample_counter = 0;
    int32_t pair_index = 0;
    int32_t sample_index = 0;
    int32_t previous_class = 0;
    int32_t tile_speed = speed_bytes[0];

    memset(out, 0, sizeof(*out));
    memset(out->speed_samples, speed_bytes[0], sizeof(out->speed_samples));
    out->sample_interval = ((int32_t)track->track_length / 0xdc) / 2;

    position = 2;
    while (position < track->track_length) {
        int16_t center_x;
        int16_t center_y;
        int32_t tile_index;
        uint8_t tile;
        int32_t row_index;
        int32_t speed_class;

        if (pair_index < 0 || pair_index >= GPM2_RACE_TRACK_PAIR_DWORDS ||
            !gpm2_track_position_pixel(track, position, &center_x, &center_y)) {
            return 0;
        }
        tile_index = (int32_t)center_y * GPM2_PCX_ROW_WIDTH + center_x;
        if (tile_index < 0 || tile_index >= GPM2_RACE_TILEMAP_BYTES) {
            return 0;
        }
        tile = tilemap[tile_index];
        if (tile >= 0x69 && tile <= 0x6d) {
            tile_speed = speed_bytes[tile - 0x69];
        }
        else if (tile == 0x70) {
            out->paired_values[pair_index] = 0x70;
        }
        else {
            out->paired_values[pair_index] = 0;
        }

        sample_counter++;
        row_index = position / 2;
        if (row_index < 0 || row_index >= track->trd_row_count) {
            return 0;
        }
        speed_class = ((int32_t)track->trd_rows[row_index].word4 - 0x7d0) / 0x1388;
        if (speed_class >= 4) {
            speed_class = 4;
        }
        if (speed_class <= 0) {
            speed_class = 0;
        }
        if (sample_counter >= out->sample_interval) {
            if (sample_index >= GPM2_RACE_TRACK_SPEED_SAMPLE_BYTES) {
                return 0;
            }
            sample_counter = 0;
            out->speed_samples[sample_index] = speed_bytes[speed_class];
            sample_index++;
        }
        if (speed_class != previous_class) {
            out->paired_values[pair_index] = (uint32_t)speed_class;
            previous_class = speed_class;
        }
        pair_index += 2;
        position += 2;
        out->positions_scanned++;
    }

    out->samples_written = sample_index;
    (void)tile_speed;
    return 1;
}

static int race_make_asset_path(char *out, size_t out_size, const char *directory,
                                const char *format, int32_t track_number) {
    char name[64];
    int written = snprintf(name, sizeof(name), format, track_number);

    if (written <= 0 || (size_t)written >= sizeof(name)) {
        return 0;
    }
    written = snprintf(out, out_size, "%s/%s", directory, name);
    return written > 0 && (size_t)written < out_size;
}

static int race_load_pcx_asset(const char *directory, int32_t track_number,
                               const char *lower_format, const char *upper_format,
                               uint32_t flags, uint8_t *frame,
                               gpm2_pcx_file_info_t *info) {
    char path[512];

    if (race_make_asset_path(path, sizeof(path), directory, lower_format, track_number) &&
        gpm2_pcx_load_file_into(path, flags, frame, info)) {
        return 1;
    }
    if (race_make_asset_path(path, sizeof(path), directory, upper_format, track_number) &&
        gpm2_pcx_load_file_into(path, flags, frame, info)) {
        return 1;
    }
    return 0;
}

int32_t gpm2_race_load_track_graphics(const char *directory,
                                      int32_t track_number,
                                      gpm2_race_track_graphics_t *out) {
    gpm2_pcx_file_info_t info;
    uint8_t *frame;

    memset(out, 0, sizeof(*out));
    frame = (uint8_t *)calloc(1, GPM2_PCX_FRAME_PIXELS);
    if (frame == 0) {
        return 0;
    }

    if (race_load_pcx_asset(directory, track_number, "track%d.pcx", "TRACK%d.PCX",
                            0x14, frame, &info)) {
        gpm2_race_tilemap_copy_from_frame(out->tilemap, frame);
        out->tile_rows = info.rows;
        out->tile_width = info.width;
        out->loaded_mask |= GPM2_RACE_TRACK_GRAPHICS_TILE;
    }
    if (race_load_pcx_asset(directory, track_number, "track%da.pcx", "TRACK%dA.PCX",
                            0x14, frame, &info)) {
        out->art_rows = info.rows;
        out->art_width = info.width;
        out->loaded_mask |= GPM2_RACE_TRACK_GRAPHICS_ART;
    }
    if (race_load_pcx_asset(directory, track_number, "trakbase.pcx", "TRAKBASE.PCX",
                            0x34, frame, &info)) {
        out->base_rows = info.rows;
        out->base_width = info.width;
        out->loaded_mask |= GPM2_RACE_TRACK_GRAPHICS_BASE;
    }
    memcpy(out->background, frame, GPM2_RACE_TILEMAP_BYTES);
    free(frame);
    return out->loaded_mask == (GPM2_RACE_TRACK_GRAPHICS_TILE |
                                GPM2_RACE_TRACK_GRAPHICS_ART |
                                GPM2_RACE_TRACK_GRAPHICS_BASE);
}

void gpm2_race_tilemap_copy_from_frame(uint8_t *tilemap, const uint8_t *frame) {
    memcpy(tilemap, frame, GPM2_RACE_TILEMAP_BYTES);
}

int32_t gpm2_race_movement_xy_step(uint8_t *car,
                                   const gpm2_track_t *track,
                                   int16_t old_position,
                                   uint8_t session_mode,
                                   int32_t first_lap_helper_result,
                                   uint8_t positive_probe_tile,
                                   uint8_t negative_probe_tile,
                                   gpm2_race_movement_xy_out_t *out) {
    int16_t old_center_x;
    int16_t old_center_y;
    int16_t new_center_x;
    int16_t new_center_y;
    int16_t new_position = race_record_read_s16(car, 0x04);
    int32_t dx;
    int32_t dy;
    int32_t x;
    int32_t y;
    int32_t shrink;

    if (!gpm2_track_position_pixel(track, old_position, &old_center_x, &old_center_y) ||
        !gpm2_track_position_pixel(track, new_position, &new_center_x, &new_center_y)) {
        return 0;
    }

    dx = race_record_read_s16(car, 0x00) - old_center_x;
    dy = race_record_read_s16(car, 0x02) - old_center_y;
    shrink = race_record_read_s16(car, 0x06) != 0x0f &&
             race_record_read_s16(car, 0x6c) != 1000 &&
             (session_mode != 5 || car[0x21] >= 1 || first_lap_helper_result != 1);
    if (shrink) {
        if (dx != 0) {
            dx += dx < 1 ? 1 : -1;
        }
        if (dy != 0) {
            dy += dy < 1 ? 1 : -1;
        }
    }

    x = new_center_x + dx;
    y = new_center_y + dy;
    race_record_write_s16(car, 0x00, (int16_t)x);
    race_record_write_s16(car, 0x02, (int16_t)y);
    x = race_record_read_s16(car, 0x00);
    y = race_record_read_s16(car, 0x02);
    out->negative_coordinate_fallback = 0;
    if (x < 0 || y < 0) {
        race_record_write_s16(car, 0x00, old_center_x);
        race_record_write_s16(car, 0x02, old_center_y);
        x = old_center_x;
        y = old_center_y;
        out->negative_coordinate_fallback = 1;
    }

    out->positive_probe_index = (y * 5 + 0x0f) * 0x80 + x + 3;
    out->negative_probe_index = (y * 5 - 0x0f) * 0x80 + x - 3;
    out->on_tile_surface = positive_probe_tile >= 0x60 && positive_probe_tile <= 0x75 &&
                           negative_probe_tile >= 0x60 && negative_probe_tile <= 0x75;
    if (!out->on_tile_surface) {
        if (race_record_read_s16(car, 0x06) == 0x0f) {
            race_record_write_s16(car, 0x06, 8);
        }
        race_record_write_s16(car, 0x6c, 0x73);
    }
    out->shrink_applied = shrink;
    out->x = (int16_t)x;
    out->y = (int16_t)y;
    return 1;
}

static void race_collision_swap_words(uint8_t *a, uint8_t *b, int32_t offset) {
    int16_t av = race_record_read_s16(a, offset);
    race_record_write_s16(a, offset, race_record_read_s16(b, offset));
    race_record_write_s16(b, offset, av);
}

int32_t gpm2_race_post_collision_resolution(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                            int32_t self_index,
                                            int32_t other_index,
                                            int16_t pre_step_position,
                                            const gpm2_race_post_collision_in_t *in,
                                            gpm2_rng_t *rng,
                                            gpm2_race_post_collision_out_t *out) {
    uint8_t *self_car;
    uint8_t *other_car;
    int16_t self_order;
    int16_t other_order;
    int16_t marker;
    int32_t maneuver_open;

    memset(out, 0, sizeof(*out));
    if (in == 0 || rng == 0 || in->overtake_in_progress == 0 || in->zero_flags == 0 ||
        self_index < 0 || self_index >= GPM2_RACE_CAR_COUNT ||
        other_index < 0 || other_index >= GPM2_RACE_CAR_COUNT || self_index == other_index) {
        return -1;
    }
    self_car = cars[self_index];
    other_car = cars[other_index];
    self_order = race_record_read_s16(self_car, 0x0c);
    other_order = race_record_read_s16(other_car, 0x0c);

    if (race_record_read_s16(self_car, 0x68) >= 5) {
        race_record_write_s16(self_car, 0x68, 0);
        if (!(other_order < self_order || in->session_mode != 5u)) {
            uint8_t byte_value;

            race_collision_swap_words(self_car, other_car, 0x04);
            race_collision_swap_words(self_car, other_car, 0x06);
            byte_value = self_car[0x18];
            self_car[0x18] = other_car[0x18];
            other_car[0x18] = byte_value;
            race_collision_swap_words(self_car, other_car, 0x00);
            race_collision_swap_words(self_car, other_car, 0x02);
            race_record_write_s16(other_car, 0x68, 0);
            out->action = GPM2_POST_COLLISION_SWAP;
            return 1;
        }
    }

    if (self_car[0x16] == 6u && other_order > self_order) {
        int32_t roll = race_collision_rand_scaled(rng, 0x83);
        out->order_contact_rolls++;
        if (roll == 0) {
            out->order_contact_events++;
        }
    }

    marker = race_record_read_s16(self_car, 0x6c);
    maneuver_open = marker != 0x73 && *in->overtake_in_progress == 0 &&
                    in->session_mode != 4u && self_car[0x16] != 6u;
    if (maneuver_open) {
        if (in->other_pace < in->self_pace) {
            if (in->session_mode == 5u) {
                int32_t roll = race_collision_rand_scaled(rng, 3);
                out->overtake_commentary_rolls++;
                if (roll == 0 && self_order > 0) {
                    out->overtake_commentary_events++;
                }
            }
            if (marker == 0x71 || marker == 0x72) {
                int32_t delta = marker == 0x71 ? 9 : -9;
                int32_t x = race_record_read_s16(self_car, 0x00);
                int32_t y = race_record_read_s16(self_car, 0x02);
                int32_t heading = race_record_read_s16(self_car, 0x0a);
                uint32_t packed = gpm2_race_lateral_move(x, y, heading, delta);
                int32_t driver_byte = marker == 0x71 ?
                                      in->right_driver_byte : in->left_driver_byte;

                race_record_write_s16(self_car, 0x00, (int16_t)(packed & 0xffffu));
                race_record_write_s16(self_car, 0x02, (int16_t)((packed >> 16) & 0xffffu));
                race_record_write_s16(self_car, 0x6c, 1000);
                *in->overtake_in_progress = (uint8_t)(*in->overtake_in_progress + 1u);
                race_record_write_s16(self_car, 0x0e, 0);
                out->maneuver = 1;
                out->action = GPM2_POST_COLLISION_MANEUVER;

                gpm2_race_overtake_crash_resolution(driver_byte, rng,
                                                    &out->crash_resolution);
                if (out->crash_resolution.crash) {
                    race_record_write_s16(self_car, 0x06, 0x80);
                    self_car[0x6a] = 0;
                    race_record_write_s16(self_car, 0x62,
                                          race_record_read_s16(self_car, 0x0a));
                    in->zero_flags[self_index] = (uint8_t)out->crash_resolution.incident_self;
                    if (out->crash_resolution.both_crash) {
                        race_record_write_s16(other_car, 0x06, 0x80);
                        other_car[0x6a] = 0;
                        race_record_write_s16(other_car, 0x62,
                                              race_record_read_s16(other_car, 0x0a));
                        in->zero_flags[other_index] = (uint8_t)out->crash_resolution.incident_other;
                        in->zero_flags[self_index] = (uint8_t)out->crash_resolution.incident_self_second;
                    }
                }
                else if (self_car[0x16] == 4u) {
                    int32_t roll;
                    if (in->incident_hook != 0) {
                        in->incident_hook(self_index, other_index, in->incident_hook_user);
                    }
                    roll = race_collision_rand_scaled(rng, 0x1f);
                    out->blame_rolls++;
                    if (roll == 0) {
                        out->blame_events++;
                    }
                }
                else if (other_car[0x16] == 1u) {
                    int32_t roll;
                    if (in->incident_hook != 0) {
                        in->incident_hook(other_index, self_index, in->incident_hook_user);
                    }
                    roll = race_collision_rand_scaled(rng, 0x1f);
                    out->blame_rolls++;
                    if (roll == 0) {
                        out->blame_events++;
                    }
                }
            }
        }
        else {
            race_record_write_s16(self_car, 0x0e,
                                  gpm2_race_blocked_speed_clamp(race_record_read_s16(self_car, 0x0e),
                                                                in->threshold));
            out->action = GPM2_POST_COLLISION_BLOCKED;
        }
    }

    race_record_write_s16(self_car, 0x04, pre_step_position);
    return 1;
}

int32_t gpm2_race_lap_finish_check(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                   int32_t self_index,
                                   const gpm2_race_lap_finish_in_t *in,
                                   gpm2_race_lap_finish_out_t *out) {
    uint8_t *car;
    uint8_t lap;
    int16_t target;
    int32_t finished;
    int32_t index;

    memset(out, 0, sizeof(*out));
    if (in == 0 || in->finish_count == 0 || in->first_finisher == 0 ||
        in->zero_flags == 0 || self_index < 0 || self_index >= GPM2_RACE_CAR_COUNT) {
        return -1;
    }
    car = cars[self_index];
    lap = car[0x21];
    target = race_record_read_s16(car, 0x1e);
    finished = in->session_mode == 2u ? target <= (int16_t)lap : target < (int16_t)lap;
    if (!finished) {
        return 0;
    }
    if (in->session_mode != 2u) {
        car[0x21] = (uint8_t)(car[0x21] - 1u);
        out->lap_byte_decremented = 1;
    }

    if (in->session_mode == 5u || in->session_mode == 4u) {
        if (in->session_mode == 5u) {
            race_record_write_s16(car, 0x06, 0x87);
            (*in->finish_count)++;
            out->finish_state_written = 1;
            out->result_record_events++;
            if (*in->first_finisher == -1) {
                *in->first_finisher = (int16_t)self_index;
                out->first_finish_cascade = 1;
                if (in->result_queue != 0 && in->result_queue_count != 0 &&
                    *in->result_queue_count >= 0 && *in->result_queue_count < 4) {
                    uint32_t *record = in->result_queue + *in->result_queue_count * 4;
                    record[0] = 9;
                    record[1] = (uint32_t)self_index;
                    record[2] = 0xffffffffu;
                    (*in->result_queue_count)++;
                }
                for (index = 0; index < GPM2_RACE_CAR_COUNT; index++) {
                    uint8_t *other = cars[index];
                    int16_t state = race_record_read_s16(other, 0x06);
                    if (other[0x514] < 8u && state != 0x87 && state != 0x82 &&
                        state != 0x8d && state != 0x13 && state != 0x8e) {
                        race_record_write_s16(other, 0x08, state);
                        race_record_write_s16(other, 0x06, 0x87);
                        in->zero_flags[index] = 0;
                        out->cascaded_cars++;
                    }
                }
            }
        }
    }
    else if (in->focus_car >= 0 && in->focus_car < GPM2_RACE_CAR_COUNT) {
        race_record_write_s16(cars[in->focus_car], 0x78, 2);
    }
    if (in->focus_car == self_index) {
        out->focus_events++;
    }
    return 1;
}

int32_t gpm2_race_lap_completion_core(uint8_t *car,
                                      const gpm2_race_lap_completion_core_in_t *in,
                                      gpm2_race_lap_completion_core_out_t *out) {
    int16_t hour;
    int16_t minute;
    int16_t second;
    int16_t fraction;
    uint8_t lap;
    uint8_t entry_lap;

    memset(out, 0, sizeof(*out));
    if (car == 0 || in == 0) {
        return -1;
    }
    minute = race_record_read_s16(car, 0x4e4);
    second = race_record_read_s16(car, 0x4e6);
    if (minute < 1 && car[0x21] != 0u && second < 0x1e) {
        out->fast_lap_rejected = 1;
        return 0;
    }
    out->accepted = 1;
    entry_lap = car[0x21];

    car[0x21] = (uint8_t)(car[0x21] + 1u);
    lap = car[0x21];
    race_record_write_s16(car, 0x1a, (int16_t)(race_record_read_s16(car, 0x1a) + 1));
    race_record_write_s16(car, 0x1c, (int16_t)(race_record_read_s16(car, 0x1c) - 1));

    if (in->hook != 0) {
        if (race_record_read_s16(car, 0x1a) == 1) {
            out->team_hook_calls++;
            in->hook(car, 1, in->hook_user);
        }
        out->wear_hook_calls++;
        if (in->raw_wear != 0) {
            gpm2_race_car_wear_t wear_view;
            if (in->rng == 0) {
                return -1;
            }
            gpm2_race_wear_view_load(car, &wear_view);
            if (wear_view.pit_phase != -1) {
            wear_view.fuel_reserve_warned = in->raw_wear->supplemental.fuel_reserve_warned;
            memcpy(wear_view.condition, in->raw_wear->supplemental.condition,
                   sizeof(wear_view.condition));
            wear_view.wear_mask = in->raw_wear->supplemental.wear_mask;
            if (in->raw_wear->components.condition != 0) {
                wear_view.wear_mask = 0;
            }
            wear_view.comp_quality = in->raw_wear->supplemental.comp_quality;
            wear_view.puncture_limit = in->raw_wear->supplemental.puncture_limit;
            {
                int32_t base_wear = in->raw_wear->base_tyre_wear;
                if (in->raw_wear->base_input != 0) {
                    gpm2_race_base_wear_out_t base_out;
                    base_wear = gpm2_race_base_tyre_wear(car, in->raw_wear->base_input,
                                                         in->rng, &base_out);
                    out->raw_wear_rand_calls += base_out.rand_calls;
                }
                gpm2_lap_wear_and_failure_step(&wear_view,
                                               in->raw_wear->session_mode,
                                               in->raw_wear->wet_level,
                                               in->raw_wear->is_player_team,
                                               base_wear,
                                               in->rng,
                                               &out->raw_wear_events);
                out->raw_wear_rand_calls += out->raw_wear_events.rand_calls;
                if (in->raw_wear->component_table != 0) {
                    gpm2_race_component_wear_out_t component_out;
                    gpm2_race_component_wear_step_on_table(in->raw_wear->component_table,
                                                           in->raw_wear->is_player_team,
                                                           in->rng, &component_out);
                    out->raw_wear_rand_calls += component_out.rand_calls;
                }
                else if (in->raw_wear->components.condition != 0) {
                    gpm2_race_component_wear_in_t components = in->raw_wear->components;
                    gpm2_race_component_wear_out_t component_out;
                    components.is_player_team = in->raw_wear->is_player_team;
                    gpm2_race_component_wear_step(&components, in->rng, &component_out);
                    out->raw_wear_rand_calls += component_out.rand_calls;
                }
                if (wear_view.state != 0x84) {
                    out->pre_service_display_events++;
                    if (in->raw_wear->is_player_team != 0u && wear_view.pit_phase >= 1) {
                        out->pre_service_queue_events += gpm2_race_event_queue_push(
                            in->car_index, 0x1c, 0, in->raw_wear->is_player_team,
                            in->raw_wear->event_queue, in->raw_wear->event_queue_count);
                    }
                }
                {
                    gpm2_race_wear_service_tail_in_t tail_in;
                    gpm2_race_wear_service_tail_out_t tail_out;
                    tail_in.weather_a = (int8_t)in->raw_wear->wet_level;
                    tail_in.weather_b = (int8_t)in->raw_wear->weather_b;
                    tail_in.is_player_team = in->raw_wear->is_player_team;
                    tail_in.player_spin_check = in->raw_wear->player_spin_check;
                    gpm2_race_wear_service_tail(&wear_view, &tail_in, in->rng, &tail_out);
                    out->raw_wear_rand_calls += tail_out.rand_calls;
                }
                {
                    uint32_t reliability_flags = 0;
                    if (in->raw_wear->reliability != 0) {
                        reliability_flags = in->raw_wear->reliability->reliability_flags;
                    }
                    if (in->raw_wear->late_failures != 0) {
                        gpm2_race_late_failure_in_t late_in = *in->raw_wear->late_failures;
                        late_in.reliability_flags = reliability_flags;
                        if (late_in.incident_context == 0) {
                            late_in.incident_context = in->raw_wear->incident_context;
                        }
                        if (in->raw_wear->component_table != 0) {
                            gpm2_race_component_table_view_t table_view;
                            gpm2_race_component_table_view_load(in->raw_wear->component_table, &table_view);
                            gpm2_race_component_table_fill_assessment_inputs(&table_view, &late_in, 0);
                        }
                        gpm2_race_late_failure_rolls(&wear_view, &late_in, in->rng,
                                                     &out->raw_late_failure_events);
                        out->raw_wear_rand_calls += out->raw_late_failure_events.rand_calls;
                        reliability_flags = out->raw_late_failure_events.reliability_flags;
                    }
                    if (in->raw_wear->reliability != 0) {
                        gpm2_race_reliability_assessment_in_t reliability_in = *in->raw_wear->reliability;
                        gpm2_race_reliability_assessment_out_t reliability_out;
                        reliability_in.reliability_flags = reliability_flags;
                        if (reliability_in.incident_context == 0) {
                            reliability_in.incident_context = in->raw_wear->incident_context;
                        }
                        if (in->raw_wear->component_table != 0) {
                            gpm2_race_component_table_view_t table_view;
                            gpm2_race_component_table_view_load(in->raw_wear->component_table, &table_view);
                            gpm2_race_component_table_fill_assessment_inputs(&table_view, 0, &reliability_in);
                        }
                        gpm2_race_reliability_assessment(&wear_view, &reliability_in,
                                                         in->rng, &reliability_out);
                        out->raw_reliability_flags = reliability_out.reliability_flags;
                        out->raw_reliability_incident_code = reliability_out.incident_code;
                        out->raw_reliability_incident_events = reliability_out.incident_events;
                    }
                }
            }
            gpm2_race_wear_view_store(car, &wear_view);
            if (in->raw_wear->post_wear_score != 0) {
                gpm2_race_post_wear_score_out_t score_out;
                int32_t score_result = gpm2_race_post_wear_score_update(
                    car, in->raw_wear->post_wear_score, &score_out);
                if (score_result < 0) {
                    return -1;
                }
                out->post_wear_score_calls++;
            }
            if (in->raw_wear->best_lap_sample != 0) {
                gpm2_race_best_lap_sample_out_t sample_out;
                if (gpm2_race_best_lap_sample_update(car, in->raw_wear->best_lap_sample,
                                                     &sample_out) < 0) {
                    return -1;
                }
                out->best_lap_sample_calls++;
            }
            out->raw_wear_applied = 1;
            }
        }
        else {
            in->hook(car, 2, in->hook_user);
        }
        out->ordering_hook_calls++;
        in->hook(car, 3, in->hook_user);
        out->pit_scan_hook_calls++;
        in->hook(car, 4, in->hook_user);
    }

    hour = race_record_read_s16(car, 0x4e2);
    minute = race_record_read_s16(car, 0x4e4);
    second = race_record_read_s16(car, 0x4e6);
    fraction = race_record_read_s16(car, 0x4e8);
    if (in->current_record != 0) {
        in->current_record[0] = race_record_read_s16(car, 0x22);
        in->current_record[1] = race_record_read_s16(car, 0x24);
        in->current_record[2] = lap;
        in->current_record[3] = hour;
        in->current_record[4] = minute;
        in->current_record[5] = second;
        in->current_record[6] = fraction;
    }
    if (in->total_record != 0) {
        in->total_record[0] = race_record_read_s16(car, 0x22);
        in->total_record[1] = race_record_read_s16(car, 0x24);
        in->total_record[2] = lap;
    }

    if (lap > 1u && in->total_record != 0) {
        in->total_record[6] = (int16_t)(in->total_record[6] + fraction);
        while (in->total_record[6] > 999) {
            in->total_record[6] = (int16_t)(in->total_record[6] - 1000);
            in->total_record[5] = (int16_t)(in->total_record[5] + 1);
        }
        in->total_record[5] = (int16_t)(in->total_record[5] + second);
        while (in->total_record[5] > 0x3b) {
            in->total_record[5] = (int16_t)(in->total_record[5] - 0x3c);
            in->total_record[4] = (int16_t)(in->total_record[4] + 1);
        }
        in->total_record[4] = (int16_t)(in->total_record[4] + minute);
        while (in->total_record[4] > 0x3b) {
            in->total_record[4] = (int16_t)(in->total_record[4] - 0x3c);
            in->total_record[3] = (int16_t)(in->total_record[3] + 1);
        }
        race_record_write_s16(car, 0x4ea, in->total_record[3]);
        race_record_write_s16(car, 0x4ec, in->total_record[4]);
        race_record_write_s16(car, 0x4ee, in->total_record[5]);
        race_record_write_s16(car, 0x4f0, in->total_record[6]);
        if (in->lap_order_bytes != 0 && in->car_index >= 0) {
            in->lap_order_bytes[in->car_index * 0x5a + lap] = (uint8_t)race_record_read_s16(car, 0x0c);
        }
    }

    if (in->hook != 0) {
        out->pit_decision_hook_calls++;
        in->hook(car, 5, in->hook_user);
    }

    if (in->car_index >= 0 && in->lap_total_records != 0) {
        uint8_t *record = in->lap_total_records + in->car_index * 0x438 + entry_lap * 0xc;
        race_record_write_s16(record, 0x2, race_record_read_s16(car, 0x4ea));
        race_record_write_s16(record, 0x4, race_record_read_s16(car, 0x4ec));
        race_record_write_s16(record, 0x6, race_record_read_s16(car, 0x4ee));
        race_record_write_s16(record, 0x8, race_record_read_s16(car, 0x4f0));
    }
    if (in->car_index >= 0 && in->lap_current_records != 0) {
        uint8_t *record = in->lap_current_records + in->car_index * 0x438 + entry_lap * 0xc;
        race_record_write_s16(record, 0x4, race_record_read_s16(car, 0x4e4));
        race_record_write_s16(record, 0x6, race_record_read_s16(car, 0x4e6));
        race_record_write_s16(record, 0x8, race_record_read_s16(car, 0x4e8));
    }
    if (in->car_index >= 0 && in->lap_current_records != 0) {
        uint8_t *record = in->lap_current_records + in->car_index * 0x438 + entry_lap * 0xc;
        if (race_record_read_s16(car, 0x1a) > 0 && lap > 1u) {
            record[0xb] = 1;
        } else {
            record[0xb] = 0;
        }
    }

    if (!in->defer_timer_reset && (in->session_mode != 5u || lap != 1u)) {
        race_record_write_s16(car, 0x4e8, 0);
        race_record_write_s16(car, 0x4e6, 0);
        race_record_write_s16(car, 0x4e4, 0);
        race_record_write_s16(car, 0x4e2, 0);
    }
    return 0;
}

static gpm2_lap_time_t race_car_current_lap_time(const uint8_t *car) {
    gpm2_lap_time_t lap;
    lap.hour = race_record_read_s16(car, 0x4e2);
    lap.minute = race_record_read_s16(car, 0x4e4);
    lap.second = race_record_read_s16(car, 0x4e6);
    lap.millisecond = race_record_read_s16(car, 0x4e8);
    return lap;
}

static gpm2_lap_time_t race_car_best_lap_time(const uint8_t *car) {
    gpm2_lap_time_t lap;
    lap.hour = 0;
    lap.minute = race_record_read_s16(car, 0x4f4);
    lap.second = race_record_read_s16(car, 0x4f6);
    lap.millisecond = race_record_read_s16(car, 0x4f8);
    return lap;
}

void gpm2_race_fastest_lap_update(uint8_t *car,
                                  const gpm2_race_fastest_in_t *in,
                                  gpm2_rng_t *rng,
                                  gpm2_race_fastest_out_t *out) {
    gpm2_lap_time_t current;
    gpm2_lap_time_t best;

    memset(out, 0, sizeof(*out));
    if (in == 0 || in->state == 0) {
        return;
    }
    if (race_record_read_s16(car, 0x1a) <= 0 || race_record_read_s16(car, 0x06) == 0x84) {
        return;
    }
    out->outer_started = 1;
    if (in->time_acceleration_allowed) {
        int32_t wear_calls;
        int32_t index;
        race_record_write_s16(car, 0x06, 0x8d);
        out->time_acceleration_event = 1;
        if ((in->network_flags & 8u) == 0u) {
            wear_calls = 2;
        }
        else {
            wear_calls = in->accelerated_wear_count;
        }
        for (index = 0; index < wear_calls; index++) {
            if ((in->network_flags & 8u) != 0u) {
                car[(uint32_t)car[0x511] * 3u + 0x519u] = 100;
                car[0x7e] = 10;
                car[0x5a1] = 100;
            }
            out->accelerated_wear_calls++;
            if (in->raw_wear != 0) {
                gpm2_race_car_wear_t wear_view;
                gpm2_lap_wear_events_t wear_events;
                gpm2_race_wear_view_load(car, &wear_view);
                if (wear_view.pit_phase != -1) {
                wear_view.fuel_reserve_warned = in->raw_wear->supplemental.fuel_reserve_warned;
                memcpy(wear_view.condition, in->raw_wear->supplemental.condition,
                       sizeof(wear_view.condition));
                wear_view.wear_mask = in->raw_wear->supplemental.wear_mask;
                if (in->raw_wear->components.condition != 0) {
                    wear_view.wear_mask = 0;
                }
                wear_view.comp_quality = in->raw_wear->supplemental.comp_quality;
                wear_view.puncture_limit = in->raw_wear->supplemental.puncture_limit;
                {
                    int32_t base_wear = in->raw_wear->base_tyre_wear;
                    if (in->raw_wear->base_input != 0) {
                        gpm2_race_base_wear_out_t base_out;
                        base_wear = gpm2_race_base_tyre_wear(car, in->raw_wear->base_input,
                                                             rng, &base_out);
                        out->raw_wear_rand_calls += base_out.rand_calls;
                    }
                    gpm2_lap_wear_and_failure_step(&wear_view,
                                                   in->raw_wear->session_mode,
                                                   in->raw_wear->wet_level,
                                                   in->raw_wear->is_player_team,
                                                   base_wear,
                                                   rng,
                                                   &wear_events);
                    out->raw_wear_rand_calls += wear_events.rand_calls;
                    if (in->raw_wear->component_table != 0) {
                        gpm2_race_component_wear_out_t component_out;
                        gpm2_race_component_wear_step_on_table(in->raw_wear->component_table,
                                                               in->raw_wear->is_player_team,
                                                               rng, &component_out);
                        out->raw_wear_rand_calls += component_out.rand_calls;
                    }
                    else if (in->raw_wear->components.condition != 0) {
                        gpm2_race_component_wear_in_t components = in->raw_wear->components;
                        gpm2_race_component_wear_out_t component_out;
                        components.is_player_team = in->raw_wear->is_player_team;
                        gpm2_race_component_wear_step(&components, rng, &component_out);
                        out->raw_wear_rand_calls += component_out.rand_calls;
                    }
                    if (wear_view.state != 0x84) {
                        out->pre_service_display_events++;
                        if (in->raw_wear->is_player_team != 0u && wear_view.pit_phase >= 1) {
                            out->pre_service_queue_events += gpm2_race_event_queue_push(
                                in->car_index, 0x1c, 0, in->raw_wear->is_player_team,
                                in->raw_wear->event_queue, in->raw_wear->event_queue_count);
                        }
                    }
                    {
                        gpm2_race_wear_service_tail_in_t tail_in;
                        gpm2_race_wear_service_tail_out_t tail_out;
                        tail_in.weather_a = (int8_t)in->raw_wear->wet_level;
                        tail_in.weather_b = (int8_t)in->raw_wear->weather_b;
                        tail_in.is_player_team = in->raw_wear->is_player_team;
                        tail_in.player_spin_check = in->raw_wear->player_spin_check;
                        gpm2_race_wear_service_tail(&wear_view, &tail_in, rng, &tail_out);
                        out->raw_wear_rand_calls += tail_out.rand_calls;
                    }
                    {
                        uint32_t reliability_flags = 0;
                        if (in->raw_wear->reliability != 0) {
                            reliability_flags = in->raw_wear->reliability->reliability_flags;
                        }
                        if (in->raw_wear->late_failures != 0) {
                            gpm2_race_late_failure_in_t late_in = *in->raw_wear->late_failures;
                            late_in.reliability_flags = reliability_flags;
                            if (late_in.incident_context == 0) {
                                late_in.incident_context = in->raw_wear->incident_context;
                            }
                            if (in->raw_wear->component_table != 0) {
                                gpm2_race_component_table_view_t table_view;
                                gpm2_race_component_table_view_load(in->raw_wear->component_table, &table_view);
                                gpm2_race_component_table_fill_assessment_inputs(&table_view, &late_in, 0);
                            }
                            gpm2_race_late_failure_rolls(&wear_view, &late_in, rng,
                                                         &out->raw_late_failure_events);
                            out->raw_wear_rand_calls += out->raw_late_failure_events.rand_calls;
                            reliability_flags = out->raw_late_failure_events.reliability_flags;
                        }
                        if (in->raw_wear->reliability != 0) {
                            gpm2_race_reliability_assessment_in_t reliability_in = *in->raw_wear->reliability;
                            gpm2_race_reliability_assessment_out_t reliability_out;
                            reliability_in.reliability_flags = reliability_flags;
                            if (reliability_in.incident_context == 0) {
                                reliability_in.incident_context = in->raw_wear->incident_context;
                            }
                            if (in->raw_wear->component_table != 0) {
                                gpm2_race_component_table_view_t table_view;
                                gpm2_race_component_table_view_load(in->raw_wear->component_table, &table_view);
                                gpm2_race_component_table_fill_assessment_inputs(&table_view, 0, &reliability_in);
                            }
                            gpm2_race_reliability_assessment(&wear_view, &reliability_in,
                                                             rng, &reliability_out);
                            out->raw_reliability_flags = reliability_out.reliability_flags;
                            out->raw_reliability_incident_code = reliability_out.incident_code;
                            out->raw_reliability_incident_events = reliability_out.incident_events;
                        }
                    }
                }
                gpm2_race_wear_view_store(car, &wear_view);
                }
            }
            else if (in->wear_hook != 0) {
                in->wear_hook(car, in->wear_hook_user);
            }
        }
    }

    current = race_car_current_lap_time(car);
    best = race_car_best_lap_time(car);
    if (gpm2_lap_time_less(current, best) && current.minute > 0) {
        int32_t roll;
        race_record_write_s16(car, 0x4f4, current.minute);
        race_record_write_s16(car, 0x4f6, current.second);
        race_record_write_s16(car, 0x4f8, current.millisecond);
        car[0x505] = (uint8_t)(car[0x21] - 1u);
        if (in->time_acceleration_allowed) {
            roll = (gpm2_msvc_rand(rng) * 2) / 0x7fff;
            out->rand_calls++;
            car[0x505] = (uint8_t)(car[0x505] + (uint8_t)roll);
        }
        car[0x504] = 1;
        race_record_write_s16(car, 0x74,
                              (int16_t)(race_record_read_s16(car, 0x74) | 0x20));
        out->personal_best_updated = 1;

        roll = (gpm2_msvc_rand(rng) * 0x17) / 0x7fff;
        out->rand_calls++;
        if (roll == 0 && car[0x21] > 7u) {
            out->best_commentary_events++;
        }
        if (in->session_mode == 2u) {
            out->qualifying_insert_events++;
            if (car[0x21] < 4u) {
                roll = (gpm2_msvc_rand(rng) * 3) / 0x7fff;
                out->rand_calls++;
                (void)roll;
            }
        }
        best = race_car_best_lap_time(car);
    }

    if (in->session_mode == 5u && current.minute > 0 &&
        gpm2_lap_time_less(current, in->state->session_fastest)) {
        in->state->session_fastest = current;
        in->state->session_driver = race_record_read_s16(car, 0x22);
        out->session_fastest_updated = 1;
    }
    else if (in->session_mode == 2u &&
             gpm2_lap_time_less(best, in->state->track_fastest)) {
        in->state->track_fastest = best;
        in->state->track_driver = race_record_read_s16(car, 0x22);
        out->track_fastest_updated = 1;
    }
}

int32_t gpm2_race_post_lap_ordinary_tail(uint8_t *car,
                                         int32_t self_index,
                                         const gpm2_race_post_lap_tail_in_t *in,
                                         gpm2_rng_t *rng,
                                         gpm2_race_post_lap_tail_out_t *out) {
    int32_t desire_limit;
    int32_t roll;
    int16_t state;

    memset(out, 0, sizeof(*out));
    if (in == 0) {
        return -1;
    }
    if (in->focus_car == self_index) {
        out->focus_events++;
    }

    desire_limit = 4 - (int32_t)in->driver_byte_2f;
    if (((int32_t)(in->race_laps_scalar >> 1) + 0xf) < (int32_t)car[0x21] &&
        (in->team_flags & 0x10u) == 0u &&
        (int32_t)car[0x50d] < desire_limit) {
        car[0x50d] = (uint8_t)desire_limit;
        out->desire_raised = 1;
    }

    roll = (gpm2_msvc_rand(rng) * 100) / 0x7fff;
    out->rand_calls++;
    if (roll < (int32_t)car[0x50d] && car[0x50d] < 100u) {
        roll = (gpm2_msvc_rand(rng) * 6) / 0x7fff;
        out->rand_calls++;
        if ((int32_t)in->driver_byte_2d <= roll) {
            car[0x50d] = 100;
            roll = (gpm2_msvc_rand(rng) * ((int32_t)in->track_length - 4)) / 0x7fff;
            out->rand_calls++;
            race_record_write_s16(car, 0x50e, (int16_t)(roll + 2));
            out->pit_schedule_events++;
        }
    }

    if (in->session_mode == 5u && car[0x21] > 3u && car[0x50d] < 100u &&
        race_record_read_s16(car, 0x0c) > 7 && in->safety_global > 0xe &&
        in->team_quality_byte > 5u) {
        roll = (gpm2_msvc_rand(rng) * 0x3d) / 0x7fff;
        out->rand_calls++;
        if (roll == 0) {
            roll = (gpm2_msvc_rand(rng) * 5) / 0x7fff;
            out->rand_calls++;
            out->safety_events++;
            out->safety_period = roll + 5;
        }
    }

    out->ordering_events++;
    out->ui_events++;

    state = race_record_read_s16(car, 0x06);
    if ((state == 0x84 || state == 0x85 || state == 0x86) &&
        (car[(uint32_t)car[0x511] * 3u + 0x519u] == 0u || car[0x7e] == 0u)) {
        car[0x50d] = 0;
    }

    if ((in->network_flags & 8u) == 0u || race_record_read_s16(car, 0x1a) < 1) {
        return 0;
    }
    out->end_hook_events++;
    return 1;
}

int32_t gpm2_race_lap_completion_compose(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                         int32_t self_index,
                                         const gpm2_race_lap_completion_compose_in_t *in,
                                         gpm2_race_lap_completion_compose_out_t *out) {
    uint8_t *car;
    gpm2_race_lap_completion_core_in_t core_in;
    int32_t core_result;
    uint8_t lap;

    memset(out, 0, sizeof(*out));
    if (in == 0 || in->core == 0 || in->finish == 0 ||
        self_index < 0 || self_index >= GPM2_RACE_CAR_COUNT) {
        return -1;
    }
    car = cars[self_index];
    core_in = *in->core;
    core_in.defer_timer_reset = 1;
    core_result = gpm2_race_lap_completion_core(car, &core_in, &out->core);
    if (!out->core.accepted) {
        return core_result;
    }

    if (in->fastest != 0) {
        gpm2_race_fastest_lap_update(car, in->fastest, in->rng,
                                     &out->fastest_detail);
    }

    lap = car[0x21];
    if (in->core->session_mode != 5u || lap != 1u) {
        race_record_write_s16(car, 0x4e8, 0);
        race_record_write_s16(car, 0x4e6, 0);
        race_record_write_s16(car, 0x4e4, 0);
        race_record_write_s16(car, 0x4e2, 0);
    }

    out->finish_called = 1;
    out->finish_result = gpm2_race_lap_finish_check(cars, self_index, in->finish,
                                                    &out->finish);
    if (out->finish_result != 1) {
        if (in->post_lap_tail != 0) {
            int32_t tail_result = gpm2_race_post_lap_ordinary_tail(
                car, self_index, in->post_lap_tail, in->rng, &out->post_tail);
            if (tail_result != 0) {
                return tail_result;
            }
        }
        else if (in->ordinary_tail_hook != 0) {
            out->ordinary_tail_calls++;
            in->ordinary_tail_hook(car, in->ordinary_tail_user);
        }
    }
    return out->finish_result;
}

int32_t gpm2_race_surface_tile_tail(uint8_t *car,
                                    const gpm2_track_t *track,
                                    const uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES],
                                    const gpm2_race_surface_tail_in_t *in,
                                    gpm2_race_surface_tail_out_t *out) {
    int16_t position;
    int16_t center_x;
    int16_t center_y;
    int32_t tile_index;
    int32_t row_index;
    uint8_t tile;
    int32_t slot;

    memset(out, 0, sizeof(*out));
    if (car == 0 || track == 0 || tilemap == 0 || in == 0) {
        return -1;
    }
    position = race_record_read_s16(car, 0x04);
    if (!gpm2_track_position_pixel(track, position, &center_x, &center_y)) {
        return 0;
    }
    tile_index = (int32_t)center_y * GPM2_PCX_ROW_WIDTH + center_x;
    if (tile_index < 0 || tile_index >= GPM2_RACE_TILEMAP_BYTES) {
        return 0;
    }
    tile = tilemap[tile_index];
    out->tile = tile;

    if (tile > 0x60u && tile < 0x76u) {
        race_record_write_s16(car, 0x5a6,
                              (int16_t)(race_record_read_s16(car, 0x5a6) + 1));
        out->surface_counter_incremented = 1;
    }

    row_index = race_track_row_index(track, position);
    if (row_index < 0) {
        return 0;
    }
    race_record_write_s16(car, 0x0a, track->trd_rows[row_index].heading);

    if (tile >= 0x69u && tile < 0x6eu) {
        int16_t old_class = race_record_read_s16(car, 0x28);
        int16_t new_class = (int16_t)(tile - 0x69u);
        race_record_write_s16(car, 0x28, new_class);
        out->speed_zone = 1;
        if (new_class < old_class) {
            race_record_write_s16(car, 0x7a, 1);
        }
        else {
            race_record_write_s16(car, 0x7a, 0);
            if (race_record_read_s16(car, 0x1a) > 0) {
                car[0x2a] = (uint8_t)((4 - in->driver_aggression_byte) * 4);
                out->aggression_written = 1;
            }
        }
    }

    if (tile == 0x70u) {
        int32_t can_enter = in->session_mode != 4u &&
                            (in->session_mode != 5u ||
                             (uint16_t)car[0x21] != (uint16_t)race_record_read_s16(car, 0x1e));
        race_record_write_s16(car, 0x578, 0);
        race_record_write_s16(car, 0x57a, 0);
        if (can_enter) {
            for (slot = 0; slot < 4; slot++) {
                if (car[0x5e + slot] == car[0x21]) {
                    out->pit_entry = 1;
                    out->pit_slot = slot;
                    race_record_write_s16(car, 0x06, 0x84);
                    race_record_write_s16(car, 0x508, race_record_read_s16(car, 0x00));
                    race_record_write_s16(car, 0x50a, race_record_read_s16(car, 0x02));
                    race_record_write_s16(car, 0x0e, 0);
                    race_record_write_s16(car, 0x6c, 0x73);
                    race_record_write_s16(car, 0x00, (int16_t)(center_x - 4));
                    race_record_write_s16(car, 0x02, (int16_t)(center_y - 4));
                    if (in->session_mode == 5u) {
                        out->pit_notification_events++;
                        if (slot >= 1 && in->suppress_pit_commentary == 0 &&
                            (in->notification_flags & 2u) == 0) {
                            out->pit_commentary_events++;
                        }
                    }
                    break;
                }
            }
            if (race_record_read_s16(car, 0x78) > 0) {
                out->pit_entry = 1;
                race_record_write_s16(car, 0x06, 0x84);
                race_record_write_s16(car, 0x508, race_record_read_s16(car, 0x00));
                race_record_write_s16(car, 0x50a, race_record_read_s16(car, 0x02));
                race_record_write_s16(car, 0x0e, 0);
                race_record_write_s16(car, 0x6c, 0x73);
                race_record_write_s16(car, 0x00, (int16_t)(center_x - 4));
                race_record_write_s16(car, 0x02, (int16_t)(center_y - 4));
                if (in->session_mode == 5u) {
                    out->pit_notification_events++;
                }
            }
        }
    }
    else if (tile == 0x71u || tile == 0x72u) {
        race_record_write_s16(car, 0x6c, tile);
        out->lane_marker_written = 1;
    }
    else if (tile == 0x73u) {
        int32_t allowed = !(in->session_mode == 4u && race_record_read_s16(car, 0x1a) == 0) &&
                          !(in->session_mode == 5u && car[0x21] == 0u);
        if (allowed) {
            race_record_write_s16(car, 0x6c, tile);
            out->lane_marker_written = 1;
            if (race_record_read_s16(car, 0x06) == 0x0f) {
                race_record_write_s16(car, 0x06, 8);
                out->state8_written = 1;
            }
        }
    }
    return 1;
}

static int32_t race_movement_project_xy(const uint8_t *car,
                                        const gpm2_track_t *track,
                                        int16_t old_position,
                                        int16_t new_position,
                                        uint8_t session_mode,
                                        int32_t first_lap_helper_result,
                                        int32_t *x_out,
                                        int32_t *y_out) {
    int16_t old_center_x;
    int16_t old_center_y;
    int16_t new_center_x;
    int16_t new_center_y;
    int32_t dx;
    int32_t dy;
    int32_t shrink;
    int32_t x;
    int32_t y;

    if (!gpm2_track_position_pixel(track, old_position, &old_center_x, &old_center_y) ||
        !gpm2_track_position_pixel(track, new_position, &new_center_x, &new_center_y)) {
        return 0;
    }
    dx = race_record_read_s16(car, 0x00) - old_center_x;
    dy = race_record_read_s16(car, 0x02) - old_center_y;
    shrink = race_record_read_s16(car, 0x06) != 0x0f &&
             race_record_read_s16(car, 0x6c) != 1000 &&
             (session_mode != 5 || car[0x21] >= 1 || first_lap_helper_result != 1);
    if (shrink) {
        if (dx != 0) {
            dx += dx < 1 ? 1 : -1;
        }
        if (dy != 0) {
            dy += dy < 1 ? 1 : -1;
        }
    }
    x = new_center_x + dx;
    y = new_center_y + dy;
    if (x < 0 || y < 0) {
        x = old_center_x;
        y = old_center_y;
    }
    *x_out = x;
    *y_out = y;
    return 1;
}

int32_t gpm2_race_normal_driving_position_tick(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                               int32_t self_index,
                                               const gpm2_track_t *track,
                                               const uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES],
                                               int16_t threshold,
                                               int32_t driver_byte_0xc,
                                               const gpm2_race_normal_tick_in_t *in,
                                               gpm2_rng_t *rng,
                                               gpm2_race_normal_tick_out_t *out) {
    uint8_t *car;
    int16_t old_position;
    int16_t new_position;
    int16_t target_x;
    int16_t target_y;
    int32_t projected_x;
    int32_t projected_y;
    int32_t forward;
    int32_t rear;
    uint8_t positive_tile = 0;
    uint8_t negative_tile = 0;
    int32_t scan_result;

    memset(out, 0, sizeof(*out));
    if (in == 0 || in->collision_scan == 0 || track == 0 || tilemap == 0 ||
        self_index < 0 || self_index >= GPM2_RACE_CAR_COUNT) {
        return -1;
    }
    car = cars[self_index];
    if (in->movement_pace_valid) {
        int16_t before = race_record_read_s16(car, 0x0e);
        int16_t after = gpm2_race_movement_accumulate(in->movement_pace, before);
        out->movement_pace_applied = 1;
        out->movement_dead_scale = gpm2_race_movement_dead_scale(in->movement_pace);
        out->movement_accum_before = before;
        out->movement_accum_after = after;
        race_record_write_s16(car, 0x0e, after);
    }
    old_position = race_record_read_s16(car, 0x04);
    if (!gpm2_race_movement_position_step_on_track(car, track, threshold,
                                                   driver_byte_0xc,
                                                   &out->position_step)) {
        return 0;
    }
    if (out->movement_pace_applied) {
        out->movement_accum_after = race_record_read_s16(car, 0x0e);
    }
    new_position = race_record_read_s16(car, 0x04);
    if (!gpm2_track_position_pixel(track, new_position, &target_x, &target_y)) {
        return -1;
    }

    if (race_record_read_s16(car, 0x6c) != 1000 &&
        race_record_read_s16(car, 0x68) < 5) {
        scan_result = gpm2_race_collision_scan_positions(cars, self_index,
                                                         target_x, target_y,
                                                         in->collision_scan, rng,
                                                         &out->collision_scan);
        if (scan_result < 0) {
            return -1;
        }
        if (scan_result == 1) {
            race_record_write_s16(car, 0x04, old_position);
            race_record_write_s16(car, 0x68,
                                  (int16_t)(race_record_read_s16(car, 0x68) + 1));
            out->collision_detected = 1;
            if (in->post_collision != 0) {
                int32_t other_index = out->collision_scan.collision_index;
                if (other_index < 0 && in->collision_scan->last_collision_index != 0) {
                    other_index = *in->collision_scan->last_collision_index;
                }
                if (!gpm2_race_post_collision_resolution(cars, self_index, other_index,
                                                         old_position, in->post_collision,
                                                         rng, &out->post_collision)) {
                    return -1;
                }
            }
            return 2;
        }
    }
    race_record_write_s16(car, 0x68, 0);

    if (!race_movement_project_xy(car, track, old_position, new_position,
                                  in->collision_scan->session_mode,
                                  in->first_lap_helper_result,
                                  &projected_x, &projected_y)) {
        return -1;
    }
    if (in->interaction_flag != 0) {
        int16_t hit_index = 0;
        int32_t hit;
        if (in->stuck_car == 0 || in->stuck_ticks == 0 ||
            in->collision_scan->last_collision_index == 0) {
            return -1;
        }
        hit = gpm2_race_collision_scan_probe(cars, in->interaction_car_count,
                                             self_index, projected_x, projected_y,
                                             &hit_index);
        if (hit < 0) {
            return -1;
        }
        *in->collision_scan->last_collision_index = hit_index;
        if (hit == 1) {
            out->interaction_hit = 1;
            if (out->position_step.lap_crossed &&
                in->collision_scan->session_mode != 4u) {
                out->lap_completion_calls = 1;
                if (in->lap_completion_compose != 0) {
                    out->lap_completion_result =
                        gpm2_race_lap_completion_compose(cars, self_index,
                                                         in->lap_completion_compose,
                                                         &out->lap_compose);
                }
                else if (in->lap_completion_core != 0) {
                    out->lap_completion_result =
                        gpm2_race_lap_completion_core(car, in->lap_completion_core,
                                                      &out->lap_core);
                }
                else if (in->lap_completion_hook != 0) {
                    out->lap_completion_result = in->lap_completion_hook(self_index,
                                                                         in->lap_completion_user);
                }
            }
            if (*in->stuck_car <= 3) {
                race_record_write_s16(car, 0x04, old_position);
                if (*in->stuck_car == self_index) {
                    int32_t old_ticks = *in->stuck_ticks;
                    (*in->stuck_ticks)++;
                    if (old_ticks >= 7) {
                        out->interaction_spun = 1;
                    }
                }
                else {
                    uint8_t *other = cars[(int32_t)hit_index];
                    int32_t max_delta = 0;
                    *in->stuck_car = self_index;
                    *in->stuck_ticks = 0;
                    out->interaction_spun = gpm2_race_proximity_test(
                        race_record_read_s16(car, 0x00), race_record_read_s16(car, 0x02),
                        race_record_read_s16(other, 0x00), race_record_read_s16(other, 0x02),
                        3, &max_delta);
                }
                if (out->interaction_spun) {
                    race_record_write_s16(car, 0x06, 0x83);
                    car[0x6a] = 0;
                    race_record_write_s16(car, 0x62, race_record_read_s16(car, 0x0a));
                }
                return 3;
            }
        }
        else if (*in->stuck_car == self_index) {
            *in->stuck_car = 99;
            *in->stuck_ticks = 0;
        }
    }
    gpm2_race_evade_tile_offsets(projected_x, projected_y, &forward, &rear);
    if (forward >= 0 && forward < GPM2_RACE_TILEMAP_BYTES) {
        positive_tile = tilemap[forward];
    }
    if (rear >= 0 && rear < GPM2_RACE_TILEMAP_BYTES) {
        negative_tile = tilemap[rear];
    }
    if (!gpm2_race_movement_xy_step(car, track, old_position,
                                    in->collision_scan->session_mode,
                                    in->first_lap_helper_result,
                                    positive_tile, negative_tile,
                                    &out->xy)) {
        return -1;
    }
    out->xy_applied = 1;

    if (out->position_step.lap_crossed) {
        race_record_write_s16(car, 0x0e, 0);
        if (in->collision_scan->session_mode == 4u) {
            int16_t pit_phase = race_record_read_s16(car, 0x1a);
            if (pit_phase == 0) {
                race_record_write_s16(car, 0x1a, (int16_t)(pit_phase + 1));
            }
            else if (pit_phase == 1) {
                if (race_record_read_s16(car, 0x4ec) > 0) {
                    race_record_write_s16(car, 0x1a, (int16_t)(pit_phase + 1));
                }
            }
            else if (race_record_read_s16(car, 0x4ec) < 1) {
                race_record_write_s16(car, 0x1a, 1);
            }
        }
        else {
            out->lap_completion_calls = 1;
            if (in->lap_completion_compose != 0) {
                out->lap_completion_result =
                    gpm2_race_lap_completion_compose(cars, self_index,
                                                     in->lap_completion_compose,
                                                     &out->lap_compose);
            }
            else if (in->lap_completion_core != 0) {
                out->lap_completion_result =
                    gpm2_race_lap_completion_core(car, in->lap_completion_core,
                                                  &out->lap_core);
            }
            else if (in->lap_completion_hook != 0) {
                out->lap_completion_result = in->lap_completion_hook(self_index,
                                                                     in->lap_completion_user);
            }
        }
    }

    if (!(out->position_step.lap_crossed &&
          in->collision_scan->session_mode != 4u &&
          out->lap_completion_result == 1)) {
        gpm2_race_surface_tail_in_t surface_in;
        int32_t surface_result;
        memset(&surface_in, 0, sizeof(surface_in));
        surface_in.session_mode = in->collision_scan->session_mode;
        surface_in.driver_aggression_byte = in->driver_aggression_byte;
        surface_in.suppress_pit_commentary = in->suppress_pit_commentary;
        surface_in.notification_flags = in->notification_flags;
        surface_result = gpm2_race_surface_tile_tail(car, track, tilemap,
                                                     &surface_in, &out->surface_tail);
        if (surface_result < 0) {
            return -1;
        }
    }
    return 1;
}

int32_t gpm2_race_initialize_grid_car_tail(uint8_t *car,
                                            uint8_t team_control,
                                            uint8_t initialized_flag,
                                            uint8_t special_flag,
                                            int8_t weather_a,
                                            int8_t weather_b,
                                            int16_t laps_remaining,
                                            gpm2_rng_t *rng,
                                            gpm2_race_pit_seed_out_t *out) {
    if (team_control != 1) {
        car[0x7e] = 0x14;
        car[0x510] = 0;
        car[0x511] = 0;
        race_record_write_s16(car, 0x80, 0);
        race_record_write_s16(car, 0x512, 0);
    }
    if (initialized_flag == 0) {
        if ((int8_t)car[0x7e] < 10) {
            car[0x7e] = 0x14;
        }
        car[0x510] = 0;
        car[0x511] = 0;
        race_record_write_s16(car, 0x80, 0);
        race_record_write_s16(car, 0x512, 0);
    }
    if (team_control != 1) {
        gpm2_race_initialize_first_tyre_set(car, weather_a, weather_b);
    }
    return gpm2_race_seed_pit_schedule_and_fuel(car, (uint8_t)laps_remaining,
                                                initialized_flag, special_flag,
                                                laps_remaining, rng, out);
}

void gpm2_race_initialize_first_tyre_set(uint8_t *car,
                                          int8_t weather_a,
                                          int8_t weather_b) {
    car[0x517] = gpm2_select_tyre_compound(weather_a, weather_b);
    car[0x519] = 100;
    car[0x518] = 0;
    car[0x511] = 0;
}

static int32_t race_pit_seed_roll3(gpm2_rng_t *rng) {
    return (gpm2_msvc_rand(rng) * 3) / 0x7fff;
}

int32_t gpm2_race_seed_pit_schedule_and_fuel(uint8_t *car,
                                             uint8_t session_laps,
                                             uint8_t initialized_flag,
                                             uint8_t special_flag,
                                             int16_t laps_remaining,
                                             gpm2_rng_t *rng,
                                             gpm2_race_pit_seed_out_t *out) {
    int32_t working;
    int32_t index;
    int32_t roll;

    memset(out, 0, sizeof(*out));
    if (initialized_flag != 0 && special_flag != 1) {
        return 0;
    }
    for (index = 0; index < 4; index++) {
        car[0x5e + index] = 0xff;
    }

    working = session_laps;
    roll = race_pit_seed_roll3(rng);
    out->rand_calls++;
    if (roll == 0 && working > 0x32) {
        working = working / 4;
        out->three_stop_branch = 1;

        roll = race_pit_seed_roll3(rng);
        out->rand_calls++;
        car[0x5e] = (uint8_t)(working - roll);
        roll = race_pit_seed_roll3(rng);
        out->rand_calls++;
        car[0x5f] = (uint8_t)(working * 2 - roll);
        roll = race_pit_seed_roll3(rng);
        out->rand_calls++;
        car[0x60] = (uint8_t)(working * 3 - roll);
    }
    else {
        working = working / 3;
        car[0x5e] = (uint8_t)working;
        roll = race_pit_seed_roll3(rng);
        out->rand_calls++;
        car[0x5f] = (uint8_t)(working * 2 - roll);
    }

    if (car[0x26] == 1) {
        for (index = 0; index < 4; index++) {
            if (car[0x5e + index] != 0xff) {
                car[0x5e + index] = (uint8_t)(car[0x5e + index] - 3);
            }
        }
    }

    out->fuel_load = gpm2_calc_initial_fuel_load(laps_remaining, car[0x21],
                                                 car + 0x5e, (int8_t)car[0x7f]);
    car[0x7e] = (uint8_t)out->fuel_load;
    return 1;
}

int32_t gpm2_race_seed_grid_and_initialize_cars(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                                 const int16_t ttd_words[GPM2_TRACK_TTD_WORDS],
                                                 int16_t session_laps,
                                                 const uint8_t team_controls[GPM2_RACE_TEAM_COUNT],
                                                 uint8_t initialized_flag,
                                                 uint8_t special_flag,
                                                 int8_t weather_a,
                                                 int8_t weather_b,
                                                 gpm2_rng_t *rng,
                                                 gpm2_race_grid_seed_result_t *result) {
    int32_t slot;
    int32_t initialized = 0;

    gpm2_race_seed_grid_positions(cars, ttd_words, session_laps, result);
    for (slot = 0; slot < GPM2_RACE_GRID_SLOTS; slot++) {
        int32_t car_index = 0;
        int16_t team_index;
        uint8_t control = 0;
        gpm2_race_pit_seed_out_t pit_out;

        while (car_index < GPM2_RACE_CAR_COUNT &&
               (race_record_read_s16(cars[car_index], 0x502) != slot ||
                cars[car_index][0x514] >= 8u)) {
            car_index++;
        }
        if (car_index >= GPM2_RACE_CAR_COUNT) {
            continue;
        }
        team_index = race_record_read_s16(cars[car_index], 0x24);
        if (team_index >= 0 && team_index < GPM2_RACE_TEAM_COUNT) {
            control = team_controls[team_index];
        }
        initialized += gpm2_race_initialize_grid_car_tail(cars[car_index], control,
                                                           initialized_flag, special_flag,
                                                           weather_a, weather_b,
                                                           session_laps, rng, &pit_out);
    }
    return initialized;
}

void gpm2_race_seed_grid_positions(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                   const int16_t ttd_words[GPM2_TRACK_TTD_WORDS],
                                   int16_t session_laps,
                                   gpm2_race_grid_seed_result_t *result) {
    int32_t slot;
    int32_t ttd_word_index = 0;

    memset(result, 0, sizeof(*result));
    for (slot = 0; slot < GPM2_RACE_GRID_SLOTS; slot++) {
        int32_t car_index = 0;
        uint8_t *car;
        int16_t team_index;

        while (car_index < GPM2_RACE_CAR_COUNT &&
               (race_record_read_s16(cars[car_index], 0x502) != slot ||
                cars[car_index][0x514] >= 8u)) {
            car_index++;
        }
        if (car_index >= GPM2_RACE_CAR_COUNT) {
            continue;
        }

        car = cars[car_index];
        team_index = race_record_read_s16(car, 0x24);
        if (team_index >= 0 && team_index < GPM2_RACE_TEAM_COUNT) {
            result->team_car_counts[team_index]++;
        }
        result->matched_cars++;

        race_record_write_s16(car, 0x68, 0);
        race_record_write_s16(car, 0x04, ttd_words[ttd_word_index]);
        race_record_write_s16(car, 0x00, ttd_words[ttd_word_index + 1]);
        race_record_write_s16(car, 0x02, ttd_words[ttd_word_index + 2]);
        race_record_write_s16(car, 0x0a, (int16_t)(ttd_words[ttd_word_index + 3] * 2));
        race_record_write_s16(car, 0x66, ttd_words[ttd_word_index + 4]);
        race_record_write_s16(car, 0x62, race_record_read_s16(car, 0x66));
        ttd_word_index += 5;
        result->consumed_groups++;

        race_record_write_s16(car, 0x28, 0);
        race_record_write_s16(car, 0x1a, 0);
        race_record_write_s16(car, 0x1c, session_laps);
        race_record_write_s16(car, 0x1e, session_laps);
        race_record_write_s16(car, 0x0c, (int16_t)slot);

        race_record_write_s16(car, 0x4e8, 0);
        race_record_write_s16(car, 0x4e6, 0);
        race_record_write_s16(car, 0x4e4, 0);
        race_record_write_s16(car, 0x4e2, 0);
        race_record_write_s16(car, 0x4f0, 0);
        race_record_write_s16(car, 0x4ee, 0);
        race_record_write_s16(car, 0x4ec, 0);
        race_record_write_s16(car, 0x4ea, 0);
        race_record_write_s16(car, 0x4f8, 9999);
        race_record_write_s16(car, 0x4f6, 9999);
        race_record_write_s16(car, 0x4f4, 9999);
        race_record_write_s16(car, 0x4f2, 9999);
    }
}

static int32_t race_focus_marker_product(int32_t value, int32_t multiplier) {
    return (int32_t)((uint32_t)value * (uint32_t)multiplier);
}

int32_t gpm2_race_focus_marker_update(const uint8_t *car,
                                      int32_t erase_only,
                                      gpm2_race_focus_marker_state_t *marker,
                                      const gpm2_race_focus_marker_in_t *in,
                                      gpm2_race_focus_marker_out_t *out) {
    int16_t state;
    int32_t source_x = 0;
    int32_t source_y = 0;
    int32_t x;
    int32_t y;

    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (car == 0 || marker == 0 || in == 0 || out == 0) {
        return -1;
    }

    state = race_record_read_s16(car, 0x06);
    if (state == 0x87 || state == 0x82 || state == 0x8d || state == 0x8e) {
        return 0;
    }

    if (state == 0x84 || state == 0x86 || state == 0x85) {
        int16_t lane;
        if (in->pit_rows == 0 || in->pit_row_count <= 0) {
            return -1;
        }
        lane = race_record_read_s16(car, 0x578);
        if (lane < 0 || lane >= in->pit_row_count) {
            return -1;
        }
        source_x = in->pit_rows[lane].x;
        source_y = in->pit_rows[lane].y;
        out->used_pit_row = 1;
    } else {
        int32_t position;
        if (in->track_rows == 0 || in->track_row_count <= 0) {
            return -1;
        }
        position = race_record_read_s16(car, 0x04);
        int32_t row = 0;
        out->fallback_row = 1;
        if ((position >> 1) + 0x0c < (int32_t)in->track_row_count &&
            position >= 0x0c) {
            row = (position & ~1) / 2;
            out->fallback_row = 0;
        }
        if (row < 0 || row >= in->track_row_count) {
            return -1;
        }
        source_x = in->track_rows[row].x;
        source_y = in->track_rows[row].y;
        out->used_track_row = row;
    }

    out->source_x = source_x;
    out->source_y = source_y;
    x = race_focus_marker_product(source_x, 267) / 640 + 0x18;
    y = race_focus_marker_product(source_y, 147) / 460 + 0x23;
    out->screen_x = x;
    out->screen_y = y;

    if (marker->valid != 0) {
        out->erase_calls = 1;
        out->erase_x = marker->x - 0x0e;
        out->erase_y = marker->y - 0x0e;
        out->erase_width = 0x1c;
        out->erase_height = 0x1c;
    }
    if (erase_only != 0) {
        return 1;
    }

    marker->color = 220;
    out->line_calls = 4;
    out->lines[0][0] = x - 4;
    out->lines[0][1] = y - 4;
    out->lines[0][2] = x + 4;
    out->lines[0][3] = y + 4;
    out->lines[0][4] = 220;
    out->lines[1][0] = x + 4;
    out->lines[1][1] = y - 4;
    out->lines[1][2] = x - 4;
    out->lines[1][3] = y + 4;
    out->lines[1][4] = 220;
    x--;
    out->lines[2][0] = x - 4;
    out->lines[2][1] = y - 4;
    out->lines[2][2] = x + 4;
    out->lines[2][3] = y + 4;
    out->lines[2][4] = 220;
    out->lines[3][0] = x + 4;
    out->lines[3][1] = y - 4;
    out->lines[3][2] = x - 4;
    out->lines[3][3] = y + 4;
    out->lines[3][4] = 220;

    marker->x = x;
    marker->y = y;
    marker->valid = 1;
    return 1;
}

int32_t gpm2_race_focus_marker_window_update(const uint8_t *car,
                                             int32_t erase_only,
                                             gpm2_race_focus_marker_state_t *marker,
                                             const gpm2_race_focus_marker_window_in_t *in,
                                             gpm2_race_focus_marker_window_out_t *out) {
    int32_t counter = 4;
    int32_t old_counter;
    int32_t marker_result = 0;

    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (car == 0 || marker == 0 || in == 0 || out == 0 || in->marker_in == 0) {
        return -1;
    }

    out->window_lookup_calls = 1;
    if (in->window_index != -1) {
        uint32_t first;
        uint32_t second;
        out->window_activate_calls++;
        if (in->ui_records == 0 || in->ui_record_index < 0 ||
            in->ui_record_index >= in->ui_record_count) {
            return -1;
        }
        out->record_offset = (uint32_t)in->ui_record_index * 21850u;
        memcpy(&first, in->ui_records + out->record_offset, sizeof(first));
        memcpy(&second, in->ui_records + out->record_offset + 4, sizeof(second));
        if (first != 0 && second != 0) {
            out->marker_calls++;
            marker_result = gpm2_race_focus_marker_update(car, erase_only, marker,
                                                          in->marker_in, &out->marker);
            if (marker_result < 0) {
                return -1;
            }
            if (erase_only == 0) {
                out->post_draw_helper_calls = 2;
            }
        }
        out->window_close_calls++;
    }

    out->network_tail_gate_open = in->network_mode == 2 &&
                                  in->network_secondary == 0 &&
                                  (in->freeze_word != 0 || in->session_kind == 5);
    old_counter = counter;
    counter--;
    if (out->network_tail_gate_open && old_counter == 0) {
        counter = 4;
        out->network_message_calls++;
    }
    (void)counter;
    return marker_result == 1;
}

static void race_session_message47(gpm2_race_session_minute_weather_tail_out_t *out,
                                   int32_t code) {
    if (out->message47_count < 2) {
        out->message47_codes[out->message47_count] = code;
    }
    out->message47_count++;
}

static int32_t race_session_weather_action066(const gpm2_race_session_minute_weather_tail_in_t *in,
                                              uint8_t target_weather,
                                              uint8_t current_weather,
                                              gpm2_race_session_minute_weather_tail_out_t *out) {
    gpm2_race_action_message_in_t action_in;
    int32_t slot;
    if (in->network_mode == 0 || in->network_secondary != 0 ||
        (in->network_flags & 8u) != 0) {
        return 0;
    }
    if (out->action066_calls >= 2) {
        return -1;
    }
    memset(&action_in, 0, sizeof(action_in));
    action_in.network_value = in->network_secondary;
    slot = out->action066_calls;
    out->action066_calls++;
    return gpm2_race_action_message(1, 0, 0x66,
                                    (int32_t)(int8_t)target_weather,
                                    (int32_t)(int8_t)current_weather,
                                    &action_in, &out->action066[slot]);
}

int32_t gpm2_race_session_minute_weather_tail(const gpm2_race_session_minute_weather_tail_in_t *in,
                                              gpm2_rng_t *rng,
                                              gpm2_race_session_minute_weather_tail_out_t *out) {
    int32_t action_result;
    int32_t changed;
    uint8_t new_target;

    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (in == 0 || rng == 0 || out == 0 || in->tick_counter == 0 ||
        in->de62_word == 0 || in->minute_counter == 0 || in->d1cc == 0 ||
        in->current_weather == 0 || in->target_weather == 0 ||
        in->weather_minute_counter == 0 || in->weather_mirror == 0) {
        return -1;
    }

    if (*in->tick_counter % 50u == 0u) {
        out->periodic_helper_calls = 1;
    }
    if (*in->tick_counter < 600u) {
        return 1;
    }

    *in->tick_counter = 0;
    *in->de62_word = 0;
    *in->minute_counter = (uint16_t)(*in->minute_counter + 1u);
    out->minute_rollovers = 1;

    if ((int16_t)*in->minute_counter % 5 == 0) {
        if (in->network_mode != 0 && in->network_secondary == 0) {
            out->backup_calls = 1;
        }
        if (in->session_kind == 5u && *in->d1cc == 2u) {
            *in->d1cc = 0;
            out->d1cc_clears = 1;
        }
        if (in->network_mode == 0 || in->network_secondary == 0) {
            out->weather_drift_steps = 1;
            if ((int8_t)*in->current_weather < (int8_t)*in->target_weather) {
                *in->current_weather = (uint8_t)(*in->current_weather + 1u);
                if ((int8_t)*in->current_weather > 3) {
                    race_session_message47(out, 5);
                }
            } else if ((int8_t)*in->current_weather > (int8_t)*in->target_weather) {
                *in->current_weather = (uint8_t)(*in->current_weather - 1u);
            }
            out->refresh_helper_calls++;
            action_result = race_session_weather_action066(in, *in->target_weather,
                                                           *in->current_weather, out);
            if (action_result < 0) {
                return -1;
            }
        }
    }

    if (in->network_mode == 0 || in->network_secondary == 0) {
        *in->weather_minute_counter = (uint8_t)(*in->weather_minute_counter + 1u);
        out->weather_minute_steps = 1;
        if (*in->weather_minute_counter >= in->weather_volatility) {
            *in->weather_minute_counter = 0;
            if ((int8_t)*in->target_weather > 0) {
                out->weather_change_attempts = 1;
                new_target = gpm2_race_weather_step(*in->target_weather, rng, &changed);
                *in->target_weather = new_target;
                if (changed != 0) {
                    out->weather_changes = 1;
                    action_result = race_session_weather_action066(in, *in->target_weather,
                                                                   *in->current_weather, out);
                    if (action_result < 0) {
                        return -1;
                    }
                    *in->weather_mirror = (uint32_t)(int32_t)(int8_t)*in->target_weather;
                    out->weather_mirror_writes = 1;
                    out->region_helper_calls = 1;
                    if ((int8_t)*in->target_weather != 0) {
                        if ((int8_t)*in->target_weather == 1) {
                            race_session_message47(out, 2);
                        } else if ((int8_t)*in->current_weather < 2) {
                            race_session_message47(out, 1);
                        } else if ((int8_t)*in->current_weather > (int8_t)*in->target_weather) {
                            race_session_message47(out, 4);
                        } else {
                            race_session_message47(out, 3);
                        }
                    }
                    out->refresh_helper_calls++;
                }
            }
        }
    }
    return 1;
}

int32_t gpm2_race_screen_update(const gpm2_race_screen_update_in_t *in,
                                gpm2_race_screen_update_out_t *out) {
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (in == 0 || out == 0) {
        return -1;
    }
    if ((in->flags_66e508 & 8u) != 0) {
        return 0;
    }
    if (in->ui_state == 0) {
        return -1;
    }
    out->helper_4877e0_calls = 1;
    if (gpm2_ui_screen_refresh_entry(0, in->ui_state,
                                     &out->screen_refresh) != 1) {
        return -1;
    }
    return 1;
}

int32_t gpm2_race_car_index_queue_clear(uint8_t *count_byte) {
    if (count_byte == 0) {
        return -1;
    }
    *count_byte = 0;
    return 1;
}

int32_t gpm2_race_car_index_queue_append(uint8_t car_index,
                                         uint8_t *queue,
                                         int32_t queue_capacity,
                                         uint8_t *count_byte) {
    if (queue == 0 || count_byte == 0 || queue_capacity <= 0 ||
        *count_byte >= queue_capacity) {
        return -1;
    }
    queue[*count_byte] = car_index;
    *count_byte = (uint8_t)(*count_byte + 1u);
    return 1;
}

int32_t gpm2_race_car_index_queue_remove(int32_t remove_index,
                                         uint8_t *queue,
                                         int32_t queue_capacity,
                                         uint8_t *count_byte) {
    int32_t scan;
    int32_t kept;
    if (queue == 0 || count_byte == 0 || queue_capacity <= 0) {
        return -1;
    }
    if (*count_byte == 0) {
        return 0;
    }
    if (*count_byte > queue_capacity) {
        return -1;
    }
    kept = 0;
    for (scan = 0; scan < *count_byte; scan++) {
        if (scan != remove_index) {
            queue[kept] = queue[scan];
            kept++;
        }
    }
    *count_byte = (uint8_t)(*count_byte - 1u);
    return 1;
}

int32_t gpm2_race_car_index_queue_process_first(const gpm2_race_queue_first_process_in_t *in,
                                                gpm2_race_queue_first_process_out_t *out) {
    const uint8_t *car;
    int32_t car_index;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (in == 0 || out == 0 || in->count_byte == 0) {
        return -1;
    }
    out->count_result = gpm2_race_car_index_queue_count(in->count_byte);
    if (out->count_result < 1) {
        out->helper_5166c0_calls = 1;
        return 1;
    }
    if (in->queue == 0 || in->cars == 0 || in->queue_capacity <= 0 ||
        out->count_result > in->queue_capacity || in->car_count <= 0) {
        return -1;
    }
    car_index = in->queue[0];
    if (car_index >= in->car_count) {
        return -1;
    }
    out->processed_car_index = car_index;
    car = in->cars + (uint32_t)car_index * GPM2_RACE_CAR_RECORD_SIZE;
    out->helper_5131c0_calls = 1;
    out->helper_5131c0_args[0] = race_record_read_s16(car, 0x24);
    out->helper_5131c0_args[1] = car[0x26];
    out->helper_5131c0_args[2] = 1;
    out->remove_calls = 1;
    out->remove_result = gpm2_race_car_index_queue_remove(0, in->queue,
                                                          in->queue_capacity,
                                                          in->count_byte);
    if (out->remove_result == -1) {
        return -1;
    }
    return 1;
}

int32_t gpm2_race_car_index_queue_count(const uint8_t *count_byte) {
    if (count_byte == 0) {
        return -1;
    }
    return *count_byte;
}

int32_t gpm2_race_frame_focus_ordered_tick(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                           int32_t car_count,
                                           uint8_t session_kind,
                                           const gpm2_race_frame_tick_in_t *frame_in,
                                           const gpm2_race_frame_focus_in_t *focus_in,
                                           gpm2_rng_t *rng,
                                           gpm2_race_frame_focus_out_t *out) {
    int32_t erase_result;
    int32_t frame_result;
    int32_t redraw_result;

    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (cars == 0 || frame_in == 0 || focus_in == 0 || rng == 0 || out == 0 ||
        focus_in->marker == 0 || focus_in->window_in == 0) {
        return -1;
    }
    if (focus_in->focus_car_index < 0 || focus_in->focus_car_index >= car_count ||
        focus_in->focus_car_index >= GPM2_RACE_CAR_COUNT) {
        return -1;
    }

    out->erase_calls = 1;
    erase_result = gpm2_race_focus_marker_window_update(cars[focus_in->focus_car_index], 1,
                                                        focus_in->marker,
                                                        focus_in->window_in,
                                                        &out->erase);
    if (erase_result < 0) {
        return -1;
    }
    out->erase_result = erase_result;

    frame_result = gpm2_race_frame_tick(cars, car_count, session_kind,
                                        frame_in, rng, &out->frame);
    if (frame_result < 0) {
        return -1;
    }
    out->frame_result = frame_result;

    if (focus_in->session_tail != 0) {
        out->session_tail_calls = 1;
        if (gpm2_race_session_minute_weather_tail(focus_in->session_tail, rng,
                                                  &out->session_tail) != 1) {
            return -1;
        }
    }

    out->helper_4816f0_calls = 1;
    out->helper_4816f0_result = focus_in->helper_4816f0_result;
    if (focus_in->car_index_queue_count_byte != 0) {
        out->helper_4816f0_result =
            gpm2_race_car_index_queue_count(focus_in->car_index_queue_count_byte);
        if (out->helper_4816f0_result < 0) {
            return -1;
        }
    }
    if (out->helper_4816f0_result < 1) {
        out->helper_528050_calls = 1;
        out->helper_528050_result = focus_in->helper_528050_result;
        if (focus_in->event_queue_count != 0) {
            out->helper_528050_result =
                gpm2_race_event_queue_count(focus_in->event_queue_count);
        }
        if (out->helper_528050_result < 1) {
            out->helper_517190_calls = 1;
            if (focus_in->zero_event_handler != 0) {
                out->helper_517190_result =
                    gpm2_race_zero_event_queue_handler(focus_in->zero_event_handler,
                                                       &out->zero_event_handler);
                if (out->helper_517190_result < 0) {
                    return -1;
                }
            }
        } else {
            out->helper_5272f0_calls = 1;
            if (focus_in->event_queue_sync != 0) {
                out->helper_5272f0_result =
                    gpm2_race_event_queue_sync(focus_in->event_queue_sync,
                                               &out->event_queue_sync);
                if (out->helper_5272f0_result < 0) {
                    return -1;
                }
            }
        }
        if (focus_in->window_in->freeze_word == 0) {
            if (focus_in->field_67d9d6 == 0) {
                out->helper_494020_calls = 1;
                if (focus_in->screen_update != 0) {
                    int32_t update_result = gpm2_race_screen_update(focus_in->screen_update,
                                                                    &out->helper_494020);
                    if (update_result == -1) {
                        return -1;
                    }
                    out->helper_494020_result = update_result;
                }
            }
        } else {
            int32_t lookup_result;
            out->record_lookup_calls = 1;
            lookup_result = gpm2_ui_record_index_from_id(1u,
                                                         focus_in->window_in->ui_records,
                                                         focus_in->window_in->ui_record_count);
            if (lookup_result == -2) {
                return -1;
            }
            out->record_lookup_result = lookup_result;
            out->record_group_calls = 1;
            out->record_group_index = lookup_result;
            if (focus_in->ui_cycle != 0) {
                int32_t group_result = gpm2_ui_record_window_cycle_forward(
                    lookup_result, focus_in->window_in->ui_records,
                    focus_in->window_in->ui_record_count,
                    focus_in->ui_cycle->state,
                    focus_in->ui_cycle->window_visible,
                    focus_in->ui_cycle->client_input,
                    &out->record_group_activation_result,
                    &out->record_group_draw_calls,
                    &out->record_group_client_events,
                    &out->record_group_close_calls);
                if (group_result == -1) {
                    return -1;
                }
                out->record_group_result = group_result;
            }
            out->redraw_calls = 1;
            redraw_result = gpm2_race_focus_marker_window_update(cars[focus_in->focus_car_index], 0,
                                                                 focus_in->marker,
                                                                 focus_in->window_in,
                                                                 &out->redraw);
            if (redraw_result < 0) {
                return -1;
            }
            out->redraw_result = redraw_result;
        }
    } else if (focus_in->positive_branch != 0) {
        int32_t positive_result;
        out->positive_branch_calls = 1;
        positive_result = gpm2_race_positive_queue_branch(
            (const gpm2_race_positive_queue_branch_in_t *)focus_in->positive_branch,
            (gpm2_race_positive_queue_branch_out_t *)focus_in->positive_branch_out);
        out->positive_branch_result = positive_result;
        if (positive_result < 0) {
            return -1;
        }
    }
    return 1;
}

int32_t gpm2_race_action_forward(int32_t arg1,
                                 int32_t arg2,
                                 int32_t arg3,
                                 int32_t arg4,
                                 int32_t arg5,
                                 const gpm2_race_action_forward_in_t *in,
                                 gpm2_race_action_forward_out_t *out) {
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (in == 0 || out == 0) {
        return -1;
    }
    if (in->network_mode == 0 ||
        (in->freeze_word == 0 && in->session_kind != 5u) ||
        (in->network_flags & 8u) != 0u) {
        return 0;
    }
    gpm2_race_action_message_in_t message_in;
    out->inner_calls = 1;
    out->args[0] = arg1;
    out->args[1] = arg2;
    out->args[2] = arg3;
    out->args[3] = arg4;
    out->args[4] = arg5;
    memset(&message_in, 0, sizeof(message_in));
    message_in.car_records = in->car_records;
    message_in.car_count = in->car_count;
    message_in.action107_table = in->action107_table;
    message_in.action107_entry_count = in->action107_entry_count;
    message_in.network_value = in->network_value;
    if (gpm2_race_action_message(arg1, arg2, arg3, arg4, arg5,
                                 &message_in, &out->message) != 1) {
        return -1;
    }
    return 1;
}

static void gpm2_race_action_message_emit(gpm2_race_action_message_out_t *out,
                                          int32_t lead,
                                          int32_t message_id,
                                          int32_t payload_size) {
    gpm2_race_action_message_send_t *send = &out->sends[out->send_calls];
    send->first_arg = lead;
    send->second_arg = 0;
    send->message_id = message_id;
    send->fourth_arg = 0;
    send->payload_pointer_passed = 1;
    send->payload_size = payload_size;
    out->send_calls++;
}

static int32_t gpm2_race_action_message_byte(const uint8_t *bytes,
                                             int32_t total_bytes,
                                             int32_t offset,
                                             uint8_t *value) {
    if (offset < 0 || offset >= total_bytes) {
        return -1;
    }
    *value = bytes[offset];
    return 1;
}

int32_t gpm2_race_action_message(int32_t arg1,
                                 int32_t arg2,
                                 int32_t arg3,
                                 int32_t arg4,
                                 int32_t arg5,
                                 const gpm2_race_action_message_in_t *in,
                                 gpm2_race_action_message_out_t *out) {
    int32_t lead;
    int32_t payload_size;
    int32_t payload[6];
    const uint8_t *car;
    int32_t car_offset;
    int32_t total_bytes;
    int32_t uses_car;
    if (in == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    memset(payload, 0, sizeof(payload));
    lead = arg1 != 0 ? 0x89 : 0x33;
    payload_size = 0x10;
    payload[0] = arg2;
    payload[1] = arg3;
    payload[2] = arg4;
    payload[3] = arg5;
    uses_car = arg3 == 4 || arg3 == 11 || arg3 == 105 || arg3 == 106 || arg3 == 107;
    total_bytes = in->car_count > 0 ? in->car_count * GPM2_RACE_CAR_RECORD_SIZE : 0;
    car_offset = 0;
    car = in->car_records;
    if (uses_car) {
        if (in->car_records == 0 || in->car_count <= 0 ||
            arg2 < 0 || arg2 >= in->car_count) {
            return -1;
        }
        car_offset = arg2 * GPM2_RACE_CAR_RECORD_SIZE;
        car = in->car_records + car_offset;
    }
    if (arg3 == 4) {
        payload[2] = car[0x16];
        payload[3] = race_record_read_s16(car, 0x6e);
        payload[4] = race_record_read_s16(car, 0x70);
        payload[5] = race_record_read_s16(car, 0x72);
        payload_size = 0x18;
    } else if (arg3 == 11) {
        payload[2] = car[0x5e];
        payload[3] = car[0x5f];
        payload[4] = car[0x60];
        payload[5] = car[0x61];
        payload_size = 0x18;
    } else if (arg3 == 105) {
        uint8_t triple_index;
        uint8_t value;
        payload[2] = (int8_t)car[0x7e];
        payload[3] = car[0x21];
        triple_index = car[0x511];
        if (gpm2_race_action_message_byte(in->car_records, total_bytes,
                                          car_offset + 0x519 + (int32_t)triple_index * 3,
                                          &value) != 1) {
            return -1;
        }
        payload[4] = (int8_t)value;
        payload_size = 0x14;
    } else if (arg3 == 106) {
        int32_t dynamic_index;
        uint8_t value;
        dynamic_index = race_record_read_s16(car, 0x80);
        payload[2] = dynamic_index;
        if (gpm2_race_action_message_byte(in->car_records, total_bytes,
                                          car_offset + dynamic_index + 0x19a,
                                          &value) != 1) {
            return -1;
        }
        payload[3] = value;
        if (gpm2_race_action_message_byte(in->car_records, total_bytes,
                                          car_offset + dynamic_index + 0x82,
                                          &value) != 1) {
            return -1;
        }
        payload[4] = value;
        payload[5] = race_record_read_s16(car, 4);
        payload_size = 0x18;
    } else if (arg3 == 107) {
        const uint8_t *entry;
        if (in->action107_table == 0 || arg2 < 0 || arg2 >= in->action107_entry_count) {
            return -1;
        }
        entry = in->action107_table + arg2 * 14;
        payload[2] = race_record_read_s16(car, 0x0c);
        payload[3] = race_record_read_s16(entry, 0);
        payload[4] = race_record_read_s16(entry, 2);
        payload[5] = race_record_read_s16(entry, 4);
        payload_size = 0x18;
    } else if (arg3 == 12 || arg3 == 14) {
        memcpy(&payload[3], &in->network_value, sizeof(in->network_value));
    }
    out->payload_size = payload_size;
    memcpy(out->payload, payload, sizeof(out->payload));
    if (arg3 >= 200) {
        gpm2_race_action_message_emit(out, lead, 0xfe, payload_size);
    }
    if (arg3 >= 100 && in->network_value == 0) {
        gpm2_race_action_message_emit(out, lead, 0xfd, payload_size);
    }
    if (arg3 < 100) {
        gpm2_race_action_message_emit(out, lead, 0xfc, payload_size);
    }
    return 1;
}

int32_t gpm2_race_key_one_icon_cycle(uint8_t *cycle_index,
                                     uint32_t *control_flag,
                                     const gpm2_race_key_one_icon_cycle_in_t *in,
                                     gpm2_race_key_one_icon_cycle_out_t *out) {
    int32_t offset;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (cycle_index == 0 || control_flag == 0 || in == 0 || out == 0) {
        return -1;
    }
    *control_flag = 1;
    out->window_lookup_calls = 1;
    if (*cycle_index == 0) {
        offset = 0;
    } else if (*cycle_index == 1) {
        offset = 1;
    } else if (*cycle_index == 2) {
        offset = 2;
    } else {
        offset = 3;
    }
    out->icon_calls = 1;
    out->icon_code = (in->window_state_result != 0 ? 0x2b : 0x27) + offset;
    out->icon_second_arg = 0;
    *cycle_index = (uint8_t)(*cycle_index + 1u);
    if (*cycle_index >= 4u) {
        *cycle_index = 0;
    }
    out->next_cycle_index = *cycle_index;
    return 1;
}

static int32_t race_control_strip_read_s32(const uint8_t *record, int32_t offset) {
    int32_t value;
    memcpy(&value, record + offset, sizeof(value));
    return value;
}

static const uint8_t *race_control_strip_record(
    const gpm2_race_control_strip_redraw_in_t *in,
    int32_t index) {
    if (in->control_records == 0 || index < 0 || index >= in->control_record_count) {
        return 0;
    }
    return in->control_records + index * GPM2_RACE_CONTROL_RECORD_STRIDE;
}

int32_t gpm2_race_control_strip_redraw(int32_t ignored,
                                       int32_t repaint,
                                       uint32_t *deferred_flag,
                                       const gpm2_race_control_strip_redraw_in_t *in,
                                       gpm2_race_control_strip_redraw_out_t *out) {
    static const int32_t control_ids[GPM2_RACE_CONTROL_STRIP_COUNT] = {
        0x0b, 0x0a, 0x0c, 0x1b, 0x10, 0x1d
    };
    static const int32_t base_cells[5] = { 0x0d, 0x0b, 0x0f, 0x2f, 0x11 };
    static const int32_t activation_ids[4] = { 3, 5, 6, 1 };
    int32_t slot;

    (void)ignored;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (deferred_flag == 0 || in == 0 || out == 0) {
        return -1;
    }
    if (in->freeze_word == 0) {
        return 0;
    }
    if (in->busy_dword != 0) {
        *deferred_flag = 1;
        out->deferred_writes = 1;
        return 0;
    }

    for (slot = 0; slot < GPM2_RACE_CONTROL_STRIP_COUNT; slot++) {
        out->lookup_ids[slot] = control_ids[slot];
    }
    out->lookup_calls = GPM2_RACE_CONTROL_STRIP_COUNT;

    for (slot = 0; slot < 5; slot++) {
        int32_t index = in->lookup_results[slot];
        const uint8_t *record;
        int32_t cell;
        gpm2_race_control_strip_draw_t *draw;
        if (index == -1) {
            continue;
        }
        record = race_control_strip_record(in, index);
        if (record == 0) {
            return -1;
        }
        if ((record[0x38] & 1u) != 0u) {
            continue;
        }
        cell = base_cells[slot];
        if (slot < 4) {
            if (out->activation_calls < 4) {
                out->activation_ids[out->activation_calls] = activation_ids[slot];
            }
            out->activation_calls++;
            if (in->activation_results[slot] != 0) {
                cell--;
            }
        } else if ((in->network_flags & 0x10u) != 0u) {
            cell--;
        }
        draw = &out->draws[out->draw_calls];
        memset(draw, 0, sizeof(*draw));
        draw->control_id = control_ids[slot];
        draw->record_index = index;
        draw->cell_index = cell;
        draw->x = race_control_strip_read_s32(record, 0);
        draw->y = race_control_strip_read_s32(record, 4);
        draw->width = 0x1e;
        draw->height = 0x1c;
        draw->sprite_base = 0x651b80u;
        draw->repaint = repaint != 0;
        out->draw_calls++;
        if (repaint != 0) {
            out->repaint_calls++;
        }
    }

    if (in->network_mode != 0 && in->network_secondary != 0) {
        out->final_network_suppressed = 1;
        return 1;
    }
    slot = 5;
    if (in->lookup_results[slot] != -1) {
        const uint8_t *record = race_control_strip_record(in, in->lookup_results[slot]);
        gpm2_race_control_strip_draw_t *draw;
        if (record == 0) {
            return -1;
        }
        draw = &out->draws[out->draw_calls];
        memset(draw, 0, sizeof(*draw));
        draw->control_id = control_ids[slot];
        draw->record_index = in->lookup_results[slot];
        draw->cell_index = (in->network_flags & 0x100u) != 0u ? 0x25 : 0x24;
        draw->x = race_control_strip_read_s32(record, 0);
        draw->y = race_control_strip_read_s32(record, 4);
        draw->width = 0x1e;
        draw->height = 0x1c;
        draw->sprite_base = 0x651b80u;
        draw->repaint = repaint != 0;
        out->draw_calls++;
        if (repaint != 0) {
            out->repaint_calls++;
        }
    }
    return 1;
}


int32_t gpm2_race_frame_timer_stop(const gpm2_race_frame_timer_stop_in_t *in,
                                   gpm2_race_frame_timer_stop_out_t *out) {
    int32_t strip_result;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
        out->field638cf4_write = -1;
    }
    if (in == 0 || out == 0 || in->flags_66e508 == 0 ||
        in->field_66d3b8 == 0 || in->field_638cf4 == 0) {
        return -1;
    }
    if (in->redraw_callback_695f00 == 0x481250u &&
        (in->strip_in == 0 || in->strip_deferred_flag == 0)) {
        return -1;
    }

    *in->field_66d3b8 = 0;
    out->field66d3b8_writes = 1;
    if (*in->field_638cf4 == 0) {
        uint32_t latched = (*in->flags_66e508 & 0x100u) != 0u ? 1u : 0u;
        *in->field_638cf4 = latched;
        out->field638cf4_write = (int32_t)latched;
    }
    *in->flags_66e508 = (uint16_t)(*in->flags_66e508 & 0xfeffu);
    out->timer_stop_calls = 1;

    if (in->redraw_callback_695f00 == 0x481250u) {
        out->control_strip_calls = 1;
        out->control_strip_first_arg = 0;
        out->control_strip_repaint_arg = 1;
        strip_result = gpm2_race_control_strip_redraw(0, 1,
                                                      in->strip_deferred_flag,
                                                      in->strip_in,
                                                      &out->control_strip);
        out->control_strip_result = strip_result;
        if (strip_result < 0) {
            return -1;
        }
    }
    return 1;
}


static void race_control_table_write_u32(uint8_t *record, int32_t offset, uint32_t value) {
    record[offset] = (uint8_t)(value & 0xffu);
    record[offset + 1] = (uint8_t)((value >> 8) & 0xffu);
    record[offset + 2] = (uint8_t)((value >> 16) & 0xffu);
    record[offset + 3] = (uint8_t)((value >> 24) & 0xffu);
}

int32_t gpm2_media_playback_stop(const gpm2_media_stop_in_t *in,
                                 gpm2_media_stop_out_t *out) {
    uint16_t device;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (in == 0 || out == 0 || in->device_id_7191f4 == 0 || in->field_61b23c == 0) {
        return -1;
    }
    device = *in->device_id_7191f4;
    if (device != 0) {
        out->mci_calls = 1;
        out->mci_args[0] = device;
        out->mci_args[1] = 0x808;
        out->mci_args[2] = 2;
        out->mci_args[3] = 0;
    }
    *in->field_61b23c = 0;
    out->field61b23c_writes = 1;
    return 1;
}

int32_t gpm2_media_device_close(const gpm2_media_close_in_t *in,
                                gpm2_media_close_out_t *out) {
    gpm2_media_stop_in_t stop_in;
    uint16_t device;
    int32_t result;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (in == 0 || out == 0 || in->device_id_7191f4 == 0 || in->field_61b23c == 0) {
        return -1;
    }
    stop_in.device_id_7191f4 = in->device_id_7191f4;
    stop_in.field_61b23c = in->field_61b23c;
    result = gpm2_media_playback_stop(&stop_in, &out->stop);
    out->stop_calls = 1;
    if (result < 0) {
        return -1;
    }
    device = *in->device_id_7191f4;
    if (device != 0) {
        out->close_mci_calls = 1;
        out->close_mci_args[0] = device;
        out->close_mci_args[1] = 0x804;
        out->close_mci_args[2] = 2;
        out->close_mci_args[3] = 0;
        *in->device_id_7191f4 = 0;
        out->device_id_writes = 1;
    }
    return 1;
}

static int16_t race_command_driver_index(const gpm2_race_command_processor_in_t *in,int32_t car_index){
 if(car_index<0)return -1;
 return race_record_read_s16(in->car_records,car_index*1542+0x22);
}

static int32_t race_command_driver_byte(const gpm2_race_command_processor_in_t *in,int32_t car_index){
 int16_t driver=race_command_driver_index(in,car_index);
 if(driver<0)return -1;
 return (int8_t)in->driver_records[(int32_t)driver*174];
}

static void race_command_resolve_driver(const gpm2_race_command_processor_in_t *in,gpm2_race_command_processor_out_t *out,int32_t car_index){
 gpm2_race_driver_name_t resolved;int16_t driver=race_command_driver_index(in,car_index);
 if(driver>=0){
  gpm2_race_driver_name_resolve(in->driver_records,driver,in->normal_driver_names,in->special_driver_names,&resolved);
  if(out->driver_name_events<2)out->driver_name_order[out->driver_name_events]=driver;
  out->driver_name_events++;
 }
}

static int32_t race_commentary_number_sound(const char *prefix,int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){
 if(!in||!out||!in->sound_5caf70)return -1;memset(out,0,sizeof(*out));
 sprintf_s(out->filename,sizeof(out->filename),"%s%d.wav!",prefix,value);out->itoa_events=1;out->strcat_events=2;out->strcpy_events=1;
 out->append_mode=append!=0;
 if(!out->append_mode){strcpy_s((char *)in->sound_5caf70,128,out->filename);out->strcpy_events++;}
 else{strcat_s((char *)in->sound_5caf70,128,out->filename);out->strcat_events++;}
 strcpy_s(out->sound_result,sizeof(out->sound_result),(const char *)in->sound_5caf70);
 return 1;
}

static void race_commentary_title_boundary(const gpm2_race_commentary_title_in_t *in,gpm2_race_commentary_title_out_t *out){
 out->setwindowtext_events=1;out->setwindowtext_args[0]=in->window_6e932c;out->setwindowtext_args[1]=1;
}

int32_t gpm2_race_commentary_sleep_tick(const gpm2_race_commentary_title_in_t *in,gpm2_race_commentary_title_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->sleep_events=1;out->sleep_arg=3;return 1;
}

int32_t gpm2_race_commentary_sound_on_title(const gpm2_race_commentary_title_in_t *in,gpm2_race_commentary_title_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->sprintf_events=1;
 sprintf_s(out->title,sizeof(out->title),"S-ON:restart_sound=%d    last_music_index=%d",in->restart_sound_5caf60,in->last_music_index_61b258);
 race_commentary_title_boundary(in,out);return 1;
}

int32_t gpm2_race_commentary_sound_off_title(int32_t index,const gpm2_race_commentary_title_in_t *in,gpm2_race_commentary_title_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->sprintf_events=1;
 sprintf_s(out->title,sizeof(out->title),"S-OFF:restart_sound=%d    last_music_index=%d  index=%d",in->restart_sound_5caf60,in->last_music_index_61b258,index);
 race_commentary_title_boundary(in,out);return 1;
}

static int32_t race_commentary_plain_sound(const char *prefix,int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){
 if(!in||!out||!in->sound_5caf70)return -1;memset(out,0,sizeof(*out));
 sprintf_s(out->filename,sizeof(out->filename),"%s%d.wav!",prefix,value);out->itoa_events=1;out->strcat_events=2;out->strcpy_events=1;out->append_mode=append!=0;
 if(!out->append_mode){strcpy_s((char *)in->sound_5caf70,128,out->filename);out->strcpy_events++;}else{strcat_s((char *)in->sound_5caf70,128,out->filename);out->strcat_events++;}
 strcpy_s(out->sound_result,sizeof(out->sound_result),(const char *)in->sound_5caf70);return 1;
}

int32_t gpm2_race_commentary_fspin_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_plain_sound("fspin",value,append,in,out);}
int32_t gpm2_race_commentary_fblow_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_plain_sound("fblow",value,append,in,out);}
int32_t gpm2_race_commentary_ftwoc_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_plain_sound("ftwoc",value,append,in,out);}
int32_t gpm2_race_commentary_ftens_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_plain_sound("ftens",value,append,in,out);}
int32_t gpm2_race_commentary_fcheq_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_plain_sound("fcheq",value,append,in,out);}
int32_t gpm2_race_commentary_false_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_plain_sound("false",value,append,in,out);}
int32_t gpm2_race_commentary_stall_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_plain_sound("stall",value,append,in,out);}
int32_t gpm2_race_commentary_pass_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_plain_sound("pass",value,append,in,out);}
int32_t gpm2_race_commentary_weat_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_plain_sound("weat",value,append,in,out);}
int32_t gpm2_race_commentary_form_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_plain_sound("form",value,append,in,out);}
int32_t gpm2_race_commentary_intro_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_plain_sound("intro",value,append,in,out);}
int32_t gpm2_race_commentary_ord_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_plain_sound("ord",value,append,in,out);}

static int32_t race_commentary_lane_sound(const char *prefix,int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){
 static const char letters[5]="abcd";char suffix[2];
 if(!in||!out||!in->sound_5caf70)return -1;memset(out,0,sizeof(*out));suffix[0]=0;suffix[1]=0;
 lane=(int8_t)lane;lane--;if(lane>=0&&lane<=3)suffix[0]=letters[lane];
 sprintf_s(out->filename,sizeof(out->filename),"%s%d%s.wav!",prefix,value,suffix);out->itoa_events=1;out->strcat_events=2;out->strcpy_events=1;out->append_mode=append!=0;
 if(!out->append_mode){strcpy_s((char *)in->sound_5caf70,128,out->filename);out->strcpy_events++;}else{strcat_s((char *)in->sound_5caf70,128,out->filename);out->strcat_events++;}
 strcpy_s(out->sound_result,sizeof(out->sound_result),(const char *)in->sound_5caf70);return 1;
}

int32_t gpm2_race_commentary_fpits_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_lane_sound("fpits",value,append,lane,in,out);}
int32_t gpm2_race_commentary_pit_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_lane_sound("pit",value,append,lane,in,out);}
int32_t gpm2_race_commentary_fover_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_lane_sound("fover",value,append,lane,in,out);}
int32_t gpm2_race_commentary_ftyre_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_lane_sound("ftyre",value,append,lane,in,out);}

int32_t gpm2_race_commentary_reti_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_lane_sound("reti",value,append,lane,in,out);}
int32_t gpm2_race_commentary_early_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_lane_sound("early",value,append,lane,in,out);}
int32_t gpm2_race_commentary_midd_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_lane_sound("midd",value,append,lane,in,out);}
int32_t gpm2_race_commentary_endd_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_lane_sound("endd",value,append,lane,in,out);}
int32_t gpm2_race_commentary_send_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_lane_sound("send",value,append,lane,in,out);}
int32_t gpm2_race_commentary_rend_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_lane_sound("rend",value,append,lane,in,out);}
int32_t gpm2_race_commentary_time_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_lane_sound("time",value,append,lane,in,out);}
static int32_t race_commentary_pair_lane_sound(const char *prefix,int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){
 char suffix[2];if(!in||!out||!in->sound_5caf70)return -1;memset(out,0,sizeof(*out));suffix[0]=0;suffix[1]=0;
 lane=(int8_t)lane;if(lane==1)suffix[0]='a';else if(lane==2)suffix[0]='b';
 sprintf_s(out->filename,sizeof(out->filename),"%s%d%s.wav!",prefix,value,suffix);out->itoa_events=1;out->strcat_events=2;out->strcpy_events=1;out->append_mode=append!=0;
 if(!out->append_mode){strcpy_s((char *)in->sound_5caf70,128,out->filename);out->strcpy_events++;}else{strcat_s((char *)in->sound_5caf70,128,out->filename);out->strcat_events++;}
 strcpy_s(out->sound_result,sizeof(out->sound_result),(const char *)in->sound_5caf70);return 1;
}

int32_t gpm2_race_commentary_qual_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_pair_lane_sound("qual",value,append,lane,in,out);}
int32_t gpm2_race_commentary_seas_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_pair_lane_sound("seas",value,append,lane,in,out);}
int32_t gpm2_race_commentary_race_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){
 static const char letters[5]="abcd";char suffix[2];char number[24];
 if(!in||!out||!in->sound_5caf70)return -1;memset(out,0,sizeof(*out));suffix[0]=0;suffix[1]=0;number[0]=0;
 if(value>0)sprintf_s(number,sizeof(number),"%d",value);
 lane=(int8_t)lane;lane--;if(lane>=0&&lane<=3)suffix[0]=letters[lane];
 sprintf_s(out->filename,sizeof(out->filename),"race%s%s.wav!",number,suffix);out->itoa_events=value>0;out->strcat_events=2;out->strcpy_events=1;out->append_mode=append!=0;
 if(!out->append_mode){strcpy_s((char *)in->sound_5caf70,128,out->filename);out->strcpy_events++;}else{strcat_s((char *)in->sound_5caf70,128,out->filename);out->strcat_events++;}
 strcpy_s(out->sound_result,sizeof(out->sound_result),(const char *)in->sound_5caf70);return 1;
}

static int32_t race_commentary_ordinal_sound(const char *prefix,int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){
 if(!in||!out||!in->sound_5caf70)return -1;memset(out,0,sizeof(*out));value++;
 if(value>0x10){if(in->overflow_61b260==0)return -1;*in->overflow_61b260=1;}
 sprintf_s(out->filename,sizeof(out->filename),"%s%d.wav!",prefix,value);out->itoa_events=1;out->strcat_events=2;out->strcpy_events=1;out->append_mode=append!=0;
 if(!out->append_mode){strcpy_s((char *)in->sound_5caf70,128,out->filename);out->strcpy_events++;}else{strcat_s((char *)in->sound_5caf70,128,out->filename);out->strcat_events++;}
 strcpy_s(out->sound_result,sizeof(out->sound_result),(const char *)in->sound_5caf70);return 1;
}

int32_t gpm2_race_commentary_th_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_ordinal_sound("th",value,append,in,out);}
int32_t gpm2_race_commentary_pos_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_ordinal_sound("pos",value,append,in,out);}

static uint32_t race_sound_le32(const uint8_t *p);

static void race_network_misc_init(gpm2_network_misc_helpers_out_t *out){memset(out,0,sizeof(*out));out->entered=1;out->result=1;}
static void race_timer_dialog_init(const gpm2_network_timer_dialog_in_t *in,gpm2_network_timer_dialog_out_t *out){(void)in;memset(out,0,sizeof(*out));out->entered=1;out->result=1;}
int32_t gpm2_network_progress_paint(const gpm2_network_progress_paint_in_t *in,gpm2_network_progress_paint_out_t *out){
 int32_t x,w,base,mid;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->getdc_events=1;out->clientrect_events=1;out->viewport_events=1;x=in->client_left+15;w=(in->client_right-in->client_left)-2*x;base=in->viewport_x*3+5;mid=in->viewport_x+(in->viewport_x/2)+in->viewport_x;out->x_margin=x;out->bar_width=w;out->y_base=base;out->y_mid=mid;
 if(in->progress!=in->old_55dbec){
  int32_t pw=w;out->fillrect_brushes[out->fillrect_events++]=in->brush4;
  if(in->progress<=in->total&&in->total>0&&in->progress>0){pw=(int32_t)(((int64_t)in->progress*w)/in->total);if(pw>=x)out->fillrect_brushes[out->fillrect_events++]=in->brush2;else pw=0;}else pw=0;
  out->progress_fill_width=pw;out->loadstring_events=1;if(in->format_text&&strstr(in->format_text,"%d"))snprintf(out->text,sizeof(out->text),in->format_text,in->progress,in->total);else snprintf(out->text,sizeof(out->text),"%d/%d",in->progress,in->total);out->textout_events=1;out->textout_args[0]=(int32_t)in->hdc;out->textout_args[1]=x;out->textout_args[2]=base-in->viewport_x-0x14;out->textout_args[3]=(int32_t)strlen(out->text);out->textout_args[4]=1;
 }
 out->releasedc_events=1;out->copied[0]=(uint32_t)in->field30;out->copied[1]=(uint32_t)in->field40;out->copied[2]=(uint32_t)in->progress;out->copied[3]=(uint32_t)in->field38;out->copied[4]=(uint32_t)in->field4c;out->copied[5]=(uint32_t)in->total;out->copied[6]=(uint32_t)(uint8_t)in->field5a;out->result=1;return 1;
}

int32_t gpm2_network_timer_callback_508210(const gpm2_network_timer_chain_in_t *in,gpm2_network_timer_chain_out_t *out){if(!in||!out)return -1;memset(out,0,sizeof(*out));out->killtimer_events=1;out->killtimer_args[0][0]=0;out->killtimer_args[0][1]=in->timer_55d424;out->local_one=1;out->prep507f10_events=1;out->prep507f10_args[0]=0xfe;out->prep507f10_args[1]=0;out->prep507f10_args[2]=1;out->prep507f10_args[3]=0x508270;out->settimer_events=1;out->settimer_args[0]=0;out->settimer_args[1]=1;out->settimer_args[2]=0x7d0;out->settimer_args[3]=in->timer_proc_55d420;out->timer_after=in->timer_55d424;out->result=1;return 1;}
int32_t gpm2_network_timer_record_508270(const gpm2_network_timer_chain_in_t *in,gpm2_network_timer_chain_out_t *out){if(!in||!out)return -1;memset(out,0,sizeof(*out));if(in->record_field10==1)out->helper508290_events=1;out->result=1;return 1;}

int32_t gpm2_network_teardown_if_null(uint32_t arg0,const gpm2_network_setup_helpers_in_t *in,gpm2_network_setup_helpers_out_t *out){if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;if(!arg0){out->teardown_events=1;out->helper504ca0_events=1;out->helper43b8a0_events=1;}out->result=1;return 1;}
int32_t gpm2_network_timing_reset(const gpm2_network_setup_helpers_in_t *in,gpm2_network_setup_helpers_out_t *out){if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->value_57b3c8=10;out->value_55dbcc=10;out->value_57b3cc=0;out->value_57b294=0;out->byte_55dbd0=0;out->byte_71b940=0;out->byte_54e7fa=in->local_player_flag==1?1:0;out->result=1;return 1;}
int32_t gpm2_network_runtime_pair(gpm2_network_setup_helpers_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->runtime538940_events=1;out->runtime538730_events=1;out->result=1;return 1;}
int32_t gpm2_network_object_metric(const gpm2_network_setup_helpers_in_t *in,gpm2_network_setup_helpers_out_t *out){int32_t v;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;if(!in->object_present){out->result=0;return 0;}out->object_callback_events=1;v=in->metric_18;if(in->sign_0c<0)v=-v;out->result=v;return v;}
int32_t gpm2_network_dead_timer_start(gpm2_network_setup_helpers_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->helper44c2b0_events=1;out->result=1;return 1;}

int32_t gpm2_network_retry_watch(const gpm2_network_retry_watch_in_t *in,gpm2_network_retry_watch_out_t *out){
 uint8_t count;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->compare_events=1;count=in->count_55dbd0;if(in->compare_result==0){count=(uint8_t)(count+1);if(count>=3){out->serializer_events=1;out->serializer_args[0]=4;out->serializer_args[1]=0;}}out->count_after=count;out->result=1;return 1;
}

int32_t gpm2_network_player_broadcast(const gpm2_network_player_broadcast_in_t *in,gpm2_network_player_broadcast_out_t *out){
 uint32_t i;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;if(in->local_index<4){size_t n=strlen((const char *)in->player_names[in->local_index]);if(n>100)n=100;memcpy(out->text,in->player_names[in->local_index],n);memcpy(out->text+n,": ",3);}
 if(in->edit_text){size_t have=strlen(out->text),n=strlen(in->edit_text);if(have+n>=sizeof(out->text))n=sizeof(out->text)-have-1;memcpy(out->text+have,in->edit_text,n);out->text[have+n]=0;}out->sendmessage_events=1;
 for(i=0;i<in->player_count&&i<4;i++){
  if(i==in->local_index||(in->mask_71b970&(1u<<i))){uint32_t *a=out->root_args[out->root_events];a[0]=0;a[1]=1;a[2]=i;a[3]=0;a[4]=1;out->recipients[out->root_events]=i;out->root_events++;}
 }
 if(in->flag_71b968)out->sleep_events=1;if(in->flag_71b964)out->helper4f50e0_events=1;out->result=1;return 1;
}

int32_t gpm2_network_flag_set_506680(gpm2_network_misc_helpers_out_t *out){if(!out)return -1;race_network_misc_init(out);out->stored[0]=1;return 1;}
int32_t gpm2_network_flag_clear_5066a0(gpm2_network_misc_helpers_out_t *out){if(!out)return -1;race_network_misc_init(out);out->stored[0]=0;return 1;}

int32_t gpm2_network_timer_proc(const gpm2_network_timer_dialog_in_t *in,gpm2_network_timer_dialog_out_t *out){
 if(!in||!out)return -1;race_timer_dialog_init(in,out);out->killtimer_events=1;out->killtimer_args[0]=0;out->killtimer_args[1]=in->timer_55d424;out->forward_events=1;out->forward_args[0]=0xfe;out->forward_args[1]=0;out->forward_args[2]=1;out->forward_args[3]=0x508270;out->settimer_events=1;out->settimer_args[0]=0;out->settimer_args[1]=1;out->settimer_args[2]=0x7d0;out->settimer_args[3]=in->timer_proc_55d420;out->timer_after=1;return 1;
}
int32_t gpm2_network_timer_record_callback(const gpm2_network_timer_dialog_in_t *in,gpm2_network_timer_dialog_out_t *out){if(!in||!out)return -1;race_timer_dialog_init(in,out);if(in->record_field10==1)out->teardown_events=1;return 1;}
int32_t gpm2_network_timer_dialog_launch(const gpm2_network_timer_dialog_in_t *in,gpm2_network_timer_dialog_out_t *out){if(!in||!out)return -1;race_timer_dialog_init(in,out);out->dialog_events=1;out->dialog_args[0]=in->instance_6e932c;out->dialog_args[1]=0x71;out->dialog_args[2]=in->parent_57b2c4;out->dialog_args[3]=0x5082f0;out->dialog_args[4]=0;return 1;}
int32_t gpm2_network_timer_dialog_proc(const gpm2_network_timer_dialog_in_t *in,gpm2_network_timer_dialog_out_t *out){
 if(!in||!out)return -1;race_timer_dialog_init(in,out);
 if(in->message==0x110){out->dialog_handle_final=in->window;out->center_events=1;out->settext_events=1;out->show_events=1;out->settimer_events=1;out->settimer_args[0]=in->window;out->settimer_args[1]=1;out->settimer_args[2]=0x7d0;out->settimer_args[3]=0;out->result=1;return 1;}
 if(in->message==0x113){out->root_events=1;out->root_args[0]=9;out->root_args[1]=0;out->root_args[2]=0;out->root_args[3]=0;out->root_args[4]=in->arg_56c6a8;out->result=1;return 1;}
 if(in->message==0xf){out->paint_events=1;out->result=1;return 1;}
 if(in->message==0x204){out->enddialog_events=1;out->result=1;return 1;}
 if(in->message==0x10){out->dialog_handle_final=0;out->killtimer_events=1;out->killtimer_args[0]=in->window;out->killtimer_args[1]=in->dialog_timer_56c6a4;out->result=1;return 1;}
 if(in->message==0x44){out->result=0x44;return 0x44;}
 out->result=0;return 0;
}

int32_t gpm2_network_player_add(const gpm2_network_player_add_in_t *in,gpm2_network_player_add_out_t *out){
 uint32_t index;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;memcpy(out->table_after,in->table_before,sizeof(out->table_after));if(in->player_count>=4)return -1;index=(uint32_t)(int16_t)(in->record[2]|((uint16_t)in->record[3]<<8));out->selected_index=index;if(index<4)memcpy(out->table_after[index],in->record,34);out->result=(int32_t)index;return (int32_t)index;
}

int32_t gpm2_network_destroy_window(const gpm2_network_misc_helpers_in_t *in,gpm2_network_misc_helpers_out_t *out){if(!in||!out)return -1;race_network_misc_init(out);if(!in->window_57b2d2){out->result=0;return 0;}out->destroy_events=1;out->destroy_arg=in->window_57b2d2;out->destroy_result=1;out->result=1;return 1;}
int32_t gpm2_network_callback_set3(uint32_t a1,uint32_t a2,uint32_t a3,gpm2_network_misc_helpers_out_t *out){if(!out)return -1;race_network_misc_init(out);out->stored[0]=a1;out->stored[1]=a2;out->stored[2]=a3;return 1;}
int32_t gpm2_network_callback_set_owner(uint32_t a1,gpm2_network_misc_helpers_out_t *out){if(!out)return -1;race_network_misc_init(out);out->stored[0]=a1;return 1;}
int32_t gpm2_network_callback_set_object(uint32_t a1,gpm2_network_misc_helpers_out_t *out){if(!out)return -1;race_network_misc_init(out);out->stored[1]=a1;return 1;}
int32_t gpm2_network_callback_set_extra(uint32_t a1,gpm2_network_misc_helpers_out_t *out){if(!out)return -1;race_network_misc_init(out);out->stored[2]=a1;return 1;}
int32_t gpm2_network_timer_teardown(const gpm2_network_misc_helpers_in_t *in,gpm2_network_misc_helpers_out_t *out){if(!in||!out)return -1;race_network_misc_init(out);out->killtimer_events=1;out->killtimer_args[0]=0;out->killtimer_args[1]=in->timer_55d424;out->dialog_teardown_events=1;return 1;}

int32_t gpm2_network_shutdown_notify(const gpm2_network_shutdown_notify_in_t *in,gpm2_network_shutdown_notify_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;if(!in->network_mode){out->result=1;return 1;}if(in->flag_66dc37){out->record_events=1;out->record_args[0]=0xfe;out->record_args[1]=0;out->record_args[2]=1;out->record_args[3]=0x502670;out->record_value=0x75;}else{out->dialog_teardown_events=1;out->helper5025b0_events=1;}out->result=1;return 1;
}

int32_t gpm2_network_confirm_proc(const gpm2_network_confirm_proc_in_t *in,gpm2_network_confirm_proc_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;
 if(in->message==0x110){out->center_events=1;out->set_text_events=1;out->show_events=1;out->result=1;return 1;}
 if(in->message==0x111){if((in->wparam&0xffff)==0x403){out->enddialog_events=1;out->enddialog_result=0;out->result=1;return 1;}return 0;}
 if(in->message==0x44){out->pump_events=1;return 0;}
 if(in->message==0xf){memcpy(out->rect_after,in->rect,sizeof(out->rect_after));out->beginpaint_events=1;out->clientrect_events=1;out->rect_after[0]+=10;out->rect_after[1]+=20;out->rect_after[2]-=20;out->rect_after[3]-=40;out->drawtext_events=1;out->drawtext_flags=0x110;out->endpaint_events=1;return 0;}
 return 0;
}

int32_t gpm2_network_file_copy(const gpm2_network_file_copy_in_t *in,gpm2_network_file_copy_out_t *out){
 uint32_t size;int iter;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->source_open_events=1;if(in->source_open_result==-1)return in->errno_value;out->dest_open_events=1;out->dest_open_flags[0]=0x8502;if(in->dest_open_result==-1){if(in->open_errno!=0x11)return in->open_errno;out->dest_open_events=2;out->dest_open_flags[1]=0x8302;if(in->dest_open_fallback==-1)return in->open_errno;}
 size=0xff00;out->filelength_events=2;if(in->file_size<size)size=in->file_size;out->allocation_events=1;out->allocation_sizes[0]=size;if(in->allocation_fail){size=0x2ee0;out->allocation_events=2;out->allocation_sizes[1]=size;return 12;}
 for(iter=0;iter<4;iter++){
  int32_t rd=in->read_results[iter],wr;if(rd<=0)break;if(in->eof_after[iter]&&iter>0)break;out->read_events++;if(rd==-1)return in->errno_value;out->copy_sizes[iter]=(uint32_t)rd;wr=in->write_results[iter];out->write_events++;if(wr==-1)return in->errno_value;if(in->eof_after[iter])break;
 }
 out->close_events=2;out->free_events=1;out->result=0;return 0;
}

int32_t gpm2_network_confirm_dialog(const gpm2_network_confirm_dialog_in_t *in,gpm2_network_confirm_dialog_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;if(in->active_56c744){out->early_exit=1;out->result=1;return 1;}memcpy(out->copied_first,in->first,32);memcpy(out->copied_second,in->second,32);out->proc_value=0x50a1d0;out->dialog_events=1;out->dialog_args[0]=in->instance_6e932c;out->dialog_args[1]=0x88;out->dialog_args[2]=in->parent_57b2c4;out->dialog_args[3]=0x50a1d0;out->dialog_args[4]=0;out->active_final=0;out->result=1;return 1;
}

int32_t gpm2_network_queue_purge(const gpm2_network_queue_purge_in_t *in,gpm2_network_queue_purge_out_t *out){
 uint8_t slots[3][127];uint32_t q,i=0,sp=0,stride,validators=0;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;if(!in->network_mode){out->early_exit=1;out->result=1;return 1;}memcpy(slots,in->slots,sizeof(slots));q=in->queue_count;if(in->network_mode==2)out->legacy_events=1;out->initial_log_events=1;stride=q*127;
 while(i<q&&i<3){
  uint8_t *slot=slots[sp];int keep=0;if(slot[4]==2){uint32_t value=(uint32_t)slot[7]|((uint32_t)slot[8]<<8)|((uint32_t)slot[9]<<16)|((uint32_t)slot[10]<<24);int valid=in->validator_results[validators&3];validators++;if(valid||(value==0x33&&slot[0x19]==0x66&&slot[0x1a]==0&&slot[0x1b]==0&&slot[0x1c]==0))keep=1;}
  if(keep){sp++;if(sp>=3)sp=2;}
  else{uint32_t amount=stride>=127?stride-127:0;uint32_t movebytes=amount;if(movebytes>127)movebytes=127;if(sp<2)memmove(slots[sp],slots[sp+1],movebytes);out->delete_events++;q=(uint32_t)((int32_t)q-1);if((int32_t)q<0)q=0;}
  stride=stride>=127?stride-127:0;i++;
 }
 memcpy(out->slots_after,slots,sizeof(slots));out->queue_after=q;out->final_log_events=1;out->result=1;return 1;
}

int32_t gpm2_network_type96_forward(const gpm2_network_mode_forward_in_t *in,gpm2_network_mode_forward_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;if(in->network_mode){out->root_events=1;out->root_args[0]=0x60;out->root_args[1]=0;out->root_args[2]=in->a1;out->root_args[3]=0;out->root_args[4]=1;out->root_args[5]=0xc;out->root_payload[0]=in->a2;out->root_payload[1]=in->a3;out->root_payload[2]=in->a4;}out->result=1;return 1;
}
int32_t gpm2_network_mode_purge_dispatch(const gpm2_network_mode_forward_in_t *in,gpm2_network_mode_forward_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;if(in->network_mode){if(in->network_mode==2)out->legacy_events=1;else out->purge_events=1;}out->result=1;return 1;
}
int32_t gpm2_network_reset_display(const gpm2_network_reset_display_in_t *in,gpm2_network_reset_display_out_t *out){
 uint32_t res;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->helper5066c0_events=1;out->queue_count_final=0;out->helper504cf0_events=1;out->dialog_teardown_events=1;res=0x3b60;if(in->reason==1)res=0x3b65;else if(in->reason==2)res=0x3b64;else if(in->reason==3)res=0x3b66;out->resource_id=res;out->loadstring_events=1;out->text_events=1;out->helper43b8a0_events=1;out->result=1;return 1;
}

int32_t gpm2_network_transfer_receive(const gpm2_network_transfer_in_t *in,gpm2_network_transfer_out_t *out){
 int32_t len,type,sender;uint16_t expected;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;if(!in->handler_len){out->result=0;return 0;}out->ack_events=1;out->receive_events=1;
 len=(int8_t)in->header[0];sender=(int8_t)in->header[3];type=(int8_t)in->header[4];if(len>5)len-=5;if(len>0x500){out->result=0;return 0;}out->payload_len=(uint32_t)len;out->payload_receive_events=1;out->packet_type=(uint8_t)type;out->packet_sender=(uint8_t)sender;expected=(uint16_t)(((uint16_t)in->header[1]<<8)|in->header[2]);
 if(len<1){out->response_events=1;out->response[0]=0xa1;out->result=0;return 0;}
 if(expected!=in->checksum_value){out->checksum_fail=1;out->response_events=1;out->response[0]=0xa1;out->result=0;return 0;}
 out->response_events=1;out->response[0]=0x97;out->response[1]=(uint8_t)type;
 if(type<1||type>10){out->lane=0;out->result=1;return 1;}out->lane=type;
 switch(type){
 case 1:
  if(in->network_mode){out->serializer_events=1;out->serializer_args[0][0]=1;out->serializer_args[0][1]=0;}else{out->queue_process_events=1;}
  break;
 case 2:out->root_dispatch_events=1;break;
 case 3:out->root_dispatch_events=1;break;
 case 4:out->session_copy_events=1;out->join_dialog_events=1;break;
 case 5:case 6:if(in->callback_present)out->object_callback_events=1;break;
 case 7:
  if(in->network_mode){out->serializer_events=1;out->serializer_args[0][0]=1;out->serializer_args[0][1]=0;}
  else{out->queue_process_events=1;}
  break;
 case 10:if(!in->network_mode)out->state_71b99c=1;break;
 default:break;
 }
 out->result=1;return 1;
}

int32_t gpm2_network_submit(const gpm2_network_submit_in_t *in,gpm2_network_submit_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;
 if(in->network_mode==0x63||in->network_mode==1){uint32_t n=in->payload_len<32?in->payload_len:32;out->buffered_type=in->type;memcpy(out->buffered_payload,in->payload,n);out->serializer_events=1;out->serializer_args[0][0]=in->alternate?6:5;out->serializer_args[0][1]=in->payload_len+1;}
 else{out->root_events=1;out->root_args[0]=in->type;out->root_args[1]=0;out->root_args[2]=0xfe;out->root_args[3]=0;out->root_args[4]=1;out->root_args[5]=in->payload_len;}
 out->result=1;return 1;
}

int32_t gpm2_network_end_dialog(const gpm2_network_end_dialog_in_t *in,gpm2_network_end_dialog_out_t *out){if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;if(in->dialog_56c6a0){out->enddialog_events=1;out->enddialog_args[0][0]=in->dialog_56c6a0;out->enddialog_args[0][1]=0;}out->result=1;return 1;}

int32_t gpm2_network_status_dispatch(const gpm2_network_status_dispatch_in_t *in,gpm2_network_status_dispatch_out_t *out){
 uint8_t type,queued;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;type=in->type;queued=in->type4_queued;
 if(in->busy_initial==1){out->log_events=1;out->queue_insert_events=1;out->type4_queued_final=queued;out->busy_final=1;out->result=0;return 0;}
 if(type==4&&!queued){out->queue_insert_events=1;queued=1;out->type4_queued_final=queued;out->busy_final=0;out->result=0;return 0;}
 if(type!=1&&type!=7&&type!=4){
  if(!(in->retransmit_flag&&in->queue_count==0&&!queued)){out->queue_insert_events=1;out->type4_queued_final=queued;out->busy_final=0;out->result=0;return 0;}
 }
 out->reliable_events=1;out->reliable_args[0]=type;out->type4_queued_final=queued;out->busy_final=0;out->result=in->reliable_result?1:0;return out->result;
}

int32_t gpm2_network_reliable_handler(const gpm2_network_reliable_in_t *in,gpm2_network_reliable_out_t *out){
 uint32_t attempts=0,hsi=0,psi=0,type;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;type=in->packet[4];if(in->reentry){out->reentry_exit=1;return 0;}if(type==2&&in->packet[7]==3&&!in->host_value&&in->packet[0x27]==0x75&&in->packet[0x28]==0&&in->packet[0x29]==0&&in->packet[0x2a]==0){out->fast_path=1;out->result=1;return 1;}
 out->busy_set=1;
 for(;;){
  uint8_t response;out->ack_send_events++;out->ack_receive_events++;response=in->handshake_response[hsi&7];out->handshake_seen[hsi&7]=response;hsi++;
  if(response==0xab)out->log_events++;
  if(response==0x83){
   uint8_t post,echo;out->packet_send_events++;out->post_receive_events++;post=in->post_response[psi&7];echo=in->post_echo[psi&7];out->post_seen[psi&7]=post;out->post_echo_seen[psi&7]=echo;psi++;
   if(post==0x97&&echo==(uint8_t)in->packet_type_arg){
    out->busy_final=0;
    if(type>=2&&type<=6&&type!=3){
     if(type==4){out->display_lock_events=1;out->session_dialog_events=1;}
     if(in->callback_present){
      memcpy(out->callback_original,in->packet+5,18);memcpy(out->callback_record,in->packet+5,18);memcpy(out->callback_record+14,in->packet+7,4);memset(out->callback_record+2,0,4);out->callback_record[2]=12;out->callback_record[0]=1;memset(out->callback_record+10,0,4);out->callback_record[10]=in->callback_mode?0:1;out->callback_events=1;
     }
    }
    out->result=1;return 1;
   }
  }
  attempts++;out->retry_events=(int32_t)attempts;
  if(attempts>3){
   uint8_t count;int timeout=0;out->log_events++;out->retry_timeout_events=1;count=in->retry_count;if(type==4||count)count=(uint8_t)(count+1);if(count>=10)timeout=1;if(!timeout)out->queue_insert_events=1;out->busy_final=0;out->result=0;return 0;
  }
  out->log_events++;
 }
}

int32_t gpm2_network_host_predicate(const gpm2_network_host_predicate_in_t *in,gpm2_network_host_predicate_out_t *out){if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->result=in->value_55d5c4?1:0;return out->result;}
int32_t gpm2_network_retry_timeout(const gpm2_network_retry_timeout_in_t *in,gpm2_network_retry_timeout_out_t *out){
 uint8_t count;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;if(in->packet_type!=4&&in->retry_count==0){out->result=0;return 0;}count=(uint8_t)(in->retry_count+1);out->retry_after_increment=count;if(count<10){out->retry_final=count;out->result=0;return 0;}out->display_lock_events=1;out->display_lock_args[0]=0x7d0;out->display_lock_args[1]=0;out->value_71b974=1;out->retry_final=0;out->queue_count_final=0;out->session_dialog_events=1;out->result=1;return 1;
}

int32_t gpm2_network_queue_process(const gpm2_network_queue_process_in_t *in,gpm2_network_queue_process_out_t *out){
 uint8_t slots[3][127];uint32_t fc;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;memcpy(slots,in->slots,sizeof(slots));if(in->queue_count<1){out->early_exit=1;out->result=1;return 1;}out->log_events++;out->log_args[out->log_events-1]=1;
 for(fc=0;fc<in->queue_count&&fc<3;fc++){
  uint32_t len=slots[fc][0];if(len>127)len=127;memcpy(out->copied,slots[fc],len);out->copy_events++;out->dispatch_types[out->dispatch_events]=slots[fc][4];out->dispatch_events++;
  if(!in->dispatch_results[fc]){
   uint32_t j,q=in->queue_count;out->blocked_events=1;out->blocked_index=fc;for(j=0;j<q-fc&&j<3;j++)memcpy(slots[j],slots[fc+j],127);q-=fc;if((int32_t)q<0)q=0;memcpy(out->shifted,slots,sizeof(slots));out->queue_after=q;
   if(in->retransmit_flag_54e7fa==1){out->serializer_events=1;out->serializer_args[0][0]=1;out->serializer_args[0][1]=0;out->log_events++;out->log_args[out->log_events-1]=2;}
   out->log_events++;out->log_args[out->log_events-1]=3;out->result=1;return 1;
  }
 }
 out->queue_after=0;out->log_events++;out->log_args[out->log_events-1]=4;out->empty_log_events=1;out->result=1;return 1;
}

int32_t gpm2_network_queue_insert(const gpm2_network_queue_insert_in_t *in,gpm2_network_queue_insert_out_t *out){
 uint32_t i,type;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;type=in->packet[4];if(type==1||type==7){out->early_exit=1;out->result=1;return 1;}
 for(i=0;i<in->queue_count&&i<2;i++){
  uint8_t *slot=(uint8_t *)in->slots[i];int replace=0,kind=0;
  if(type==6&&slot[4]==6&&slot[5]==in->packet[5]){replace=1;kind=6;}
  else if(type==2&&slot[7]==0x52){replace=1;kind=2;}
  if(replace){memcpy(out->replaced,in->packet,0x7f);out->duplicate_events=1;out->duplicate_index=(int32_t)i;out->replace_events=1;out->replace_kind=kind;out->queue_after=in->queue_count;out->result=1;return 1;}
  if(in->packet_len<=127&&memcmp(slot,in->packet,in->packet_len)==0){out->duplicate_events=1;out->duplicate_index=(int32_t)i;out->queue_after=in->queue_count;out->result=1;return 1;}
 }
 out->log_events++;out->log_args[out->log_events-1]=1;out->insert_events=1;out->insert_index=in->queue_count;if(in->queue_count<2)memcpy(out->inserted,in->packet,in->packet_len<127?in->packet_len:127);else memcpy(out->inserted,in->packet,in->packet_len<127?in->packet_len:127);out->source_terminator_zeroed=1;
 {
  uint32_t q=in->queue_count+1;
  if(q>0x14){out->log_events++;out->log_args[out->log_events-1]=2;out->helper50a3d0_events=1;}
  if(q>0x63){q=0x63;out->cap_events=1;}
  if(in->ui_flag_66dc37){out->ui_events=1;out->ui_byte=8;out->ui_args[0]=0x20;out->ui_args[1]=1;}
  if(q>0x1e){out->log_events++;out->log_args[out->log_events-1]=3;q=0;out->reset_events=1;}
  out->queue_after=q;
 }
 out->result=1;return 1;
}

int32_t gpm2_network_receive_pump(const gpm2_network_receive_pump_in_t *in,gpm2_network_receive_pump_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));if(in->byte_71b988||!in->object_handler||in->byte_71b9e8)return 0;if((in->network_57b2ee!=0x63&&in->network_57b2ee!=1)||in->byte_71b98c!=1)return 0;
 out->entered=1;out->busy_after_set=1;out->receive_events=1;out->receive_args[0]=0x7f;out->receive_args[1]=0x542310;if(in->handler_len){out->zero_events=1;out->zero_index=in->handler_len;if(in->first_542310==0xab)out->helper508950_events=1;}out->watchdog_events=1;out->busy_final=0;out->result=1;return 1;
}

int32_t gpm2_network_constant_one_509940(gpm2_network_small_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->result=1;return 1;}
int32_t gpm2_network_empty_509960(gpm2_network_small_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->result=1;return 1;}
static int32_t race_network_log_send_impl(uint32_t text,const gpm2_network_log_in_t *in,gpm2_network_log_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->sendmessage_events=2;out->sendmessage_args[0][0]=in->window_57b2d6;out->sendmessage_args[0][1]=0x180;out->sendmessage_args[0][2]=0;out->sendmessage_args[0][3]=text;out->sendmessage_args[1][0]=in->window_57b2d6;out->sendmessage_args[1][1]=0x186;out->sendmessage_args[1][2]=in->send_results[0];out->sendmessage_args[1][3]=0;out->result=1;return 1;
}
int32_t gpm2_network_log_send(uint32_t text,const gpm2_network_log_in_t *in,gpm2_network_log_out_t *out){return race_network_log_send_impl(text,in,out);}
int32_t gpm2_network_log_send_alt(uint32_t text,const gpm2_network_log_in_t *in,gpm2_network_log_out_t *out){return race_network_log_send_impl(text,in,out);}

int32_t gpm2_network_watchdog(const gpm2_network_watchdog_in_t *in,gpm2_network_watchdog_out_t *out){
 uint32_t limit;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->counter_71b998_after=in->counter_71b998;out->counter_71b99c_after=in->counter_71b99c;out->elapsed_after=in->elapsed_57b3cc;
 if((int32_t)in->counter_71b998>0){out->counter_71b998_after++;if(out->counter_71b998_after>0xd3){out->reset_events=1;out->reset_args[0]=in->local_57b2e6==0?3:1;out->result=1;return 1;}}
 if((int32_t)in->counter_71b99c>0){out->counter_71b99c_after++;if(out->counter_71b99c_after>0x33){out->reset_events=1;out->reset_args[0]=2;}}
 if(in->active_54e7fa){limit=in->local_57b2e6==0?in->hostbase_57b3c8:in->base_55dbcc;out->elapsed_after++;if(out->elapsed_after>limit){out->serializer_events=1;out->serializer_args[0]=1;out->serializer_args[1]=0;}}
 out->result=1;return 1;
}

int32_t gpm2_network_serializer(const gpm2_network_serializer_in_t *in,gpm2_network_serializer_out_t *out){
 uint32_t len=1,n;if(!in||!out)return -1;memset(out,0,sizeof(*out));if((in->network_57b2ee!=0x63&&in->network_57b2ee!=1)||!in->object_handler)return 0;out->entered=1;
 switch(in->type){
 case 1:case 7:case 10:out->object_callback_events=1;len=5;out->stored_55d410=in->dword_71b984;out->selected_source=in->dword_71b984;break;
 case 2:out->object_callback_events=1;len=(uint8_t)(in->packet_len_57b2a6+0x12);out->stored_55d410=0x57b4a0;out->selected_source=0x57b4a0;break;
 case 3:out->object_callback_events=1;if(in->value==0x63){len=1;out->selected_source=0;}else{len=0x78;out->selected_source=0x54e9b0+in->value*96;}out->stored_55d410=out->selected_source;break;
 case 4:out->object_callback_events=1;len=0x20;out->stored_55d410=0x55dc20;out->selected_source=0x55dc20;out->byte_71b990=1;out->log_events=1;out->disconnect_gate_events=1;break;
 case 5:case 6:out->object_callback_events=1;len=(uint8_t)in->value;out->stored_55d410=0x57b4a0;out->selected_source=0x57b4a0;break;
 default:len=1;out->stored_55d410=0;out->selected_source=0;break;
 }
 out->selected_len=len;out->packet_len=len+5;out->packet[3]=(uint8_t)in->value;out->packet[4]=in->type;
 if(in->type==3&&in->value==0x63)out->packet[5]=1;
 else if((in->type==8||in->type==9||(in->type!=1&&in->type!=2&&in->type!=3&&in->type!=4&&in->type!=5&&in->type!=6&&in->type!=7&&in->type!=10)))out->packet[5]=1;
 else{n=len;if(n>sizeof(out->packet)-5)n=sizeof(out->packet)-5;if(in->payload)memcpy(out->packet+5,in->payload,n);}
 out->packet[0]=(uint8_t)out->packet_len;out->checksum_value=in->checksum;out->packet[1]=(uint8_t)(in->checksum>>8);out->packet[2]=(uint8_t)in->checksum;out->status_events=1;out->status_result=in->status_result;out->result=1;return 1;
}

int32_t gpm2_network_emit_byte(uint8_t value,gpm2_network_serialize_helper_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->emitted[0]=value;out->emitted_count=1;out->cursor_delta=1;out->count_after=1;out->result=1;return 1;}
int32_t gpm2_network_emit_bytes(uint32_t len,const uint8_t *bytes,gpm2_network_serialize_helper_out_t *out){uint32_t i;if(!out)return -1;memset(out,0,sizeof(*out));for(i=0;i<len&&i<sizeof(out->emitted);i++)out->emitted[i]=bytes?bytes[i]:0;out->emitted_count=len;out->cursor_delta=len;out->count_after=(uint8_t)len;out->result=1;return 1;}
int32_t gpm2_network_status_check(uint8_t value,const gpm2_network_serialize_helper_in_t *in,gpm2_network_serialize_helper_out_t *out){int32_t r;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->helper508490_events=1;r=in->helper508490_result;if(value==1||value==7){out->log_events=1;out->log_args[0]=r==1?0x71bcf8:0x71bd04;if(r==1){out->clear_54e7fa=1;out->clear_66d254=1;out->clear_57b3cc=1;}}out->result=r;return r;}
int32_t gpm2_network_threshold_set(int32_t arg0,int32_t arg1,gpm2_network_serialize_helper_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->value_57b3c8=arg0/10;out->value_55dbcc=arg1/10;out->result=1;return 1;}

int32_t gpm2_network_file_transfer(const gpm2_network_file_transfer_in_t *in,gpm2_network_file_transfer_out_t *out){
 uint32_t pos=0,seq=0,got,chunk;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->open_events=1;out->open_args[0]=(uint32_t)(uintptr_t)in->path;out->open_args[1]=0x10;out->seek_events=1;out->seek_args[0][0]=(uint32_t)in->open_result;out->seek_args[0][1]=0;out->seek_args[0][2]=2;chunk=in->chunk_54e7f6;out->malloc_events=1;out->malloc_size=chunk+3;
 if(in->alloc_result){
  out->root_events=1;out->root_types[0]=0x63;out->root_lens[0]=1;out->displaywait_events=1;out->displaywait_args[0]=2000;out->seek_events=2;out->seek_args[1][0]=(uint32_t)in->open_result;out->seek_args[1][1]=0;out->seek_args[1][2]=0;
  for(;;){
   uint32_t slot;if(out->root_events>=8||out->read_events>=8)break;got=0;if(in->file_bytes&&pos<in->file_size){got=in->file_size-pos;if(got>chunk)got=chunk;}slot=out->root_events;out->packet_head[slot][0]=3;out->packet_head[slot][1]=(uint8_t)in->arg3;out->packet_head[slot][2]=(uint8_t)seq;if(got!=chunk)out->packet_head[slot][2]|=0x80;out->read_lens[out->read_events]=got;out->read_events++;out->root_types[slot]=0x17;out->root_lens[slot]=got+3;out->root_events++;seq++;if(in->throttle_54e7f2==2)out->sleep_events++;pos+=got;if(got!=chunk)break;
  }
  out->free_events=1;
 }
 out->close_events=1;out->result=1;return 1;
}

int32_t gpm2_network_player_remove(const gpm2_network_player_remove_in_t *in,gpm2_network_player_remove_out_t *out){
 uint32_t i;if(!in||!out)return -1;memset(out,0,sizeof(*out));if(in->players_57b2ea<=in->index)return -1;out->local_after=in->local_57b2e6;for(i=in->index;i<in->players_57b2ea&&out->copy_events<8;i++){out->copies[out->copy_events][0]=i;out->copies[out->copy_events][1]=i+1;out->copy_events++;if(in->local_57b2e6==i+1)out->local_after--;}out->first_byte=in->index==0?1:0;out->result=1;return 1;
}

int32_t gpm2_network_root_dispatch(const gpm2_network_root_in_t *in,gpm2_network_root_out_t *out){
 uint32_t first=0,last=0,i,len=0,val=0,extra=0,consumed=0;if(!in||!out)return -1;memset(out,0,sizeof(*out));
 if(!in->block_71b944&&in->network_57b2ee==1){out->early=1;return 0;}
 out->init_after_entry=in->init_71b9e0?in->init_71b9e0:1;
 if(in->network_57b2ee==0x63||in->network_57b2ee==1){if(!in->object_57b2ca||!in->object_handler){out->early=2;return 0;}if(in->flags==2&&in->queue_57b294>0x1e){out->early=4;return 0;}}
 out->entered=1;out->sequence_reset_events=1;if(in->network_57b2ee==0x63||in->network_57b2ee==1)out->object_callback_events=1;out->busy_55dc00=0;
 if(in->recipient==0xfb||in->recipient==0xfe){first=0;last=in->players_57b2ea?in->players_57b2ea-1:0;}else if(in->recipient==0xfc){first=0;last=0;}else if(in->recipient==0xfd){first=1;last=in->players_57b2ea?in->players_57b2ea-1:0;}else if(in->recipient==0xff){first=in->local_57b2e6;last=first;}else{if((int32_t)in->recipient<0||in->recipient>=in->players_57b2ea){out->early=3;return 0;}first=last=in->recipient;}
 out->recipient_first=first;out->recipient_last=last;
 switch(in->type){case 0:val=in->var0;len=in->string_payload?(uint32_t)strlen(in->string_payload)+1:1;consumed=1;break;case 1:val=in->var0;len=0;consumed=1;break;case 3:val=in->var0;len=0x84;consumed=1;break;case 4:val=in->var0;len=0x18;consumed=1;break;case 5:val=in->var0;len=0x1c;consumed=1;break;case 6:val=in->var0;len=in->var1;consumed=2;break;case 7:val=in->var0;len=0x84;consumed=1;break;case 8:val=in->var0;len=4;consumed=1;break;case 9:val=0;len=0;consumed=0;break;case 10:val=in->var0;len=4;consumed=1;break;default:val=in->var0;len=in->var1;consumed=2;break;}
 extra=in->var1;out->payload_len=len;out->payload_value=val;out->payload_extra=extra;out->varargs_consumed=consumed;out->header_type0=0x1f;out->header_type=in->type;out->header_sender=in->local_57b2e6;
 if(in->type==3){for(i=first;i<=last&&i<8;i++){if(!(i==in->local_57b2e6&&in->recipient!=0xfe))out->type3_count_events++;}out->type3_copy_events=1;}else{out->type3_copy_events=0;}
 out->memset_events=1;
 for(i=first;i<=last&&i<8;i++){out->recipient_mask|=1u<<i;if(i==in->local_57b2e6&&in->recipient!=0xfe){out->local_mask|=1u<<i;}else{out->send_mask|=1u<<i;out->send_lengths[i]=len+0x13;if(in->send_result>=0){out->send_success_mask|=1u<<i;out->callback_mask|=1u<<i;}}}
 out->result_unknown=1;out->result=0;return 0;
}

int32_t gpm2_network_record_forward(const gpm2_network_record_forward_in_t *in,gpm2_network_record_forward_out_t *out){
 int j;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->stored_55d5b0=in->arg4;out->expected_55d548=0;out->count_55d54c=0;for(j=0;j<4;j++)out->cleared[j]=0;if(in->record)memcpy(out->record_copy,in->record,sizeof(out->record_copy));if(in->arg4){out->selected_type=3;out->flags_after=in->flags|2;}else{out->selected_type=7;out->flags_after=in->flags;}out->root_events=1;out->root_args[0]=out->selected_type;out->root_args[1]=1;out->root_args[2]=in->arg1;out->root_args[3]=out->flags_after;out->root_args[4]=0x55d530;out->root_args[5]=0x84;out->result=1;return 1;
}
int32_t gpm2_network_record_forward_wrapper(const gpm2_network_record_forward_in_t *in,gpm2_network_record_forward_out_t *out){
 gpm2_network_record_forward_in_t x;gpm2_network_record_forward_out_t inner;int32_t r;if(!in||!out)return -1;x=*in;x.arg4=0;r=gpm2_network_record_forward(&x,&inner);*out=inner;out->wrapper_forward_events=1;out->wrapper_args[0]=in->arg1;out->wrapper_args[1]=in->flags;out->wrapper_args[2]=(uint32_t)(uintptr_t)in->record;out->wrapper_args[3]=0;return r;
}

int32_t gpm2_network_cursor_cleanup(uint32_t cursor_id,const gpm2_network_ui_cleanup_in_t *in,gpm2_network_ui_cleanup_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->showcursor_events=2;out->showcursor_args[0]=0;out->showcursor_args[1]=1;out->getclasslong_events=1;out->getclasslong_args[0]=in->main_window_6e932c;out->getclasslong_args[1]=0xfffffff4;out->destroycursor_events=1;out->destroycursor_args[0]=in->class_cursor;out->loadcursor_events=1;out->loadcursor_args[0]=0;out->loadcursor_args[1]=cursor_id;out->setclasslong_events=1;out->setclasslong_args[0]=in->main_window_6e932c;out->setclasslong_args[1]=0xfffffff4;out->setclasslong_args[2]=in->loaded_cursor;out->setcursor_events=1;out->setcursor_args[0]=in->loaded_cursor;out->cursor_result=in->setcursor_result;out->result=(int32_t)in->setcursor_result;return (int32_t)in->setcursor_result;
}
int32_t gpm2_network_disconnect_gate(const gpm2_network_ui_cleanup_in_t *in,gpm2_network_ui_cleanup_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->mode_gate_events=1;if(in->network_57b2ee!=0x63&&in->network_57b2ee!=1)return 0;out->helper509f00_events=1;out->result=1;return 1;
}
int32_t gpm2_network_disconnect_prompt(const gpm2_network_ui_cleanup_in_t *in,gpm2_network_ui_cleanup_out_t *out){
 size_t n;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->desktop_events=1;out->clientrect_events=1;out->clientrect_args[0]=in->desktop_window;out->loadstring_events=1;out->loadstring_args[0]=in->instance_6f7348;out->loadstring_args[1]=0x3b58;out->loadstring_args[2]=0x6dace0;out->loadstring_args[3]=0xff;if(in->resource_text){n=strlen(in->resource_text);if(n>=sizeof(out->resource_text_copy))n=sizeof(out->resource_text_copy)-1;memcpy(out->resource_text_copy,in->resource_text,n);out->resource_text_copy[n]=0;}out->dialogforward_events=1;out->dialogforward_args[0]=0x6dace0;out->dialogforward_args[1]=1;out->dialogforward_args[2]=0;out->stored_71b9ec=in->dialog_result;out->cleanup509e50_events=1;out->cleanup509e50_args[0]=0x7f02;out->stored_55dc10=in->cursor509e50_result;out->result=1;return 1;
}

int32_t gpm2_network_packet_forward(const gpm2_network_packet_forward_in_t *in,gpm2_network_packet_forward_out_t *out){
 uint32_t n;if(!in||!out)return -1;memset(out,0,sizeof(*out));if(in->network_57b2ee==0x63||in->network_57b2ee==1){
  out->lane=1;out->sprintf_events=1;{static const char suffix[]="\\DataFile.tmp";size_t plen=in->install_path?strlen(in->install_path):0;memcpy(out->path,in->install_path?in->install_path:"",plen);memcpy(out->path+plen,suffix,sizeof(suffix));}
  out->create_events=1;out->create_args[0]=(uint32_t)(uintptr_t)out->path;out->create_args[1]=0;out->write_events=2;out->write_lens[0]=4;out->write_lens[1]=in->payload_len;out->write4_value=in->arg3;n=in->payload_len;if(n>sizeof(out->write_payload))n=sizeof(out->write_payload);if(in->payload)memcpy(out->write_payload,in->payload,n);out->close_events=1;out->helper5068a0_events=1;out->helper5068a0_args[0]=in->arg1;out->helper5068a0_args[1]=(uint32_t)(uintptr_t)out->path;out->helper5068a0_args[2]=in->arg2;
 }else{
  out->lane=2;out->malloc_events=1;out->malloc_size=in->payload_len+4;if(in->alloc_result){out->alloc_first=in->arg3;n=in->payload_len;if(n>sizeof(out->alloc_payload))n=sizeof(out->alloc_payload);if(in->payload)memcpy(out->alloc_payload,in->payload,n);out->root_events=1;out->root_args[0]=in->arg2;out->root_args[1]=0;out->root_args[2]=in->arg1;out->root_args[3]=0;out->root_args[4]=in->alloc_result;out->root_args[5]=in->payload_len+4;out->free_events=1;}
 }
 out->result=1;return 1;
}

int32_t gpm2_network_join_dialog(const gpm2_network_join_dialog_in_t *in,gpm2_network_join_dialog_out_t *out){
 int j;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->sequence_reset_events=1;for(j=0;j<7;j++)out->sequence_values[j]=0xffffffffu;out->helper53a4e0_events=1;out->createdialog_events=1;out->createdialog_args[0]=0;out->createdialog_args[1]=0x6d;out->createdialog_args[2]=in->parent_57b2c0;out->createdialog_args[3]=0x507650;out->createdialog_args[4]=0;out->helper53a4f0_events=1;out->helper53a4f0_args[0]=in->object_handler;out->helper53a4f0_args[1]=0;out->helper53a4f0_args[2]=in->value_71b9a0;out->helper53a4f0_args[3]=0;out->destroy_events=1;out->byte_71b98c_final=0;out->byte_55d414=0;out->value_71b978_final=0;out->terminal_callback_events=1;out->terminal_value=in->terminal_value_55dc38;out->helper450a70_events=1;out->value_690a00=0x10;out->value_6973c0=3;out->result=1;return 1;
}
int32_t gpm2_network_empty_509d40(gpm2_network_small_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->result=1;return 1;}

int32_t gpm2_network_session_dialog(const gpm2_network_session_dialog_in_t *in,gpm2_network_session_dialog_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->byte_71b990=0;out->byte_71b98c_initial=1;out->value_71b978_initial=1;out->byte_55dbd0=0;out->stored_55dbe0=0x55dc20;out->value_55d5cc=1;out->value_55d69c=0;out->helper53a4e0_events=1;out->helper53a4e0_args[0]=in->value_71b9a4;
 out->createdialog_events=1;out->createdialog_args[0]=0;out->createdialog_args[1]=0x6d;out->createdialog_args[2]=in->parent_57b2c0;out->createdialog_args[3]=0x507650;out->createdialog_args[4]=1;out->dialog_handle=in->dialog_result;
 out->helper53a290_events=1;out->helper53a290_args[0]=in->object_handler;out->helper53a290_args[1]=0x54e800;out->helper53a290_args[2]=0x507950;out->helper53a290_args[3]=0x5079b0;out->helper53a290_args[4]=0;out->destroy_events=1;out->destroy_args[0]=in->dialog_result;
 out->byte_71b98c_final=0;out->value_71b978_final=0;out->cleanup_events=1;out->teardown_events=in->cleanup_gate_71b9ec!=0;out->helper509e50_events=1;out->byte_55d414=0;out->value_71b974=0;
 if(in->terminal_55dc3c==0xfb){out->terminal_callback_events=1;out->terminal_value=in->terminal_value_55dc38;out->helper450a70_events=1;out->value_690a00=0x10;out->value_6973c0=3;}
 out->result=1;return 1;
}

int32_t gpm2_network_session_cleanup(const gpm2_network_session_cleanup_in_t *in,gpm2_network_session_cleanup_out_t *out){if(!in||!out)return -1;memset(out,0,sizeof(*out));out->teardown_events=in->dialog_gate_71b9ec!=0;out->helper509e50_events=1;out->helper509e50_args[0]=0x7f00;out->result=1;return 1;}

int32_t gpm2_network_window_create(const gpm2_network_window_in_t *in,gpm2_network_window_out_t *out){
 uint32_t *a;int32_t modern;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->version_events=1;modern=(in->version&0xff)>=4||((in->version&0xffff)>>8)==0x5f;out->getwindowlong_events=1;out->getwindowlong_args[0]=in->hwnd;out->getwindowlong_args[1]=0xfffffffa;out->createwindow_events=1;a=out->createwindow_args;
 a[0]=0;a[1]=modern?0x71be60:0x71be6c;a[2]=modern?0:0x71be68;a[3]=modern?0x50800084u:0x50800080u;a[4]=0;a[5]=0;a[6]=modern?0x80000000u:5;a[7]=modern?0x80000000u:5;a[8]=in->hwnd;a[9]=0;a[10]=in->getwindowlong_result;a[11]=0;out->result_handle=in->createwindow_result;out->result=1;return 1;
}

int32_t gpm2_network_timeout_cleanup(const gpm2_network_timeout_in_t *in,gpm2_network_timeout_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->cleanup_events=1;out->timer_callback_value=0;out->timer_value=in->timer_71b9f4;
 if(in->timer_71b9f4){out->killtimer_events=1;out->killtimer_args[0]=0;out->killtimer_args[1]=in->timer_71b9f4;if(in->killtimer_result)out->timer_value=0;}
 if(in->network_57b2ee){if(in->state_71b9f8)out->helper533c90_events=1;out->helper509e50_events=1;out->stateflag_events=1;if(!in->dialog_state_55d5c4)out->flagclear_events=1;}
 out->state_value=0;out->result=1;return 1;
}
int32_t gpm2_network_timeout_shutdown(const gpm2_network_timeout_in_t *in,gpm2_network_timeout_out_t *out){int32_t r=gpm2_network_timeout_cleanup(in,out);if(r<0)return r;out->state_value=0;return 1;}
int32_t gpm2_network_timeout_start(const gpm2_network_timeout_in_t *in,gpm2_network_timeout_out_t *out){
 int32_t r;if(!in||!out)return -1;if(!in->network_57b2ee){memset(out,0,sizeof(*out));return 0;}r=gpm2_network_timeout_cleanup(in,out);if(r<0)return r;out->start_events=1;out->timer_callback_value=0x50ad10;out->settimer_events=1;out->settimer_args[0]=0;out->settimer_args[1]=0;out->settimer_args[2]=0xfa0;out->settimer_args[3]=0x50ad10;out->timer_value=in->timer_create_result;out->state_value=0;out->result=1;return 1;
}
int32_t gpm2_network_timeout_dispatch(const gpm2_network_timeout_in_t *in,gpm2_network_timeout_out_t *out){
 int32_t r;if(!in||!out)return -1;if(!in->network_57b2ee||!in->local_57b2e6){memset(out,0,sizeof(*out));return 0;}
 if(in->callback_695f00==0x52c400||in->callback_695f00==0x481250){r=gpm2_network_timeout_start(in,out);if(r<0)return r;out->start_events=1;out->cleanup_events=1;return 1;}
 r=gpm2_network_timeout_cleanup(in,out);if(r<0)return r;out->cleanup_events=1;return 1;
}

static int32_t race_network_dead_empty(gpm2_network_misc_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->result=1;return 1;}
int32_t gpm2_network_version_supported(const gpm2_network_version_in_t *in,gpm2_network_misc_out_t *out){int32_t r;if(!in||!out)return -1;memset(out,0,sizeof(*out));r=(in->version&0xff)>=4||((in->version&0xffff)>>8)==0x5f;out->entered=1;out->result=r;return r;}
int32_t gpm2_network_queue_index_reset(gpm2_network_misc_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->written_value=0;out->result=1;return 1;}
int32_t gpm2_network_dead_empty_50a850(gpm2_network_misc_out_t *out){return race_network_dead_empty(out);}
int32_t gpm2_network_dead_empty_50a8c0(gpm2_network_misc_out_t *out){return race_network_dead_empty(out);}
int32_t gpm2_network_dead_empty_50a960(gpm2_network_misc_out_t *out){return race_network_dead_empty(out);}
int32_t gpm2_network_dead_empty_50aac0(gpm2_network_misc_out_t *out){return race_network_dead_empty(out);}
int32_t gpm2_network_dead_one_50a9b0(gpm2_network_misc_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->result=1;return 1;}

int32_t gpm2_network_timer_cleanup(const gpm2_network_cleanup_in_t *in,gpm2_network_cleanup_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->callback_value=0;out->timer_value=in->timer_71b94c;
 if(in->timer_71b94c){out->killtimer_events=1;out->killtimer_args[0]=0;out->killtimer_args[1]=in->timer_71b94c;if(in->killtimer_result)out->timer_value=0;}
 out->result=1;return 1;
}
int32_t gpm2_network_flag_set(gpm2_network_cleanup_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->flag_value=1;out->result=1;return 1;}
int32_t gpm2_network_flag_clear(gpm2_network_cleanup_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->flag_value=0;out->result=1;return 1;}
int32_t gpm2_network_flag_is_clear(const gpm2_network_cleanup_in_t *in,gpm2_network_cleanup_out_t *out){int32_t r;if(!in||!out)return -1;memset(out,0,sizeof(*out));r=in->flag_55dc0c==0;out->entered=1;out->flag_value=in->flag_55dc0c;out->result=r;return r;}
int32_t gpm2_network_flag_value(const gpm2_network_cleanup_in_t *in,gpm2_network_cleanup_out_t *out){if(!in||!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->flag_value=in->flag_55dc0c;out->result=(int32_t)in->flag_55dc0c;return (int32_t)in->flag_55dc0c;}

int32_t gpm2_network_empty_509b10(gpm2_network_small_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->result=1;return 1;}

int32_t gpm2_network_sequence_reset(gpm2_network_sequence_reset_out_t *out){int i;if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;for(i=0;i<7;i++)out->values[i]=0xffffffffu;out->result=1;return 1;}

static void race_network_forward(gpm2_network_message_dispatch_out_t *out,uint32_t a,uint32_t b,uint32_t c,uint32_t d,uint32_t e,uint32_t f){
 int n=out->forward_events;if(n<3){out->forward_args[n][0]=a;out->forward_args[n][1]=b;out->forward_args[n][2]=c;out->forward_args[n][3]=d;out->forward_args[n][4]=e;out->forward_args[n][5]=f;}out->forward_events++;
}
static void race_network_callback(gpm2_network_message_dispatch_out_t *out,uint32_t kind){
 if(out->callback_events<3)out->callback_kind[out->callback_events]=kind;out->callback_events++;
}

int32_t gpm2_network_message_dispatch(const uint8_t *packet,uint32_t *payload,const gpm2_network_message_dispatch_in_t *in,gpm2_network_message_dispatch_out_t *out){
 uint32_t type,sender,i,count;if(!packet||!payload||!in||!out)return -1;memset(out,0,sizeof(*out));type=race_sound_le32(packet+2);sender=race_sound_le32(packet+10);out->case_reached=(int32_t)type;
 switch(type){
 case 0:
  out->sendmessage_events=2;out->sendmessage_args[0][0]=in->window_57b2d6;out->sendmessage_args[0][1]=0x180;out->sendmessage_args[0][2]=0;out->sendmessage_args[0][3]=(uint32_t)(uintptr_t)payload;out->sendmessage_args[1][0]=in->window_57b2d6;out->sendmessage_args[1][1]=0x186;out->sendmessage_args[1][2]=in->sendmessage_first_result;out->sendmessage_args[1][3]=0;
  if(sender!=in->network_sender_57b2e6){if(in->beep_71b958)out->messagebeep_events=1;if(in->top_71b95c)out->bringtop_events=1;if(in->reposition_71b960)out->reposition_events=1;}
  break;
 case 1:break;
 case 3:
  if(in->callback_57b2f2)race_network_callback(out,3);race_network_forward(out,4,0,sender,0,0,0);break;
 case 4:
  payload[5]=1;payload[4]=in->queue_head_55d540;out->record_field14=1;out->record_field10=in->queue_head_55d540;for(i=0;i<6;i++)out->record_copy[i]=payload[i];count=in->count_55d54c+1;out->count_after=count;if((int32_t)count>=(int32_t)in->expected_55d548&&in->callback_55d5b0&&in->expected_55d548)out->queue_callback_events=1;break;
 case 5:
  if(in->callback_57b2fa)race_network_callback(out,5);race_network_forward(out,6,0,sender,0,0,0);break;
 case 6:
  if(in->callback_55dbb0)race_network_callback(out,6);break;
 case 7:
  if(in->callback_57b2f2)race_network_callback(out,7);break;
 case 8:
  out->case8_byte=1;count=in->case8_count-1;out->case8_count=count;if(count==0){out->helper504bb0_events=1;if(in->case8_flag&1)out->helper508460_events=1;}break;
 case 9:break;
 case 10:
  race_network_forward(out,9,0,sender,0,payload[0],0);break;
 default:
  out->case_reached=(int32_t)type;if(in->callback_57b2f6)race_network_callback(out,2);break;
 }
 out->result=in->root_result;return in->root_result;
}

static void race_dialog_show(gpm2_network_dialog_proc_out_t *out,uint32_t target,uint32_t mode){
 if(out->show_events<4){out->show_args[out->show_events][0]=target;out->show_args[out->show_events][1]=mode;}out->show_events++;
}
static void race_dialog_set_text(gpm2_network_dialog_proc_out_t *out,uint32_t target,const char *text){
 int n=out->setwindowtext_events;if(n<4){out->setwindowtext_targets[n]=target;strcpy_s(out->setwindowtext[n],sizeof(out->setwindowtext[n]),text?text:"");}out->setwindowtext_events++;
}

int32_t gpm2_network_dialog_proc(uint32_t hwnd,uint32_t message,uint32_t wparam,uint32_t lparam,const gpm2_network_dialog_proc_in_t *in,gpm2_network_dialog_proc_out_t *out){
 const char *title=0,*button=0;uint32_t id0=0,id1=0;if(!in||!out)return -1;memset(out,0,sizeof(*out));
 if(message==0x110){
  out->helper503930_events=1;out->stored_541ea0=lparam;
  if(lparam==0){title=in->resource_title0;button=in->resource_button;id0=0x3e87;id1=0x12f9;}
  else if(lparam==1){title=in->resource_title1;button=in->resource_button;id0=0x3e86;id1=0x12f9;}
  else if(lparam==2){title=in->resource_title2;id0=0x3a9f;}
  if(title){out->loadstring_ids[out->loadstring_events++]=id0;race_dialog_set_text(out,hwnd,title);}
  if(button){out->loadstring_ids[out->loadstring_events++]=id1;race_dialog_set_text(out,in->dlgitem_result,button);}
  out->open_events=1;if(in->open_result==-1&&in->value_55d5cc==1){out->getdlgitem_events=1;race_dialog_show(out,in->dlgitem_result,0);}
  out->close_events=1;race_dialog_show(out,hwnd,5);out->result=1;return 1;
 }
 if(message==0x111){
  if((wparam&0xffff)==2){out->busy_55dc00=1;out->value_55d5c8=1;{gpm2_network_dialog_teardown_out_t teardown;out->teardown_events=1;gpm2_network_dialog_teardown(&in->teardown,&teardown);}out->result=1;return 1;}
  return 0;
 }
 if(message==0x44){out->helper509970_events=1;return 0;}
 if(message==0xf){
  out->beginpaint_events=1;out->clientrect_events=1;out->rect[0]=in->rect_left;out->rect[1]=in->rect_top;out->rect[2]=in->rect_right;out->rect[3]=in->rect_bottom;
  if(hwnd==in->dialog_55d5c4){out->rect[0]+=10;out->rect[2]-=0x14;out->rect[1]+=0x14;out->rect[3]-=0x28;out->drawtext_events=1;strcpy_s(out->drawtext,sizeof(out->drawtext),in->dialog_text?in->dialog_text:"");out->drawtext_len=(int32_t)strlen(out->drawtext);}
  out->endpaint_events=1;return 0;
 }
 return 0;
}

int32_t gpm2_network_display_lock_call(uint32_t value,const gpm2_network_display_lock_in_t *in,gpm2_network_display_lock_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));if(in->network_57b2ee!=0x63&&in->network_57b2ee!=1)return 0;
 out->helper509e50_events=2;out->helper509e50_args[0]=0x7f02;out->helper509e50_args[1]=(uint32_t)in->helper509e50_first&0xffff;out->lock_values[0]=1;out->helper537790_events=1;out->helper537790_arg=value;out->lock_values[1]=0;out->result=1;return 1;
}

int32_t gpm2_network_forward_record(uint32_t arg1,uint32_t flags,const uint32_t *record,uint32_t tail,const gpm2_network_forward_in_t *in,gpm2_network_forward_out_t *out){
 uint32_t local_flags=0;if(!record||!in||!out)return -1;memset(out,0,sizeof(*out));out->stored_55dbb0=tail;memcpy(out->copied,record,6*sizeof(uint32_t));
 if(flags&1){local_flags|=1;flags&=~1u;}out->flags_after_mask=flags;out->dispatcher_events=1;out->dispatcher_args[0]=5;out->dispatcher_args[1]=local_flags;out->dispatcher_args[2]=arg1;out->dispatcher_args[3]=flags|4;out->dispatcher_args[4]=0x55dbb0;out->result=in->dispatcher_result;return in->dispatcher_result;
}

int32_t gpm2_network_dialog_gate(const char *text,uint32_t value,uint32_t callback,const gpm2_network_dialog_gate_in_t *in,gpm2_network_dialog_gate_out_t *out){
 int32_t result;int allowed;if(!text||!in||!out)return -1;memset(out,0,sizeof(*out));{gpm2_network_dialog_teardown_out_t teardown;if(gpm2_network_dialog_teardown(&in->create.teardown,&teardown)==1)out->teardown_events=1;}
 if(in->mode_6e8ef0==10)return 0;
 allowed=1;if(in->byte_66dc37&&in->callback_695f00!=0x52c400&&in->callback_58abe0!=0x52c400&&in->callback_695f00!=0x481250&&in->callback_58abe0!=0x481250)allowed=0;
 if(!allowed)return 0;
 out->forward_args[0]=0;out->forward_args[1]=value;out->forward_args[2]=callback;out->create_events=1;result=gpm2_network_dialog_create(text,value,callback,&in->create,&out->create);out->result=result;return result;
}

int32_t gpm2_network_dialog_message(const gpm2_network_dialog_message_in_t *in,gpm2_network_dialog_message_out_t *out){
 uint8_t old_mode;int32_t gate_result;if(!in||!out)return -1;memset(out,0,sizeof(*out));old_mode=in->gate.mode_6e8ef0;out->old_mode=old_mode;out->loadstring_events=1;out->loadstring_id=0x3b58;
 out->gate_events=1;{gpm2_network_dialog_gate_in_t gated=in->gate;gated.mode_6e8ef0=0x0b;gate_result=gpm2_network_dialog_gate(in->resource_text?in->resource_text:"",1,0,&gated,&out->gate);}out->helper50a6f0_events=1;out->final_mode=old_mode;out->result=1;(void)gate_result;return 1;
}

int32_t gpm2_network_dialog_create(const char *text,uint32_t value,uint32_t callback,const gpm2_network_dialog_create_in_t *in,gpm2_network_dialog_create_out_t *out){
 gpm2_network_dialog_teardown_out_t teardown;uint32_t timer_id;if(!text||!in||!out)return -1;memset(out,0,sizeof(*out));if(in->blocker_71b974)return 0;
 if(gpm2_network_dialog_teardown(&in->teardown,&teardown)==1)out->teardown_events=1;
 strcpy_s(out->copied_text,sizeof(out->copied_text),text);out->getwindowlong_events=1;out->getwindowlong_args[0]=in->owner_57b2c0;out->getwindowlong_args[1]=(uint32_t)-6;
 out->create_dialog_events=1;out->create_dialog_args[0]=(uint32_t)in->instance_result;out->create_dialog_args[1]=0x6d;out->create_dialog_args[2]=in->owner_57b2c0;out->create_dialog_args[3]=0x507650;out->create_dialog_args[4]=2;out->dialog_state=in->dialog_result;
 out->stored_55d5cc=value;out->stored_55d69c=callback;out->stored_55d5c8=0;out->stored_55d5d0=0;out->helper50ab80_events=1;
 if(!in->helper50ab80_result){out->helper50ab10_events=1;out->stored_55d5d0=1;}
 out->helper509e50_events=1;timer_id=(in->network_57b2e6==0||in->byte_66dc37==0)?0x61a8:0x3a98;out->settimer_events=1;out->settimer_args[0]=0;out->settimer_args[1]=1;out->settimer_args[2]=timer_id;out->settimer_args[3]=0x50a690;out->timer_state=in->timer_result;out->result=(int32_t)in->dialog_result;return (int32_t)in->dialog_result;
}

int32_t gpm2_network_dialog_teardown(const gpm2_network_dialog_teardown_in_t *in,gpm2_network_dialog_teardown_out_t *out){
 if(!in||!out||!in->window_55d5c4)return -1;memset(out,0,sizeof(*out));if(!*in->window_55d5c4)return 0;
 out->destroy_events=1;out->destroy_arg=*in->window_55d5c4;*in->window_55d5c4=0;out->window_value=0;out->helper50a6f0_events=1;out->helper509e50_events=1;out->helper509e50_arg=0x7f00;
 if(in->callback_55d69c){out->callback_events=1;out->callback_arg=in->value_55d5c8<1?1:0;}
 if(in->cleanup_55d5d0)out->helper50ab30_events=1;
 out->result=1;return 1;
}

int32_t gpm2_network_busy_check(uint32_t value,const gpm2_network_state_in_t *in,gpm2_network_small_out_t *out){int32_t result;(void)value;if(!in||!out)return -1;memset(out,0,sizeof(*out));result=in->busy_55dc00?-605:0;out->entered=1;out->result=result;return result;}
int32_t gpm2_network_state_flag(const gpm2_network_state_in_t *in,gpm2_network_small_out_t *out){int32_t result;if(!in||!out)return -1;memset(out,0,sizeof(*out));result=in->state_55d5c4!=0;out->entered=1;out->result=result;return result;}

int32_t gpm2_network_empty_5072c0(gpm2_network_small_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->result=1;return 1;}
int32_t gpm2_network_constant_one(gpm2_network_small_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;out->result=1;return 1;}
int32_t gpm2_network_message_type_filter(int32_t type,gpm2_network_small_out_t *out){int32_t result;if(!out)return -1;memset(out,0,sizeof(*out));result=!(type>=8&&type<=10);out->entered=1;out->result=result;return result;}

static int32_t race_ascii_ieq(const char *a,const char *b){
 while(*a&&*b){int ca=*a,cb=*b;if(ca>='A'&&ca<='Z')ca+=32;if(cb>='A'&&cb<='Z')cb+=32;if(ca!=cb)return 0;a++;b++;}return *a==*b;
}

int32_t gpm2_race_sound_initialize(const gpm2_race_sound_init_in_t *in,gpm2_race_sound_init_out_t *out){
 uint32_t rate,copy;if(!in||!out||!in->file_image)return -1;memset(out,0,sizeof(*out));out->open_events=1;if(in->open_result==-1)return 0;
 if(in->file_size<0x38)return -1;rate=race_sound_le32(in->file_image+0x2c);out->rate=rate;out->header_read_events=1;if(in->file_size<(size_t)0x38+rate)return -1;copy=rate<16?rate:16;memcpy(out->payload,in->file_image+0x38,copy);out->payload_read_events=1;out->close_events=1;
 out->profile_events=1;strcpy_s(out->profile_section,sizeof(out->profile_section),"GPM_INSTALL");strcpy_s(out->profile_key,sizeof(out->profile_key),"LEVEL");strcpy_s(out->profile_default,sizeof(out->profile_default),"MINIMAL");strcpy_s(out->profile_file,sizeof(out->profile_file),"GPM2MICP.INI");
 out->mode_7191f0=1;out->compare_events=1;if(race_ascii_ieq(in->install_level?in->install_level:"MINIMAL","MINIMAL"))out->mode_7191f0=0;out->result=1;return 1;
}

static int32_t race_mm_empty(gpm2_race_mm_wrapper_out_t *out){if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;return 1;}
int32_t gpm2_race_mm_empty_3600(gpm2_race_mm_wrapper_out_t *out){return race_mm_empty(out);}
int32_t gpm2_race_mm_empty_3610(gpm2_race_mm_wrapper_out_t *out){return race_mm_empty(out);}
int32_t gpm2_race_mm_empty_3640(gpm2_race_mm_wrapper_out_t *out){return race_mm_empty(out);}
int32_t gpm2_race_mm_empty_3650(gpm2_race_mm_wrapper_out_t *out){return race_mm_empty(out);}
int32_t gpm2_race_mm_empty_3660(gpm2_race_mm_wrapper_out_t *out){return race_mm_empty(out);}
int32_t gpm2_race_mm_sound_stop(const gpm2_race_mm_wrapper_in_t *in,gpm2_race_mm_wrapper_out_t *out){if(!in||!out)return -1;memset(out,0,sizeof(*out));out->sndplay_events=1;out->sndplay_args[1]=3;out->result=in->sndplay_result;return in->sndplay_result;}
int32_t gpm2_race_mm_wave_close(const gpm2_race_mm_wrapper_in_t *in,gpm2_race_mm_wrapper_out_t *out){if(!in||!out)return -1;memset(out,0,sizeof(*out));out->waveclose_events=1;out->waveclose_arg=in->waveout_61b238;out->result=in->waveclose_result;return in->waveclose_result;}

int32_t gpm2_race_music_sample_play(int32_t sound_index,const gpm2_race_music_sample_in_t *in,gpm2_race_music_sample_out_t *out){
 int32_t result;if(!in||!out||!in->current_5caf60||!in->playback_61b258)return -1;memset(out,0,sizeof(*out));if(sound_index<=0)sound_index=0;
 if(in->mode_word_6b4754&1){
  if((uint32_t)sound_index==*in->current_5caf60&&*in->playback_61b258==0){out->sleep_events=1;strcpy_s(out->sleep_labels[0],sizeof(out->sleep_labels[0]),"play_music_sample: early exit");return 0;}
  *in->playback_61b258=1;out->loadstring_events=1;out->loadstring_id=sound_index+0x4267;
  out->file_play_events=1;result=gpm2_race_sound_file_play(0,in->resource_text?in->resource_text:"",&in->file_play,&out->file_play);*in->current_5caf60=(uint32_t)sound_index;
 }else{*in->playback_61b258=0;result=0;}
 out->sleep_events++;strcpy_s(out->sleep_labels[out->sleep_events-1],sizeof(out->sleep_labels[0]),"end play_music_sample");out->current_value=*in->current_5caf60;out->playback_value=*in->playback_61b258;out->result=result;return result;
}

int32_t gpm2_race_sound_file_play(int32_t flags,const char *filename,const gpm2_race_sound_file_play_in_t *in,gpm2_race_sound_file_play_out_t *out){
 char local[128];(void)flags;if(!filename||!in||!out)return -1;memset(out,0,sizeof(*out));out->open_events=1;
 if(in->open_result==-1){strcpy_s(local,sizeof(local),"c:\\gpm\\");local[3]=0;if(in->mode_word_6b4754&2)strcat_s(local,sizeof(local),"gpm2\\wav\\");else strcat_s(local,sizeof(local),"gpm2\\wal\\");out->append_events++;}
 else local[0]=0;
 out->close_events=1;strcat_s(local,sizeof(local),filename);out->append_events++;strcpy_s(out->current_7192c0,sizeof(out->current_7192c0),local);strcpy_s(out->prior_7191f8,sizeof(out->prior_7191f8),local);out->copy_events=2;out->speech_play_events=1;out->speech_window=in->window_6e932c;strcpy_s(out->speech_text,sizeof(out->speech_text),local);out->result=in->speech_play_result;return in->speech_play_result;
}

int32_t gpm2_race_speech_timer_tick(const gpm2_race_speech_timer_in_t *in,gpm2_race_speech_timer_out_t *out){
 gpm2_race_key_one_icon_cycle_in_t kin;gpm2_race_key_one_icon_cycle_out_t kout;
 if(!in||!out||!in->counter_61b254||!in->threshold_7191ec)return -1;memset(out,0,sizeof(*out));(*in->counter_61b254)++;
 if(*in->threshold_7191ec>*in->counter_61b254){out->counter_value=*in->counter_61b254;out->threshold_value=*in->threshold_7191ec;return 0;}
 out->killtimer_events=1;out->killtimer_args[0]=in->window_6e932c;out->killtimer_args[1]=0x47;
 if(in->icon_cycle_index&&in->icon_control_flag){memset(&kin,0,sizeof(kin));kin.window_state_result=in->window_state_result;if(gpm2_race_key_one_icon_cycle(in->icon_cycle_index,in->icon_control_flag,&kin,&kout)==1){out->icon_events=1;out->icon_code=kout.icon_code;}}
 *in->threshold_7191ec=0;out->counter_value=*in->counter_61b254;out->threshold_value=0;out->result=1;return 1;
}

int32_t gpm2_race_speech_timer_stop(const gpm2_race_speech_timer_in_t *in,gpm2_race_speech_timer_out_t *out){
 if(!in||!out||!in->threshold_7191ec)return -1;memset(out,0,sizeof(*out));out->killtimer_events=1;out->killtimer_args[0]=in->window_6e932c;out->killtimer_args[1]=0x47;*in->threshold_7191ec=0;out->threshold_value=0;out->counter_value=in->counter_61b254?*in->counter_61b254:0;out->result=1;return 1;
}

static uint32_t race_sound_le32(const uint8_t *p);
static void race_sound_write_le32(uint8_t *p,uint32_t value);

static int16_t race_save_s16(const uint8_t *p,uint32_t off);
static void race_save_put_s16(uint8_t *p,uint32_t off,int16_t value){p[off]=(uint8_t)value;p[off+1]=(uint8_t)((uint16_t)value>>8);}
int32_t gpm2_save_migrate(uint32_t handle,const gpm2_save_migrate_in_t *in,gpm2_save_migrate_out_t *out){
 int i;if(!in||!out)return -1;memset(out,0,sizeof(*out));memcpy(out->migrated,in->current_record,sizeof(out->migrated));out->read_events=1;out->read_args[0]=handle;out->read_args[1]=0x6b5f20;out->read_args[2]=0x90;out->backup_copy_events=1;out->table_copy_events=4;out->diffscore_events=1;out->helper4c1760_events=1;
 if(!in->helper4c1760_result){out->dialog_events=1;out->dialog_resource=0x3b87;out->result=1;return 1;}
 out->helper4c17b0_events=1;
 race_save_put_s16(out->migrated,0x2a,race_save_s16(in->loaded_record,0x2a));race_save_put_s16(out->migrated,0x16,race_save_s16(in->loaded_record,0x16));race_save_put_s16(out->migrated,0x18,race_save_s16(in->loaded_record,0x18));race_save_put_s16(out->migrated,0x1a,race_save_s16(in->loaded_record,0x1a));race_save_put_s16(out->migrated,0x2c,race_save_s16(in->loaded_record,0x2c));
 for(i=0;i<7;i++)race_save_put_s16(out->migrated,0x1c+i*2,race_save_s16(in->loaded_record,0x1c+i*2));
 for(i=0;i<4;i++)out->migrated[0x89+i]=in->loaded_record[0x89+i];
 race_save_put_s16(out->migrated,0x72,race_save_s16(in->loaded_record,0x72));race_save_put_s16(out->migrated,0x76,race_save_s16(in->loaded_record,0x76));
 out->helper459eb0_events=1;race_save_put_s16(out->migrated,0x74,(int16_t)in->helper459eb0_result);out->restore_copy_events=1;out->helper459eb0_events=2;out->helper46ee00_events=1;out->dialog_events=1;out->dialog_resource=0x3b96;out->result=1;return 1;
}

static int16_t race_save_s16(const uint8_t *p,uint32_t off){return (int16_t)((uint16_t)p[off]|((uint16_t)p[off+1]<<8));}

int32_t gpm2_commentary_sort_compare(uint32_t first_score,uint32_t second_score){
 if(second_score<first_score)return 1;if(second_score>first_score)return -1;return 0;
}

typedef struct{uint32_t score;uint8_t record;uint8_t padding;}gpm2_commentary_sort_record_t;

static int gpm2_commentary_sort_record_compare(const void *first,const void *second){
 const gpm2_commentary_sort_record_t *a=(const gpm2_commentary_sort_record_t *)first,*b=(const gpm2_commentary_sort_record_t *)second;if(a->score<b->score)return -1;if(a->score>b->score)return 1;return 0;
}

void gpm2_commentary_sort_build(const gpm2_commentary_sort_build_in_t *in,gpm2_commentary_sort_build_out_t *out){
 gpm2_commentary_sort_record_t records[78];int i;if(!in||!out)return;memset(out,0,sizeof(*out));memset(records,0,sizeof(records));
 for(i=0;i<78;i++){records[i].record=(uint8_t)i;records[i].score=0xffffffu-in->word_5a[i];if(in->byte_52[i]){records[i].score-=0x14;out->active_count++;}}
 qsort(records,78,sizeof(records[0]),gpm2_commentary_sort_record_compare);
 for(i=0;i<78;i++){out->order[i]=records[i].record;if(i<8)out->pointers[i]=0x6adb20+(uint32_t)records[i].record*174;}
}

static void gpm2_commentary_standard_ui(uint32_t ui[9],uint32_t text){
 ui[0]=2;ui[1]=text;ui[2]=0x23a;ui[3]=0x199;ui[4]=2;ui[5]=0x400d;ui[6]=1;ui[7]=1;ui[8]=0;
}

static void gpm2_rle_add_call(gpm2_rle_rows_out_t *out,uint32_t kind,uint32_t x,uint32_t row,uint32_t data,int32_t count){
 if(out->call_count<32){gpm2_rle_call_t *c=out->calls+out->call_count++;c->kind=kind;c->x=x;c->row=row;c->data=data;c->count=count;}
}

void gpm2_rle_palette_load(const gpm2_rle_palette_in_t *in,gpm2_rle_palette_out_t *out){
 const uint8_t *src;uint32_t outindex;int16_t groups;if(!in||!out||!in->data)return;memset(out,0,sizeof(*out));src=in->data;outindex=0;groups=(int16_t)(src[0]|((uint16_t)src[1]<<8));src+=2;groups--;
 while(groups>=0){
  uint32_t reps;uint32_t i;outindex+=*src++;reps=*src++;if(!reps)reps=256;
  for(i=0;i<reps;i++){
   uint32_t shift=in->shift_5b04a8&31;
   if(outindex<256){
    out->table[outindex*4+2]=(uint8_t)((uint32_t)(*src)<<shift);
    out->table[outindex*4+1]=(uint8_t)((uint32_t)(src[1])<<shift);
    out->table[outindex*4]=(uint8_t)((uint32_t)(src[2])<<shift);
    out->table[outindex*4+3]=0;
   }
   src+=3;outindex++;
  }
  groups--;
 }
 if(in->existing_713cf4)out->free_events=1;
 out->create_args[0]=0x5b04d0;out->create_args[1]=0x100;
 out->map1_args[0]=in->value_5b03e0;out->map1_args[1]=0xaaaa;out->map1_args[2]=0;
 out->map2_args[0]=in->value_6dacd0;out->map2_args[1]=0xaaaa;out->map2_args[2]=0;
 out->memory1_args[0]=in->value_5b03e0;out->memory1_args[1]=0;out->memory1_args[2]=0x100;out->memory1_args[3]=0x5b04d0;
 out->memory2_args[0]=0x6f7380;out->memory2_args[1]=0;out->memory2_args[2]=0x100;out->memory2_args[3]=0x5b04d0;
}

void gpm2_rle_rows_decode(const gpm2_rle_rows_in_t *in,gpm2_rle_rows_out_t *out){
 const uint8_t *src;int32_t lines;uint32_t row;int32_t limit;if(!in||!out||!in->data)return;memset(out,0,sizeof(*out));src=in->data;lines=in->line_count_5b0a84;row=in->row_5b08d4;limit=(int32_t)(in->limit_base_5b08d0+in->xstart_5b04b0);lines--;
 while(lines>=0){
  int32_t x=(int32_t)in->xstart_5b04b0;int8_t code=0;src++;
  for(;;){
   x+=(int32_t)code;if(x>=limit)break;
   code=(int8_t)*src++;
   if(code>=0){
    uint32_t color=*src++;gpm2_rle_add_call(out,0x5f0,(uint32_t)x,row,color,code);
   }else{
    uint8_t mag=(uint8_t)(-(uint8_t)code);int32_t count=(int8_t)mag;gpm2_rle_add_call(out,0x590,(uint32_t)x,row,*src,count);src+=(uint32_t)count;code=(int8_t)mag;
   }
  }
  row++;lines--;
 }
}

void gpm2_rle_rows_decode_alt(const gpm2_rle_rows_in_t *in,gpm2_rle_rows_out_t *out){
 const uint8_t *head;const uint8_t *data;int16_t rows;uint32_t row;if(!in||!out||!in->data)return;memset(out,0,sizeof(*out));head=in->data;row=(uint32_t)((int32_t)(int16_t)(head[0]|((uint16_t)head[1]<<8))+(int32_t)in->row_5b08d4);rows=(int16_t)(head[2]|((uint16_t)head[3]<<8));data=head+4;rows--;
 while(rows>=0){
  int32_t x=(int32_t)in->xstart_5b04b0;uint8_t items;
  if(x>=640)break;
  items=*data++;
  while(items&&x<640){
   int8_t code;x+=(int32_t)(uint8_t)*data++;code=(int8_t)*data++;
   if(code<0){
    uint8_t mag=(uint8_t)(-(uint8_t)code);int32_t count=(int8_t)mag;uint32_t color=*data++;gpm2_rle_add_call(out,0x5f0,(uint32_t)x,row,color,count);x+=count;
   }else{
    gpm2_rle_add_call(out,0x590,(uint32_t)x,row,*data,code);data+=(uint32_t)code;x+=code;
   }
   items--;
  }
  row++;rows--;
 }
}

void gpm2_rle_rows_decode_words(const gpm2_rle_rows_in_t *in,gpm2_rle_rows_out_t *out){
 const uint8_t *ptr;int16_t rows;uint32_t row;int32_t right;if(!in||!out||!in->data)return;memset(out,0,sizeof(*out));ptr=in->data;rows=(int16_t)(ptr[0]|((uint16_t)ptr[1]<<8));ptr+=2;row=in->row_5b08d4;right=(int32_t)(in->limit_base_5b08d0+in->xstart_5b04b0-1);
 for(;;){
  int16_t code;
read_command:
  code=(int16_t)(ptr[0]|((uint16_t)ptr[1]<<8));ptr+=2;
  if(code<0){
   if(((uint16_t)code)&0x4000){
    row=(uint32_t)((int32_t)row-(int32_t)code);
    goto read_command;
   }
   gpm2_rle_add_call(out,0x560,(uint32_t)right,row,0,code);
   code=(int16_t)(ptr[0]|((uint16_t)ptr[1]<<8));ptr+=2;
   if(code==0)goto row_done;
  }
  {
   int32_t x=(int32_t)in->xstart_5b04b0;
   while(code!=0){
    int32_t doubled;x+=(int32_t)(uint8_t)*ptr++;doubled=(int8_t)*ptr++;doubled+=doubled;
    if(doubled>=0){
     gpm2_rle_add_call(out,0x590,(uint32_t)x,row,*ptr,doubled);x+=doubled;ptr+=(uint32_t)doubled;
    }else{
     uint16_t word;doubled=-doubled;word=(uint16_t)(ptr[0]|((uint16_t)ptr[1]<<8));ptr+=2;gpm2_rle_add_call(out,0x650,(uint32_t)x,row,word,doubled>>1);x+=doubled;
    }
    code=(int16_t)(code-1);
   }
  }
row_done:
  row++;rows=(int16_t)(rows-1);if(rows<=0)break;
 }
}

void gpm2_rle_dispatch(const uint8_t *header,const uint8_t *chunks,gpm2_rle_dispatch_out_t *out){
 int32_t i;int16_t count;const uint8_t *cur;if(!header||!chunks||!out)return;memset(out,0,sizeof(*out));count=(int16_t)(header[6]|((uint16_t)header[7]<<8));cur=chunks;
 for(i=0;i<count;i++){
  const uint8_t *record=cur;uint32_t size;uint16_t type;if(out->count<16){uint32_t slot=out->count;size=(uint32_t)record[0]|((uint32_t)record[1]<<8)|((uint32_t)record[2]<<16)|((uint32_t)record[3]<<24);type=(uint16_t)(record[4]|((uint16_t)record[5]<<8));out->types[slot]=type;out->payload_offsets[slot]=(uint32_t)(record+6-chunks);out->count++;
   if(type==4){if(out->shift_count<4)out->shift_writes[out->shift_count++]=0;}
   else if(type==11){if(out->shift_count<4)out->shift_writes[out->shift_count++]=2;}
   cur+=size;
  }else{size=(uint32_t)record[0]|((uint32_t)record[1]<<8)|((uint32_t)record[2]<<16)|((uint32_t)record[3]<<24);cur+=size;}
 }
}

void gpm2_blit_select(const gpm2_blit_select_in_t *in,gpm2_blit_select_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->obj_713cf4)out->map_events=1;
 if(in->flags_5b04bc&1){out->kind=0x6a;out->args[0]=in->target_6dacd0;out->args[1]=in->x_5b04b8;out->args[2]=in->y_5b04c4;out->args[3]=in->width_5b08d0*2;out->args[4]=in->height_5b0a84*2;out->args[5]=in->window_5b03e0;out->args[6]=0;out->args[7]=0;out->args[8]=in->width_5b08d0;out->args[9]=in->height_5b0a84;}
 else if(in->flags_5b04bc&2){out->kind=0x6a;out->args[0]=in->target_6dacd0;out->args[1]=0;out->args[2]=0;out->args[3]=0x280;out->args[4]=0x1cc;out->args[5]=in->window_5b03e0;out->args[6]=0;out->args[7]=0;out->args[8]=in->width_5b08d0;out->args[9]=in->height_5b0a84;}
 else{out->kind=0x52;out->args[0]=in->target_6dacd0;out->args[1]=in->x_5b04b8;out->args[2]=in->y_5b04c4;out->args[3]=in->width_5b08d0;out->args[4]=in->height_5b0a84;out->args[5]=in->window_5b03e0;out->args[6]=0;out->args[7]=0;}
}

void gpm2_offset_update(const gpm2_offset_update_in_t *in,gpm2_offset_update_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->import_events=1;out->validate_events=1;if(in->validate_result<0){out->result=in->validate_result;return;}out->field54=in->base50+in->read0;out->result=0;
}

void gpm2_frame_decode(const gpm2_frame_decode_in_t *in,gpm2_frame_decode_out_t *out){
 int32_t result;if(!in||!out)return;memset(out,0,sizeof(*out));out->frame_out=in->frame_5b04ac;out->validate_events=1;result=in->validate_result;if(result<0){out->result=result;return;}
 if((in->header1&0xffff)!=0xf1fa){out->result=-3;return;}
 if((int32_t)(in->header0-0x10)>0){
  out->memory_events=1;result=in->memory_result;
  if(result>=0){out->decode_events=1;result=in->decode_result;if(result>=0){out->dispatch_events=1;result=in->dispatch_result;if(in->flag_5b03e8&&in->frame_5b04ac==in->end_5b08d8)result=(int32_t)in->delay_5b04a4;}}
  out->free_events=1;
 }
 if(in->blit_flags&3)out->blit_kind=0x6a;else out->blit_kind=0x52;
 if(in->end_5b08d8==in->frame_5b04ac)out->end_events=1;
 out->frame_out=in->frame_5b04ac+1;out->result=result;
}

void gpm2_timer_frame_callback(const gpm2_timer_frame_in_t *in,gpm2_timer_frame_out_t *out){
 int decode=0;if(!in||!out)return;memset(out,0,sizeof(*out));out->frame_out=in->frame_5b04ac;
 if(in->frame_5b04ac<=in->end_5b08dc){out->first_decode_events=1;decode=in->first_decode_result;if(decode>=0)return;}
 if(in->active_5b03ec){out->reset_events=1;out->frame_out=1;out->offset_events=1;out->import_events=1;out->second_decode_events=1;return;}
 if(!in->exit_7191ec){out->finish_events=1;out->cleanup_events=1;}
}

void gpm2_config_load(const char *path,const gpm2_config_load_in_t *in,gpm2_config_load_out_t *out){
 int32_t handle;if(!in||!out)return;memset(out,0,sizeof(*out));
 if(!path||!path[0]){out->flag_out=0;out->result=1;return;}
 out->contains_events=1;if(!in->contains_result){out->flag_out=0;out->result=1;return;}
 out->open_events=1;handle=in->open1_result;
 if(!handle){out->fallback_events=1;out->open_events++;handle=in->open2_result;if(!handle){out->result=0;return;}}
 out->flag_out=(uint32_t)handle;out->read_events=1;out->validate_events=1;if(in->validate_result){out->result=0;return;}out->init_events=1;out->result=1;
}

void gpm2_config_table_load(const gpm2_config_table_in_t *in,gpm2_config_table_out_t *out){
 uint32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));out->end_out=in->end_value;out->delay_out=in->delay_value;
 for(i=0;i<in->delay_value&&i<8;i++){out->record_events++;out->nul_events++;out->values[0][i]=in->values[0][i];out->values[1][i]=in->values[1][i];out->values[2][i]=in->values[2][i];}
}

void gpm2_config_close(const gpm2_config_close_in_t *in,gpm2_config_close_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->handle)out->close_events=1;out->end_out=0;
}

void gpm2_draw_pixel(gpm2_draw_buffer_t *out,uint32_t x,uint32_t row,uint8_t value){
 uint32_t o;if(!out)return;o=x+row*320;if(o<sizeof(out->buffer))out->buffer[o]=value;
}

void gpm2_draw_literal(gpm2_draw_buffer_t *out,uint32_t x,uint32_t row,const uint8_t *data,uint16_t count){
 uint32_t o;if(!out||!data)return;o=x+row*320;while(count){if(o<sizeof(out->buffer))out->buffer[o]=*data;data++;o++;count=(uint16_t)(count-1);}
}

void gpm2_draw_repeat(gpm2_draw_buffer_t *out,uint32_t x,uint32_t row,uint8_t value,uint16_t count){
 uint32_t o;if(!out)return;o=x+row*320;while(count){if(o<sizeof(out->buffer))out->buffer[o]=value;o++;count=(uint16_t)(count-1);}
}

void gpm2_draw_words(gpm2_draw_buffer_t *out,uint32_t x,uint32_t row,uint16_t value,int32_t count){
 uint32_t o;if(!out)return;o=x+row*320;count--;while(count>=0){if(o+1<sizeof(out->buffer)){out->buffer[o]=(uint8_t)value;out->buffer[o+1]=(uint8_t)(value>>8);}o+=2;count--;}
}

void gpm2_empty_wrapper(uint32_t a,uint32_t b,uint32_t c,gpm2_empty_wrapper_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->discarded_sum=a+c;out->forwarded[0]=a;out->forwarded[1]=b;out->forwarded[2]=c;out->empty_calls=1;
}

void gpm2_mem_alloc(uint32_t size,const gpm2_mem_alloc_in_t *in,gpm2_mem_alloc_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->alloc_args[0]=0;out->alloc_args[1]=size;if(!in->alloc_handle){out->result=-5;return;}out->lock_events=1;out->field0=in->lock_ptr;out->field4=in->lock_ptr;out->result=0;
}

void gpm2_mem_free(uint32_t field4,gpm2_mem_free_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));if(field4){out->unlock_events=1;out->free_events=1;}
}

void gpm2_file_open(const char *path,const gpm2_file_open_in_t *in,gpm2_file_open_out_t *out){
 (void)path;if(!in||!out)return;memset(out,0,sizeof(*out));out->handle_out=(uint32_t)in->open_result;if(in->open_result==-1){out->result=-4;return;}out->result=0;
}

void gpm2_file_read(uint32_t dest,uint32_t size,uint32_t handle,const gpm2_file_read_in_t *in,gpm2_file_read_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->args[0]=handle;out->args[1]=dest;out->args[2]=size;out->result=(in->bytes_read==size)?0:-6;
}

void gpm2_chunk_read(uint32_t remaining,const gpm2_chunk_read_in_t *in,gpm2_chunk_read_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));while(remaining){uint32_t chunk=remaining;if(chunk>=0xfff0)chunk=0xfff0;if(out->count<8)out->chunks[out->count]=chunk;out->count++;if(in->read_error<0){out->result=in->read_error;return;}remaining-=chunk;}out->result=0;
}

void gpm2_bitmap_create(uint32_t width,int32_t height,const gpm2_bitmap_create_in_t *in,gpm2_bitmap_create_out_t *out){
 (void)width;if(!in||!out)return;memset(out,0,sizeof(*out));if(!in->init_result){out->result=0;return;}out->neg_height=-height;out->create_dc_events=1;if(!in->dc){out->result=0;return;}out->create_bitmap_events=1;if(!in->bitmap){out->delete_events=1;out->result=0;return;}out->select_events=1;out->result=(int32_t)in->dc;
}

void gpm2_bitmap_finish(uint32_t arg,const gpm2_bitmap_finish_in_t *in,gpm2_bitmap_finish_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(!in->dc){out->result=0;return;}out->select_events=1;if(!in->bitmap){out->result=0;return;}out->select_events=2;if(!in->reselect_result){out->result=0;return;}out->info_events=1;if(!in->info_result){out->result=0;return;}out->memory_events=1;out->memory_args[0]=in->dc;out->memory_args[1]=0;out->memory_args[2]=0x100;out->memory_args[3]=arg;out->result=1;
}

static void gpm2_ui_seq(gpm2_ui_chain_out_t *out,uint32_t tag){if(out&&out->n<32)out->seq[out->n++]=tag;}
static void gpm2_ui_reset(gpm2_ui_chain_out_t *out){if(out)memset(out,0,sizeof(*out));}
void gpm2_ui_chain_a30(uint32_t window,gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);if(window)gpm2_ui_seq(out,0x44e090);}
void gpm2_ui_chain_a60(gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x4eea70);}
void gpm2_ui_chain_a70(gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x4a2100);gpm2_ui_seq(out,0x44e0e0);gpm2_ui_seq(out,0x44e7c0);gpm2_ui_seq(out,0x44ead0);gpm2_ui_seq(out,0x4eead0);}
void gpm2_ui_chain_ad0(gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x411d80);gpm2_ui_seq(out,0x4076e0);}
void gpm2_ui_chain_b00(gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x4a2100);gpm2_ui_seq(out,0x4ef280);}
void gpm2_ui_chain_b30(uint32_t value,gpm2_ui_chain_out_t *out){(void)value;gpm2_ui_reset(out);gpm2_ui_seq(out,0x4a2100);gpm2_ui_seq(out,0x403340);gpm2_ui_seq(out,0x411d80);gpm2_ui_seq(out,0x4076e0);}
void gpm2_ui_chain_b90(int32_t inner_result,gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x4a2100);gpm2_ui_seq(out,0x4b3e90);gpm2_ui_seq(out,0x4ed300);if(!inner_result)gpm2_ui_seq(out,0x4eebf0);}
void gpm2_ui_chain_bf0(gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x4eede0);gpm2_ui_seq(out,0x4a2100);gpm2_ui_seq(out,0x44e0e0);gpm2_ui_seq(out,0x44e7c0);gpm2_ui_seq(out,0x44ead0);gpm2_ui_seq(out,0x407790);}
void gpm2_ui_chain_c70(gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x407920);gpm2_ui_seq(out,0x44e0e0);gpm2_ui_seq(out,0x44e7c0);gpm2_ui_seq(out,0x44ead0);}

void gpm2_scroll_text(const gpm2_scroll_text_in_t *in,gpm2_scroll_text_out_t *out){
 uint32_t y;uint32_t index;if(!in||!out)return;memset(out,0,sizeof(*out));y=in->y;index=in->index;
 while(y<0x168&&index<0x6a){out->draw_events++;y+=0x23;index++;}
 y=((uint16_t)(in->y-4));
 if(y<0x28){y+=0x23;index++;if(index==0x6a){y=0x168;index=0;}}
 out->y_out=(uint16_t)y;out->index_out=(uint8_t)index;out->invalidate_events=1;
}

void gpm2_marker_parse(const gpm2_marker_parse_in_t *in,gpm2_marker_parse_out_t *out){
 uint32_t pos=0,start=0,count=0,done=0;if(!in||!out)return;memset(out,0,sizeof(*out));
 while(!done&&pos<32){
  uint8_t c=in->chars[pos];
  if(c=='-'){if(count<16){out->starts[count]=start;out->lengths[count]=pos-start;}count++;start=pos+1;}
  else if(c=='!')done=1;
  pos++;
 }
 out->count=count;out->clear1=0;out->clear2=0;
}

void gpm2_marker_render(const gpm2_marker_render_in_t *in,gpm2_marker_render_out_t *out){
 uint32_t tick,index,old,i;if(!in||!out)return;memset(out,0,sizeof(*out));tick=in->tick+1;if(tick<3){out->tick_out=tick;out->skipped=1;out->cycle_out=in->cycle;out->index_out=in->index;return;}
 tick=0;out->format_events=1;out->text_events=1;out->cycle_out=in->cycle+1;if(out->cycle_out>20)out->cycle_out=1;
 index=in->index;if(index<4){uint32_t len=in->lengths[index];for(i=0;i<len&&i<8;i++){out->char_events++;out->draw_events+=2;}}
 old=index;index++;if(in->count<=old){index=0;out->refresh_events=1;}else out->invalidate_events=1;
 out->tick_out=tick;out->index_out=index;
}

void gpm2_marker_refresh_callback(uint32_t flag,gpm2_ui_chain_out_t *out){(void)flag;gpm2_ui_chain_c70(out);}

void gpm2_line_text_paint(const char *text,gpm2_line_text_out_t *out){
 const char *p;uint32_t y;if(!text||!out)return;memset(out,0,sizeof(*out));out->box_events=1;out->color=0xb;p=text;y=400;
 for(;;){if(out->draw_count<8)out->y[out->draw_count]=y;out->draw_count++;y+=15;p= strchr(p,'\n');if(!p)break;p++;}
}

void gpm2_ui2_f0e0(gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x4a2100);gpm2_ui_seq(out,0x411d80);gpm2_ui_seq(out,0x4ef170);gpm2_ui_seq(out,0x44d6a0);gpm2_ui_seq(out,0x4076e0);}
void gpm2_ui2_f140(gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x4b3f60);gpm2_ui_seq(out,0x4a2100);gpm2_ui_seq(out,0x4076a0);gpm2_ui_seq(out,0x43b8a0);}
void gpm2_ui2_f280(gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x4ef290);}
void gpm2_ui2_f290(gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x4b3f60);gpm2_ui_seq(out,0x4eeb30);}
void gpm2_ui2_f2b0(gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x44e0e0);gpm2_ui_seq(out,0x44e7c0);gpm2_ui_seq(out,0x44ead0);gpm2_ui_seq(out,0x4076e0);}
void gpm2_ui2_f310(gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x411d80);gpm2_ui_seq(out,0x4ef170);}
void gpm2_ui2_f330(gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x4076a0);gpm2_ui_seq(out,0x4a2100);}
void gpm2_ui2_f350(gpm2_ui_chain_out_t *out){gpm2_ui_reset(out);gpm2_ui_seq(out,0x40b0a0);}

void gpm2_mode_dispatch(uint32_t mode,const gpm2_mode_dispatch_in_t *in,gpm2_mode_dispatch_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->copied_source=in->source_6e8ed0;out->loader_events=1;out->count_out=in->count_6dc7e0;
 if(mode==0){uint32_t n=(uint32_t)(int32_t)in->count_6dc7e0*926;if(n<sizeof(in->table))out->selected_byte=in->table[n];out->lane=0x451710;}
 else if(mode==1)out->lane=0x4eff60;
 else if(mode==2)out->lane=0x4ef440;
 else if(mode==3)out->lane=0x4f0f90;
 else if(mode==4)out->lane=0x4f2070;
}

void gpm2_mode_ui(const gpm2_mode_ui_in_t *in,gpm2_mode_ui_out_t *out){
 uint32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));out->count_out=in->count_6dc7e0;out->callback_base=(in->mode_645d02==10)?0x407550:0x40bd00;out->main_events=1;
 for(i=0;i<5;i++){out->child_events++;out->child_y[i]=0x58+i*38;out->child_ptr[i]=0x6be750+i*36;}
 out->finalize_call=(in->mode_645d02==10)?0x450010:0x4508b0;out->close_events=1;if(in->flags_6b4754&8)out->special_events=1;
}

void gpm2_ranked_ui(const gpm2_ranked_ui_in_t *in,gpm2_ranked_ui_out_t *out){
 uint8_t order[5]={0,1,2,3,4};int32_t score[5];uint32_t i,j;if(!in||!out)return;memset(out,0,sizeof(*out));
 for(i=0;i<5;i++)score[i]=10-in->scores[i];
 for(i=0;i<5;i++)for(j=i+1;j<5;j++)if(score[j]<score[i]){int32_t ts=score[i];uint8_t ti=order[i];score[i]=score[j];order[i]=order[j];score[j]=ts;order[j]=ti;}
 for(i=0;i<5;i++){out->order[i]=order[i];out->scores_out[i]=score[i];}
 out->count_out=in->count_6dc7e0;out->callback_base=(in->mode_645d02==10)?0x407550:0x40bd00;out->main_events=1;
 for(i=0;i<5;i++){out->child_events++;out->child_y[i]=0x56+i*0x26;out->child_ptr[i]=0x6bec10+(uint32_t)order[i]*36;}
 out->finalize_call=(in->mode_645d02==10)?0x450010:0x4508b0;out->close_events=1;out->special_arg=0x19;
}

uint32_t gpm2_threshold_check(const gpm2_threshold_in_t *in,gpm2_threshold_out_t *out){
 uint32_t scaled,limit;if(!in)return 0;scaled=(uint32_t)(int32_t)in->score*1000000u;limit=in->row*1000000u;
 if(out){memset(out,0,sizeof(*out));out->scaled=scaled;out->row_limit=in->row;}
 if(limit>=scaled)return 1;
 if(out){out->resource_calls=2;out->format_calls=1;out->dialog_calls=1;}return 0;
}

void gpm2_table_render(const gpm2_table_render_in_t *in,gpm2_table_render_out_t *out){
 uint32_t i,j;if(!in||!out)return;memset(out,0,sizeof(*out));out->row_count=5;
 for(i=0;i<5;i++){uint32_t count=0;out->row_color[i]=(i==in->selected)?100:11;out->row_y[i]=0x5c+i*38;for(j=0;j<14;j++)if(in->states[j]!=2&&in->selections[j]==i)count++;out->row_count_result[i]=count;}
 out->detail_calls=1;if(in->selected==5){out->detail_first=-1;out->detail_ptr=0;out->detail_third=0;}else{out->detail_first=in->selected;out->detail_ptr=0x6be750+(uint32_t)in->selected*36;out->detail_third=in->detail_color;}
}

uint32_t gpm2_participation_count(uint8_t selection,const uint8_t *states,const uint8_t *selections){
 uint32_t i,count=0;if(!states||!selections)return 0;for(i=0;i<14;i++)if(states[i]!=2&&selections[i]==selection)count++;return count;
}

uint32_t gpm2_spacing_for_participants(uint8_t selection,const uint8_t *states,const uint8_t *selections){
 uint32_t count=gpm2_participation_count(selection,states,selections);if(count>=5)return 0x10;return 0x10+(5-count)*2;
}

void gpm2_random_assign(const gpm2_random_assign_in_t *in,gpm2_random_assign_out_t *out){
 uint8_t used[10]={0};uint32_t i,draw=0;if(!in||!out)return;memset(out,0,sizeof(*out));
 for(i=0;i<5;i++){int32_t v;do{v=(in->randoms[draw++]*10)/0x7fff;}while(v>=0&&v<10&&used[v]==0xff);if(v>=0&&v<10)used[v]=0xff;out->values[i]=(int16_t)v;}
 out->draws=draw;
}

uint32_t gpm2_scaled_table_call(uint32_t index,int32_t value,const gpm2_scaled_call_in_t *in,gpm2_scaled_call_out_t *out){
 int32_t scaled;if(!in||!out)return 0;scaled=((value-8)/8)*5;memset(out,0,sizeof(*out));out->table_value=in->table[index&7];out->scaled=scaled;out->third=0xfa;return in->helper_result;
}

void gpm2_five_fixed_ui(const gpm2_five_fixed_ui_in_t *in,gpm2_five_fixed_ui_out_t *out){
 uint32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));out->count_out=in->count_6dc7e0;out->callback_base=(in->mode_645d02==10)?0x407550:0x40bd00;out->main_events=1;
 for(i=0;i<5;i++){out->child_events++;out->child_y[i]=0x57+i*0x28;out->child_ptr[i]=0x6e8b10+i*0x24;}
 out->finalize_call=(in->mode_645d02==10)?0x450010:0x4508b0;out->random_quotient=(in->random_value*5)/0x7fff;out->close_events=1;out->special_arg=0x1f;
}

uint32_t gpm2_scaled_table_call_b(uint32_t index,int32_t value,const gpm2_scaled_call_in_t *in,gpm2_scaled_call_out_t *out){
 int32_t scaled;if(!in||!out)return 0;scaled=((value-8)/8)*5;memset(out,0,sizeof(*out));out->table_value=in->table[index&7];out->scaled=scaled;out->third=0xfa;return in->helper_result;
}

uint32_t gpm2_participation_count_b(uint8_t selection,const uint8_t *states,const uint8_t *selections){
 return gpm2_participation_count(selection,states,selections);
}

uint32_t gpm2_spacing_variant_b(uint8_t selection,const uint8_t *states,const uint8_t *selections){
 uint32_t count=gpm2_participation_count_b(selection,states,selections);return 0x10+(4-count)*2;
}

uint32_t gpm2_unsigned_round_helper(uint32_t value,uint32_t percent,uint32_t quantum){
 uint32_t v=(uint32_t)(((uint32_t)(percent+100))*value/100u);if(quantum>1&&(v%quantum)!=0)v=(v/quantum+1)*quantum;return v;
}

void gpm2_capped_random_distribution(const gpm2_capped_random_in_t *in,gpm2_capped_random_out_t *out){
 uint8_t counts[5]={0};uint32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));
 for(i=0;i<16;i++){int32_t v=(in->randoms[i]*5)/0x7fff;while(v>=0&&v<5&&counts[v]>=5)v=(v>=4)?0:v+1;if(v>=0&&v<5)counts[v]++;out->values[i]=(uint8_t)v;out->draws++;}
 for(i=0;i<5;i++)out->counts[i]=counts[i];
}

uint32_t gpm2_inverse_scale_quantized(uint32_t value,uint32_t amount,uint32_t quantum){
 uint32_t v=(uint32_t)((100u-amount)*value/100u);if(quantum>1&&(v%quantum)!=0)v=(v/quantum+1)*quantum;return v;
}

uint32_t gpm2_signed_scale_select(uint32_t value,int32_t amount,uint32_t quantum){
 if(amount>=0)return gpm2_unsigned_round_helper(value,(uint32_t)amount,quantum);return gpm2_inverse_scale_quantized(value,0u-(uint32_t)amount,quantum);
}

uint32_t gpm2_participation_count_c(uint8_t selection,const uint8_t *states,const uint8_t *selections){
 return gpm2_participation_count(selection,states,selections);
}

uint32_t gpm2_spacing_variant_c(uint8_t selection,const uint8_t *states,const uint8_t *selections){
 uint32_t count=gpm2_participation_count_c(selection,states,selections);if(count>=5)return 0x10;return 0x10+(5-count)*2;
}

uint32_t gpm2_scaled_four_table_call(uint32_t index,int32_t value,const gpm2_scaled_four_in_t *in,gpm2_scaled_four_out_t *out){
 int32_t scaled;uint32_t table;if(!in||!out)return 0;scaled=((value-4)/4)*2;table=in->table[index&7];memset(out,0,sizeof(*out));out->table_value=table;out->scaled=scaled;out->third=0xfa;return gpm2_inverse_scale_quantized(table,(uint32_t)scaled,0xfa);
}

void gpm2_ranked_six_ui(const gpm2_ranked_six_ui_in_t *in,gpm2_ranked_six_ui_out_t *out){
 uint8_t order[5]={0,1,2,3,4};int32_t score[5];uint32_t i,j;if(!in||!out)return;memset(out,0,sizeof(*out));
 for(i=0;i<5;i++)score[i]=10-in->scores[i];
 for(i=0;i<5;i++)for(j=i+1;j<5;j++)if(score[j]<score[i]){int32_t ts=score[i];uint8_t ti=order[i];score[i]=score[j];order[i]=order[j];score[j]=ts;order[j]=ti;}
 for(i=0;i<5;i++){out->order[i]=order[i];out->scores_out[i]=score[i];}
 out->count_out=in->count_6dc7e0;out->selected_out=(in->selected>5)?5:in->selected;out->copied_source=in->source_6e8ed0;out->loader_events=1;out->callback_base=(in->mode_645d02==10)?0x407550:0x40bd00;out->main_events=1;
 for(i=0;i<5;i++){out->child_events++;out->child_y[i]=0x2f+(i+1)*0x26;out->child_ptr[i]=0x6dfa30+(uint32_t)order[i]*36;}
 out->child_events++;out->child_y[5]=0x2f+5*0x26+0x28;out->child_ptr[5]=0x6dfa30+0xb4;
 out->finalize_call=(in->mode_645d02==10)?0x450010:0x4508b0;out->close_events=1;out->special_arg=0x1b;
}

uint32_t gpm2_scaled_four_table_call_b(uint32_t index,int32_t value,const gpm2_scaled_four_in_t *in,gpm2_scaled_four_out_t *out){
 int32_t scaled;uint32_t table;if(!in||!out)return 0;scaled=((value-8)/4)*2;table=in->table[index&7];memset(out,0,sizeof(*out));out->table_value=table;out->scaled=scaled;out->third=0xfa;return gpm2_inverse_scale_quantized(table,(uint32_t)scaled,0xfa);
}

uint32_t gpm2_range_validate_1_16(int32_t value,gpm2_range_validate_out_t *out){
 if(out)memset(out,0,sizeof(*out));if(value>=1&&value<=16)return 1;if(out){out->resource_calls=2;out->dialog_calls=1;}return 0;
}

void gpm2_table_dispatch(uint32_t command,const gpm2_table_dispatch_in_t *in,gpm2_table_dispatch_out_t *out){
 uint32_t lane=command-1,index;if(!in||!out)return;memset(out,0,sizeof(*out));out->stored_command=command;out->lane_index=lane;index=in->index_69c998&7;
 if(lane==0){out->resource_id=0x22eb;out->table_base=0x6bec10;}
 else if(lane==1){out->resource_id=0x22f8;out->table_base=0x6e8b10;}
 else if(lane==2){out->resource_id=0x3aaa;out->table_base=0x6be750;}
 else if(lane==3){out->resource_id=0x277e;out->table_base=0x6dfa30;}
 else lane=0xffffffff;
 out->lane_index=lane;if(out->table_base)out->table_value=in->table[index];
 out->first_callback=0x4f36f0;out->second_callback=0x4f3110;out->create_events=4;out->draw_events=2;out->finish_calls=1;
}

void gpm2_table_paint(const gpm2_table_paint_in_t *in,gpm2_table_paint_out_t *out){
 uint32_t i,col=0,y=0x32;if(!in||!out)return;memset(out,0,sizeof(*out));out->lane_index=in->command-1;
 if(out->lane_index==0)out->selection_offset=0x3c;else if(out->lane_index==1)out->selection_offset=0x48;else if(out->lane_index==2)out->selection_offset=0x44;else if(out->lane_index==3)out->selection_offset=0x50;
 for(i=0;i<14;i++){
  if(in->states[i]==2)continue;
  if(col==3){col=0;y+=0x14;}
  if(in->selections[i]!=in->target)continue;
  out->paint_index[out->painted]=(uint8_t)i;out->paint_x[out->painted]=0x28+col*0x48;out->paint_y[out->painted]=y;out->painted++;col++;
 }
 if(out->painted==0)out->empty_draws=1;out->footer_draws=2;out->final_callback=0x4f3660;out->final_arg=0;
}

void gpm2_detail_dispatch(uint32_t command,uint32_t arg,gpm2_detail_dispatch_out_t *out){
 uint32_t lane=command-1;if(!out)return;memset(out,0,sizeof(*out));out->lane_index=lane;
 if(lane==0)out->target=0x4f0ca0;else if(lane==1)out->target=0x4f1a20;else if(lane==2)out->target=0x4f1e20;else if(lane==3)out->target=0x4f2c30;
 if(out->target){out->passed_arg=arg;out->calls=1;}else out->lane_index=0xffffffff;
}

void gpm2_table_input(uint32_t event,const gpm2_table_input_in_t *in,gpm2_table_input_out_t *out){
 uint32_t lane;if(!in||!out)return;memset(out,0,sizeof(*out));out->length_out=in->length;
 if(event==0){out->close_calls=1;return;}
 if(event==1){out->redraw_lane=in->command;lane=in->command-1;if(lane==0)out->redraw_target=0x4f38d0;else if(lane==1)out->redraw_target=0x4f3d40;else if(lane==2)out->redraw_target=0x4f4190;else if(lane==3)out->redraw_target=0x4f4600;return;}
 if(event==2){
  if(in->length<100){out->length_out=in->length+1;out->update_calls=1;out->detail_calls=1;}
  return;
 }
 if(event==3){
  if(in->length>1){out->length_out=in->length-1;out->update_calls=1;out->detail_calls=1;}
  return;
 }
 if(event==4){
  out->length_out=in->length;if(out->length_out>=100)out->length_out=100;if(out->length_out<=1)out->length_out=1;out->update_calls=1;out->detail_calls=1;
 }
}

void gpm2_window_small_init(gpm2_window_small_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->class_style=0x1003;out->class_callback=0x4f5950;out->init_extra0=0;out->init_extra1=0;
}
void gpm2_window_small_all(gpm2_window_small_out_t *out){
 uint32_t i;if(!out)return;memset(out,0,sizeof(*out));for(i=0;i<8;i++){out->cleanup_args[out->cleanup_calls++]=i;}
}
void gpm2_window_small_scan(const uint32_t handles[8],uint32_t needle,gpm2_window_small_out_t *out){
 uint32_t i;if(!handles||!out)return;memset(out,0,sizeof(*out));for(i=0;i<8;i++)if(handles[i]==needle)out->cleanup_args[out->cleanup_calls++]=i;
}
void gpm2_window_small_one(uint32_t arg,gpm2_window_small_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->cleanup_args[out->cleanup_calls++]=arg;
}
void gpm2_window_small_close(gpm2_window_small_out_t *out){
 if(!out)return;gpm2_window_small_all(out);out->unregister_calls=1;
}

void gpm2_window_destroy_deep(uint32_t slot,const gpm2_window_destroy_in_t *in,gpm2_window_destroy_out_t *out){
 (void)slot;if(!in||!out)return;memset(out,0,sizeof(*out));if(!in->object||!in->enabled)return;
 if(in->owner&&in->peer)out->owner_messages=2;
 out->update_calls=1;out->destroy_calls=1;out->final_calls=1;
}
void gpm2_window_destroy_gate(int32_t slot,const gpm2_window_destroy_in_t *in,gpm2_window_destroy_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(slot<0||!in->object||!in->enabled)return;out->forwarded=1;
}

void gpm2_window_release(uint32_t slot,const gpm2_window_release_in_t *in,gpm2_window_release_out_t *out){
 int32_t type;if(!in||!out)return;memset(out,0,sizeof(*out));if(slot==0){out->early_exit=1;return;}
 out->release_calls=2;out->destroy_calls=1;out->zeroed_fields=4;type=(int32_t)in->type;
 if(type==1){out->command_kind=4;out->command_calls=1;}
 else if(type==3){out->child_close_type=7;out->command_kind=1;out->command_calls=1;}
 else if(type==5){out->command_kind=3;out->command_calls=1;}
 else if(type==6){out->command_kind=2;out->command_calls=1;}
 else if(type==7){out->child_close_type=3;out->command_kind=5;out->command_calls=1;}
 out->deep_calls=1;if(in->special_active&&type>=1&&type<=6)out->redraw_calls=1;
}

void gpm2_slot_one_a(uint32_t slot,gpm2_slot_loop_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->calls5770[out->count5770++]=slot;
}
void gpm2_slot_all_a(gpm2_slot_loop_out_t *out){
 uint32_t i;if(!out)return;memset(out,0,sizeof(*out));for(i=1;i<8;i++)out->calls5770[out->count5770++]=i;
}
void gpm2_slot_all_b(const gpm2_slot_loop_in_t *in,gpm2_slot_loop_out_t *out){
 uint32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));for(i=1;i<8;i++)out->calls56e0[out->count56e0++]=i;if(in->current_equal)out->helper7d80=1;
}
void gpm2_slot_all_c(const gpm2_slot_loop_in_t *in,gpm2_slot_loop_out_t *out){
 uint32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));if(in->byte_flag)for(i=1;i<8;i++)out->calls5610[out->count5610++]=i;out->final50e0=1;
}
void gpm2_slot_show(int32_t slot,const gpm2_slot_loop_in_t *in,gpm2_slot_loop_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(slot<0||!in->object||!in->enabled)return;
 if(in->type==1&&(in->mode_byte!=0xb||!in->special_active))return;out->show_calls=1;
}

void gpm2_slot_hide(int32_t slot,const gpm2_slot_visibility_in_t *in,gpm2_slot_visibility_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(slot<0||!in->object||!in->enabled)return;out->hide_calls=1;
}
void gpm2_slot_refresh(int32_t slot,const gpm2_slot_visibility_in_t *in,gpm2_slot_visibility_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(slot<0||!in->object||!in->enabled)return;out->validation_calls=1;out->middle_calls=1;if(in->validation!=-1)out->final_calls=1;
}

uint32_t gpm2_slot_active_query(int32_t slot,const gpm2_slot_query_in_t *in){
 if(!in||slot<0||slot>=7)return 0;return in->objects[slot]&&in->enabled[slot];
}
int32_t gpm2_slot_find_type(uint32_t type,const gpm2_slot_query_in_t *in){
 uint32_t i;if(!in)return -1;for(i=0;i<7;i++)if(in->enabled[i]&&in->types[i]==type)return (int32_t)i;return -1;
}
uint32_t gpm2_slot_type_active(uint32_t type,const gpm2_slot_query_in_t *in,gpm2_slot_query_out_t *out){
 int32_t index=gpm2_slot_find_type(type,in);if(out){memset(out,0,sizeof(*out));out->index=index;out->lookup_calls=1;out->active=gpm2_slot_active_query(index,in);}return gpm2_slot_active_query(index,in);
}

int32_t gpm2_window_find_object(uint32_t object,const gpm2_window_rect_in_t *in){
 uint32_t i;if(!in)return -1;for(i=0;i<7;i++)if(in->enabled[i]&&in->objects[i]==object)return (int32_t)i;return -1;
}
void gpm2_window_refresh_object(uint32_t object,const gpm2_window_rect_in_t *in,gpm2_window_rect_out_t *out){
 int32_t index;if(!in||!out)return;memset(out,0,sizeof(*out));index=gpm2_window_find_object(object,in);out->index=index;if(index==-1)return;out->validation_calls=1;out->validation_slot=(uint32_t)index;out->middle_calls=1;if(in->validation!=-1)out->final_calls=1;
}
void gpm2_window_invalidate_current(const gpm2_window_rect_in_t *in,gpm2_window_rect_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));
 if(in->flags&4){out->clear_calls=1;return;}
 if(in->flags&1){out->callback_calls=1;if(in->flags&8){out->rect_calls=1;out->rect_mode=0;}return;}
 out->rect_calls=1;out->rect_mode=0;
}
void gpm2_window_invalidate_rect(gpm2_window_rect_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->rect_calls=1;out->rect_mode=0;
}
void gpm2_window_move_object(uint32_t object,const gpm2_window_rect_in_t *in,gpm2_window_rect_out_t *out){
 int32_t index;if(!in||!out)return;memset(out,0,sizeof(*out));index=gpm2_window_find_object(object,in);out->index=index;if(index==-1)return;out->validation_calls=1;out->validation_slot=0;out->rect_calls=1;out->rect_mode=2;if(in->validation!=-1)out->final_calls=1;
}

void gpm2_record_text_init(const gpm2_record_text_in_t *in,gpm2_record_text_out_t *out){
 int32_t mode;if(!in||!out)return;memset(out,0,sizeof(*out));mode=in->mode;out->resource_id=0x2521;
 if(mode==-1){out->effective_mode=-1;out->direct_copy=1;return;}
 if(in->override_flag==0&&in->override_ok==1)mode=in->override_mode;out->effective_mode=mode;out->format_copy=1;out->lookup_stride=1542;
}
void gpm2_mode_record_init(gpm2_record_text_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->command_kind=0xc;out->callback=0x4f6650;out->child_count=3;
}

void gpm2_record_text_update(const gpm2_record_nav_in_t *in,gpm2_record_nav_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->text_init_calls=1;if(in->type1_present)out->window_update_calls=1;
}
void gpm2_record_navigate(const gpm2_record_nav_in_t *in,gpm2_record_nav_out_t *out){
 int32_t start,candidate,original;if(!in||!out)return;memset(out,0,sizeof(*out));if(in->event!=0x25&&in->event!=0x27)return;
 if(in->override_flag){start=in->current_mode;out->reset_override=1;}else start=in->override_mode;
 original=start;candidate=start;out->start_mode=start;
 for(;;){
  if(in->event==0x25){candidate++;if(candidate>=0x27)candidate=0;}
  else{int32_t before=candidate;candidate--;if(before<=0)candidate=0x26;}
  out->steps++;if(in->table[candidate&0x3f]==in->match_byte)break;if(original==candidate)break;
 }
 out->candidate=candidate;out->finish_calls=2;
}

void gpm2_record_layout(const gpm2_record_layout_in_t *in,gpm2_record_layout_out_t *out){
 int32_t mode,x,y,halfw,halfh;if(!in||!out)return;memset(out,0,sizeof(*out));if(in->type1_slot<=0||!in->enabled)return;
 mode=in->current_mode;if(in->override_flag==0&&in->override_ok==1)mode=in->override_mode;out->effective_mode=mode;
 x=(int32_t)in->record_width-in->client_width/4;y=(int32_t)in->record_height-in->client_height/4;if(x<0)x=0;if(y<0)y=0;
 halfw=in->client_width/2;halfh=in->client_height/2;if(x+halfw>=0x280)x=0x280-halfw;if(y+halfh>=0x190)y=0x190-halfh;
 out->x=x;out->y=y;out->width=halfw;out->height=halfh;
 if(!in->empty_byte){out->validation_calls=1;out->clear_calls=1;if(in->validation!=-1)out->final_calls=1;}
 out->rect_calls=1;out->rect_mode=6;
}

void gpm2_panel_create_pair(const gpm2_panel_in_t *in,gpm2_panel_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->callbacks[0]=0x4f69f0;out->create_calls++;
 if(in->create3_ok){out->command_subtypes[out->command_calls++]=1;out->bitmap_calls++;out->helper_a_calls++;out->clear_calls++;}
 out->callbacks[1]=0x4f6ac0;out->create_calls++;
 if(in->create7_ok){out->command_subtypes[out->command_calls++]=5;out->bitmap_calls++;out->helper_b_calls++;out->layout_calls++;out->clear_calls++;}
}
void gpm2_panel3_paint(const gpm2_panel_in_t *in,gpm2_panel_out_t *out){
 uint32_t valid=1;if(!in||!out)return;memset(out,0,sizeof(*out));if(in->type3_slot==-1)return;
 out->validation_calls=1;if(in->validation==-1)valid=0;
 if(in->active_object&&in->active_enabled)out->paint_calls=1;
 if(valid)out->final_calls=1;
}

void gpm2_panel7_paint(const gpm2_panel7_in_t *in,gpm2_panel7_out_t *out){
 uint32_t valid=1;if(!in||!out)return;memset(out,0,sizeof(*out));if(in->type7_slot==-1)return;
 out->validation_calls=1;if(in->validation==-1)valid=0;
 if(in->active_object&&in->active_enabled){out->paint_calls=1;out->clear_global=1;out->layout_calls=1;out->table_calls=1;}
 if(valid)out->final_calls=1;
}
void gpm2_panel7_input(uint32_t x,uint32_t y,const gpm2_panel7_in_t *in,gpm2_panel7_out_t *out){
 (void)x;if(!in||!out)return;memset(out,0,sizeof(*out));if(in->type7_slot==-1)return;
 out->validation_calls=1;if(in->active_object&&in->active_enabled){out->table_calls=1;if(y==0){out->reset_calls=1;out->invalidate_calls=1;}}
 out->final_calls=1;
}

void gpm2_type3_fixed_rect(gpm2_type56_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->rect_calls=1;out->rect_slot_type=3;
}
void gpm2_type5_create(const gpm2_type56_in_t *in,gpm2_type56_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->create_type=5;out->callback=0x4f7540;if(in->create_ok){out->command_subtype=3;out->bitmap_calls=1;out->clear_calls=1;}
}
void gpm2_type5_paint(const gpm2_type56_in_t *in,gpm2_type56_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->background_calls=2;
 if(in->mode==1||in->mode==3||in->mode==4){out->centered_text_calls=1;out->color=10;return;}
 out->fallback_a=1;if(in->mode==2)out->fallback_b=1;else out->fallback_c=1;
}
void gpm2_type6_create(const gpm2_type56_in_t *in,gpm2_type56_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->create_type=6;out->callback=0x4f7710;if(in->create_ok){out->command_subtype=2;out->bitmap_calls=1;out->clear_calls=1;}
}

void gpm2_type6_paint(const gpm2_type6_paint_in_t *in,gpm2_type6_paint_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->type6_slot==-1||!in->active_object||!in->active_enabled)return;
 out->background_calls=2;out->frame_calls=1;
 if(in->mode==1||in->mode==3||in->mode==4){out->centered_text_calls=1;out->color=10;return;}
 out->fallback_a=1;if(in->mode==2)out->fallback_b=1;else out->fallback_c=1;
}

void gpm2_window_create_shared(const gpm2_window_create_in_t *in,gpm2_window_create_out_t *out){
 uint32_t i,slot=7;if(!in||!out)return;memset(out,0,sizeof(*out));out->slot=-1;
 for(i=0;i<7;i++)if((in->occupied_mask&(1u<<i))==0){slot=i;break;}
 if(slot==7)return;
 if(in->duplicate_type==in->type){out->duplicate_destroy=1;return;}
 if(slot==0)return;
 out->slot=(int32_t)slot;if(in->flags&4)out->font_calls=1;
 if(in->flags&4)out->create_special=1;else if(in->flags&2)out->create_normal=1;
 out->state_writes=6;out->byte_flag=(in->flags&0x100)?0:1;
 if(in->window_ok&&in->resource_ok)out->finalize_calls=1;else out->release_calls=1;
 out->result=1;
}

void gpm2_window_activate(uint32_t slot,const gpm2_window_activate_in_t *in,gpm2_window_activate_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));
 if(slot==0){out->object_source=0x6e932c;out->alternate_resource_lane=0;}else{out->object_source=in->object;out->alternate_resource_lane=1;}
 out->dword_copies=24;out->enabled_value=1;out->string_copies=3;out->string_sizes[0]=0x2f80;out->string_sizes[1]=0x32;out->string_sizes[2]=0x251c;
}

void gpm2_window_finalize(uint32_t slot,gpm2_window_finalize_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->slot=slot;out->dword_copies=23;out->string_copies=3;out->string_sizes[0]=0x2f80;out->string_sizes[1]=0x32;out->string_sizes[2]=0x251c;out->final_copy=1;
}

void gpm2_window_dc_paint(const gpm2_window_dc_in_t *in,gpm2_window_dc_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->current_slot<0)return;out->rect_query=1;out->dc_get=1;out->palette_set=1;out->paint_calls=1;out->dc_release=1;
}
void gpm2_window_noop_callback(void){}
void gpm2_window_dc_paint_rect(const gpm2_window_dc_in_t *in,uint32_t x,uint32_t y,uint32_t w,uint32_t h,gpm2_window_dc_out_t *out){
 (void)x;(void)y;(void)w;(void)h;if(!in||!out)return;memset(out,0,sizeof(*out));if(in->current_slot<0)return;out->dc_get=1;out->palette_set=1;out->paint_calls=1;out->dc_release=1;
}

void gpm2_window_push_validation(const gpm2_window_stack_in_t *in,gpm2_window_push_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->depth_after=in->depth;
 if(in->depth==10||in->slot==-1){if(in->depth==10)out->message_type=16;out->result=-1;return;}
 out->push_copies=5;out->finalize_calls=1;out->depth_after=(uint8_t)(in->depth+1);out->result=in->slot;
}
void gpm2_window_pop_validation(const gpm2_window_pop_in_t *in,gpm2_window_pop_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->depth_after=in->depth;out->result=-1;
 if(in->depth==0){out->message_type=0x30;return;}
 out->depth_after=(uint8_t)(in->depth-1);
 if(!in->saved_font){out->message_type=0;return;}
 if(!in->window_valid&&in->saved_slot!=0){out->destroy_zero=1;return;}
 out->restore_copies=4;out->finalize_calls=1;
}

void gpm2_context_depth_decrement(const gpm2_context_reset_in_t *in,gpm2_context_reset_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->depth_after=in->depth;if(in->depth)out->depth_after=(uint8_t)(in->depth-1);
}
void gpm2_context_pop_reset(const gpm2_context_reset_in_t *in,gpm2_context_reset_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->depth_after=in->depth;if(in->depth)out->depth_after=(uint8_t)(in->depth-1);out->pop_calls=1;out->push_calls=1;
}
void gpm2_window_base_init(gpm2_context_reset_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->base_writes=4;out->activation_calls=1;
}
int32_t gpm2_history_lookup(const gpm2_history_lookup_in_t *in){
 uint32_t i,pos;if(!in)return -1;for(i=0;i<in->count;i++)if(in->entries[i]==in->handle)return (int32_t)i;
 pos=in->count;for(;;){if(in->count==in->start)return -1;if(pos==0)pos=6;else pos--;if(in->entries[pos]==in->handle)return (int32_t)pos;if(pos==in->start)return -1;}
}
void gpm2_history_insert(const gpm2_history_insert_in_t *in,gpm2_history_insert_out_t *out){
 uint32_t i,slot;if(!in||!out)return;memset(out,0,sizeof(*out));slot=in->count;for(i=0;i<in->count;i++)if(in->entries[i]==in->handle){slot=i;break;}
 out->slot=(int32_t)slot;out->copy_calls=1;out->count_after=in->count;if(slot==in->count){out->count_after=in->count+1;if(out->count_after==7)out->count_after=0;}
}

void gpm2_window0_dc_paint(uint32_t x,uint32_t y,uint32_t w,uint32_t h,gpm2_state_callback_out_t *out){
 (void)x;(void)y;(void)w;(void)h;if(!out)return;memset(out,0,sizeof(*out));out->dc_get=1;out->palette_set=1;out->paint_calls=1;out->dc_release=1;
}
void gpm2_counter_decrement(gpm2_counter_in_t *in,gpm2_state_callback_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));in->counter--;out->counter_after=in->counter;out->byte_after=(in->counter<0)?0:1;
}
void gpm2_counter_increment(gpm2_counter_in_t *in,gpm2_state_callback_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));in->counter++;out->counter_after=in->counter;out->byte_after=(in->counter<0)?0:1;
}
void gpm2_counter_reset_inactive(gpm2_state_callback_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->counter_after=-10;out->byte_after=0;
}
void gpm2_counter_reset_active(gpm2_state_callback_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->counter_after=0;out->byte_after=1;
}
void gpm2_flag_set_a(gpm2_state_callback_out_t *out){if(!out)return;memset(out,0,sizeof(*out));out->flag=1;}
void gpm2_flag_set_b(gpm2_state_callback_out_t *out){if(!out)return;memset(out,0,sizeof(*out));out->flag=1;}

void gpm2_dialog_destroy(const gpm2_dialog_destroy_in_t *in,gpm2_dialog_destroy_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(!in->window_exists)return;if(in->flags&0x20){out->message_calls=1;return;}out->destroy_calls=1;out->result=1;
}
void gpm2_dialog_clear(gpm2_dialog_clear_out_t *out){if(!out)return;memset(out,0,sizeof(*out));out->zero_writes=4;}
void gpm2_dialog_register_class(const gpm2_dialog_class_in_t *in,gpm2_dialog_class_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->class_arg==0)out->window_lookup=1;out->string_load=1;out->class_writes=8;out->result=in->register_result&0xffff;
}

uint32_t gpm2_hook_install_deadlane(void){return 1;}
void gpm2_hook_uninstall(const gpm2_hook_unhook_in_t *in,gpm2_hook_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->hook_exists)out->unhook_calls=1;out->result=1;
}
void gpm2_hook_proc(const gpm2_hook_proc_in_t *in,gpm2_hook_proc_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->code>=0){out->point_copies=2;out->dc_get=1;out->paint_calls=1;out->dc_release=1;}out->next_calls=1;
}

void gpm2_crosshair_paint(const gpm2_crosshair_paint_in_t *in,gpm2_crosshair_paint_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(!in->flag20)return;out->rect_queries=3;out->format_calls=1;out->color_sets=1;out->text_calls=1;
}
void gpm2_dialog_callback_install(gpm2_callback_install_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->window_lookup=1;out->callback_value=0x4f94f0;out->message_calls=1;
}

void gpm2_dialog_proc(const gpm2_save_dialog_proc_in_t *in,gpm2_save_dialog_proc_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));
 if(in->message==0xf){out->dc_get=1;out->dc_release=1;return;}
 if(in->message==0x110){out->init_writes=15;out->result=1;return;}
 if(in->message!=0x111)return;
 if(in->command==0x400){out->state_reads=15;out->text_format=1;out->list_message=1;out->redraw=1;out->result=1;return;}
 if(in->command==0x401){out->redraw=1;out->result=1;return;}
}

int32_t gpm2_candidate_search(const gpm2_candidate_search_in_t *in,gpm2_candidate_search_out_t *out){
 uint32_t i;if(!in)return -1;if(out)memset(out,0,sizeof(*out));
 for(i=1;i<4;i++){uint32_t candidate=i+in->start;if(candidate>2)candidate-=3;if(in->valid_mask&(1u<<candidate)){if(out){out->byte_writes=1;out->word_writes=1;}return (int32_t)candidate;}}
 return -1;
}
void gpm2_selection_cycle(const gpm2_selection_in_t *in,gpm2_selection_out_t *out){
 uint32_t old;if(!in||!out)return;memset(out,0,sizeof(*out));old=in->counter;out->counter_after=old-1;if(old==0)out->counter_after=2;out->search_arg=out->counter_after;
 if(in->search_result==-1){out->failure_calls=2;return;}out->record_copy_bytes=1542;out->save_calls=1;
}
void gpm2_record_save(uint32_t base,gpm2_save_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->path_base=base+0x400;out->format_calls=1;out->save_calls=1;
}

void gpm2_save_ui_build(gpm2_save_ui_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->callback_registers=1;out->control_creates=12;out->palette_ops=3;out->text_format=1;out->display_calls=1;out->finish_calls=1;
}
void gpm2_save_state_callback(const gpm2_save_state_in_t *in,gpm2_save_state_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->state_after=in->state;if(in->state==0x20&&in->helper_result==0){out->mode_writes=1;out->indirect_calls=1;out->state_after=0;}
}

void gpm2_save_paint(const gpm2_save_paint_in_t *in,gpm2_save_paint_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));
 if(in->init_state!=0x5f){out->init_calls=1;out->state_after=0x5f;}else{out->alt_init_calls=1;out->state_after=in->init_state;}
 out->chrome_calls=4;if(in->selection!=-1)out->detail_calls=1;out->terminal_a=1;out->terminal_b=1;
}

void gpm2_save_child_a(const gpm2_save_child_in_t *in,gpm2_save_child_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->resource_id=(in->record_byte==6)?0x3b3f:0x3b3e;out->text_calls=1;out->border_calls=1;if(in->arg)out->extra_calls=1;
}
void gpm2_save_child_b(const gpm2_save_child_in_t *in,uint32_t mode_byte,gpm2_save_child_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->resource_id=(mode_byte&0xff)+0x1d93;out->text_calls=1;out->border_calls=1;if(in->arg)out->extra_calls=1;
}

void gpm2_save_list_paint(const gpm2_save_list_in_t *in,gpm2_save_list_out_t *out){
 uint32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));out->header_draws=4;out->row_step=15;
 for(i=0;i<in->count&&i<3;i++){out->rows_drawn++;if(in->rows[i][0x2a/2]==0||in->rows[i][0x12/2]==0x270f)out->fallback_dates++;else out->formatted_dates++;}
 if(in->arg)out->final_rects=1;
}

void gpm2_save_mode_ui_create(gpm2_save_mode_ui_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->callback_registers=1;out->control_creates=1;out->finish_calls=1;out->activation_calls=1;
}
void gpm2_save_mode_input(const gpm2_save_input_in_t *in,gpm2_save_input_out_t *out){
 int32_t selection;if(!in||!out)return;memset(out,0,sizeof(*out));selection=in->selection;
 if(in->mode!=1){out->selection_after=selection;return;}
 if(selection==0)selection=2;else selection--;out->search_calls=1;selection=in->search_result;
 if(selection==-1){out->failure_calls=2;}else{out->rebuild_calls=1;}
 out->selection_after=selection;
}

void gpm2_save_empty_callback(void){
}
void gpm2_save_failure_sequence(gpm2_call_count_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->calls=3;
}
void gpm2_palette_extract(const uint8_t source[1024],gpm2_palette_out_t *out){
 uint32_t i;if(!source||!out)return;memset(out,0,sizeof(*out));
 for(i=0;i<256;i++){out->entries[i][0]=source[i*4+2];out->entries[i][1]=source[i*4+1];out->entries[i][2]=source[i*4];out->entries[i][3]=0;}
 out->iterations=256;
}
void gpm2_palette_rotate(uint32_t entries[256],gpm2_palette_rotate_out_t *out){
 uint32_t first,i;if(!entries||!out)return;memset(out,0,sizeof(*out));first=entries[10];
 for(i=10;i<254;i++)entries[i]=entries[i+1];
 entries[254]=first;out->first_entry=first;out->rotations=244;out->palette_creates=1;out->palette_applies=1;
}
void gpm2_window_callback_register(gpm2_call_count_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->calls=1;
}

void gpm2_save_input_dispatch(const gpm2_save_dispatch_in_t *in,gpm2_save_dispatch_out_t *out){
 int32_t len;if(!in||!out)return;memset(out,0,sizeof(*out));len=in->text_len;
 if((int32_t)in->mode>=1&&(int32_t)in->mode<=4)out->state_copies=3;
 switch(in->mode){
 case 4:out->close_calls=1;break;
 case 5:out->byte_writes=1;out->helper_calls=1;break;
 case 6:out->byte_writes=1;out->create_ui_calls=1;break;
 case 7:out->byte_writes=1;if(in->save_count<12)out->transition_calls=1;else out->error_calls=1;break;
 case 8:out->search_calls=1;if(!in->search_same){if(in->sound_enabled)out->sound_paths=1;else out->finish_calls=1;}break;
 case 9:out->length_after=len;break;
 case 10:out->length_after=len+1;out->format_calls=1;out->ui_update_calls=1;break;
 case 11:out->length_after=len;if(len>1){out->length_after=len-1;out->format_calls=1;out->ui_update_calls=1;}break;
 case 12:out->callback_installs=1;out->callback_id=0x15;break;
 case 13:out->callback_installs=1;out->callback_id=0x14;break;
 default:break;
 }
}

void gpm2_wipe_step(const gpm2_wipe_in_t *in,gpm2_wipe_out_t *out){
 int32_t width,counter;if(!in||!out)return;memset(out,0,sizeof(*out));width=in->counter*4;if(width>=64)width=64;if(width<0)width=0;out->width=width;
 if(64-width!=0)out->first_blits=1;if(width!=0)out->second_blits=1;counter=in->counter+1;out->rect_calls=1;if(counter>=16)out->finish_calls=2;out->counter_after=counter;
}
void gpm2_save_byte_update(const gpm2_save_byte_in_t *in,gpm2_save_byte_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->byte==-1)return;out->byte_writes=1;out->child_calls=1;if(in->byte==4){out->format_calls=1;out->ui_updates=1;}
}
void gpm2_record_state_update(const gpm2_save_byte_in_t *in,gpm2_record_state_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->byte!=-1){out->state_writes=4;out->record_helpers=1;out->selected_byte=(in->byte==0)?9:6;}out->child_calls=1;
}

void gpm2_noise_step(const gpm2_noise_in_t *in,gpm2_noise_out_t *out){
 int32_t counter;if(!in||!out)return;memset(out,0,sizeof(*out));out->iterations=400;out->random_calls=800;out->pixel_draws=400;out->rect_calls=1;counter=in->counter+1;if(counter>=20)out->finish_calls=2;out->counter_after=counter;
}

void gpm2_grid_step(const gpm2_grid_in_t *in,gpm2_grid_out_t *out){
 static const uint32_t counts[10]={8,6,4,2,1,8,8,8,8,8};int32_t row,counter;if(!in||!out)return;memset(out,0,sizeof(*out));out->initial_draws=1;
 if(in->counter<5)row=in->counter;else if(in->counter<10)row=9-in->counter;else row=-1;
 if(row>=0&&row<10)out->tile_blits=counts[row];else if(in->counter>=10)out->finish_calls=2;
 counter=in->counter+1;out->rect_calls=1;out->counter_after=counter;
}

void gpm2_big_list_paint(const gpm2_big_list_in_t *in,gpm2_big_list_out_t *out){
 uint32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));out->header_draws=6;
 for(i=0;i<in->count&&i<4;i++){
  out->rows_drawn++;out->base_draws+=4;
  if(in->length[i]==0||in->year[i]==0x270f){out->fallback_dates++;continue;}
  out->formatted_dates++;
  if(i+1==in->count){out->final_row_effects=1;out->detail_lines+=in->extra[i];}
  else out->detail_lines+=1;
 }
}

void gpm2_save_transition(const gpm2_transition_in_t *in,gpm2_transition_out_t *out){
 int32_t len;if(!in||!out)return;memset(out,0,sizeof(*out));len=in->text_len;out->scan_iterations=20;
 if(len>100){out->clamp_errors=1;len=100;}
 else if(len<3){out->clamp_errors=1;len=3;}
 else if(in->best==0){out->empty_errors=1;out->early_return=1;out->length_after=len;return;}
 else if(in->best<len){out->confirm_errors=1;len=in->best;}
 out->length_after=len;out->format_calls=1;out->ui_updates=1;out->sound_calls=1;out->flag_iterations=in->flag_count;
 if(in->first_stat_low&&in->first_target_match)out->stat_adds++;
 if(in->second_stat_low)out->stat_adds++;
 out->byte_writes=1;out->scaled_calls=1;out->record_reset_iterations=40;out->activation_calls=1;out->record_init_writes=10;out->final_calls=5;
}

void gpm2_post_command(const gpm2_post_command_in_t *in,gpm2_post_command_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->init_calls=3;
 switch(in->command){
 case 0x20:if(in->flag)out->error_calls=1;out->reset_calls=1;out->lane_c_calls=1;break;
 case 0x58:out->lane_a_calls=1;out->base_calls=1;break;
 case 0x59:out->base_calls=1;break;
 case 0x6f:break;
 case 0x70:out->base_calls=1;out->lane_d_calls=1;if(in->lookup_result!=-1)out->success_calls=1;else out->failure_calls=1;break;
 default:out->reset_calls=1;out->lane_c_calls=1;break;
 }
}
void gpm2_pack3_wrapper(uint32_t a,uint32_t b,uint32_t c,gpm2_pack_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->pack_calls=1;out->args[0]=a;out->args[1]=b;out->args[2]=c;
}

void gpm2_save_data_loader(const gpm2_loader_in_t *in,gpm2_loader_out_t *out){
 uint32_t i,type;if(!in||!out)return;memset(out,0,sizeof(*out));if(!in->open_ok)return;
 out->fixed_reads=7;for(i=0;i<4;i++){out->outer_iterations++;type=in->types[i];if(type<4){out->type_counts[type]++;out->table_writes+=5;}}
 out->close_calls=1;
}

void gpm2_small_create(gpm2_small_create_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->create_calls=1;out->initial_value=1;
}
void gpm2_record_loop(const gpm2_record_loop_in_t *in,gpm2_record_loop_out_t *out){
 int32_t current;if(!in||!out)return;memset(out,0,sizeof(*out));if(in->total==0&&in->current==0)return;current=in->current;
 while(in->total>current){current++;out->iterations++;out->record_writes+=2;if(in->mode_is_117)out->mode_zero_writes++;else out->mode_one_writes++;out->callbacks++;}
 out->final_calls=1;
}

void gpm2_record_callback(const gpm2_record_callback_in_t *in,gpm2_record_callback_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->direct_arg=-1;out->scan_iterations=4;if(!in->header_equal)return;out->reset_writes=2;
 switch(in->command){
 case 0:break;
 case 0x50:out->cleanup_calls=1;out->action_calls=1;if(in->valid)out->error_calls=1;else out->alt_calls=1;break;
 case 0x47:out->cleanup_calls=1;out->action_calls=1;out->bool_arg=in->valid?1:0;break;
 case 0x4d:out->cleanup_calls=1;out->action_calls=1;out->direct_arg=(int32_t)in->valid;break;
 case 0x75:if(in->valid){out->cleanup_calls=1;out->final_actions=2;}break;
 default:break;
 }
}

void gpm2_small_forward_create(gpm2_small_forward_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->create_calls=1;out->first_value=2;out->second_value=1;
}
void gpm2_byte_event_callback(const gpm2_byte_event_in_t *in,gpm2_byte_event_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->event!=0x3a)return;out->byte_writes=1;if(in->gate==0){if(in->byte)out->nonzero_calls=1;else out->zero_calls=1;}
}
void gpm2_output_event_callback(const gpm2_output_event_in_t *in,gpm2_output_event_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->event==1){out->output_writes=2;out->pointer_id=1;out->teardown_calls=1;}else if(in->event==0x3a){out->output_writes=2;out->pointer_id=2;}
}

void gpm2_session_dispatch(const gpm2_session_dispatch_in_t *in,gpm2_session_dispatch_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->copy_operations=1;out->string_copies=in->arg?1:2;
 if(in->arg&&in->copied_field_is_two)return;
 out->create_calls=1;if(in->first_create==-1)return;out->validation_calls=1;
 if(!in->validate_ok){out->error_calls=1;return;}
 if(!in->global_is_99){out->create_calls++;if(in->second_create==-1)return;}
 out->success_calls=3;out->result=1;
}

void gpm2_action_select(const gpm2_action_select_in_t *in,gpm2_action_select_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->teardown_calls=1;if(in->arg)out->nonzero_calls=1;else out->zero_calls=1;
}
void gpm2_swap_forward(uint32_t a,uint32_t b,gpm2_swap_forward_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->forward_calls=1;out->first=b;out->second=a;
}

void gpm2_player_swap(const gpm2_player_swap_in_t *in,gpm2_player_swap_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->lookup_calls=8;out->cross_byte_writes=8;
 out->first_scan_iterations=78;out->first_replacements=in->first_a_matches+in->first_b_matches;
 out->second_scan_iterations=16;out->second_replacements=in->second_a_matches+in->second_b_matches;
 out->large_copy_operations=3;out->state_byte_writes=2;out->block_copy_operations=12;
}

void gpm2_file_dialog_create(const gpm2_file_dialog_create_in_t *in,gpm2_file_dialog_create_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));
 if(in->mode==1){out->create_calls=1;out->callback_id=1;out->message_id=0x70;}
 else if(in->mode==2){out->create_calls=1;out->callback_id=2;out->message_id=0x86;}
 else if(in->mode==0x63){out->create_calls=1;out->callback_id=1;out->message_id=0x87;}
}
void gpm2_file_dialog_proc(const gpm2_file_dialog_proc_in_t *in,gpm2_file_dialog_proc_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));
 if(in->message==0x110){out->init_calls=1;out->text_calls=1;out->result=1;return;}
 if(in->message==0xf){out->close_reads=1;out->result_writes=1;return;}
 if(in->message!=0x111)return;
 if(in->command==1){out->text_calls=1;if(in->text_len>1&&!in->trailing_slash)out->append_calls=1;out->result_writes=1;out->result=1;return;}
 if(in->command==2){out->result_writes=1;out->result=1;return;}
}

void gpm2_center_dialog(const gpm2_center_in_t *in,gpm2_center_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->rect_queries=3;out->metric_calls=3;out->x=(in->parent_width-in->child_width)/3;out->y=(in->parent_height-in->child_height)/2;out->move_calls=1;
}

void gpm2_alt_dialog_proc(const gpm2_alt_dialog_in_t *in,gpm2_alt_dialog_out_t *out){
 static const uint32_t baud[4]={0x2580,0x3840,0x4b00,0x7080};
 if(!in||!out)return;memset(out,0,sizeof(*out));
 if(in->message==0x110){out->center_calls=1;if(in->mode==1){out->title_loads=1;out->enable_calls=2;}out->radio_checks=2;out->result=1;return;}
 if(in->message==0xf)return;
 if(in->message!=0x111)return;
 if(in->command==2){out->end_dialogs=1;out->result=1;return;}
 if(in->command==5){if(in->mode==0x63)out->text_copies=1;out->scan_loops=2;out->baud_value=baud[in->second_selection&3];out->end_dialogs=1;out->result=1;return;}
 if(in->command>=0x3eb&&in->command<=0x3f3)out->radio_checks=1;
}

void gpm2_diag_write(gpm2_diag_write_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->log_writes=6;out->format_calls=3;
}
void gpm2_diag_init(uint32_t arg,gpm2_diag_init_out_t *out){
 (void)arg;if(!out)return;memset(out,0,sizeof(*out));out->global_writes=2;out->helper_calls=1;out->type_value=0xfe;
}
void gpm2_diag_dispatch(const gpm2_diag_dispatch_in_t *in,gpm2_diag_dispatch_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(!in->first_flag)return;if(in->second_flag){out->direct_calls=1;}else{out->local_writes=2;out->indirect_calls=1;}
}
void gpm2_diag_forward(gpm2_diag_forward_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->forward_calls=1;out->first_arg=0x4f;out->third_arg=0xfc;
}

void gpm2_diag_export(const gpm2_diag_export_in_t *in,gpm2_diag_export_out_t *out){
 uint32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));out->format_calls=1;out->open_calls=1;out->write_calls=7;out->helper_calls=4;for(i=0;i<4;i++){out->table_selections[i]=1;}out->byte_copies=24;out->close_calls=1;out->final_calls=1;
}

void gpm2_dead_copy(gpm2_dead_copy_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->local_reads=4;
}

void gpm2_state_init(const gpm2_state_init_in_t *in,gpm2_state_init_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->initial_writes=2;if(!in->enabled)return;
 out->reset_iterations=15;out->player_iterations=in->player_count;out->search_iterations=in->player_count*13;out->assignment_writes=in->player_count*3;out->team_iterations=3;out->static_byte_writes=4;
 if(in->player_count)out->message_iterations=in->player_count-1;out->copy_calls=out->message_iterations;out->dispatch_calls=out->message_iterations;
 if(in->mode==2)out->mode2_calls=1;out->format_calls=1;out->terminal_calls=4;out->final_writes=4;
}

void gpm2_dead_state(gpm2_dead_state_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->dead_writes=2;
}
void gpm2_pack4_message(const gpm2_pack4_in_t *in,gpm2_pack4_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->byte_writes=1;if(in->enabled){out->packed_bytes=4;out->message_calls=1;}
}

void gpm2_comm_init(const gpm2_comm_init_in_t *in,gpm2_comm_init_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->initial_global_writes=8;out->allocation_calls=1;if(!in->allocation_success)return;
 out->object_writes=25;out->object_calls=1;if(!in->object_success){out->close_calls=2;return;}
 out->communication_writes=5;out->copy_calls=1;out->helper_calls=1;out->reset_iterations=6;out->final_calls=1;if(in->final_result)out->result=1;
}

void gpm2_slot_close(const gpm2_slot_close_in_t *in,gpm2_slot_close_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(!in->active)return;out->close_calls=1;out->clear_writes=1;out->result=1;
}
void gpm2_slot_scan(const gpm2_slot_scan_in_t *in,gpm2_slot_scan_out_t *out){
 uint32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));for(i=0;i<5;i++){out->iterations=i+1;if(!(in->active_mask&(1u<<i))){out->result=(int32_t)i;return;}}out->result=-1;
}
int32_t gpm2_slot_scan_wrapper(const gpm2_slot_scan_in_t *in){gpm2_slot_scan_out_t out;gpm2_slot_scan(in,&out);return out.result;}
void gpm2_shutdown_a(const gpm2_shutdown_a_in_t *in,gpm2_shutdown_a_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->helper_calls=1;if(in->enabled)out->message_calls=1;out->clear_writes=1;out->result=1;
}
void gpm2_shutdown_b(const gpm2_shutdown_b_in_t *in,gpm2_shutdown_b_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->helper_calls=4;out->message_calls=2;if(in->mode==2&&in->flag)out->message_calls=3;out->clear_writes=1;out->result=1;
}
void gpm2_shutdown_final(gpm2_shutdown_final_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->helper_calls=3;out->free_calls=1;out->result=1;
}

void gpm2_class_init(const gpm2_class_init_in_t *in,gpm2_class_init_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(!in->argument)out->owner_queries=1;out->create_calls=1;out->style_reads=1;out->global_writes=2;out->class_registrations=4;out->resource_calls=2;out->callback_values[0]=0x5053e0;out->callback_values[1]=0x505a40;out->callback_values[2]=0x505ac0;out->result=in->registration_bits&0xffff;
}

void gpm2_comm_unregister(gpm2_comm_unregister_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->unregister_calls=1;
}
void gpm2_comm_child_window(const gpm2_comm_child_in_t *in,gpm2_comm_child_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->copy_calls=1;if(in->existing)out->message_calls=2;else out->create_calls=1;out->show_calls=1;out->update_calls=1;out->move_calls=1;
}
void gpm2_comm_window_create(gpm2_comm_window_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->create_calls=1;out->dc_calls=1;out->message_calls=2;out->resource_loads=1;out->show_calls=1;out->update_calls=1;
}
uint32_t gpm2_comm_window_exists(uint32_t state){return state?1u:0u;}

void gpm2_comm_class_proc(const gpm2_comm_class_proc_in_t *in,gpm2_comm_class_proc_out_t *out){
 uint32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));
 if(in->message==0x100){if(in->wparam==0xd){out->send_messages=3;out->helper_calls=1;}else out->forward_calls=1;return;}
 if(in->message!=0x233){out->forward_calls=1;return;}
 out->copy_calls=1;out->compare_calls=2;if(!in->extension_match){out->enum_iterations=in->enum_count;for(i=0;i<in->enum_count;i++){out->text_updates++;out->helper_calls++;}out->close_calls=1;}out->free_calls=1;
}

void gpm2_comm_main_proc(const gpm2_comm_main_proc_in_t *in,gpm2_comm_main_proc_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));
 if(in->message==0x100){if(in->wparam==0xd||in->wparam==0x1b||in->wparam==0x20)out->key_calls=3;else out->forward_calls=1;return;}
 if(in->message==0x84){out->forward_calls=1;if(in->notify_result>=0xa&&in->notify_result<=0x11)return;out->forward_calls++;return;}
 if(in->message==1){out->create_calls=1;out->gdi_setup_calls=4;out->copy_calls=1;out->measure_calls=2;out->layout_calls=1;out->center_calls=1;return;}
 if(in->message==2){out->clear_writes=1;out->forward_calls=1;return;}
 if(in->message==5){if(in->wparam==0||in->wparam==2){out->window_calls=2;out->move_calls=1;}else out->forward_calls=1;return;}
 if(in->message==0x111){out->command_calls=1;return;}
 if(in->message==0xf){out->cleanup_calls=5;out->window_calls=3;return;}
 out->forward_calls=1;
}

void gpm2_comm_subclass_proc(const gpm2_comm_subclass_proc_in_t *in,gpm2_comm_subclass_proc_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->message==0xf)out->subclass_calls=2;out->forward_calls=1;
}

void gpm2_comm_window_proc(const gpm2_comm_window_proc_in_t *in,gpm2_comm_window_proc_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));
 if(in->message==1){out->dc_calls=1;out->create_windows=2;out->helper_calls=1;out->resource_loads=1;out->copy_calls=1;out->measure_calls=1;out->dc_calls++;out->focus_calls=1;return;}
 if(in->message==2){out->clear_writes=1;return;}
 if(in->message==5){if(in->wparam==0||in->wparam==2){out->dc_calls=2;out->move_calls=3;out->resource_loads=1;out->measure_calls=1;return;}out->forward_calls=1;return;}
 if(in->message==0x111){if(in->command_target_match)out->helper_calls=1;out->forward_calls=1;return;}
 if(in->message==0x112){if(in->wparam==1)out->dialog_creates=1;out->forward_calls=1;return;}
 if(in->message==0x10){out->update_calls=1;return;}
 if(in->message==0xf)out->subclass_calls=2;
 out->forward_calls=1;
}

void gpm2_comm_dialog_proc(const gpm2_comm_dialog_in_t *in,gpm2_comm_dialog_out_t *out){
 uint32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));
 if(in->message==0x110){out->center_calls=1;out->radio_writes=4;out->text_writes=in->player_count>4?4:in->player_count;for(i=0;i<6;i++)if(in->flag_mask&(1u<<i))out->feature_writes++;out->speed_writes=2;out->result=1;return;}
 if(in->message==0xf){out->close_reads=1;out->result_writes=1;return;}
 if(in->message!=0x111)return;
 if(in->command>=0x405&&in->command<=0x408){uint32_t index=in->command-0x405;if(index==in->selected_player||index>=in->player_count)return;out->radio_writes=1;return;}
 if(in->command==1){out->scan_iterations=in->player_count+9;out->state_writes=8;out->end_dialogs=1;out->result=1;return;}
 if(in->command==2){out->end_dialogs=1;out->result=1;return;}
}

void gpm2_comm_process(const gpm2_comm_process_in_t *in,gpm2_comm_process_out_t *out){
 uint32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));out->format_calls=1;out->length_calls=1;out->append_calls=1;out->window_messages=1;out->scan_iterations=in->player_count;for(i=0;i<in->player_count;i++)if(i==in->selected_player||(in->enable_mask&(1u<<i)))out->send_calls++;if(in->sound_flag)out->sound_calls=1;if(in->screen_flag)out->screen_calls=1;
}
void gpm2_comm_byte_set(gpm2_comm_byte_out_t *out){if(!out)return;memset(out,0,sizeof(*out));out->byte_value=1;}
void gpm2_comm_byte_clear(gpm2_comm_byte_out_t *out){if(!out)return;memset(out,0,sizeof(*out));out->byte_value=0;}
void gpm2_comm_update_window(const gpm2_comm_update_in_t *in,gpm2_comm_update_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(!in->window_exists)return;out->update_calls=1;out->result=1;
}

void gpm2_comm_set_all(gpm2_comm_setter_out_t *out){if(!out)return;memset(out,0,sizeof(*out));out->writes=3;}
void gpm2_comm_set_first(gpm2_comm_setter_out_t *out){if(!out)return;memset(out,0,sizeof(*out));out->writes=1;}
void gpm2_comm_set_second(gpm2_comm_setter_out_t *out){if(!out)return;memset(out,0,sizeof(*out));out->writes=1;}
void gpm2_comm_set_third(gpm2_comm_setter_out_t *out){if(!out)return;memset(out,0,sizeof(*out));out->writes=1;}
void gpm2_player_insert(const gpm2_player_insert_in_t *in,gpm2_player_insert_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->count>=4){out->result=-1;return;}out->copy_bytes=34;out->selected=in->input_index;out->result=(int32_t)in->input_index;
}
void gpm2_player_remove(const gpm2_player_remove_in_t *in,gpm2_player_remove_out_t *out){
 uint32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));if(in->index>=in->count){out->result=-1;return;}out->result=0;for(i=in->index;i+1<in->count;i++){out->shift_iterations++;out->copy_bytes+=34;if(in->selected==i+1)out->selected_adjustments++;}if(in->index==0)out->first_byte_writes=1;
}

void gpm2_packet_forward(gpm2_packet_forward_out_t *out){if(!out)return;memset(out,0,sizeof(*out));out->forward_calls=1;}
void gpm2_packet_setup(const gpm2_packet_setup_in_t *in,gpm2_packet_setup_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->state_writes=3;out->clear_iterations=4;out->copy_bytes=24;out->protocol=in->mode?3:7;out->flags_or2=in->mode?1:0;out->forward_calls=1;
}

static uint32_t gpm2_get_le32_local(const uint8_t *p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static void gpm2_put_le32_local(uint8_t *p,uint32_t v){p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);p[2]=(uint8_t)(v>>16);p[3]=(uint8_t)(v>>24);}

void gpm2_record_validate(uint8_t *record,const char *path,const gpm2_record_validate_in_t *in,gpm2_record_validate_out_t *out){
 int32_t result;int32_t adjusted;if(!record||!path||!in||!out)return;memset(out,0,sizeof(*out));adjusted=0;result=in->lookup1_result;out->lookup_calls=1;
 if(result<0){out->prefix_events=1;adjusted=1;result=in->lookup2_result;out->lookup_calls++;}
 if(result>=0){
  out->validate_events=1;result=in->validate_result;
  if(result>=0){
   uint32_t magic=(uint32_t)record[4]|((uint32_t)record[5]<<8);out->stored_path_adjusted=(uint32_t)adjusted;
   if(magic==0xaf12){
    int32_t scaled=(int32_t)(gpm2_get_le32_local(record+0x10)*1000);scaled/=70;gpm2_put_le32_local(record+0x10,(uint32_t)scaled);out->import720614_events=1;out->result=0;return;
   }
   if(magic==0xaf11){
    int32_t scaled;gpm2_put_le32_local(record+0x50,0x80);scaled=(int32_t)(gpm2_get_le32_local(record+0x10)*1000);scaled/=70;gpm2_put_le32_local(record+0x10,(uint32_t)scaled);out->result=0;return;
   }
   result=-2;
  }
  out->cleanup_events=1;
 }
 out->result=result;
}

void gpm2_timer_start_wrapper(const gpm2_timer_start_wrapper_in_t *in,gpm2_timer_start_wrapper_out_t *out){
 int i;if(!in||!out)return;memset(out,0,sizeof(*out));for(i=0;i<7;i++)out->forwarded[i]=in->args[i];
 if(in->inner_result==1){out->timer_events=1;out->timer_args[0]=0x4ee1b0;out->timer_args[1]=in->args[2];out->dword_5b03ec=1;out->result=1;}
}

void gpm2_timer_memory_fill(const gpm2_timer_memory_in_t *in,gpm2_timer_memory_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->memory_args[0]=in->value_5b03d8;out->memory_args[1]=0xa;out->memory_args[2]=0xfa00;
}

void gpm2_timer_memory_copy(const gpm2_timer_memory_in_t *in,uint32_t source,gpm2_timer_memory_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->memory_args[0]=in->value_5b03d8;out->memory_args[1]=source;out->memory_args[2]=0xfa00;
}

void gpm2_timer_cleanup(const gpm2_timer_cleanup_in_t *in,uint32_t invoke_final,gpm2_timer_cleanup_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));
 if(in->flag_71b1cc){out->close_events=1;out->free_events=1;out->flag_out=0;}else out->flag_out=0;
 out->helper4ee530_events=1;if(invoke_final)out->final_callback_events=1;
}

void gpm2_timer_control_close(const gpm2_timer_control_in_t *in,gpm2_timer_control_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->import720884_events=1;out->import720884_args[0]=in->window_6e932c;out->import720884_args[1]=0x1f;
}

void gpm2_timer_probe_or_dialog(const gpm2_timer_probe_in_t *in,gpm2_timer_probe_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->import720880_events=1;out->import720880_args[0]=in->window_6e932c;out->import720880_args[1]=0x1f;out->import720880_args[2]=in->word_5b03dc;out->import720880_args[3]=0;
 if(!in->probe_result){out->gettext_events=1;out->control=0x2301;out->dialog_events=1;out->cleanup_events=1;out->result=0;return;}
 out->result=1;
}

void gpm2_commentary_timer2_init(const gpm2_commentary_timer2_init_in_t *in,gpm2_commentary_timer2_init_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->helper4b3530_args[0]=0x22;out->helper4b3530_args[1]=0;out->byte_5b0ae0=0;out->dword_5b0b04=0x15e;out->callbacks[0]=0x4ed030;out->callbacks[1]=0x4ed050;out->callbacks[2]=0x407550;gpm2_commentary_standard_ui(out->ui_args,0x71b1ac);out->close_events=1;out->loader_args[0]=0x71b1b0;out->loader_args[1]=in->value_6f7344;out->loader_args[2]=0xf230;out->timer_args[0]=0x4ed080;out->timer_args[1]=0xf;
}

void gpm2_commentary_display4f(gpm2_commentary_display47_out_t *out){if(!out)return;memset(out,0,sizeof(*out));out->helper40bd30_events=1;out->helper40bd30_arg=0x4f;}

void gpm2_commentary_driver_order(const gpm2_commentary_driver_order_in_t *in,gpm2_commentary_driver_order_out_t *out){
 gpm2_commentary_sort_record_t records[13];int i,count=0;if(!in||!out)return;memset(out,0,sizeof(*out));memset(records,0,sizeof(records));
 for(i=0;i<13;i++){if(in->driver_state[i]==2)continue;records[count].record=(uint8_t)i;records[count].score=0xffffffu-in->score_word[i];count++;}
 out->active_count=(uint32_t)count;qsort(records,(size_t)count,sizeof(records[0]),gpm2_commentary_sort_record_compare);
 for(i=0;i<count;i++){out->order[i]=records[i].record;out->order_bytes[i]=records[i].record;if(i<4)out->pointers[i]=0x69eb30+(uint32_t)records[i].record*2372;}
}

void gpm2_commentary_driver_init(const gpm2_commentary_driver_init_in_t *in,gpm2_commentary_driver_init_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->order_events=1;out->byte_5b0ae0=0;out->dword_5b0b04=0x15e;out->callbacks[0]=0x4ec9f0;out->callbacks[1]=0x4eca10;out->callbacks[2]=0x407550;gpm2_commentary_standard_ui(out->ui_args,0x71b18c);out->close_events=1;out->loader_args[0]=0x71b190;out->loader_args[1]=in->value_6f7344;out->loader_args[2]=0xf230;out->timer_args[0]=0x4ecb70;out->timer_args[1]=0xf;
}

void gpm2_commentary_display4e(gpm2_commentary_display47_out_t *out){if(!out)return;memset(out,0,sizeof(*out));out->helper40bd30_events=1;out->helper40bd30_arg=0x4e;}


void gpm2_commentary_loader_init(const gpm2_commentary_loader_init_in_t *in,gpm2_commentary_loader_init_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->loader_args[0]=0x71b154;out->loader_args[1]=in->value_6f7344;out->loader_args[2]=0xf230;out->callbacks[0]=0x4ebdf0;out->callbacks[1]=0x4ec130;out->callbacks[2]=0x407550;gpm2_commentary_standard_ui(out->ui_args,0x71b164);out->close_events=1;
}

void gpm2_commentary_standings_init(gpm2_commentary_standings_init_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->helper4b3d40_events=1;out->callbacks[0]=0x4ec220;out->callbacks[1]=0x4ec2a0;out->callbacks[2]=0x407550;gpm2_commentary_standard_ui(out->ui_args,0x71b168);out->close_events=1;
}

void gpm2_commentary_timer_init(const gpm2_commentary_timer_init_in_t *in,gpm2_commentary_timer_init_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->helper4b3530_args[0]=0x22;out->helper4b3530_args[1]=0;out->helper4ec420_events=1;out->byte_5b0ae0=0;out->dword_5b0b04=0x15e;out->callbacks[0]=0x4ec3d0;out->callbacks[1]=0x4ec3f0;out->callbacks[2]=0x407550;gpm2_commentary_standard_ui(out->ui_args,0x71b16c);out->close_events=1;out->loader_args[0]=0x71b170;out->loader_args[1]=in->value_6f7344;out->loader_args[2]=0xf230;out->timer_args[0]=0x4ec540;out->timer_args[1]=0xf;
}

static void gpm2_commentary_mode1_gate_impl(const gpm2_commentary_mode1_gate_in_t *in,gpm2_commentary_mode1_gate_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->mode_717610!=1)return;if(in->word_645d02==0)out->call4e8400_events=1;else if(in->word_645d02==10)out->call4c3df0_events=1;else out->helper480000_events=1;
}

void gpm2_commentary_mode1_gate_a(const gpm2_commentary_mode1_gate_in_t *in,gpm2_commentary_mode1_gate_out_t *out){gpm2_commentary_mode1_gate_impl(in,out);}

void gpm2_commentary_mode1_gate_b(const gpm2_commentary_mode1_gate_in_t *in,gpm2_commentary_mode1_gate_out_t *out){gpm2_commentary_mode1_gate_impl(in,out);}

void gpm2_commentary_display47(gpm2_commentary_display47_out_t *out){if(!out)return;memset(out,0,sizeof(*out));out->helper40bd30_events=1;out->helper40bd30_arg=0x47;}

void gpm2_commentary_refresh_gate(const gpm2_commentary_refresh_gate_in_t *in,gpm2_commentary_refresh_gate_out_t *out){if(!in||!out)return;memset(out,0,sizeof(*out));if(in->mode_717610){out->helper407920_events=1;out->call4c3df0_events=1;}}

void gpm2_commentary_dual_init(const gpm2_commentary_dual_init_in_t *in,gpm2_commentary_dual_init_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->byte_5b0ae0=0;out->dword_71be7c=2;out->dword_5b0b04=0x15e;if(in->flag_57b2ee)out->helper4a2100_events=1;
 out->loader_args[0][0]=0x71b120;out->loader_args[0][1]=in->value_6f7344;out->loader_args[0][2]=0xf230;out->loader_args[1][0]=0x71b130;out->loader_args[1][1]=in->value_713cf0;out->loader_args[1][2]=0x6e9a;out->callbacks[0]=0x4eafb0;out->callbacks[1]=0x4eafd0;out->callbacks[2]=0x407550;
 out->ui_args[0]=2;out->ui_args[1]=0x71b140;out->ui_args[2]=0x23a;out->ui_args[3]=0x199;out->ui_args[4]=2;out->ui_args[5]=0x400d;out->ui_args[6]=1;out->ui_args[7]=1;if(in->word_645d02!=10)out->helper4508b0_events=1;out->close_events=1;
 out->timer_events=1;if(in->flag_57b2ee){out->timer_args[0]=0x4eb040;out->timer_args[1]=1;out->direct4eb040_events=1;out->helper411d80_events=1;out->helper411d80_args[0]=0x71b144;out->helper411d80_args[1]=0x104;}else{out->timer_args[0]=0x4eb3f0;out->timer_args[1]=0xf;}
}

void gpm2_commentary_scroll_command(const gpm2_commentary_scroll_command_in_t *in,gpm2_commentary_scroll_command_out_t *out){
 uint32_t v;if(!in||!out)return;memset(out,0,sizeof(*out));out->index_out=in->index_69c994;
 if(in->mode_717610==0){if(in->flag_7153fc)out->helper409dc0_events=1;return;}
 if(in->mode_717610==1){out->call4e8400_events=1;return;}
 if(in->mode_717610==2){out->call4e4e90_events=1;return;}
 if(in->mode_717610==3){v=in->index_69c994+16;if((int32_t)(uint32_t)(in->byte_6adb1e-1)<=(int32_t)v){v=(uint32_t)(in->byte_6adb1e-1);out->fe20_events=1;out->fe20_first=3;}out->index_out=v;out->fe90_events=1;out->fe90_first=4;out->close_events=1;return;}
 if(in->mode_717610==4){v=in->index_69c994-16;if((int32_t)v<=0){out->fe20_events=1;out->fe20_first=4;v=0;}out->index_out=v;out->fe90_events=1;out->fe90_first=3;out->close_events=1;return;}
 out->helper450ad0_events=1;
}

void gpm2_commentary_display_helper(gpm2_commentary_display_helper_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->helper40bd30_events=1;out->helper40bd30_arg=0x50;
}

void gpm2_commentary_simple_gate(const gpm2_commentary_simple_gate_in_t *in,gpm2_commentary_simple_gate_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(!in->mode_717610)return;out->helper407920_events=1;if(in->word_645d02==0)out->call4e8400_events=1;else if(in->word_645d02==10)out->call4c3df0_events=1;
}

void gpm2_commentary_toggle_command(const gpm2_commentary_toggle_command_in_t *in,gpm2_commentary_toggle_command_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->index_out=in->index_69c994;out->offset_out=0;
 if(in->mode_717610==0){if(in->flag_7153fc)out->helper409dc0_events=1;return;}
 if(in->mode_717610==1){out->call4e8400_events=1;return;}
 if(in->mode_717610==2){out->index_out=1-in->index_69c994;out->label_events=1;if(out->index_out){out->label_control=0xf;out->label_text=0x71b0e4;}else{out->label_control=0xd;out->label_text=0x71b0e8;}out->close_events=1;return;}
 if(in->mode_717610==3){out->offset_out=16;out->fe90_events=1;out->fe90_first=4;out->fe20_events=1;out->fe20_first=3;out->close_events=1;return;}
 if(in->mode_717610==4){out->offset_out=0;out->fe90_events=1;out->fe90_first=3;out->fe20_events=1;out->fe20_first=4;out->close_events=1;return;}
 out->helper450ad0_events=1;
}

void gpm2_commentary_paged_init(const gpm2_commentary_paged_init_in_t *in,gpm2_commentary_paged_init_out_t *out){
 int i;if(!in||!out)return;memset(out,0,sizeof(*out));out->copied_value=in->value_6e8ed0;out->loader_args[0]=0x71b0ec;out->loader_args[1]=in->value_6e8ed0+0x3de0;out->loader_args[2]=0x14a0;out->index_out=0;out->callbacks[0]=0x4ea8e0;out->callbacks[1]=0x4ead70;out->callbacks[2]=0x407550;
 out->ui_events=2;out->ui_args[0][1]=0x71b0f8;out->ui_args[0][2]=0x23a;out->ui_args[0][3]=0x199;out->ui_args[0][5]=0x400d;out->ui_args[0][7]=1;
 out->ui_args[1][1]=0x71b0fc;out->ui_args[1][2]=0x23a;out->ui_args[1][3]=0x167;out->ui_args[1][5]=0x72;out->ui_args[1][7]=7;
 if(in->byte_6adb1e>=16){
  out->ui_events=4;out->ui_args[2][1]=0x71b100;out->ui_args[2][2]=0x1f4;out->ui_args[2][3]=0x199;out->ui_args[2][5]=0x4027;out->ui_args[2][7]=5;out->ui_args[3][1]=0x71b104;out->ui_args[3][2]=0x1ae;out->ui_args[3][3]=0x199;out->ui_args[3][5]=0x4025;out->ui_args[3][7]=3;out->fe20_events=1;out->fe20_first=in->value_71760c-1;
 }
 for(i=0;i<4;i++)out->ui_args[i][8]=0;if(in->word_645d02!=10)out->helper4508b0_events=1;out->close_events=1;
}

void gpm2_commentary_extended_init(const gpm2_commentary_extended_init_in_t *in,gpm2_commentary_extended_init_out_t *out){
 gpm2_commentary_counter_out_t count;int i;if(!in||!out)return;memset(out,0,sizeof(*out));gpm2_commentary_group_counter(&in->counter,&count);out->count_out=count.count;out->index_out=0;out->offset_out=0;
 out->loader_args[0][0]=0x71b0a0;out->loader_args[0][1]=in->value_6dc704;out->loader_args[0][2]=0xce40;out->loader_args[1][0]=0x71b0ac;out->loader_args[1][1]=in->value_6dc704+0x7bc0;out->loader_args[1][2]=0x2940;out->callbacks[0]=0x4ea070;out->callbacks[1]=0x4ea670;out->callbacks[2]=0x407550;
 for(i=0;i<4;i++){out->ui_args[i][0]=2;out->ui_args[i][3]=0x199;out->ui_args[i][4]=2;}
 out->ui_args[0][1]=0x71b0b8;out->ui_args[0][2]=0x23a;out->ui_args[0][5]=0x400d;out->ui_args[0][6]=0;out->ui_args[0][7]=1;
 out->ui_args[1][1]=0x71b0bc;out->ui_args[1][2]=0x168;out->ui_args[1][5]=0x70;out->ui_args[1][6]=0;out->ui_args[1][7]=0xd;
 out->ui_args[2][1]=0x71b0c0;out->ui_args[2][2]=0x1f4;out->ui_args[2][5]=0x4027;out->ui_args[2][6]=0;out->ui_args[2][7]=5;
 out->ui_args[3][1]=0x71b0c4;out->ui_args[3][2]=0x1ae;out->ui_args[3][5]=0x4025;out->ui_args[3][6]=0;out->ui_args[3][7]=3;
 out->fe20_events=1;if(in->word_645d02!=10)out->helper4508b0_events=1;out->close_events=1;
}

void gpm2_commentary_results_init(const gpm2_commentary_results_init_in_t *in,gpm2_commentary_results_init_out_t *out){
 gpm2_commentary_counter_out_t count;int i;if(!in||!out)return;memset(out,0,sizeof(*out));out->loader_events=1;out->loader_args[0][0]=0x71b044;out->loader_args[0][1]=in->value_6dc704;out->loader_args[0][2]=0x3de0;
 if(in->word_645d02==10){out->loader_events=2;out->loader_args[1][0]=0x71b050;out->loader_args[1][1]=in->value_6dc704;out->loader_args[1][2]=0x14a0;}
 gpm2_commentary_group_counter(&in->counter,&count);out->count_out=count.count;out->offset_out=0;out->callbacks[0]=0x4e9160;out->callbacks[1]=0x4e8e20;out->callbacks[2]=0x407550;
 for(i=0;i<3;i++){out->ui_args[i][0]=2;out->ui_args[i][3]=0x199;out->ui_args[i][4]=2;}
 out->ui_args[0][1]=0x71b060;out->ui_args[0][2]=0x23a;out->ui_args[0][5]=0x400d;out->ui_args[0][6]=1;out->ui_args[0][7]=1;
 out->ui_args[1][1]=0x71b064;out->ui_args[1][2]=0x1f4;out->ui_args[1][5]=0x4027;out->ui_args[1][6]=0;out->ui_args[1][7]=5;
 out->ui_args[2][1]=0x71b068;out->ui_args[2][2]=0x1ae;out->ui_args[2][5]=0x4025;out->ui_args[2][6]=0;out->ui_args[2][7]=3;
 out->fe20_events=1;if(in->word_645d02!=10)out->helper4508b0_events=1;out->close_events=1;
}

void gpm2_commentary_simple_init(const gpm2_commentary_simple_init_in_t *in,gpm2_commentary_simple_init_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->loader_args[0]=0x71b07c;out->loader_args[1]=in->value_6f7344;out->loader_args[2]=0xd4f8;out->callbacks[0]=0x4e97d0;out->callbacks[1]=0x4e8e20;out->callbacks[2]=0x407550;
 out->ui_args[0]=2;out->ui_args[1]=0x71b08c;out->ui_args[2]=0x23a;out->ui_args[3]=0x199;out->ui_args[4]=2;out->ui_args[5]=0x400d;out->ui_args[6]=1;out->ui_args[7]=1;if(in->word_645d02!=10)out->helper4508b0_events=1;out->close_events=1;
}

void gpm2_commentary_group_counter(const gpm2_commentary_counter_in_t *in,gpm2_commentary_counter_out_t *out){
 uint32_t group,rec;if(!in||!out)return;memset(out,0,sizeof(*out));
 for(group=0;group<26;group++)for(rec=0;rec<78;rec++){
  int include;if(in->group_58[rec]!=group)continue;
  if(in->byte_22[rec]<2&&in->byte_21[rec]!=14&&in->driver_state[in->byte_21[rec]]!=2)include=1;
  else include=in->word_5a[rec]!=0;
  if(include){if(out->count<16)out->entries[out->count]=(group<<16)|rec;out->count++;}
 }
}

void gpm2_commentary_pager_callback(const gpm2_commentary_pager_in_t *in,gpm2_commentary_pager_out_t *out){
 uint32_t off;if(!in||!out)return;memset(out,0,sizeof(*out));out->offset_out=in->offset_69c998;
 if(in->mode_717610==0){if(in->flag_7153fc)out->helper409dc0_events=1;return;}
 if(in->mode_717610==1){if(in->word_645d02==0)out->call4e8400_events=1;else if(in->word_645d02==10)out->call4c3df0_events=1;else out->helper480000_events=1;return;}
 if(in->mode_717610==2){
  if((int32_t)in->selected_value>100){out->helper450ad0_events=1;return;}off=in->offset_69c998;
  if(in->count_69c99c){off+=16;if((int32_t)(off+16)>=(int32_t)in->count_69c99c){out->fe20_args[out->fe20_events++]=2;}}else{off=16;out->fe20_args[out->fe20_events++]=2;}
  out->offset_out=off;out->fe90_args[out->fe90_events++]=3;out->close_events=1;return;
 }
 if(in->mode_717610==3){
  if((int32_t)in->selected_value>100){out->helper450ad0_events=1;return;}off=in->offset_69c998-16;out->offset_out=off;
  if(off==0||(in->count_69c99c&&off-16==0)){out->fe90_args[out->fe90_events++]=2;if(off==0)out->fe20_args[out->fe20_events++]=3;}
  out->close_events=1;return;
 }
 out->helper450ad0_events=1;
}

void gpm2_commentary_mode_dispatch(const gpm2_commentary_mode_dispatch_in_t *in,gpm2_commentary_mode_dispatch_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));
 if(in->mode_717610==0){if(in->flag_7153fc)out->helper409dc0_events=1;return;}
 if(in->mode_717610==1){out->helper4a3d20_events=1;if(in->word_645d02==0)out->call4e8400_events=1;else if(in->word_645d02==10)out->call4c3df0_events=1;else out->helper480000_events=1;return;}
 if(in->mode_717610==2){if((int32_t)in->selected_value>100)out->helper450ad0_events=1;else out->helper521050_events=1;return;}
 out->helper450ad0_events=1;
}

void gpm2_commentary_hint_paint(gpm2_commentary_hint_out_t *out){
 if(!out)return;memset(out,0,sizeof(*out));out->byte_6dd4f8=0xb;out->gettext_events=1;out->control=0x1b91;out->draw_args[0]=0x6dace0;out->draw_args[1]=0x140;out->draw_args[2]=0x46;out->draw_args[3]=0;out->helper411d80[0]=0x71afe8;out->helper411d80[1]=0x14;
}

void gpm2_commentary_menu_gate(const gpm2_commentary_menu_gate_in_t *in,gpm2_commentary_menu_gate_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));
 if(in->word_69eb24==0&&in->byte_6adb1e==0){out->gettext_events=2;out->controls[0]=0x1b96;out->controls[1]=0x1b95;out->dialog_events=1;return;}
 out->helper406e20_events=1;out->menu_init_events=1;
}

void gpm2_commentary_menu_init(const gpm2_commentary_menu_init_in_t *in,gpm2_commentary_menu_init_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->dword_69c99c=0;out->callbacks[0]=0x4e8710;out->callbacks[1]=0x4e8d00;out->callbacks[2]=0x407550;
 out->ui_args[0]=2;out->ui_args[1]=0x71b004;out->ui_args[2]=0x23a;out->ui_args[3]=0x199;out->ui_args[4]=2;out->ui_args[5]=0x400d;out->ui_args[6]=1;out->ui_args[7]=1;
 if(in->word_645d02==10){
  out->loader_events=1;out->loader_args[0]=0x71b008;out->loader_args[1]=in->value_6dc704+0x14a0;out->loader_args[2]=0x14a0;
  out->second_ui_args[0]=2;out->second_ui_args[1]=0x71b014;out->second_ui_args[2]=0x1f4;out->second_ui_args[3]=0x199;out->second_ui_args[4]=2;out->second_ui_args[5]=0x72;out->second_ui_args[6]=1;out->second_ui_args[7]=3;
 }else out->helper4508b0_events=1;
 out->close_events=1;
}

void gpm2_commentary_wrap_draw(const gpm2_commentary_wrap_in_t *in,gpm2_commentary_wrap_out_t *out){
 char buf[64];size_t base=0;uint32_t y;if(!in||!out)return;memset(out,0,sizeof(*out));memcpy(buf,in->text,sizeof(buf));y=in->y;
 for(;;){
  size_t len=strlen(buf+base);uint32_t width=len<64?in->width_by_len[len]:0xffff;int split_done=0;int32_t i;out->measure_events++;
  if(width<=in->limit){
   out->byte_6dd4f8=in->byte_mode;if(out->draw_events<8){out->draws[out->draw_events].len=(uint32_t)len;out->draws[out->draw_events].x=in->x;out->draws[out->draw_events].y=y;out->draws[out->draw_events].font=in->font;}out->draw_events++;break;
  }
  for(i=(int32_t)len-1;i>=0;i--){
   char c=buf[base+(size_t)i];if(c!=' '&&c!='-')continue;
   if(out->split_events<8)out->split_positions[out->split_events]=(uint32_t)i;out->split_events++;buf[base+(size_t)i]=0;
   width=(size_t)i<64?in->width_by_len[i]:0xffff;out->measure_events++;
   if(width<=in->limit){
    if(out->draw_events<8){out->draws[out->draw_events].len=(uint32_t)i;out->draws[out->draw_events].x=in->x;out->draws[out->draw_events].y=y;out->draws[out->draw_events].font=in->font;}out->draw_events++;
    y+=(in->font==9||in->font==10)?27:15;base+=(size_t)i+1;if(buf[base]==0)return;split_done=1;break;
   }
   buf[base+(size_t)i]=c;out->restore_events++;
  }
  if(!split_done){}
 }
}

void gpm2_commentary_alt_init(const gpm2_commentary_alt_init_in_t *in,gpm2_commentary_alt_init_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->stored_callback=in->callback;out->stored_mode=(uint8_t)in->mode;out->stored_value=in->value;out->word_5b42f0=0;
 out->formatter_args[0]=0x5b0c90;out->formatter_args[1]=in->mode;out->formatter_args[2]=0;out->formatter_args[3]=0;out->table_out=0x5b0c90;
 out->loader_args[0]=0x71afd8;out->loader_args[1]=in->value_6dc704;out->loader_args[2]=0x14a0;out->callbacks[0]=0x4e8160;out->callbacks[1]=0x4e81d0;out->callbacks[2]=0x407550;
 out->ui_args[0]=1;out->ui_args[1]=0x71afe4;out->ui_args[2]=0x23a;out->ui_args[3]=0x199;out->ui_args[5]=0x400d;out->ui_args[7]=1;out->close_events=1;
}

void gpm2_commentary_paint_preserve(const gpm2_commentary_paint_preserve_in_t *in,gpm2_commentary_paint_preserve_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->paint_events=1;out->index_during=0;out->mode_during=in->override_5bb142;out->index_out=in->index_69c994;out->bytes_out[0]=in->bytes_5b7980[0];out->bytes_out[1]=in->bytes_5b7980[1];out->bytes_out[2]=in->bytes_5b7980[2];
}

void gpm2_commentary_confirm_callback(const gpm2_commentary_confirm_in_t *in,gpm2_commentary_confirm_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(in->mode_717610!=1)return;
 if(in->byte_5bb142==0x20){
  out->gettext_events=2;out->controls[0]=0x1f3f;out->controls[1]=0x1ede;out->format_events=1;out->helper_value=in->helper4a6370_result;out->dialog_events=1;out->finance_events=1;out->finance_args[0]=(uint16_t)in->word_6dc7e0;out->finance_args[1]=0x1b;out->finance_args[2]=in->value_5bb148;
 }
 out->callback_events=1;
}

void gpm2_commentary_paint_callback(const gpm2_commentary_paint_in_t *in,gpm2_commentary_paint_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->record_offset=in->index_69c994*240;out->byte_6dd4f8=10;out->value_e8_out=in->value_e8;
 if(in->flags_ec&1){
  out->lane=1;out->command=0x37;out->position_args[0]=in->table_5bb144+out->record_offset;out->position_args[1]=0xba;out->position_args[2]=0x40;out->position_args[3]=10;out->position_args[4]=10;out->position_args[5]=0x140;
  if(in->flags_ec&2){
   if(in->value_e8>0x4e)out->value_e8_out=0;
   out->format_ids[out->format_events++]=0x71af98;out->loader_events=1;
   if(!in->loader_result)out->format_ids[out->format_events++]=0x71afa8;
  }else out->format_ids[out->format_events++]=0x71afb0;
  out->draw_args[1]=0x168;out->draw_args[2]=0x41;out->draw_args[3]=0x100;out->draw_args[4]=0x15e;out->draw_args[5]=0x37;
 }else{
  out->lane=2;out->command=0x36;out->position_args[0]=in->table_5bb144+out->record_offset;out->position_args[1]=0x141;out->position_args[2]=0x10e;out->position_args[3]=10;out->position_args[4]=10;out->position_args[5]=0x24e;
  out->format_ids[out->format_events++]=0x71afb8;out->draw_args[1]=0x1a;out->draw_args[2]=0x40;out->draw_args[3]=0x24e;out->draw_args[4]=0xc8;out->draw_args[5]=0x27;
 }
 out->position=(int32_t)in->position_byte-3;out->page=in->page_byte;if(out->position<0){out->position+=31;out->page--;}
 out->finance_events=1;out->finance_args[1]=(uint32_t)out->position;
 if(in->word_645d02==10&&in->event_first)out->finance_args[2]=11;else out->finance_args[2]=(uint32_t)out->page;
 out->finance_args[3]=(uint16_t)in->word_716120;
 out->final4037b0[0]=in->index_69c994+7;out->final4037b0[1]=0x262;out->final4037b0[2]=5;out->final4037b0[3]=7;out->final4039a0[1]=0x19;out->final4039a0[2]=0x1b6;out->final4039a0[3]=7;
}

void gpm2_commentary_mode_callback(const gpm2_commentary_callback_in_t *in,gpm2_commentary_callback_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->selected=in->mode_6e8ef0==10?in->table_a:in->table_b;out->case_key=out->selected-1;out->index_out=in->index_69c994;
 if(out->case_key==0){
  out->lane=1;
  if(in->flag_71ac70){out->copy_events=1;out->byte_71ac70=0;out->byte_71ac6c=in->value_71ac74;}
  else{out->byte_71ac70=in->flag_71ac70;out->byte_71ac6c=0;}
  out->helper450270_events=1;
  if(in->word_645d02==0)out->helper40b0a0_events=1;
  else if(in->word_645d02==10)out->helper4c3df0_events=1;
  else out->helper4ce7e0_events=1;
  return;
 }
 if(out->case_key==1){
  out->lane=2;out->index_out=in->index_69c994+1;
  if((int32_t)in->table_count-1==(int32_t)out->index_out){out->mode20_events=1;out->mode20_args[0]=2;out->mode20_args[1]=0;}
  out->mode90_events=1;out->mode90_args[0]=3;out->mode90_args[1]=0;out->close_events=1;return;
 }
 if(out->case_key==2){
  out->lane=3;out->index_out=in->index_69c994-1;
  if(out->index_out==0){out->mode20_events=1;out->mode20_args[0]=3;out->mode20_args[1]=0;}
  out->mode90_events=1;out->mode90_args[0]=2;out->mode90_args[1]=0;out->close_events=1;return;
 }
 if(out->case_key==3){out->lane=4;out->menu_events=3;out->index_out=in->index_69c994;return;}
 if(out->case_key==4){out->lane=5;out->helper4d21d0_events=1;out->index_out=in->index_69c994;return;}
 out->lane=6;out->helper450ad0_events=1;
}

void gpm2_commentary_command_loop_4e82b0(gpm2_commentary_command_loop_out_t *out){
 int32_t i,pos;if(!out)return;memset(out,0,sizeof(*out));pos=0;out->dispatch[pos][0]=4;out->dispatch[pos][1]=4;out->dispatch[pos][2]=1;pos++;
 for(i=0;i<54;i++){if(i==34)continue;out->dispatch[pos][0]=4;out->dispatch[pos][1]=(uint32_t)i;out->dispatch[pos][2]=1;pos++;}
 out->dispatch[pos][0]=0x2b;out->dispatch[pos][1]=10;out->dispatch[pos][2]=1;pos++;out->dispatch_events=pos;out->byte_5b7980=10;
}

void gpm2_commentary_command_loop_4e8320(gpm2_commentary_command_loop_out_t *out){
 int32_t i,dpos=0,fpos=0;if(!out)return;memset(out,0,sizeof(*out));
 for(i=0;i<13;i++){
  out->dispatch[dpos][0]=0x23;out->dispatch[dpos][1]=(uint32_t)i;out->dispatch[dpos][2]=0;dpos++;
  out->dispatch[dpos][0]=0x24;out->dispatch[dpos][1]=(uint32_t)i;out->dispatch[dpos][2]=0;dpos++;
  out->formatter[fpos][0]=0x5b4300;out->formatter[fpos][1]=0x13;out->formatter[fpos][2]=(uint32_t)i;out->formatter[fpos][3]=0;fpos++;
 }
 out->dispatch_events=dpos;out->formatter_events=fpos;
}

void gpm2_commentary_command_loop_4e8390(gpm2_commentary_command_loop_out_t *out){
 int32_t i;if(!out)return;memset(out,0,sizeof(*out));
 for(i=0;i<54;i++){out->formatter[i][0]=0x5b4300;out->formatter[i][1]=5;out->formatter[i][2]=(uint32_t)i;out->formatter[i][3]=0;}
 out->formatter_events=54;
}

void gpm2_commentary_command_callback(const gpm2_commentary_command_in_t *in,gpm2_commentary_command_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));if(!in->enable_6ba644)return;
 if(in->command_715078==0x61)out->helper4e82b0_events=1;
 if(in->command_715078==0x64)out->helper4e8390_events=1;
 if(in->command_715078==0x74)out->helper4e8320_events=1;
 if(in->command_715078==0x63){out->dispatch_events=1;out->dispatch_args[0]=0;out->dispatch_args[1]=0;out->dispatch_args[2]=0;}
}

void gpm2_commentary_mode_entry(const gpm2_commentary_mode_entry_in_t *in,gpm2_commentary_mode_entry_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));out->stored_table=in->table;if(in->word_645d02!=10)out->grid_events=1;out->stored_arg=in->arg;out->copied_value=in->value_6e8ed0;
 out->loader_args[0]=0x71af80;out->loader_args[1]=in->value_6e8ed0;out->loader_args[2]=0x3de0;out->callbacks[0]=0x4e7af0;out->callbacks[1]=0x4e7d60;out->callbacks[2]=0x4e7a80;
 out->ui4240_events=1;out->ui4240_args[0][0]=1;out->ui4240_args[0][1]=0x71af8c;out->ui4240_args[0][2]=0x23a;out->ui4240_args[0][3]=0x199;out->ui4240_args[0][5]=0x400d;out->ui4240_args[0][7]=1;
 if(in->table_count>1){
  out->ui4240_events=3;out->ui4240_args[1][0]=2;out->ui4240_args[1][1]=0x71af90;out->ui4240_args[1][2]=0x1f4;out->ui4240_args[1][3]=0x199;out->ui4240_args[1][5]=0x4027;out->ui4240_args[1][7]=5;out->ui4240_args[2][0]=3;out->ui4240_args[2][1]=0x71af94;out->ui4240_args[2][2]=0x1ae;out->ui4240_args[2][3]=0x199;out->ui4240_args[2][5]=0x4025;out->ui4240_args[2][7]=3;
  out->ui4800_events=1;out->ui4800_args[0][0]=4;out->ui4800_args[0][1]=0x82;out->ui4800_args[0][2]=0x28;out->ui4800_args[0][3]=10;out->ui4800_args[0][4]=10;
  if(in->arg==0){out->mode_events=1;out->mode_args[0]=3;out->mode_args[1]=0;}
  else if((int32_t)in->table_count-1<=(int32_t)in->arg){out->mode_events=1;out->mode_args[0]=2;out->mode_args[1]=0;}
 }
 out->ui4800_events++;out->ui4800_args[out->ui4800_events-1][0]=5;out->ui4800_args[out->ui4800_events-1][1]=10;out->ui4800_args[out->ui4800_events-1][2]=0x1b8;out->ui4800_args[out->ui4800_events-1][3]=10;out->ui4800_args[out->ui4800_events-1][4]=10;
 if(in->word_645d02!=10)out->final_grid_events=1;out->close450010_events=1;out->close44ead0_events=1;
}

int32_t gpm2_commentary_word_5b7960(int16_t value){return value;}

int32_t gpm2_commentary_predicate_4e7850(const gpm2_commentary_predicate_in_t *in,gpm2_commentary_predicate_out_t *out){
 int32_t i;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->match_index=-1;
 for(i=0;i<in->count;i++){out->scanned++;if((int32_t)in->values[i]==(int32_t)(uint32_t)in->key){out->match_index=i;out->match_offset=(uint32_t)i*240;out->result=0;return 0;}}
 out->result=1;return 1;
}

int32_t gpm2_commentary_mode_zero(const gpm2_commentary_mode_in_t *in,gpm2_commentary_mode_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->call_args[0]=0;out->call_args[1]=0x5b7ae0;out->result=in->helper_result;return out->result;
}

int32_t gpm2_commentary_mode_table(const gpm2_commentary_mode_in_t *in,gpm2_commentary_mode_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->call_args[0]=in->arg;out->call_args[1]=0x5b4300;out->result=in->helper_result;return out->result;
}

void gpm2_commentary_event_dispatch(const gpm2_commentary_dispatch_in_t *in,gpm2_commentary_dispatch_out_t *out){
 if(!in||!out)return;memset(out,0,sizeof(*out));
 if(in->type==0){out->lane=0;out->reset_writes=7;return;}
 if(in->type==34){out->lane=1;out->write_events=1;out->table=0x5b7ae0;}
 else if(in->type>=35&&in->type<=40){out->lane=2;out->write_events=1;out->table=0x5b4300;}
 else{
  out->lane=3;out->predicate_events=1;
  if(!in->predicate_result)return;
  out->write_events=1;out->table=0x5b4300;
 }
 out->args[0]=in->type;out->args[1]=in->arg1;out->args[2]=in->arg2;
}

void gpm2_commentary_event_write(const gpm2_commentary_event_write_in_t *in,gpm2_commentary_event_write_out_t *out){
 int32_t i;if(!in||!out)return;memset(out,0,sizeof(*out));out->next_index=in->record_index;
 if(in->gate_byte!=1)return;
 out->accepted=1;out->record_offset=(uint32_t)in->record_index*44;out->bytes[0]=in->first;out->bytes[1]=in->second;out->bytes[2]=in->third;
 for(i=0;i<10;i++){out->trailing[i]=in->trailing[i];out->stored_count++;if(in->trailing[i]==-1)break;}
 out->next_index=(uint8_t)(in->record_index+1);out->dword_increment_events=1;
}

static int32_t race_table_lookup_signed(const gpm2_table_lookup_in_t *in,gpm2_table_lookup_out_t *out,uint32_t base,uint32_t stride){
 int32_t i;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->table_base=base;out->stride=stride;out->match_index=-1;
 for(i=0;i<32;i++){out->scanned++;if((int32_t)in->values[i]==in->key){out->match_index=i;out->result=i;return i;}}
 out->result=14;return 14;
}
int32_t gpm2_lookup_6b3d31(const gpm2_table_lookup_in_t *in,gpm2_table_lookup_out_t *out){return race_table_lookup_signed(in,out,0x6b3d31,76);}
int32_t gpm2_lookup_6ac4e1(const gpm2_table_lookup_in_t *in,gpm2_table_lookup_out_t *out){return race_table_lookup_signed(in,out,0x6ac4e1,76);}
int32_t gpm2_lookup_6ad151(const gpm2_table_lookup_in_t *in,gpm2_table_lookup_out_t *out){return race_table_lookup_signed(in,out,0x6ad151,76);}
int32_t gpm2_lookup_69d241(const gpm2_table_lookup_in_t *in,gpm2_table_lookup_out_t *out){return race_table_lookup_signed(in,out,0x69d241,78);}

int32_t gpm2_lookup_pair_6adb21(const gpm2_pair_lookup_in_t *in,gpm2_pair_lookup_out_t *out){
 int32_t i;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->table_base=0x6adb21;out->stride=174;out->match_index=-1;
 for(i=0;i<78;i++){out->scanned++;if((uint32_t)in->first[i]==in->key1&&(uint32_t)in->second[i]==in->key2){out->match_index=i;out->result=i+1;return out->result;}}
 out->result=0;return 0;
}

void gpm2_commentary_reset(gpm2_commentary_reset_out_t *out){
 if(!out)return;out->byte_5ca008=0;out->dword_5ca098=0;out->byte_5ca182=1;
}

static const uint32_t race_save_write_rows[][2]={
 {0x132u,0x716118u},
 {0x60u,0x69ced0u},
 {0x2u,0x6dc7e0u},
 {0x14u,0x5b0af0u},
 {0x2a4u,0x6b2e30u},
 {0x17a0u,0x6b4780u},
 {0xb4u,0x6bec10u},
 {0xb4u,0x6be750u},
 {0xd8u,0x6dfa30u},
 {0x154u,0x6b2cd0u},
 {0x94u,0x6ac440u},
 {0xb90u,0x6b65f0u},
 {0x94u,0x66d110u},
 {0x2u,0x69eb24u},
 {0x1u,0x6adb1eu},
 {0x1au,0x5c80e0u},
 {0x954cu,0x5beb90u},
 {0x1u,0x71ac6cu},
 {0x69u,0x5b7980u},
 {0xb4u,0x6e8b10u},
 {0x222u,0x66dc40u},
 {0x6u,0x66d3c0u},
 {0xb6u,0x6514e0u},
 {0x3662u,0x5b4300u},
 {0x3662u,0x5b7ae0u},
 {0x3662u,0x5bb150u},
 {0xa488u,0x66e540u},
 {0xa488u,0x662c80u},
 {0x126u,0x67d9d0u},
 {0x27u,0x647460u},
 {0x30eu,0x69cbb0u},
 {0x27u,0x661110u},
 {0x1u,0x66dc37u}
};

int32_t gpm2_save_write_table(uint32_t handle,const gpm2_save_write_table_in_t *in,gpm2_save_write_table_out_t *out){
 int32_t pos=0;uint32_t i;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->failure_index=-1;
 out->types[pos]=1;out->lens[pos]=2;out->addrs[pos]=0;out->header_values[0]=1;if(in->write_results[pos]==-1){out->write_events=pos+1;out->failure_index=pos;out->result=0;(void)handle;return 0;}pos++;
 out->types[pos]=1;out->lens[pos]=2;out->addrs[pos]=0;out->header_values[1]=3;if(in->write_results[pos]==-1){out->write_events=pos+1;out->failure_index=pos;out->result=0;(void)handle;return 0;}pos++;
 for(i=0;i<sizeof(race_save_write_rows)/sizeof(race_save_write_rows[0]);i++){
  out->types[pos]=0;out->lens[pos]=race_save_write_rows[i][0];out->addrs[pos]=race_save_write_rows[i][1];
  if(in->write_results[pos]==-1){out->write_events=pos+1;out->failure_index=pos;out->result=0;(void)handle;return 0;}pos++;
 }
 out->write_events=pos;out->result=in->write_results[34];(void)handle;return out->result;
}

int32_t gpm2_save_conditional_read(uint32_t handle,const gpm2_save_conditional_read_in_t *in,gpm2_save_conditional_read_out_t *out){
 int32_t i;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->read_events=2;out->read_lens[0]=4;out->read_lens[1]=4;out->current_record_addr=in->base_638ba8+(uint32_t)((int32_t)in->current_index*1542)+0x24;out->current_table_addr=0x6adb22+(uint32_t)((int32_t)in->current_field22*174);
 if((int32_t)in->current_field24!=(int32_t)in->key1||(int32_t)in->current_table_byte!=(int32_t)in->key2){out->gettext_events=2;out->gettext_controls[0]=0x17b6;out->gettext_controls[1]=0x17b5;out->dialog_events=1;out->result=1;(void)handle;return 1;}
 for(i=0;i<in->count_66d26a;i++){
  out->scan_count++;
  if((int32_t)in->record_field24[i]==(int32_t)in->key1&&(int32_t)in->record_table_byte[i]==(int32_t)in->key2){
   out->match_index=i;out->match_record_base=in->base_638ba8+(uint32_t)(i*1542);out->match_table_addr=0x6adb22+(uint32_t)((int32_t)in->record_field22[i]*174);
   out->read_lens[2]=0x118;out->read_addrs[2]=out->match_record_base+0x19a;out->read_lens[3]=0x118;out->read_addrs[3]=out->match_record_base+0x3ca;out->read_events=4;out->result=1;(void)handle;return 1;
  }
 }
 out->match_index=-1;out->result=1;(void)handle;return 1;
}

int32_t gpm2_save_indexed_lookup(const gpm2_save_indexed_lookup_in_t *in,gpm2_save_indexed_lookup_out_t *out){
 int32_t index,value;if(!in||!out)return -1;memset(out,0,sizeof(*out));index=in->index_645d00;value=in->record_value;out->record_offset=(uint32_t)(index*1542);out->record_addr=in->base_638ba8+out->record_offset+0x22;out->table_offset=(uint32_t)(value*174);out->table_addr=0x6adb22+out->table_offset;out->result=in->table_byte;return out->result;
}

static const uint32_t race_save_load_reads[][2]={
 {0x1f8u,0x6907e0u},
 {0x1f8u,0x680f90u},
 {0x2u,0x64745cu},
 {0x1u,0x66d3b6u},
 {0x1u,0x661137u},
 {0x1u,0x651240u},
 {0x2u,0x645d00u},
 {0x2u,0x67db2cu},
 {0x2u,0x638cf0u},
 {0x2u,0x718778u},
 {0x2u,0x662c78u},
 {0x12cu,0x651110u},
 {0x222u,0x66dc40u},
 {0x222u,0x651250u},
 {0x222u,0x638810u},
 {0xdb6u,0x646670u},
 {0x27u,0x66dc10u},
 {0x27u,0x647460u},
 {0x27u,0x645de0u},
 {0x2u,0x645fc6u},
 {0x4u,0x67dbd0u},
 {0x2u,0x66e508u},
 {0x4eu,0x66d200u},
 {0x1u,0x661137u},
 {0x138u,0x638a40u},
 {0x27u,0x651b50u},
 {0x1u,0x67db2au},
 {0x1u,0x645ddau},
 {0x1u,0x67d9c6u},
 {0x1u,0x66d268u},
 {0x1u,0x718768u},
 {0x1u,0x71876cu},
 {0x4u,0x651474u},
 {0x2u,0x66d264u},
 {0x2u,0x64745cu},
 {0x2u,0x66d24eu},
 {0x1u,0x638a32u},
 {0xb6u,0x6514e0u},
 {0x4u,0x67dbd0u},
 {0x2u,0x661208u},
 {0x5e6u,0x646080u},
 {0x2u,0x67dbd4u},
 {0x27u,0x647430u},
 {0x1u,0x66d3b2u},
 {0x2u,0x645dd8u},
 {0x10u,0x6515a0u},
 {0x2u,0x651b78u},
 {0x2u,0x66d26cu},
 {0x2u,0x66d408u},
 {0x1u,0x67db2bu},
 {0x4u,0x66d40cu},
 {0x1u,0x61b26cu},
 {0x1u,0x6510d1u},
 {0x1u,0x638a33u},
 {0x1u,0x66d261u},
 {0x1u,0x6610f8u},
 {0x140u,0x638bb0u},
 {0x12cu,0x651110u},
 {0x1u,0x651240u},
 {0xdb6u,0x646670u},
 {0x2u,0x66d3ccu},
 {0x2u,0x66d262u},
 {0x2u,0x6514ceu},
 {0x2u,0x66d250u},
 {0x1u,0x66d3d0u},
 {0x1u,0x647457u},
 {0x1u,0x66d260u},
 {0x1u,0x67d82eu},
 {0x1u,0x645fcau},
 {0x2u,0x66d3bcu},
 {0x1u,0x66d3b6u},
 {0x1u,0x6510d0u},
 {0x28u,0x66de70u},
 {0x2u,0x66d3c0u},
 {0x2u,0x67d82cu},
 {0x1u,0x66e507u},
 {0x2u,0x651596u},
 {0x2u,0x651b0cu},
 {0x2u,0x6510d2u},
 {0x2u,0x64745au},
 {0x2u,0x66120au},
 {0x2u,0x66d266u},
 {0x2u,0x66d1acu},
 {0x1u,0x661100u},
 {0x2u,0x66d26au},
 {0xeu,0x651b10u},
 {0x30eu,0x69cbb0u},
 {0x30eu,0x6b1ca0u},
 {0x30eu,0x6b3380u},
 {0x30eu,0x69cf30u},
 {0x186u,0x67d840u},
 {0x186u,0x645e40u},
 {0x27u,0x6789d0u},
 {0x27u,0x645db0u},
 {0x27u,0x645e10u},
 {0x27u,0x638b80u},
 {0x27u,0x651b20u},
 {0x27u,0x66e510u},
 {0x27u,0x67db00u},
 {0x27u,0x67dbe0u},
 {0x2u,0x66d252u},
 {0x2u,0x645d02u},
 {0x2u,0x6514d0u},
 {0x2u,0x645dacu},
 {0x2u,0x66d3b0u},
 {0x2u,0x638800u},
 {0x2u,0x645fc8u},
 {0x2u,0x66e508u},
 {0x2u,0x662c78u},
 {0x2u,0x645d00u},
 {0x2u,0x638cf0u},
 {0x2u,0x67db2cu},
 {0x1u,0x638ba7u},
 {0x2u,0x61b26eu},
 {0x2u,0x61b262u}
};

int32_t gpm2_save_write_load_table(uint32_t handle,const gpm2_save_write_load_table_in_t *in,gpm2_save_write_load_table_out_t *out){
 int32_t pos=0;uint32_t i;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->failure_index=-1;
 out->types[pos]=1;out->lens[pos]=2;out->header_values[0]=1;if(in->write_results[pos]==-1){out->write_events=pos+1;out->failure_index=pos;out->result=0;(void)handle;return 0;}pos++;
 out->types[pos]=1;out->lens[pos]=2;out->header_values[1]=0;if(in->write_results[pos]==-1){out->write_events=pos+1;out->failure_index=pos;out->result=0;(void)handle;return 0;}pos++;
 out->helper539c78_events=1;out->helper_after_index=1;
 out->types[pos]=2;out->lens[pos]=2;if(in->write_results[pos]==-1){out->write_events=pos+1;out->failure_index=pos;out->result=0;(void)handle;return 0;}pos++;
 out->types[pos]=3;out->lens[pos]=in->dynamic_len1;out->addrs[pos]=in->dynamic_destination;if(in->write_results[pos]==-1){out->write_events=pos+1;out->failure_index=pos;out->result=0;(void)handle;return 0;}pos++;
 out->types[pos]=1;out->lens[pos]=2;out->fixed_len2=0x55c;if(in->write_results[pos]==-1){out->write_events=pos+1;out->failure_index=pos;out->result=0;(void)handle;return 0;}pos++;
 out->types[pos]=3;out->lens[pos]=0x55c;out->addrs[pos]=0x6515b0;if(in->write_results[pos]==-1){out->write_events=pos+1;out->failure_index=pos;out->result=0;(void)handle;return 0;}pos++;
 for(i=0;i<sizeof(race_save_load_reads)/sizeof(race_save_load_reads[0]);i++){
  out->types[pos]=0;out->lens[pos]=race_save_load_reads[i][0];out->addrs[pos]=race_save_load_reads[i][1];
  if(in->write_results[pos]==-1){out->write_events=pos+1;out->failure_index=pos;out->result=0;(void)handle;return 0;}pos++;
 }
 out->write_events=pos;out->result=1;(void)handle;return 1;
}

int32_t gpm2_save_load_table(uint32_t handle,const gpm2_save_load_in_t *in,gpm2_save_load_out_t *out){
 int32_t pos=0;uint32_t i;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->byte_64604e=0;
 out->types[pos]=1;out->lens[pos]=2;out->addrs[pos]=0;pos++;
 out->types[pos]=1;out->lens[pos]=2;out->addrs[pos]=0;pos++;
 out->helper4a7780_events=1;out->helper_after_index=1;
 out->types[pos]=2;out->lens[pos]=2;out->addrs[pos]=0;pos++;
 out->types[pos]=3;out->lens[pos]=in->len1;out->addrs[pos]=in->dynamic_destination;pos++;
 out->types[pos]=2;out->lens[pos]=2;out->addrs[pos]=0;pos++;
 out->types[pos]=3;out->lens[pos]=in->len2;out->addrs[pos]=0x6515b0;pos++;
 for(i=0;i<sizeof(race_save_load_reads)/sizeof(race_save_load_reads[0]);i++){out->types[pos]=0;out->lens[pos]=race_save_load_reads[i][0];out->addrs[pos]=race_save_load_reads[i][1];pos++;}
 (void)handle;out->read_events=pos;out->word_645d02=0;out->result=1;return 1;
}

int32_t gpm2_save_write_current(uint32_t handle,const gpm2_save_write_in_t *in,gpm2_save_write_out_t *out){
 uint32_t source;if(!in||!out)return -1;memset(out,0,sizeof(*out));source=0x6b4780+in->index_69c994*384+in->index_69c998*144;out->write_events=1;out->write_args[0]=handle;out->write_args[1]=source;out->write_args[2]=0x90;out->result=in->write_result!=-1;return out->result;
}

int32_t gpm2_save_diff_score(const gpm2_save_diff_in_t *in,gpm2_save_diff_out_t *out){
 int32_t score=0,i,count;if(!in||!out)return -1;memset(out,0,sizeof(*out));
 if(race_save_s16(in->new_record,0x2a)!=race_save_s16(in->old_record,0x2a))score+=25;
 else{count=race_save_s16(in->new_record,0x2a);for(i=0;i<count;i++)if(race_save_s16(in->new_record,0x1c+i*2)!=race_save_s16(in->old_record,0x1c+i*2))score++;}
 if(race_save_s16(in->new_record,0x16)!=race_save_s16(in->old_record,0x16))score+=race_save_s16(in->new_record,0x18)-race_save_s16(in->old_record,0x18);
 if(race_save_s16(in->new_record,0x18)!=race_save_s16(in->old_record,0x18))score+=race_save_s16(in->new_record,0x18)-race_save_s16(in->old_record,0x18);
 if(race_save_s16(in->new_record,0x2c)!=race_save_s16(in->old_record,0x2c))score+=5;
 for(i=0;i<4;i++)if(in->new_record[0x89+i]!=in->old_record[0x89+i])score+=10;
 if(race_save_s16(in->new_record,0x72)!=race_save_s16(in->old_record,0x72))score+=5;
 if(race_save_s16(in->new_record,0x76)!=race_save_s16(in->old_record,0x76))score+=5;
 out->score=score;out->result=score;return score;
}

int32_t gpm2_save_extension_gps(char *path,char *out_path,uint32_t out_size){
 char *p;uint32_t i;if(!path||!out_path||!out_size)return -1;p=strrchr(path,'\\');if(p){p++;for(i=0;i<8&&p[0]&&p[0]!='.';i++)p++;p[0]='.';p[1]='G';p[2]='P';p[3]='S';p[4]=0;}snprintf(out_path,out_size,"%s",path);return p?1:0;
}

int32_t gpm2_save_compress_write(const gpm2_save_compress_in_t *in,gpm2_save_compress_out_t *out){
 gpm2_race_sound_encode_in_t ei;gpm2_race_sound_codec_out_t enc;uint32_t chunk=0;int error=0;if(!in||!out)return -1;memset(out,0,sizeof(*out));out->open_events=2;
 if(in->input_handle==-1||in->output_handle==-1){out->close_events=2;out->result=0;return 0;}
 do{
  uint8_t tag='X';uint16_t len;int wi;
  out->read_events++;memset(&ei,0,sizeof(ei));memset(&enc,0,sizeof(enc));ei.raw=in->raw;gpm2_race_sound_encode(&ei,&enc);out->encode_events++;len=(uint16_t)(enc.output_len>50000?50000:enc.output_len);out->encoded_len=len;
  wi=out->write_events<8?out->write_events:7;out->write_lens[out->write_events]=1;out->write_heads[out->write_events][0]=tag;out->write_events++;if(in->write_results[wi]==-1||in->write_results[wi]==0){error=1;break;}
  wi=out->write_events<8?out->write_events:7;out->write_lens[out->write_events]=2;out->write_heads[out->write_events][0]=(uint8_t)len;out->write_heads[out->write_events][1]=(uint8_t)(len>>8);out->write_events++;if(in->write_results[wi]==-1||in->write_results[wi]==0){error=1;break;}
  wi=out->write_events<8?out->write_events:7;out->write_lens[out->write_events]=len;if(len)memcpy(out->write_heads[out->write_events],enc.output,len<4?len:4);out->write_events++;if(in->write_results[wi]==-1||in->write_results[wi]==0){error=1;break;}
  chunk++;
 }while(in->read_len==50000&&!error&&chunk<2);
 if(!error){int wi=out->write_events<8?out->write_events:7;(void)wi;out->write_lens[out->write_events]=1;out->write_heads[out->write_events][0]='Z';out->write_events++;}
 out->close_events=2;if(error){out->delete_events=1;out->result=0;return 0;}out->result=1;return 1;
}

int32_t gpm2_race_sound_decode(const gpm2_race_sound_decode_in_t *in,gpm2_race_sound_codec_out_t *out){
 uint8_t decoded[50000];uint32_t sp=0,pos=0,j;if(!in||!out||!in->compressed)return -1;memset(out,0,sizeof(*out));memset(decoded,0,sizeof(decoded));
 while(pos<50000){
  uint8_t c=in->compressed[sp];uint32_t count;
  if(c>0x7e){
   count=(uint32_t)((c-0x7f)&0xffff);
   for(j=0;j<count&&pos<50000;j++)decoded[pos++]=in->compressed[sp+1];
   sp+=2;
  }else{
   count=c;sp++;
   for(j=0;j<count&&pos<50000;j++)decoded[pos++]=in->compressed[sp++];
  }
  if(count==0)break;
 }
 if(pos<50000)return 0;memcpy(out->output,decoded,sizeof(out->output));out->output_len=pos;out->result=1;return 1;
}

int32_t gpm2_race_sound_encode(const gpm2_race_sound_encode_in_t *in,gpm2_race_sound_codec_out_t *out){
 uint8_t encoded[50100];uint32_t state=0,inpos=0,outpos=0,marker=0,runbyte=0,count=0;if(!in||!out||!in->raw)return -1;memset(out,0,sizeof(*out));memset(encoded,0,sizeof(encoded));
 while(inpos<50000){
  if(state==0){
   if(in->raw[inpos+1]==in->raw[inpos]){
    state=1;count=2;marker=outpos;runbyte=in->raw[inpos];encoded[outpos]=2;encoded[outpos+1]=(uint8_t)runbyte;outpos+=2;inpos+=2;
   }else{
    state=2;count=3;marker=outpos;encoded[outpos]=2;encoded[outpos+1]=in->raw[inpos];encoded[outpos+2]=in->raw[inpos+1];outpos+=3;inpos+=2;
   }
  }else if(state==2){
   if(encoded[outpos-1]==in->raw[inpos]){
    encoded[marker]--;inpos--;outpos--;state=0;
   }else{
    encoded[outpos++]=in->raw[inpos++];encoded[marker]++;count++;if(count==0x7f)state=0;
   }
  }else if(state==1){
   if(in->raw[inpos]==runbyte){
    encoded[marker]++;inpos++;count++;
    if(count==0x7f){encoded[marker]=(uint8_t)(encoded[marker]+0x7f);state=0;}
   }else{
    encoded[marker]=(uint8_t)(encoded[marker]+0x7f);state=0;
   }
  }
 }
 if(state==1)encoded[marker]=(uint8_t)(encoded[marker]+0x7f);
 outpos+=2;memcpy(out->output,encoded,sizeof(out->output));out->output_len=outpos;out->result=1;return 1;
}

int32_t gpm2_race_media_initialize(const gpm2_race_sound_media_in_t *in,gpm2_race_sound_media_out_t *out){if(!in||!out)return -1;memset(out,0,sizeof(*out));out->media539a80_events=1;out->media539a80_args[0]=0x61b238;out->media539a80_args[1]=0;out->media539a80_args[2]=0x5caf50;out->media539a80_args[3]=in->window_6e932c;out->media539a80_args[4]=0;out->media539a80_args[5]=0x10000;out->result=in->media_result;return in->media_result;}
int32_t gpm2_race_media_command3(uint32_t arg0,const gpm2_race_sound_media_in_t *in,gpm2_race_sound_media_out_t *out){if(!in||!out)return -1;memset(out,0,sizeof(*out));out->media539a86_events=1;out->media539a86_args[0]=arg0;out->media539a86_args[1]=3;out->result=in->media_result;return in->media_result;}
int32_t gpm2_race_sound_start(uint32_t arg0,uint32_t arg1,const gpm2_race_sound_media_in_t *in,gpm2_race_sound_media_out_t *out){
 uint32_t second=arg1;if(!in||!out)return -1;memset(out,0,sizeof(*out));if(!(in->mode_6b4754&2)){out->result=0;return 0;}second=in->device_61b23c?1:0;out->second_arg_after=second;out->media539a8c_events=1;out->media539a8c_args[0]=in->device_7191f4;out->media539a8c_args[1]=0x814;out->media539a8c_args[2]=2;out->media539a8c_args[3]=0;out->value_61b230_unknown=1;out->playback_61b258=1;out->helper4b81e0_events=1;out->helper4b81e0_args[0]=0x7193b0;out->helper4b3690_events=1;out->helper4b3690_args[0]=second;out->helper4b3690_args[1]=arg0;out->result=1;return 1;
}

int32_t gpm2_race_sound_load(int32_t sound_index,const char *sound_text,int32_t voice_index,const gpm2_race_sound_loader_in_t *in,gpm2_race_sound_loader_out_t *out){
 char first[256],part[256],destination[128];const char *next,*bang;uint8_t *base,flag;uint32_t rate,total,index,file_index;gpm2_race_sound_concat_in_t cin;gpm2_race_sound_concat_out_t cout;gpm2_race_speech_path_in_t pin;gpm2_race_speech_path_out_t pout;
 if(!sound_text||!in||!out||!in->buffer_5cb0e0||!in->mix_5f3190)return -1;
 memset(out,0,sizeof(*out));strcpy_s(first,sizeof(first),sound_text);strcpy_s(part,sizeof(part),sound_text);bang=strchr(part,'!');next=0;
 if(bang){*(char *)bang=0;next=bang+1;}
 pin.mode_7191f0=in->mode_7191f0;pin.destination_5cafe0=(uint8_t *)destination;gpm2_race_speech_path_compose(part,&pin,&pout);
 out->open_events=1;if(!in->files[0].image||in->files[0].open_result==-1)return 0;
 if(in->files[0].size<0x38||in->buffer_size<0x38)return -1;
 base=in->buffer_5cb0e0;memcpy(base,in->files[0].image,0x38);rate=race_sound_le32(base+0x2c);flag=0;
 if(rate<1||rate>0x27100){flag=1;rate=race_sound_le32(base+0x28);}total=race_sound_le32(base+4);
 if(rate<1||rate>0x27100){out->close_events=1;return 0;}
 if(in->files[0].size<(size_t)0x38+rate||in->buffer_size<(size_t)0x38+rate)return -1;
 memcpy(base+0x38,in->files[0].image+0x38,rate);out->close_events=1;
 file_index=1;
 while(next){
  bang=strchr(next,'!');if(!bang)break;
  strcpy_s(first,sizeof(first),next);{char *end=strchr(first,'!');if(end)*end=0;}
  next=bang+1;if(file_index>=8)return -1;
  gpm2_race_speech_path_compose(first,&pin,&pout);
  memset(&cin,0,sizeof(cin));cin.total_61b234=&total;cin.buffer_5cb0e0=base;cin.buffer_size=in->buffer_size;cin.flag_5cafd4=&flag;cin.file_image=in->files[file_index].image;cin.file_size=in->files[file_index].size;cin.open_result=in->files[file_index].open_result;
  out->concat_results[out->concat_calls]=gpm2_race_sound_concat_file(sound_index,first,voice_index,&cin,&cout);out->concat_rates[out->concat_calls]=cout.rate;out->concat_calls++;out->open_events+=cout.open_events;out->close_events+=cout.close_events;file_index++;
  if(out->concat_results[out->concat_calls-1]==0)return 0;
 }
 if(total<1||total>0x27100)return 0;
 if(in->mix_size<total||in->buffer_size<(size_t)0x38+total)return -1;
 for(index=0;index<total;index++)in->mix_5f3190[index]=(uint8_t)(((uint32_t)base[0x38+index]+in->mix_5f3190[index])>>1);
 if(file_index>=8)return -1;
 memset(&cin,0,sizeof(cin));cin.total_61b234=&total;cin.buffer_5cb0e0=base;cin.buffer_size=in->buffer_size;cin.flag_5cafd4=&flag;cin.file_image=in->files[file_index].image;cin.file_size=in->files[file_index].size;cin.open_result=in->files[file_index].open_result;
 out->concat_results[out->concat_calls]=gpm2_race_sound_concat_file(sound_index,"fade.wav",voice_index,&cin,&cout);out->concat_rates[out->concat_calls]=cout.rate;out->concat_calls++;out->open_events+=cout.open_events;out->close_events+=cout.close_events;
 out->final_total=total;out->duration_61b248=((total+total*4-0x118)*2)/0x2b11;for(index=0;index<total&&index<16;index++)out->mixed[index]=in->mix_5f3190[index];out->result=1;return 1;
}

static uint32_t race_sound_le32(const uint8_t *p){
 return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);
}
static void race_sound_write_le32(uint8_t *p,uint32_t value){
 p[0]=(uint8_t)value;p[1]=(uint8_t)(value>>8);p[2]=(uint8_t)(value>>16);p[3]=(uint8_t)(value>>24);
}

int32_t gpm2_race_sound_concat_file(int32_t sound_index,const char *path,int32_t voice_index,const gpm2_race_sound_concat_in_t *in,gpm2_race_sound_concat_out_t *out){
 uint8_t *header;uint32_t total,rate,copy;(void)sound_index;(void)path;(void)voice_index;
 if(!in||!out||!in->total_61b234||!in->buffer_5cb0e0||!in->flag_5cafd4||!in->file_image)return -1;
 memset(out,0,sizeof(*out));total=*in->total_61b234;out->initial_total=total;
 if(total<1||total>0x27100)return 0;
 out->open_events=1;if(in->open_result==-1)return 0;
 if(in->file_size<0x38||in->buffer_size<(size_t)total+0x38)return -1;
 header=in->buffer_5cb0e0+total;memcpy(header,in->file_image,0x38);out->header_read_events=1;
 rate=race_sound_le32(header+0x2c);if(rate<1||rate>0x27100)rate=race_sound_le32(header+0x28);out->rate=rate;
 if(rate<1||rate>0x27100){out->close_events=1;return 0;}
 if(in->file_size<(size_t)0x38+rate||in->buffer_size<(size_t)total+0x38+rate)return -1;
 if(!*in->flag_5cafd4){
  race_sound_write_le32(in->buffer_5cb0e0+4,race_sound_le32(in->buffer_5cb0e0+4)+rate);race_sound_write_le32(in->buffer_5cb0e0+0x2c,race_sound_le32(in->buffer_5cb0e0+0x2c)+rate);race_sound_write_le32(in->buffer_5cb0e0+0x34,race_sound_le32(in->buffer_5cb0e0+0x34)+rate);
 }else race_sound_write_le32(in->buffer_5cb0e0+0x28,race_sound_le32(in->buffer_5cb0e0+0x28)+rate);
 memcpy(header+0x38,in->file_image+0x38,rate);out->payload_read_events=1;out->close_events=1;*in->total_61b234=total+rate;
 copy=rate<16?rate:16;memcpy(out->payload,header+0x38,copy);out->final_total=*in->total_61b234;out->base_field04=race_sound_le32(in->buffer_5cb0e0+4);out->base_field28=race_sound_le32(in->buffer_5cb0e0+0x28);out->base_field2c=race_sound_le32(in->buffer_5cb0e0+0x2c);out->base_field34=race_sound_le32(in->buffer_5cb0e0+0x34);out->result=1;return 1;
}

int32_t gpm2_race_track_music_select(uint32_t index,const gpm2_race_track_music_in_t *in,gpm2_race_track_music_out_t *out){
 static const int32_t ids[11]={0x20,0x21,0x12,0x15,0x17,0x19,0x1a,0x1b,0x1c,0x1d,0x1e};uint32_t selector;if(!in||!out||!in->table_69f2a6)return -1;memset(out,0,sizeof(*out));selector=in->table_69f2a6[index*2372u];out->selector=(int32_t)selector;out->forward_events=1;out->sound_id=selector<=10?ids[selector]:0x11;out->second_arg=0;return 1;
}

int32_t gpm2_race_music_advance(const gpm2_race_music_advance_in_t *in,gpm2_race_music_advance_out_t *out){
 uint32_t cur;if(!in||!out)return -1;memset(out,0,sizeof(*out));if(in->field_61b23c)return 1;
 if(in->field_61b250==1)out->helper3690_events=1;
 else if(in->playback_61b258==1){
  if(in->strcmp_result){cur=in->current_5caf60;
   if(cur==0x24||cur==0x25){out->play_events=1;out->sound_id=0x23;}
   else if(cur>=0x12&&cur<=0x21){out->play_events=1;out->sound_id=0x22;}
   else if(cur==0x26)out->icon_events=1;
   else if(cur==1)out->close_events=1;
   else{out->play_events=1;out->sound_id=(int32_t)cur+1;}}}
 else out->close_events=1;
 if(in->last_61b25c==in->current_5caf60)out->speech_play_events=1;return 1;
}

int32_t gpm2_race_music_select(const gpm2_race_music_select_in_t *in,gpm2_race_music_select_out_t *out){
 static const int32_t ids[7]={9,12,13,16,11,10,15};int32_t roll,id;if(!in||!out||!in->rng||!in->playback_61b258)return -1;memset(out,0,sizeof(*out));roll=gpm2_msvc_rand(in->rng);out->rand_calls=1;*in->playback_61b258=((roll*20)/0x7fff)==0?1:0;out->playback_value=*in->playback_61b258;
 out->selector=(int32_t)in->selector_word_69eb24&7;id=out->selector<=6?ids[out->selector]:14;if(in->current_5caf60!=(uint32_t)id){out->forward_events=1;out->sound_id=id;out->second_arg=0;}out->sleep_events=1;return 1;
}

int32_t gpm2_race_wal_file_dispatch(const char *filename,uint32_t flags,const gpm2_race_wal_file_in_t *in,gpm2_race_wal_file_out_t *out){
 char local[128];int32_t handle;if(!filename||!in||!out)return -1;memset(out,0,sizeof(*out));
 if((in->mode_word_6b4754&1)==0){out->result=0;return 0;}
 out->direct_open_events=1;handle=in->direct_open_result;
 if(handle==-1){strcpy_s(local,sizeof(local),"c:\\gpm\\");strcat_s(local,sizeof(local),"wal\\");strcat_s(local,sizeof(local),filename);out->fallback_open_events=1;handle=in->fallback_open_result;if(handle==-1){out->result=0;return 0;}}
 else strcpy_s(local,sizeof(local),filename);
 out->close_events=1;out->forward_events=1;out->forward_flags=flags|2;strcpy_s(out->path,sizeof(out->path),local);out->result=1;return 1;
}

int32_t gpm2_race_speech_null_sound(gpm2_race_speech_null_out_t *out){
 if(!out)return -1;memset(out,0,sizeof(*out));out->forward_events=1;strcpy_s(out->filename,sizeof(out->filename),"null.wav");out->second_arg=0;return 1;
}

int32_t gpm2_race_speech_empty(gpm2_race_speech_empty_out_t *out){
 if(!out)return -1;memset(out,0,sizeof(*out));out->entered=1;return 1;
}

int32_t gpm2_race_speech_path_compose(const char *suffix,const gpm2_race_speech_path_in_t *in,gpm2_race_speech_path_out_t *out){
 char local[128];if(!suffix||!in||!out||!in->destination_5cafe0)return -1;memset(out,0,sizeof(*out));
 if(in->mode_7191f0==1){strcpy_s(local,sizeof(local),"spchexc\\");local[8]=0;}
 else{strcpy_s(local,sizeof(local),"c:\\gpm\\");local[3]=0;strcat_s(local,sizeof(local),"gpm2\\spchexc\\");out->append_events++;}
 strcat_s(local,sizeof(local),suffix);out->append_events++;strcpy_s((char *)in->destination_5cafe0,128,local);strcpy_s(out->path,sizeof(out->path),local);out->copy_events=2;return 1;
}

int32_t gpm2_race_speech_play(int32_t flags,uint32_t window,uint32_t text,const gpm2_race_speech_play_in_t *in,gpm2_race_speech_play_out_t *out){
 int32_t result;(void)flags;(void)text;if(!in||!out||!in->device_7191f4||!in->field_61b23c)return -1;memset(out,0,sizeof(*out));out->sleep_events=1;out->close_events=1;
 if(!*in->device_7191f4){out->open_events=1;out->open_args[0]=0;out->open_args[1]=0x803;out->open_args[2]=0x2200;result=in->open_result;if(result){out->result=result;return result;}*in->device_7191f4=in->opened_device;}
 out->sleep_events++;out->play_events=1;out->play_args[0]=*in->device_7191f4;out->play_args[1]=0x806;out->play_args[2]=1;out->play_args[3]=window;result=in->play_result;
 if(result){*in->field_61b23c=0;out->result=result;return result;}*in->field_61b23c=1;out->sleep_events++;out->device_value=*in->device_7191f4;out->field_value=1;out->result=0;return 0;
}

static int32_t race_speech_control_valid(const gpm2_race_speech_control_in_t *in,gpm2_race_speech_control_out_t *out){
 return in&&out&&in->device_7191f4&&in->flag_5caf64&&in->playback_61b258&&in->current_5caf60&&in->field_61b250&&in->field_61b23c&&in->text_7191f8;
}
static void race_speech_control_command(const gpm2_race_speech_control_in_t *in,gpm2_race_speech_control_out_t *out,uint32_t command,uint8_t flag){
 if(*in->device_7191f4){out->device_command_events=1;out->device_command_args[0]=*in->device_7191f4;out->device_command_args[1]=command;out->device_command_args[2]=2;out->device_command_args[3]=0;*in->flag_5caf64=flag;}
 out->device_value=*in->device_7191f4;out->flag_value=*in->flag_5caf64;
}
int32_t gpm2_race_speech_device_mode_set(const gpm2_race_speech_control_in_t *in,gpm2_race_speech_control_out_t *out){
 if(!race_speech_control_valid(in,out))return -1;memset(out,0,sizeof(*out));race_speech_control_command(in,out,0x809,1);return 1;
}
int32_t gpm2_race_speech_device_mode_clear(const gpm2_race_speech_control_in_t *in,gpm2_race_speech_control_out_t *out){
 if(!race_speech_control_valid(in,out))return -1;memset(out,0,sizeof(*out));race_speech_control_command(in,out,0x855,0);return 1;
}
int32_t gpm2_race_speech_restart(const gpm2_race_speech_control_in_t *in,gpm2_race_speech_control_out_t *out){
 if(!race_speech_control_valid(in,out))return -1;memset(out,0,sizeof(*out));*in->playback_61b258=0;*in->current_5caf60=0;
 if(in->mode_word_6b4754&1){out->helper3770_events=1;out->helper3770_args[0]=0;out->helper3770_args[1]=in->window_6e932c;out->helper3770_args[2]=(uint32_t)(uintptr_t)in->text_7191f8;}
 out->playback_value=0;out->current_value=0;return 1;
}
int32_t gpm2_race_speech_terminate(const gpm2_race_speech_control_in_t *in,gpm2_race_speech_control_out_t *out){
 if(!race_speech_control_valid(in,out))return -1;memset(out,0,sizeof(*out));*in->playback_61b258=0;*in->field_61b250=0;strcpy_s((char *)in->text_7191f8,128,"none");strcpy_s(out->text,sizeof(out->text),(const char *)in->text_7191f8);out->copy_events=1;
 out->reset_events=1;if(*in->device_7191f4){out->device_command_events=1;out->device_command_args[0]=*in->device_7191f4;out->device_command_args[1]=0x808;out->device_command_args[2]=2;out->device_command_args[3]=0;}*in->field_61b23c=0;out->sleep_events=1;out->playback_value=0;out->field_value=0;return 1;
}

static void race_speech_device_reset_impl(const gpm2_race_speech_device_in_t *in,gpm2_race_speech_device_out_t *out){
 if(*in->device_7191f4){out->device_command_events=1;out->device_command_args[0]=*in->device_7191f4;out->device_command_args[1]=0x808;out->device_command_args[2]=2;out->device_command_args[3]=0;}
 *in->field_61b23c=0;out->field_value=0;
}

int32_t gpm2_race_speech_device_reset(const gpm2_race_speech_device_in_t *in,gpm2_race_speech_device_out_t *out){
 if(!in||!out||!in->device_7191f4||!in->field_61b23c)return -1;memset(out,0,sizeof(*out));race_speech_device_reset_impl(in,out);out->device_value=*in->device_7191f4;return 1;
}

int32_t gpm2_race_speech_device_close(const gpm2_race_speech_device_in_t *in,gpm2_race_speech_device_out_t *out){
 if(!in||!out||!in->device_7191f4||!in->field_61b23c)return -1;memset(out,0,sizeof(*out));out->helper38f0_events=1;race_speech_device_reset_impl(in,out);
 if(*in->device_7191f4){out->device_command_events=1;out->device_command_args[0]=*in->device_7191f4;out->device_command_args[1]=0x804;out->device_command_args[2]=2;out->device_command_args[3]=0;*in->device_7191f4=0;}
 out->device_value=*in->device_7191f4;out->field_value=*in->field_61b23c;return 1;
}

int32_t gpm2_race_play_speech(int32_t sound_index,int32_t voice_index,const gpm2_race_play_speech_in_t *in,gpm2_race_play_speech_out_t *out){
 int32_t success;
 if(!in||!out||!in->current_5caf60||!in->playback_61b258||!in->sound_5caf70||!in->field_61b254||!in->field_7191ec||!in->text_7192c0||!in->text_7191f8||!in->field_5cb114||!in->header_5cb0e0)return -1;
 memset(out,0,sizeof(*out));out->entered=1;
 if((in->mode_word_6b4754&0x100)==0){*in->playback_61b258=0;out->playback_value=0;out->sleep_events=1;return 1;}
 if((uint32_t)sound_index==*in->current_5caf60&&*in->playback_61b258==0&&voice_index==-1){out->current_value=(int32_t)*in->current_5caf60;out->playback_value=*in->playback_61b258;return 1;}
 out->loader_events=1;out->loader_args[0]=sound_index;out->loader_args[1]=(int32_t)(uintptr_t)in->sound_5caf70;out->loader_args[2]=voice_index;success=(int8_t)in->loader_result==1;
 if(success){
  strcpy_s((char *)in->text_7192c0,128,(const char *)in->sound_5caf70);strcpy_s((char *)in->text_7191f8,128,(const char *)in->sound_5caf70);strcpy_s(out->text_7192c0,sizeof(out->text_7192c0),(const char *)in->text_7192c0);strcpy_s(out->text_7191f8,sizeof(out->text_7191f8),(const char *)in->text_7191f8);out->copy_events=2;
  *in->field_61b254=0;*in->field_7191ec=in->field_61b248;out->sendmessage_events=1;out->sendmessage_args[0]=in->window_6e932c;out->sendmessage_args[1]=0x47;out->sendmessage_args[2]=100;out->sendmessage_args[3]=0;
  *in->playback_61b258=0;out->helper38b0_events=1;*in->field_5cb114-=9;out->buffer_helper_events=1;
 }
 *in->current_5caf60=(uint32_t)sound_index;out->current_value=(int32_t)*in->current_5caf60;out->playback_value=*in->playback_61b258;out->field5cb114_value=*in->field_5cb114;out->sleep_events=1;return 1;
}

typedef int32_t (*gpm2_race_commentary_plain_sound_fn)(int32_t,int8_t,const gpm2_race_commentary_digit_sound_in_t *,gpm2_race_commentary_digit_sound_out_t *);
typedef int32_t (*gpm2_race_commentary_lane_sound_fn)(int32_t,int8_t,int32_t,const gpm2_race_commentary_digit_sound_in_t *,gpm2_race_commentary_digit_sound_out_t *);

static void race_commentary_dispatch_plain(gpm2_race_commentary_plain_sound_fn fn,int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *sound_in){
 gpm2_race_commentary_digit_sound_out_t scratch;fn(value,append,sound_in,&scratch);
}
static void race_commentary_dispatch_lane(gpm2_race_commentary_lane_sound_fn fn,int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *sound_in){
 gpm2_race_commentary_digit_sound_out_t scratch;fn(value,append,lane,sound_in,&scratch);
}
static uint32_t race_commentary_dispatch_cycle(uint32_t value,uint32_t limit,uint32_t reset,uint32_t *next){
 uint32_t current=value;value++;if(value>limit)value=reset;*next=value;return current;
}

int32_t gpm2_race_commentary_dispatch(uint32_t type,uint32_t flags,int32_t arg3,int32_t arg4,int32_t arg5,int32_t arg6,int32_t arg7,const gpm2_race_commentary_dispatch_in_t *in,gpm2_race_commentary_dispatch_out_t *out){
 gpm2_race_commentary_digit_sound_in_t sound_in;uint32_t variants[9];uint32_t v;int forward;uint32_t playback_state;
 (void)arg3;(void)arg6;(void)arg7;
 if(!in||!out||!in->sound_5caf70||!in->overflow_61b260)return -1;
 memset(out,0,sizeof(*out));memcpy(variants,&in->variant_719388,sizeof(variants));sound_in.sound_5caf70=in->sound_5caf70;sound_in.overflow_61b260=in->overflow_61b260;
 if(!(flags&1)&&in->dword_7191ec)return 0;
 out->entered=1;*in->overflow_61b260=0;
 switch(type){
 case 0x34:
  if(arg4<0)goto done;out->case_reached=1;v=race_commentary_dispatch_cycle(variants[0],5,1,&variants[0]);
  if(v==3)race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg5,0,&sound_in);
  else race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);
  race_commentary_dispatch_lane(gpm2_race_commentary_fpits_sound,v,1,0,&sound_in);break;
 case 0x35:
  if(arg4<0)goto done;out->case_reached=1;v=race_commentary_dispatch_cycle(variants[1],5,2,&variants[1]);
  if(v==4){race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg5,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_and_sound,arg4,1,&sound_in);}
  else if(v==5)race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg5,0,&sound_in);
  else race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);
  race_commentary_dispatch_plain(gpm2_race_commentary_ftens_sound,v,1,&sound_in);break;
 case 0x36:
  if(arg4<0)goto done;out->case_reached=1;v=race_commentary_dispatch_cycle(variants[2],5,1,&variants[2]);
  race_commentary_dispatch_plain(gpm2_race_commentary_fcheq_sound,v,0,&sound_in);break;
 case 0x37:
  if(arg4<0)goto done;out->case_reached=1;v=race_commentary_dispatch_cycle(variants[3],6,1,&variants[3]);
  if(v==1||v==4||v==5){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_fover_sound,v,1,0,&sound_in);}
  else race_commentary_dispatch_lane(gpm2_race_commentary_fover_sound,v,0,0,&sound_in);
  break;
 case 0x38:
  if(arg4<0)goto done;out->case_reached=1;v=race_commentary_dispatch_cycle(variants[4],12,7,&variants[4]);
  race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_fover_sound,v,1,0,&sound_in);break;
 case 0x39:
  if(arg4<0)goto done;out->case_reached=1;v=race_commentary_dispatch_cycle(variants[5],9,1,&variants[5]);
  if(v==4||v==5){race_commentary_dispatch_plain(gpm2_race_commentary_fspin_sound,v,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_fspin_sound,1,1,&sound_in);}
  else if(v==6||v==8){race_commentary_dispatch_plain(gpm2_race_commentary_fspin_sound,v,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_fspin_sound,3,1,&sound_in);}
  else{race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_fspin_sound,v,1,&sound_in);}
  break;
 case 0x3a:
  if(arg4<0)goto done;out->case_reached=1;v=race_commentary_dispatch_cycle(variants[6],7,1,&variants[6]);
  if(v==1||v==2){race_commentary_dispatch_plain(gpm2_race_commentary_fblow_sound,v,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_fspin_sound,1,1,&sound_in);}
  else if(v==3){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_fspin_sound,1,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_fblow_sound,v,1,&sound_in);}
  else if(v==4||v==5)race_commentary_dispatch_plain(gpm2_race_commentary_fblow_sound,v,0,&sound_in);
  else{race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_fblow_sound,v,1,&sound_in);}
  break;
 case 0x3b:
  if(arg4<0)goto done;out->case_reached=1;v=race_commentary_dispatch_cycle(variants[7],5,1,&variants[7]);
  if(v==1||v==4){race_commentary_dispatch_lane(gpm2_race_commentary_ftyre_sound,v,0,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_fspin_sound,1,1,&sound_in);}
  else if(v==2){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_fspin_sound,1,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_ftyre_sound,v,1,0,&sound_in);}
  else{race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_ftyre_sound,v,1,0,&sound_in);}
  break;
 case 0x3c:
  if(arg4<0||arg5<0)goto done;out->case_reached=1;v=race_commentary_dispatch_cycle(variants[8],9,1,&variants[8]);
  if(v==1){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_and_sound,arg5,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_ftwoc_sound,v,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_ftwoc_sound,2,1,&sound_in);}
  else if(v==3||v==4||v==6||v==7){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_and_sound,arg5,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_ftwoc_sound,v,1,&sound_in);}
  else if(v==8||v==9){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg5,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_ftwoc_sound,v,1,&sound_in);}
  else race_commentary_dispatch_plain(gpm2_race_commentary_ftwoc_sound,v,0,&sound_in);
  break;
 case 0x3d:
  if(arg4<0)goto done;out->case_reached=1;out->effective_arg3=arg3;
  if(arg3==2){race_commentary_dispatch_plain(gpm2_race_commentary_ord_sound,arg3,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_ord_sound,3,1,&sound_in);}
  else{race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_ord_sound,arg3,1,&sound_in);}
  break;
 case 0x3e:{
  static const uint8_t first_map[24]={0,6,6,1,6,6,6,6,6,6,6,6,2,6,6,6,3,6,4,6,6,6,6,5};
  static const uint8_t second_map[26]={0,5,1,1,1,1,1,2,5,5,5,5,5,5,5,5,5,5,5,5,3,5,5,5,5,4};
  int32_t adjusted=arg3;uint32_t selector=6;int32_t roll;
  if(arg4<0)goto done;out->case_reached=1;
  if(adjusted>=1&&adjusted<=24)selector=first_map[adjusted-1];
  if(selector!=6){
   if(!in->rng)return -1;roll=gpm2_msvc_rand(in->rng);out->rand_calls++;
   if(selector==0)adjusted=(roll*3)/0x7fff+1;
   else if(selector==1)adjusted=(roll*6)/0x7fff+5;
   else if(selector==2){if((roll*2)/0x7fff==0)adjusted=0x15;}
   else if(selector==3){if((roll*2)/0x7fff==0)adjusted=0x17;}
   else if(selector==4){if((roll*2)/0x7fff==0)adjusted=0x16;}
   else if(selector==5){if((roll*2)/0x7fff==0)adjusted++;}
  }
  out->effective_arg3=adjusted;
  if(adjusted>=3&&adjusted<=28)selector=second_map[adjusted-3];else selector=4;
  if(selector==0)race_commentary_dispatch_lane(gpm2_race_commentary_pit_sound,adjusted,0,0,&sound_in);
  else if(selector==1){race_commentary_dispatch_lane(gpm2_race_commentary_pit_sound,4,0,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_pit_sound,adjusted,1,0,&sound_in);}
  else if(selector==2){race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg5,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_pit_sound,adjusted,1,0,&sound_in);}
  else if(selector==3)goto done;
  else if(selector==4){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_pit_sound,adjusted,1,0,&sound_in);}
  break;}
 case 0x3f:{
  int32_t roll;int32_t adjusted=arg3;
  if(arg4<0)goto done;if(!in->rng)return -1;out->case_reached=1;roll=gpm2_msvc_rand(in->rng);out->rand_calls++;
  if((roll*2)/0x7fff==0)adjusted++;out->effective_arg3=adjusted;
  race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_false_sound,adjusted,1,&sound_in);break;}
 case 0x40:
  if(arg4<0)goto done;out->case_reached=1;out->effective_arg3=arg3;
  race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_stall_sound,1,1,&sound_in);break;
 case 0x47:{
  int32_t adjusted=arg3;
  out->case_reached=1;
  if(arg3==5){int32_t roll;if(!in->rng)return -1;roll=gpm2_msvc_rand(in->rng);out->rand_calls++;adjusted+=(roll*2)/0x7fff;}
  out->effective_arg3=adjusted;race_commentary_dispatch_plain(gpm2_race_commentary_weat_sound,adjusted,0,&sound_in);break;}
 case 0x4a:
  out->case_reached=1;out->effective_arg3=arg3;race_commentary_dispatch_plain(gpm2_race_commentary_intro_sound,arg3,0,&sound_in);break;
 case 0x48:
  if(arg4<0||arg5<0)goto done;out->case_reached=1;out->effective_arg3=arg3;
  if(arg3==1||arg3==3){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_form_sound,arg3,1,&sound_in);}
  else if(arg3==2){race_commentary_dispatch_plain(gpm2_race_commentary_form_sound,arg3,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_form_sound,3,1,&sound_in);}
  else if(arg3==4||arg3==5){race_commentary_dispatch_plain(gpm2_race_commentary_th_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg5,1,&sound_in);}
  else race_commentary_dispatch_plain(gpm2_race_commentary_form_sound,arg3,0,&sound_in);
  break;
 case 0x4b:
  out->case_reached=1;out->effective_arg3=arg3;
  if(arg3==2){race_commentary_dispatch_lane(gpm2_race_commentary_seas_sound,arg3,0,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_th_sound,arg4,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_seas_sound,arg3,1,2,&sound_in);}
  else race_commentary_dispatch_lane(gpm2_race_commentary_seas_sound,arg3,0,0,&sound_in);
  break;
 case 0x4c:
  out->case_reached=1;out->effective_arg3=arg3;
  if(arg3==1)goto done;
  if(arg3==2){race_commentary_dispatch_lane(gpm2_race_commentary_send_sound,arg3,0,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_th_sound,arg4,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_send_sound,arg3,1,2,&sound_in);}
  else if(arg3>=3&&arg3<=6)race_commentary_dispatch_lane(gpm2_race_commentary_send_sound,3,0,arg3-2,&sound_in);
  else race_commentary_dispatch_lane(gpm2_race_commentary_send_sound,arg3,0,0,&sound_in);
  break;
 case 0x4d:
  out->case_reached=1;out->effective_arg3=arg3;
  if(arg3==1){race_commentary_dispatch_lane(gpm2_race_commentary_race_sound,0,0,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_th_sound,arg4,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_race_sound,0,1,2,&sound_in);}
  else if(arg3==3){race_commentary_dispatch_lane(gpm2_race_commentary_race_sound,arg3,0,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_g_sound,arg4,1,&sound_in);}
  else if(arg3>=4&&arg3<=6){race_commentary_dispatch_lane(gpm2_race_commentary_race_sound,3,0,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_g_sound,arg4,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_race_sound,3,1,arg3-2,&sound_in);}
  else race_commentary_dispatch_lane(gpm2_race_commentary_race_sound,arg3,0,0,&sound_in);
  break;
 case 0x4e:{
  int32_t adjusted=arg3;
  out->case_reached=1;
  if(arg3==5){int32_t roll;if(!in->rng)return -1;roll=gpm2_msvc_rand(in->rng);out->rand_calls++;adjusted+=(roll*3)/0x7fff;}
  out->effective_arg3=adjusted;
  if(adjusted==1)race_commentary_dispatch_lane(gpm2_race_commentary_rend_sound,adjusted,0,2,&sound_in);
  else{
   race_commentary_dispatch_lane(gpm2_race_commentary_rend_sound,1,0,2,&sound_in);
   if(adjusted==2)race_commentary_dispatch_lane(gpm2_race_commentary_rend_sound,2,1,1,&sound_in);
   else if(adjusted==3)race_commentary_dispatch_lane(gpm2_race_commentary_rend_sound,2,1,2,&sound_in);
   else if(adjusted==4)race_commentary_dispatch_lane(gpm2_race_commentary_rend_sound,2,1,3,&sound_in);
   else if(adjusted==6||adjusted==7){race_commentary_dispatch_lane(gpm2_race_commentary_rend_sound,4,1,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_rend_sound,5,1,0,&sound_in);}
   else{race_commentary_dispatch_lane(gpm2_race_commentary_rend_sound,4,1,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_rend_sound,3,1,4,&sound_in);}
  }
  break;}
 case 0x44:
  if(arg4<0)goto done;out->case_reached=1;out->effective_arg3=arg3;
  if(arg3==1)race_commentary_dispatch_lane(gpm2_race_commentary_early_sound,arg3,0,0,&sound_in);
  else if(arg3==7||arg3==8){race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_early_sound,arg3,1,0,&sound_in);}
  else{race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_early_sound,arg3,1,0,&sound_in);}
  break;
 case 0x45:
  if(arg4<0)goto done;out->case_reached=1;out->effective_arg3=arg3;
  if(arg3==1||arg3==6||arg3==13)race_commentary_dispatch_lane(gpm2_race_commentary_midd_sound,arg3,0,0,&sound_in);
  else if(arg3==3){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_th_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_midd_sound,arg3,1,0,&sound_in);}
  else if(arg3==4){race_commentary_dispatch_lane(gpm2_race_commentary_midd_sound,arg3,0,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_th_sound,arg4,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_midd_sound,arg3,1,2,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_midd_sound,arg3,1,3,&sound_in);}
  else{race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_midd_sound,arg3,1,0,&sound_in);}
  break;
 case 0x43:{
  static const uint8_t map[17]={0,1,1,2,2,8,8,8,8,3,8,8,4,8,5,6,7};int32_t adjusted=arg3;uint32_t selector=5;
  if(arg4<0||arg5<0)goto done;out->case_reached=1;
  if(arg3==1){int32_t roll;if(!in->rng)return -1;roll=(gpm2_msvc_rand(in->rng)*15)/0x7fff;out->rand_calls++;
   if(roll<4)adjusted+=roll;else if(roll==4)adjusted=8;else if(roll<11){roll=(gpm2_msvc_rand(in->rng)*6)/0x7fff;out->rand_calls++;adjusted=roll+12;}else if(roll<13){roll=(gpm2_msvc_rand(in->rng)*2)/0x7fff;out->rand_calls++;adjusted=roll+19;}else adjusted=23;}
  else if(arg3==5){int32_t roll;if(!in->rng)return -1;roll=(gpm2_msvc_rand(in->rng)*3)/0x7fff;out->rand_calls++;adjusted+=roll;}
  out->effective_arg3=adjusted;
  if(adjusted>=3&&adjusted<=19)selector=map[adjusted-3];
  if(selector==0)race_commentary_dispatch_plain(gpm2_race_commentary_pass_sound,adjusted,0,&sound_in);
  else if(selector==1){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_and_sound,arg5,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_pass_sound,adjusted,1,&sound_in);}
  else if(selector==2){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg5,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_pass_sound,adjusted,1,&sound_in);}
  else if(selector==3){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_th_sound,arg6,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_pass_sound,adjusted,1,&sound_in);}
  else if(selector==4){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_th_sound,arg6,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_and_sound,arg5,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_pass_sound,adjusted,1,&sound_in);}
  else if(selector!=8){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_pass_sound,adjusted,1,&sound_in);}
  break;}
 case 0x42:{
  static const uint8_t map[20]={0,0,1,2,7,7,7,7,7,7,3,7,7,7,4,7,5,5,7,6};int32_t adjusted=arg3;uint32_t selector=7;
  if(arg4<0||arg5<0||arg6<0)goto done;out->case_reached=1;
  if((arg3==2||arg3==3)){int32_t roll;if(!in->rng)return -1;roll=(gpm2_msvc_rand(in->rng)*2)/0x7fff;out->rand_calls++;if(roll==0)adjusted=arg3==2?15:11;}
  out->effective_arg3=adjusted;if(adjusted>=1&&adjusted<=20)selector=map[adjusted-1];
  if(selector==0){race_commentary_dispatch_plain(gpm2_race_commentary_number_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_reti_sound,adjusted,1,0,&sound_in);}
  else if(selector==1){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg5,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_and_sound,arg6,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_reti_sound,adjusted,1,0,&sound_in);}
  else if(selector==3){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_fspin_sound,1,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg5,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_fspin_sound,1,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_reti_sound,adjusted,1,0,&sound_in);}
  else if(selector==5||selector==6){race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_reti_sound,adjusted,1,0,&sound_in);}
  else{race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_reti_sound,adjusted,1,0,&sound_in);}
  break;}
 case 0x49:{
  static const uint8_t first_map[17]={0,4,4,4,4,4,1,4,4,4,4,2,4,4,4,4,3};static const uint8_t map[22]={0,1,2,3,4,5,5,6,7,7,7,13,13,8,8,13,9,13,10,11,13,12};int32_t adjusted=arg3;uint32_t selector=13;
  if(arg4<0)goto done;out->case_reached=1;
  if(arg3>=3&&arg3<=19){uint32_t action=first_map[arg3-3];if(action!=4){int32_t roll;if(!in->rng)return -1;roll=gpm2_msvc_rand(in->rng);out->rand_calls++;if(action==0){adjusted+=(roll*5)/0x7fff;if(adjusted==7)adjusted=8;else if(adjusted==6)adjusted=4;}else adjusted+=(roll*2)/0x7fff;}}
  out->effective_arg3=adjusted;if(adjusted>=1&&adjusted<=22)selector=map[adjusted-1];
  if(selector==0)race_commentary_dispatch_lane(gpm2_race_commentary_qual_sound,adjusted,0,2,&sound_in);
  else if(selector==2||selector==4||selector==6){race_commentary_dispatch_lane(gpm2_race_commentary_qual_sound,adjusted,0,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,1,&sound_in);}
  else if(selector==9){race_commentary_dispatch_plain(gpm2_race_commentary_number_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_qual_sound,adjusted,1,0,&sound_in);}
  else if(selector==10){race_commentary_dispatch_lane(gpm2_race_commentary_qual_sound,adjusted,0,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_qual_sound,adjusted,1,2,&sound_in);}
  else if(selector==13)race_commentary_dispatch_lane(gpm2_race_commentary_qual_sound,adjusted,0,0,&sound_in);
  else{race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_qual_sound,adjusted,1,0,&sound_in);}
  break;}
 case 0x41:{
  static const uint8_t first_map[13]={0,4,4,4,4,4,1,4,4,2,4,4,3};static const uint8_t map[26]={0,0,0,1,1,2,3,4,5,6,12,12,7,12,8,12,12,9,12,12,12,10,12,12,12,11};int32_t adjusted=arg3;uint32_t selector=12;
  if(arg4<0)goto done;out->case_reached=1;
  if(arg3>=1&&arg3<=13){uint32_t action=first_map[arg3-1];if(action!=4){int32_t roll;if(!in->rng)return -1;roll=gpm2_msvc_rand(in->rng);out->rand_calls++;
   if(action==0){if((roll*2)/0x7fff==0)adjusted++;}
   else if(action==1)adjusted+=(roll*3)/0x7fff;
   else if(action==2){if((roll*2)/0x7fff==0)adjusted=35;}
   else{adjusted+=(roll*3)/0x7fff;if(adjusted==15)adjusted++;}}}
  out->effective_arg3=adjusted;if(adjusted>=10&&adjusted<=35)selector=map[adjusted-10];
  if(selector==2||selector==4)goto done;
  if(selector==0||selector==6||selector==11)race_commentary_dispatch_lane(gpm2_race_commentary_time_sound,adjusted,0,0,&sound_in);
  else if(selector==1||selector==3||selector==5||selector==10){race_commentary_dispatch_plain(gpm2_race_commentary_number_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_time_sound,adjusted,1,0,&sound_in);}
  else if(selector==7){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_number_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_time_sound,adjusted,1,0,&sound_in);}
  else if(selector==8){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_th_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_time_sound,adjusted,1,0,&sound_in);}
  else if(selector==9){race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_and_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_time_sound,adjusted,1,0,&sound_in);}
  else{race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_time_sound,adjusted,1,0,&sound_in);}
  break;}
 case 0x46:{
  static const uint8_t first46[17]={0,4,4,1,4,2,4,4,4,4,4,4,4,4,4,4,3};static const uint8_t map46[23]={0,12,1,12,2,12,3,12,4,5,6,12,7,8,8,8,8,8,12,12,9,10,11};int32_t adjusted=arg3;uint32_t selector=12;
  if(arg4<0)goto done;out->case_reached=1;
  if(arg3>=6&&arg3<=22&&first46[arg3-6]!=4){int32_t roll;if(!in->rng)return -1;roll=gpm2_msvc_rand(in->rng);out->rand_calls++;adjusted+=(first46[arg3-6]==0)?(roll*3)/0x7fff:(roll*2)/0x7fff;}
  out->effective_arg3=adjusted;if(adjusted>=1&&adjusted<=23)selector=map46[adjusted-1];
  if(selector==0){race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_endd_sound,adjusted,1,0,&sound_in);}
  else if(selector==1||selector==2){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_th_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_endd_sound,adjusted,1,0,&sound_in);}
  else if(selector==3){race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg5,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_endd_sound,adjusted,1,0,&sound_in);}
  else if(selector==4){race_commentary_dispatch_lane(gpm2_race_commentary_endd_sound,adjusted,0,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_cost_sound,arg4,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_endd_sound,adjusted,1,2,&sound_in);}
  else if(selector==5)race_commentary_dispatch_lane(gpm2_race_commentary_endd_sound,adjusted,0,0,&sound_in);
  else if(selector==6){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_endd_sound,adjusted,1,0,&sound_in);}
  else if(selector==7){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_cost_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_endd_sound,adjusted,1,0,&sound_in);}
  else if(selector==8||selector==10||selector==11){race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_number_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_endd_sound,adjusted,1,0,&sound_in);}
  else if(selector==9){race_commentary_dispatch_lane(gpm2_race_commentary_endd_sound,adjusted,0,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_endd_sound,adjusted,1,2,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_number_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_endd_sound,adjusted,1,3,&sound_in);}
  else{race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_endd_sound,adjusted,1,0,&sound_in);}
  break;}
 case 0x33:{
  static const uint8_t first33[32]={0,6,1,6,2,6,6,6,6,6,3,6,6,6,6,4,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,5};int32_t adjusted=arg3;uint32_t action=6;
  if(arg4<0)goto done;out->case_reached=1;
  if(arg3>=1&&arg3<=32)action=first33[arg3-1];
  if(action<=5){int32_t roll;if(!in->rng)return -1;roll=gpm2_msvc_rand(in->rng);out->rand_calls++;
   if(action==0||action==1){if((roll*2)/0x7fff==0)adjusted++;}
   else if(action==2){roll=(roll*4)/0x7fff;if(roll<3)adjusted+=roll;else adjusted=15;}
   else if(action==3){roll=(roll*9)/0x7fff;if(roll<4)adjusted+=roll;else if(roll<8)adjusted=roll+23;else adjusted=23;}
   else if(action==4)adjusted+=(roll*3)/0x7fff;
   else{roll=(roll*5)/0x7fff;if(roll<4)adjusted+=roll;else adjusted=39;}}
  out->effective_arg3=adjusted;
  switch(adjusted){
   case 1:
    race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_cost_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,2,&sound_in);break;
   case 2:case 17:case 18:case 36:case 40:case 41:
    race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,0,&sound_in);break;
   case 3:
    race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_th_sound,arg5,1,&sound_in);break;
   case 4:
    race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_th_sound,arg5,1,&sound_in);break;
   case 5:case 35:
    race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,0,&sound_in);break;
   case 6:
    race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg4,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted-1,1,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,0,&sound_in);break;
   case 7:case 33:case 34:case 37:case 39:
    race_commentary_dispatch_plain(gpm2_race_commentary_number_sound,arg7,0,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,0,&sound_in);break;
   case 9:case 10:case 30:
    race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_th_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,0,&sound_in);break;
   case 11:case 12:
    race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg5,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_and_sound,arg6,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,0,&sound_in);break;
   case 13:case 22:
    race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_number_sound,arg7,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,0,&sound_in);break;
   case 14:
    race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg5,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg6,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,0,&sound_in);break;
   case 15:
    race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg5,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_t_sound,arg6,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,14,1,0,&sound_in);break;
   case 16:
    race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,0,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_number_sound,arg6,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,2,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_cost_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,3,&sound_in);break;
   case 19:case 29:goto done;
   case 23:
    race_commentary_dispatch_plain(gpm2_race_commentary_digit_sound,arg4,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_and_sound,arg5,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,0,&sound_in);break;
   case 27:
    race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,0,0,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_number_sound,arg7+1,1,&sound_in);break;
   case 28:
    race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,0,0,&sound_in);break;
   case 32:
    race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,0,1,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_number_sound,arg7,1,&sound_in);race_commentary_dispatch_lane(gpm2_race_commentary_lap_sound,adjusted,1,2,&sound_in);race_commentary_dispatch_plain(gpm2_race_commentary_g_sound,arg5,1,&sound_in);break;
   default:break;}
  break;}
 default:
  if(type>=0x33&&type<=0x4e)out->case_reached=1;
  break;
 }
 out->terminal_reached=1;
 forward=in->word_67d9d6!=0||in->word_66d40a!=0||(type==0x49&&flags==1);
 if(!forward)goto done;
 if(in->byte_66dc37==1||in->byte_66dc37==3)goto done;
 if(in->network_mode_57b2ee&&!(flags&4)){
  if(!in->network_flag_57b2e6){out->network_forward_events=1;out->network_forward_args[0]=0x52;out->network_forward_args[1]=0;out->network_forward_args[2]=0xfe;out->network_forward_args[3]=0;out->network_forward_args[4]=1;out->network_forward_args[5]=0x1c;}
  else if(!(flags&2))goto done;
  else flags=0;
 }
 if(!(in->sound_flags_6b4754&0x100))goto done;
 playback_state=in->playback_state_5caf60;
 if(!*in->overflow_61b260){playback_state=0;out->playback_events=1;out->playback_args[0]=0x32;out->playback_args[1]=0;}
 out->playback_state_5caf60=playback_state;out->sleep_events=1;strcpy_s(out->sleep_label,sizeof(out->sleep_label),"do speech");
done:
 memcpy(out->variants,variants,sizeof(variants));out->overflow_61b260=*in->overflow_61b260;out->flags_after=flags;strcpy_s(out->sound_result,sizeof(out->sound_result),(const char *)in->sound_5caf70);return 1;
}

int32_t gpm2_race_commentary_number_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){
 if(!in||!out||!in->sound_5caf70)return -1;memset(out,0,sizeof(*out));
 sprintf_s(out->filename,sizeof(out->filename),"%d.wav!",value);out->itoa_events=1;out->strcat_events=1;out->strcpy_events=1;out->append_mode=append!=0;
 if(!out->append_mode){strcpy_s((char *)in->sound_5caf70,128,out->filename);out->strcpy_events++;}else{strcat_s((char *)in->sound_5caf70,128,out->filename);out->strcat_events++;}
 strcpy_s(out->sound_result,sizeof(out->sound_result),(const char *)in->sound_5caf70);return 1;
}

int32_t gpm2_race_commentary_lap_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){
 static const char letters[5]="abcd";char suffix[2];
 if(!in||!out||!in->sound_5caf70)return -1;memset(out,0,sizeof(*out));suffix[0]=0;suffix[1]=0;
 lane--;if(lane>=0&&lane<=3)suffix[0]=letters[lane];
 sprintf_s(out->filename,sizeof(out->filename),"lap%d%s.wav!",value,suffix);out->itoa_events=1;out->strcat_events=2;out->strcpy_events=1;out->append_mode=append!=0;
 if(!out->append_mode){strcpy_s((char *)in->sound_5caf70,128,out->filename);out->strcpy_events++;}else{strcat_s((char *)in->sound_5caf70,128,out->filename);out->strcat_events++;}
 strcpy_s(out->sound_result,sizeof(out->sound_result),(const char *)in->sound_5caf70);return 1;
}

int32_t gpm2_race_commentary_g_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){
 if(!in||!out||!in->sound_5caf70)return -1;memset(out,0,sizeof(*out));
 sprintf_s(out->filename,sizeof(out->filename),"g%d.wav!",value-1);out->itoa_events=1;out->strcat_events=2;out->strcpy_events=1;out->append_mode=append!=0;
 if(!out->append_mode){strcpy_s((char *)in->sound_5caf70,128,out->filename);out->strcpy_events++;}
 else{strcat_s((char *)in->sound_5caf70,128,out->filename);out->strcat_events++;}
 strcpy_s(out->sound_result,sizeof(out->sound_result),(const char *)in->sound_5caf70);return 1;
}

int32_t gpm2_race_commentary_cost_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){
 static const char *digits[15]={"0","1","2","3","4","5","6","7","8","9","10","11","12","13","14"};
 const char *middle="ceuro";
 if(!in||!out||!in->sound_5caf70)return -1;memset(out,0,sizeof(*out));
 if(value>=0&&value<=14)middle=digits[value];else if(value==20)middle="20";
 sprintf_s(out->filename,sizeof(out->filename),"c%s.wav!",middle);out->strcpy_events=1;out->strcat_events=2;out->append_mode=append!=0;
 if(!out->append_mode){strcpy_s((char *)in->sound_5caf70,128,out->filename);out->strcpy_events++;}
 else{strcat_s((char *)in->sound_5caf70,128,out->filename);out->strcat_events++;}
 strcpy_s(out->sound_result,sizeof(out->sound_result),(const char *)in->sound_5caf70);return 1;
}

int32_t gpm2_race_commentary_digit_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_number_sound("d",value,append,in,out);}
int32_t gpm2_race_commentary_and_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_number_sound("and",value,append,in,out);}
int32_t gpm2_race_commentary_t_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out){return race_commentary_number_sound("t",value,append,in,out);}

int32_t gpm2_race_command_processor(const gpm2_race_command_processor_in_t *in,gpm2_race_command_processor_out_t *out){
 static const char *one_team_format[11]={0,0,"flis\\spin%cpal.fli",0,"flis\\engb%cpal.fli","flis\\crsh%cpal.fli","flis\\tyre%cpal.fli","flis\\pits%cpal.fli","flis\\tens%cpal.fli","flis\\cheq%cpal.fli",0};
 static const uint32_t resource_ids[11]={0,0x241e,0x241f,0x241f,0x241f,0x241f,0x2420,0x2421,0x2422,0x2423,0x2424};
 static const int32_t commentary_types[11]={0,0x37,0x39,0x39,0x3a,0x3b,0x3c,0x34,0x35,0x36,0x38};
 const uint8_t *entry;uint32_t index;int32_t i,duplicate,command,arg1,arg2,first_driver_byte,second_driver_byte,type;
 if(!in||!out||!in->command_index_647488||!in->command_6510d0||!in->color_6dd4f8||!in->command_entries||!in->car_records||!in->team_records||!in->driver_records)return -1;
 memset(out,0,sizeof(*out));out->driver_name_order[0]=-1;out->driver_name_order[1]=-1;
 for(;;){
  index=*in->command_index_647488;
  if(index>=(uint32_t)in->command_entry_capacity)return -2;
  entry=in->command_entries+index*16;
  command=entry[0];arg1=(int32_t)race_record_read_u32(entry,4);arg2=(int32_t)race_record_read_u32(entry,8);
  *in->command_6510d0=(uint8_t)command;
  duplicate=0;
  for(i=0;i<(int32_t)index;i++){
   out->duplicate_scan_events++;
   if(memcmp(in->command_entries+(uint32_t)i*16,entry,12)==0)duplicate=1;
  }
  if(!duplicate)break;
  out->duplicate_skips++;index++;*in->command_index_647488=index;
  if(in->command_entry_count<=(int32_t)index)return 0;
 }
 if(in->command_entry_count<=(int32_t)index)return 0;
 out->command=command;out->command_args[0]=arg1;out->command_args[1]=arg2;
 out->second_team=arg2!=-1?(int32_t)race_record_read_s16(in->car_records,arg2*1542+0x24):-1;
 out->first_team=arg1!=-1?(int32_t)race_record_read_s16(in->car_records,arg1*1542+0x24):-1;
 if(command==3){command=1;*in->command_6510d0=1;out->command=1;}
 if(command<1||command>10)return 0;
 out->filename_events=1;
 if(out->first_team<0||((command==1||command==10)&&out->second_team<0))return -2;
 if(command==1||command==10){
  int32_t first_letter=(int32_t)in->team_records[out->first_team*3704+3]+0x41;
  int32_t second_letter=(int32_t)in->team_records[out->second_team*3704+3]+0x41;
  sprintf_s(out->filename,sizeof(out->filename),"flis\\%c%cpal.fli",first_letter,second_letter);
 } else {
  sprintf_s(out->filename,sizeof(out->filename),one_team_format[command],(int32_t)in->team_records[out->first_team*3704+3]+0x41);
 }
 out->strcmp_events=1;
 if(in->strcmp_result==0)return 0;
 out->fli_events=1;out->fli_args[0]=1;out->fli_args[1]=0x71c08c;out->fli_args[2]=10;out->fli_args[3]=0x9b;out->fli_args[4]=0x53;out->fli_args[5]=0;out->fli_args[6]=0x5181a0;
 if(in->fli_result==0)return 0;
 out->strcpy_events=1;
 out->loadstring_events=1;out->resource_id=resource_ids[command];
 if(command==6){race_command_resolve_driver(in,out,arg2);race_command_resolve_driver(in,out,arg1);}
 else if(command==1)race_command_resolve_driver(in,out,arg2);
 else race_command_resolve_driver(in,out,arg1);
 out->message_format_events=1;
 *in->color_6dd4f8=0x0b;out->color_writes=1;
 out->palette_fill_events=1;out->palette_fill_args[0]=0x9e;out->palette_fill_args[1]=0x15e;out->palette_fill_args[2]=0x13b;out->palette_fill_args[3]=0x10;out->palette_fill_args[4]=0xe;
 out->centered_text_events=1;out->centered_text_args[0]=0x140;out->centered_text_args[1]=0x160;out->centered_text_args[2]=0;
 out->bitblt_events=1;out->bitblt_args[0]=in->wing_dest_6dacd0;out->bitblt_args[1]=0x7d;out->bitblt_args[2]=0x15e;out->bitblt_args[3]=0x17f;out->bitblt_args[4]=0x14;out->bitblt_args[5]=in->wing_source_6f7380;out->bitblt_args[6]=0x7d;out->bitblt_args[7]=0x15e;
 type=commentary_types[command];out->commentary_events=1;out->commentary_args[0]=type;out->commentary_args[1]=1;out->commentary_args[2]=1;
 first_driver_byte=race_command_driver_byte(in,arg1);second_driver_byte=race_command_driver_byte(in,arg2);
 if(command==1)out->commentary_args[3]=second_driver_byte;
 else if(command==6){out->commentary_args[3]=first_driver_byte;out->commentary_args[4]=second_driver_byte;}
 else{
  out->commentary_args[3]=first_driver_byte;
  if(command==7||command==8)out->commentary_args[4]=(int32_t)in->team_records[out->first_team*3704];
 }
 out->commentary_args[5]=0;out->commentary_args[6]=0;
 (*in->command_index_647488)++;
 return 1;
}

int32_t gpm2_race_command_processor_wrapper(const gpm2_race_command_processor_wrapper_in_t *in,gpm2_race_command_processor_wrapper_out_t *out){
 if(!in||!out||!in->command_6510d0)return -1;memset(out,0,sizeof(*out));
 if(in->network_57b2ee!=0&&(in->callback_58abe0!=0x00481250u||in->gate_71be78==0))return 1;
 out->processor_events=1;out->processor_result=in->processor_result;
 if(in->processor_result==0){*in->command_6510d0=1;out->command_writes=1;out->cleanup_events=1;}
 return 1;
}

int32_t gpm2_race_command_weather_redraw(const gpm2_race_command_weather_redraw_in_t *in,gpm2_race_command_weather_redraw_out_t *out){
 static const int32_t weather_table[25]={0,0,1,1,1,0,0,1,1,1,3,3,2,2,2,3,3,2,2,2,3,3,2,2,2};
 gpm2_ui_line_strip_in_t strip_in;gpm2_ui_border_draw_in_t border_in;int32_t table_value;
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->close_events=1;out->close_arg=0;
 if(in->command_6510d0!=0x14)return 1;
 if(in->color_6dd4f8==0)return -1;
 if(in->target_weather_66d3b6<0||in->target_weather_66d3b6>4||in->current_weather_645fca<0||in->current_weather_645fca>4)return -2;
 out->weather_command=1;*in->color_6dd4f8=0x0b;out->color_writes++;
 sprintf_s(out->filename,sizeof(out->filename),"weat%d.pcx",(int32_t)in->target_weather_66d3b6+1);out->sprintf_events=1;
 out->window_region_update_events=1;out->window_region_update_args[0]=-1;out->window_region_update_args[1]=0x34;
 memset(&strip_in,0,sizeof(strip_in));strip_in.line_draw=in->line_draw;
 out->strip_result=gpm2_ui_horizontal_line_strip(0x9d,0x102,0x13d,0x112,0x19,&strip_in,&out->strip);
 if(out->strip_result<0)return -1;
 memset(&border_in,0,sizeof(border_in));border_in.line_draw=in->line_draw;
 out->border_result=gpm2_ui_border_draw(0x9d,0x102,0x13d,0x112,0x0b,0x0b,0,&border_in,&out->border);
 if(out->border_result<0)return -1;
 *in->color_6dd4f8=0x0b;out->color_writes++;
 table_value=weather_table[in->target_weather_66d3b6*5+in->current_weather_645fca];
 out->resource_id=table_value+0x26b6;out->loadstring_events=1;
 out->loadstring_args[0]=in->hinstance_6f7348;out->loadstring_args[1]=(uint32_t)out->resource_id;out->loadstring_args[2]=0x6dace0;out->loadstring_args[3]=0xff;
 out->text_render_events=1;out->text_render_args[0]=0x6dace0;out->text_render_args[1]=0xa0;out->text_render_args[2]=0x103;out->text_render_args[3]=0;
 return 1;
}

int32_t gpm2_race_mode_refresh(const gpm2_race_mode_refresh_in_t *in,gpm2_race_mode_refresh_out_t *out){
 int32_t i;if(!in||!out||!in->enabled_71b320)return -1;memset(out,0,sizeof(*out));
 if(*in->enabled_71b320){for(i=1;i<7;i++){
  if(out->loop_calls<6)out->loop_args[out->loop_calls]=i;out->loop_calls++;
  if(in->ui_records!=0){
   uint32_t handle=0;int32_t result=gpm2_ui_record_show_window(i,in->ui_records,in->ui_record_count,in->mode_6e8ef0,in->field_695f00,&handle);
   if(result<0)return -1;
   out->show_window_results[i-1]=result;out->show_window_handles[i-1]=handle;out->show_window_calls++;
  }
 }}
 out->final_calls=1;out->final_arg=in->value_71b324;return 1;
}

int32_t gpm2_race_mode1_forward(int32_t value,const gpm2_race_mode1_forward_in_t *in,gpm2_race_mode1_forward_out_t *out){
 if(!in||!out)return -1;memset(out,0,sizeof(*out));out->helper52c510_calls=1;out->helper52c510_args[0]=1;out->helper52c510_args[1]=value;return 1;
}

int32_t gpm2_race_command_cleanup(const gpm2_race_command_cleanup_in_t *in,gpm2_race_command_cleanup_out_t *out){
 if(!in||!out||!in->busy_71be94||!in->gate_57b2ee||!in->command_6510d0||!in->dword_5caf60)return -1;memset(out,0,sizeof(*out));
 if(*in->busy_71be94!=0)return 0;out->entered=1;*in->busy_71be94=1;
 if(*in->gate_57b2ee!=0)out->delay_calls=1;
 *in->busy_71be94=0;
 out->prep_calls[0]=1;out->prep_calls[1]=1;out->prep_calls[2]=1;out->prep_calls[3]=1;out->prep_calls[4]=1;
 if(*in->command_6510d0==0x14){out->command14_calls[0]=1;out->command14_calls[1]=1;}
 else if(*in->command_6510d0>=1&&*in->command_6510d0<=10){
  out->command_range_calls[0]=1;out->command_range_calls[1]=1;out->command_range_calls[2]=1;out->command_range_calls[3]=1;out->command_range_calls[4]=1;*in->dword_5caf60=0;out->dword_writes=1;out->command_range_calls[5]=1;out->command_range_calls[6]=1;
 }
 out->tail_calls[0]=1;out->tail_calls[1]=1;out->tail_calls[2]=1;return 1;
}

int32_t gpm2_race_zero_event_queue_handler(const gpm2_race_zero_event_queue_handler_in_t *in,
                                           gpm2_race_zero_event_queue_handler_out_t *out) {
    static const int32_t create_args[2][5] = {
        {0x71bfc8, 1, 0x517fd0, 1, 0},
        {0x71bfc8, 1, 0x518200, 1, 0}
    };
    int32_t count;
    uint32_t record_callback;
    uint32_t control_index;
    uint32_t entry_capacity;
    uint8_t command_code;
    int32_t result;

    if (out != 0) {
        int32_t i;
        int32_t j;
        memset(out, 0, sizeof(*out));
        out->busy_enter_result = -1;
        out->timer_stop_result = -1;
        out->group_update_result = -1;
        out->capture_result = -1;
        out->helper406770_arg = -1;
        out->helper40faa0_arg = -1;
        out->helper517340_result = -1;
        for (i = 0; i < 6; i++) {
            out->helper405b30_args[i] = -1;
        }
        for (i = 0; i < 2; i++) {
            out->control_type_write_indexes[i] = -1;
            for (j = 0; j < 5; j++) {
                out->helper406630_args[i][j] = -1;
            }
        }
        out->helper411d80_args[0] = -1;
        out->helper411d80_args[1] = -1;
    }
    if (in == 0 || out == 0 || in->flags_66e508 == 0) {
        return -1;
    }
    if ((*in->flags_66e508 & 8u) != 0u) {
        return 0;
    }
    if (in->command_queue_count == 0) {
        return -1;
    }
    count = gpm2_race_command_queue_count(in->command_queue_count);
    out->command_count_calls = 1;
    out->command_count = count;
    if (count == 0 || in->freeze_word_66d40a == 0) {
        return 0;
    }
    if (in->ui_records == 0 || in->ui_record_count < 1 || in->ui_state == 0) {
        return -1;
    }
    record_callback = race_event_queue_read_u32(in->ui_records, 0x20);
    if (in->ui_state->field_695f00 == record_callback ||
        in->ui_state->screen_callback == record_callback) {
        return 0;
    }

    if (in->busy_651108 == 0 || in->deferred_66d1a8 == 0 ||
        in->timer_stop == 0 || in->field_54df40 == 0 ||
        in->command_queue == 0 || in->command_queue_capacity < 1 ||
        in->command_code_6510d0 == 0 || in->field_647488 == 0 ||
        in->field_71508c == 0 || in->field_61b250 == 0 ||
        in->field_61b258 == 0) {
        return -1;
    }
    entry_capacity = GPM2_UI_CONTROL_TABLE_BYTES / 64u;
    if (in->ui_state->control_count == 0u || in->ui_state->control_count > entry_capacity ||
        in->control_count_after_first_create == 0u ||
        in->control_count_after_first_create > entry_capacity) {
        return -1;
    }

    out->main_entered = 1;
    result = gpm2_race_control_strip_busy_enter(in->busy_651108, in->deferred_66d1a8);
    out->busy_enter_calls = 1;
    out->busy_enter_result = result;
    if (result < 0) {
        return -1;
    }
    out->helper520e70_calls = 1;
    if (in->command_queue_broadcast != 0) {
        result = gpm2_race_command_queue_broadcast(in->command_queue_broadcast,
                                                   &out->command_queue_broadcast);
        out->command_queue_broadcast_result = result;
        if (result < 0) {
            return -1;
        }
    }
    result = gpm2_race_frame_timer_stop(in->timer_stop, &out->timer_stop);
    out->timer_stop_calls = 1;
    out->timer_stop_result = result;
    if (result < 0) {
        return -1;
    }

    *in->field_54df40 = 0;
    out->field54df40_writes = 1;
    result = gpm2_ui_record_group_update(in->ui_records, in->ui_record_count,
                                         in->ui_state, out->group_hidden_window_handles);
    out->group_update_calls = 1;
    out->group_update_result = result;
    if (result < 0) {
        return -1;
    }
    command_code = in->command_queue[0];
    *in->command_code_6510d0 = command_code;
    out->command_code = command_code;
    out->command_code_writes = 1;
    *in->field_647488 = 0;
    out->field647488_writes = 1;

    out->helper405b30_calls = 1;
    out->helper405b30_args[0] = 0x71bfc8;
    out->helper405b30_args[1] = 0;
    out->helper405b30_args[2] = 0;
    out->helper405b30_args[3] = 1;
    out->helper405b30_args[4] = 0x517fd0;
    out->helper405b30_args[5] = 0x518200;
    *in->field_71508c |= 0x20u;
    out->field71508c_or_writes = 1;

    control_index = in->ui_state->control_count - 1u;
    race_control_table_write_u32(in->ui_state->control_records,
                                 (int32_t)(control_index * 64u + 0x38u), 0x400du);
    out->control_type_write_indexes[0] = (int32_t)(control_index * 16u + 14u);
    out->control_type_write_values[0] = 0x400du;
    memcpy(out->helper406630_args[0], create_args[0], sizeof(create_args[0]));
    if (in->control_create_first != 0) {
        result = gpm2_ui_control_create_wrapper(0x71bfc8, 1, 0x517fd0, 1, 0,
                                                in->control_create_first,
                                                &out->control_create[0]);
        out->control_create_results[0] = result;
        if (result < 0) {
            return -1;
        }
    }

    control_index = in->control_count_after_first_create - 1u;
    race_control_table_write_u32(in->ui_state->control_records,
                                 (int32_t)(control_index * 64u + 0x38u), 0x4020u);
    out->control_type_write_indexes[1] = (int32_t)(control_index * 16u + 14u);
    out->control_type_write_values[1] = 0x4020u;
    memcpy(out->helper406630_args[1], create_args[1], sizeof(create_args[1]));
    if (in->control_create_second != 0) {
        result = gpm2_ui_control_create_wrapper(0x71bfc8, 1, 0x518200, 1, 0,
                                                in->control_create_second,
                                                &out->control_create[1]);
        out->control_create_results[1] = result;
        if (result < 0) {
            return -1;
        }
    }
    out->helper406630_calls = 2;

    result = gpm2_ui_record_capture(0, in->capture_value_6e932c,
                                    in->ui_records, in->ui_record_count,
                                    in->ui_state);
    out->capture_calls = 1;
    out->capture_result = result;
    if (result < 0) {
        return -1;
    }
    out->helper406770_calls = 1;
    out->helper406770_arg = 0;
    if (in->control_redraw_update != 0) {
        result = gpm2_ui_control_redraw_update(0, in->control_redraw_update,
                                               &out->control_redraw_update);
        out->control_redraw_update_result = result;
        if (result < 0) {
            return -1;
        }
    }

    if (command_code != 0x14u) {
        out->command_body_entered = 1;
        out->helper4b38b0_calls = 1;
        if (in->media_close != 0) {
            result = gpm2_media_device_close(in->media_close, &out->media_close);
            out->media_close_result = result;
            if (result < 0) {
                return -1;
            }
        }
        *in->field_61b250 = 0;
        *in->field_61b258 = 0;
        out->field61b250_writes = 1;
        out->field61b258_writes = 1;
        out->helper40faa0_calls = 1;
        out->helper40faa0_arg = 1;
        result = gpm2_ui_715a28_update(1, &out->ui_715a28_update);
        out->ui_715a28_update_result = result;
        if (result < 0) {
            return -1;
        }
        out->helper411d80_calls = 1;
        out->helper411d80_args[0] = 0x71bfcc;
        out->helper411d80_args[1] = 0x20;
        if (in->window_region_update != 0) {
            result = gpm2_ui_window_region_update(0x71bfcc, 0x20,
                                                  in->window_region_update,
                                                  &out->window_region_update);
            out->window_region_update_result = result;
            if (result < 0) {
                return -1;
            }
        }
        out->helper517340_calls = 1;
        out->helper517340_result = in->helper517340_result;
        if (in->helper517340_result == 0) {
            out->helper518200_calls = 1;
            if (in->command_cleanup != 0) {
                out->command_cleanup_result = gpm2_race_command_cleanup(in->command_cleanup,
                                                                         &out->command_cleanup);
                if (out->command_cleanup_result < 0) return -1;
            }
        }
    }
    return 1;
}

int32_t gpm2_race_player_message_notice(int32_t value,
                                        const gpm2_race_player_message_notice_in_t *in,
                                        gpm2_race_player_message_notice_out_t *out) {
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (in == 0 || out == 0) {
        return -1;
    }
    if (in->network_mode == 0) {
        return 0;
    }
    out->send_calls = 1;
    out->lead = 0x1d;
    out->arg2 = 0;
    out->message_id = 0xfb;
    out->arg4 = 0;
    out->payload_size = 8;
    out->payload[0] = 5;
    out->payload[1] = value;
    return 1;
}


int32_t gpm2_race_player_slot_flag(int32_t player_index,
                                   int32_t slot_index,
                                   const gpm2_race_player_slot_flag_in_t *in,
                                   gpm2_race_player_slot_flag_out_t *out) {
    int32_t mapped;
    int32_t car_index;
    int16_t state;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
        out->network_byte_result = -1;
        out->checked_car_index = -1;
        out->checked_car_state = -1;
    }
    if (in == 0 || out == 0) {
        return -1;
    }
    out->dead_index = player_index * 3 + slot_index;
    out->helper_50bb50_calls = 1;
    out->helper_50bb50_args[0] = player_index;
    out->helper_50bb50_args[1] = slot_index;
    mapped = in->helper_50bb50_result;

    if (in->network_mode != 0 && in->network_secondary != 0) {
        if (slot_index < 0 || in->network_slot_bytes == 0 ||
            slot_index >= in->network_slot_byte_count) {
            return -1;
        }
        out->network_byte_result = in->network_slot_bytes[slot_index];
        return out->network_byte_result;
    }
    if (in->field_67db2b == 0 && in->session_kind == 5) {
        return 1;
    }
    if (in->session_kind < 5 && mapped != slot_index) {
        car_index = player_index * 3 + mapped;
        if (car_index < 0 || in->cars == 0 || car_index >= in->car_count) {
            return -1;
        }
        state = race_record_read_s16(in->cars + (size_t)car_index * GPM2_RACE_CAR_RECORD_SIZE, 6);
        out->checked_car_index = car_index;
        out->checked_car_state = state;
        if (state == 0x8d) {
            return 1;
        }
    }
    return 0;
}


int32_t gpm2_race_player_message(int32_t player_index,
                                 int32_t arg2,
                                 int32_t arg3,
                                 const gpm2_race_player_message_in_t *in,
                                 gpm2_race_player_message_out_t *out) {
    int32_t slot;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (in == 0 || out == 0) {
        return -1;
    }

    out->payload[0] = 2;
    out->payload[1] = in->field_67db2b;
    out->payload[2] = in->session_kind;
    out->payload[6] = arg2;
    out->payload[7] = arg3;
    out->payload[8] = in->flags_66e508;
    out->payload[9] = (int32_t)in->field_718758_initial;

    if (in->network_mode != 0) {
        out->helper_531520_calls = 1;
        out->helper_531520_arg = player_index;
        for (slot = 0; slot < 3; slot++) {
            gpm2_race_player_slot_flag_in_t nested_in;
            gpm2_race_player_slot_flag_out_t nested_out;
            int32_t result;
            memset(&nested_in, 0, sizeof(nested_in));
            nested_in.network_mode = in->network_mode;
            nested_in.network_secondary = in->network_secondary;
            nested_in.network_slot_bytes = in->network_slot_bytes;
            nested_in.network_slot_byte_count = in->network_slot_byte_count;
            nested_in.field_67db2b = in->field_67db2b;
            nested_in.session_kind = in->session_kind;
            nested_in.helper_50bb50_result = in->helper_50bb50_results[slot];
            nested_in.cars = in->cars;
            nested_in.car_count = in->car_count;
            result = gpm2_race_player_slot_flag(player_index, slot, &nested_in, &nested_out);
            if (result < 0) {
                return -1;
            }
            out->slot_flag_slots[slot] = slot;
            out->slot_flag_results[slot] = result;
            out->payload[3 + slot] = result;
            out->helper50bb50_calls += nested_out.helper_50bb50_calls;
        }
        out->slot_flag_calls = 3;
        for (slot = 0; slot < 3; slot++) {
            int32_t car_index = player_index * 3 + slot;
            const uint8_t *car;
            if (car_index < 0 || in->cars == 0 || car_index >= in->car_count) {
                return -1;
            }
            car = in->cars + (size_t)car_index * GPM2_RACE_CAR_RECORD_SIZE;
            out->car_states[slot] = race_record_read_s16(car, 6);
            out->payload[10 + slot] = out->car_states[slot];
        }
        for (slot = 0; slot < 3; slot++) {
            int32_t car_index = player_index * 3 + slot;
            const uint8_t *car = in->cars + (size_t)car_index * GPM2_RACE_CAR_RECORD_SIZE;
            out->car_bytes[slot] = car[0x21];
            out->payload[13 + slot] = out->car_bytes[slot];
        }
        if (!(in->field_718758_before_send == 0 && in->field_71be78 != 0)) {
            out->send_calls = 1;
            out->lead = 0x1d;
            out->arg2 = 0;
            out->message_id = player_index;
            out->arg4 = 0;
            out->payload_size = 0x40;
        }
    }
    return 1;
}


int32_t gpm2_race_positive_queue_branch(const gpm2_race_positive_queue_branch_in_t *in,
                                        gpm2_race_positive_queue_branch_out_t *out) {
    uint8_t seen[4] = { 0, 0, 0, 0 };
    int32_t result;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
        out->queued_car_index = -1;
        out->player_index = -1;
        out->seen_write_index = -1;
    }
    if (in == 0 || out == 0 || in->count_byte == 0) {
        return -1;
    }
    out->initial_count = gpm2_race_car_index_queue_count(in->count_byte);
    if (out->initial_count < 1) {
        return 1;
    }
    if (in->freeze_word == 0 && in->field_67d9d6 == 0) {
        return 1;
    }
    out->branch_entered = 1;
    if (in->timer_stop == 0) {
        return -1;
    }
    out->timer_stop_calls = 1;
    result = gpm2_race_frame_timer_stop(in->timer_stop, &out->timer_stop);
    out->timer_stop_result = result;
    if (result < 0) {
        return -1;
    }

    if (in->network_mode != 0) {
        out->network_branch = 1;
        out->second_count = gpm2_race_car_index_queue_count(in->count_byte);
        if (out->second_count > 0) {
            const uint8_t *car;
            int32_t player;
            int32_t car_index;
            if (in->queue == 0 || in->queue_capacity < 1 || in->cars == 0) {
                return -1;
            }
            car_index = in->queue[0];
            player = 0;
            if (car_index < 0 || car_index >= in->car_count || car_index >= 4) {
                return -1;
            }
            car = in->cars + (size_t)car_index * GPM2_RACE_CAR_RECORD_SIZE;
            player = race_record_read_s16(car, 0x24);
            if (player < 0 || player >= 4) {
                return -1;
            }
            out->queued_car_index = car_index;
            out->player_index = player;
            if (seen[player] != 0) {
                out->duplicate_seen = 1;
                return 1;
            }
            if (in->notice == 0 || in->message == 0) {
                return -1;
            }
            out->notice_calls = 1;
            result = gpm2_race_player_message_notice(player, in->notice, &out->notice);
            out->notice_result = result;
            if (result < 0) {
                return -1;
            }
            out->message_calls = 1;
            result = gpm2_race_player_message(player, car[0x26], 1, in->message, &out->message);
            out->message_result = result;
            if (result < 0) {
                return -1;
            }
            seen[car_index] = 1;
            out->seen_write_index = car_index;
            return 1;
        }
    }

    if (in->queue == 0 || in->cars == 0) {
        return -1;
    }
    {
        gpm2_race_queue_first_process_in_t process_in;
        memset(&process_in, 0, sizeof(process_in));
        process_in.queue = in->queue;
        process_in.queue_capacity = in->queue_capacity;
        process_in.count_byte = in->count_byte;
        process_in.cars = in->cars;
        process_in.car_count = in->car_count;
        out->queue_process_calls = 1;
        result = gpm2_race_car_index_queue_process_first(&process_in, &out->queue_process);
        out->queue_process_result = result;
        if (result < 0) {
            return -1;
        }
    }
    return 1;
}

typedef struct{uint32_t va;uint32_t target;}gpm2_import_thunk_entry_t;
static const gpm2_import_thunk_entry_t gpm2_import_thunks[]={{0x539888u,0x7208ccu},{0x53988eu,0x7208c8u},{0x539894u,0x7208c4u},{0x5398e8u,0x72088cu},{0x539a14u,0x720854u},{0x539a1au,0x720850u},{0x539a20u,0x72084cu},{0x539a26u,0x720848u},{0x539a2cu,0x720844u},{0x539a32u,0x720840u},{0x539a38u,0x72083cu},{0x539a3eu,0x720838u},{0x539a44u,0x720834u},{0x539a4au,0x720830u},{0x539a50u,0x72082cu},{0x539a5cu,0x720824u},{0x539a62u,0x720820u},{0x539a80u,0x720900u},{0x539a86u,0x720904u},{0x539a8cu,0x720908u},{0x539a92u,0x72090cu},{0x539a98u,0x720910u},{0x539b3au,0x72091cu},{0x539b40u,0x720918u},{0x539b46u,0x720924u},{0x539b4cu,0x720928u},{0x539b52u,0x72093cu},{0x539b58u,0x72092cu},{0x539b5eu,0x720930u},{0x539b64u,0x720934u},{0x539b6au,0x720938u},{0x539b70u,0x720770u},{0x539b76u,0x720778u},{0x539b7cu,0x720774u},{0x539b82u,0x720628u},{0x539b88u,0x720750u},{0x539b8eu,0x720754u},{0x539b94u,0x72073cu},{0x539b9au,0x720740u},{0x539ba0u,0x720760u},{0x539ba6u,0x720764u},{0x539bacu,0x720768u},{0x539bb2u,0x720758u},{0x539bb8u,0x720744u},{0x539bbeu,0x72075cu},{0x539bc4u,0x7206d0u},{0x539bcau,0x72074cu},{0x539bd0u,0x720738u},{0x539bd6u,0x720734u},{0x539bdcu,0x720730u},{0x539be2u,0x72072cu},{0x539be8u,0x72062cu},{0x539beeu,0x720728u},{0x539bf4u,0x720720u},{0x539bfau,0x72071cu},{0x539c00u,0x72070cu},{0x539c06u,0x720708u},{0x539c0cu,0x720704u},{0x539c12u,0x720700u},{0x539c18u,0x7206fcu},{0x539c1eu,0x7206f8u},{0x539c24u,0x7206f4u},{0x539c2au,0x7206f0u},{0x539c30u,0x7206ecu},{0x539c36u,0x7206e8u},{0x539c3cu,0x7206e4u},{0x539c42u,0x7206e0u},{0x539c48u,0x7206dcu},{0x539c4eu,0x7206d8u},{0x539c54u,0x7206d4u},{0x539c5au,0x720630u},{0x539c60u,0x7206ccu},{0x539c66u,0x7206c8u},{0x539c6cu,0x7206c4u},{0x539c72u,0x7206c0u},{0x539c78u,0x7206bcu},{0x539c7eu,0x7206b8u},{0x539c90u,0x7206acu},{0x539cc6u,0x7206a8u},{0x539cccu,0x7206a4u},{0x539cd2u,0x720688u},{0x539cd8u,0x720684u},{0x539cdeu,0x720680u},{0x539ce4u,0x72067cu},{0x539ceau,0x720678u},{0x539cf0u,0x720674u},{0x539cf6u,0x720670u},{0x539cfcu,0x72066cu},{0x539d02u,0x720668u},{0x539e6eu,0x720664u},{0x539e74u,0x720660u},{0x539e92u,0x72064cu},{0x539f70u,0x720638u},{0x53a048u,0x720514u},{0x53a04eu,0x720510u},{0x53daf0u,0x7205b0u},{0x53daf6u,0x7205b4u},{0x53dafcu,0x7205b8u},{0x53db02u,0x7205bcu},{0x53db08u,0x7205c0u},{0x53db0eu,0x720718u},{0x53db14u,0x720714u},{0x53db1au,0x720710u},{0x53db20u,0x7206a0u},{0x53db26u,0x72069cu},{0x53db2cu,0x720698u},{0x53db32u,0x720694u},{0x53db38u,0x720690u},{0x53db3eu,0x72068cu},{0x53db44u,0x720724u}};

static uint32_t network_read_u32(const uint8_t *bytes);
static void network_write_u32(uint8_t *bytes, uint32_t value);
static void network_self_send_event(gpm2_network_self_message_out_t *out, int32_t type,
                                    uint32_t target, uint32_t var1, uint32_t var2);
static int32_t gpm2_network_payload_select(uint32_t type, const gpm2_network_send_in_t *in,
                                           uint8_t *scalar, uint8_t **payload,
                                           int32_t *size);
static int32_t network_state_write(gpm2_network_state_flag_out_t *out,
                                   uint32_t table_counter, uint32_t flag);
static int32_t network_system_message_send(uint32_t type,
                                           const gpm2_network_system_message_in_t *in,
                                           gpm2_network_system_message_out_t *out);
static int32_t small_state_forwarder_result(gpm2_small_state_forwarders_out_t *out);
static int32_t wave204_noop_result(gpm2_compiled_out_noop_out_t *out);
static int32_t ui_small_wrapper_begin(gpm2_ui_small_wrappers_out_t *out);
static int32_t ui_three_arg_wrapper(uint32_t a, uint32_t b, uint32_t c, int32_t which,
                                    gpm2_ui_small_wrappers_out_t *out);
static int32_t lookup_wrapper_begin(gpm2_lookup_wrapper_out_t *out);
static int32_t lookup_signed_word(uint32_t index, const gpm2_lookup_wrapper_in_t *in,
                                  gpm2_lookup_wrapper_out_t *out);
static int32_t helper443f50_constant(uint32_t value, gpm2_lookup_wrapper_out_t *out);
static int32_t more_small_begin(gpm2_more_small_wrappers_out_t *out);
static int32_t helper4508f0_constant(uint32_t a, uint32_t b, gpm2_more_small_wrappers_out_t *out);
static int32_t stateful_small_begin(gpm2_stateful_small_wrappers_out_t *out);
static int32_t media_wrapper_begin(gpm2_media_wrapper_out_t *out);
static int32_t sound_flags3(uint32_t sound, gpm2_media_wrapper_out_t *out);
static int32_t network_mode_misc_begin(const gpm2_network_mode_misc_in_t *in,
                                       gpm2_network_mode_misc_out_t *out);
static int32_t network_mode_orchestrator_begin(const gpm2_network_mode_orchestrator_in_t *in,
                                               gpm2_network_mode_orchestrator_out_t *out);
static int32_t race_small_begin(const gpm2_race_small_helpers_in_t *in,
                                gpm2_race_small_helpers_out_t *out);
static int32_t race_cleanup_chain(const gpm2_race_small_helpers_in_t *in,
                                  gpm2_race_small_helpers_out_t *out,
                                  int32_t extra);
static int32_t race_screen_begin(const gpm2_race_screen_helpers_in_t *in,
                                 gpm2_race_screen_helpers_out_t *out);
static int32_t race_control_begin(const gpm2_race_control_helpers_in_t *in,
                                  gpm2_race_control_helpers_out_t *out);
static int32_t race_orchestration_begin(const gpm2_race_screen_orchestration_in_t *in,
                                        gpm2_race_screen_orchestration_out_t *out);
static int32_t race_screen_open_common(const gpm2_race_screen_orchestration_in_t *in,
                                       gpm2_race_screen_orchestration_out_t *out,
                                       uint32_t resource, uint32_t width, uint32_t height,
                                       uint32_t proc_a, uint32_t proc_b);
static int32_t race_table_begin(const gpm2_race_table_helpers_in_t *in,
                                gpm2_race_table_helpers_out_t *out);
static int32_t race_small_state_begin(const gpm2_race_small_state_in_t *in,
                                gpm2_race_small_state_out_t *out);
static int32_t race_utility_begin(const gpm2_race_utility_in_t *in,
                                  gpm2_race_utility_out_t *out);
static int32_t race_forwarding_begin(const gpm2_race_forwarding_in_t *in,
                                     gpm2_race_forwarding_out_t *out);
static int32_t media_utility_begin(const gpm2_media_utility_in_t *in,
                                   gpm2_media_utility_out_t *out);
static int32_t stream_scan_begin(const gpm2_stream_scan_in_t *in,
                                 gpm2_stream_scan_out_t *out);
static int32_t dplay_begin(const gpm2_directplay_wrapper_in_t *in,
                           gpm2_directplay_wrapper_out_t *out);
static int32_t dplay_method(const gpm2_directplay_wrapper_in_t *in,
                            gpm2_directplay_wrapper_out_t *out, uint32_t offset);
static int32_t network_small2_begin(const gpm2_network_small2_in_t *in,
                                    gpm2_network_small2_out_t *out);
static int32_t runtime_small_begin(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out);
static int32_t gpm2_ui_render_number_impl(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out,int32_t variant);
static void gpm2_ui_forward5(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out);

int32_t gpm2_network_player_slots_reset(const gpm2_network_player_slots_reset_in_t *in,
                                        gpm2_network_player_slots_reset_out_t *out) {
    int32_t index;
    if (in == 0 || out == 0 || in->slots_55dbe4 == 0 || in->slot_count != 7) return -1;
    memset(out, 0, sizeof(*out));
    for (index = 0; index < 7; index++) {
        in->slots_55dbe4[index] = 0xffffffffu;
        out->writes++;
    }
    return 1;
}

int32_t gpm2_network_diagnostic_log(const gpm2_network_diagnostic_log_in_t *in,
                                    gpm2_network_diagnostic_log_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    out->calls = 1;
    return 1;
}

int32_t gpm2_network_directplay_send(uint32_t arg1, uint32_t arg2, uint32_t arg3,
                                     const uint8_t *payload, uint32_t arg5,
                                     const gpm2_network_directplay_send_in_t *in,
                                     gpm2_network_directplay_send_out_t *out) {
    int32_t status = (int32_t)0x80004005u;
    int32_t attempts = 10;
    gpm2_network_diagnostic_log_in_t diagnostic_in;
    gpm2_network_diagnostic_log_out_t diagnostic_out;
    if (in == 0 || out == 0 || payload == 0) return -1;
    memset(out, 0, sizeof(*out));
    memset(&diagnostic_in, 0, sizeof(diagnostic_in));
    if (payload[0] == 3) {
        diagnostic_in.message = "Sending '3'";
        if (gpm2_network_diagnostic_log(&diagnostic_in, &diagnostic_out) == 1) out->diagnostic_calls++;
        status++;
    }
    out->status_initial = status;
    while (in->dplay_71eaa4 != 0 && status < 0 && attempts != 0) {
        int32_t call_index = out->send_calls;
        uint32_t *args = out->send_args[call_index];
        args[0] = in->dplay_71eaa4;
        args[1] = arg1;
        args[2] = arg2;
        args[3] = arg3;
        args[4] = (uint32_t)(uintptr_t)payload;
        args[5] = arg5;
        out->send_calls++;
        status = call_index < in->send_result_count ? in->send_results[call_index] : 0;
        attempts--;
        if (status < 0) {
            diagnostic_in.message = "Send failed - dplay:365";
            if (gpm2_network_diagnostic_log(&diagnostic_in, &diagnostic_out) == 1) out->diagnostic_calls++;
            out->sleep_milliseconds[out->sleep_calls] = 200;
            out->sleep_calls++;
        }
    }
    out->attempts_remaining = attempts;
    return status;
}

int32_t gpm2_network_dialog_end(const gpm2_network_dialog_end_in_t *in,
                                gpm2_network_dialog_end_out_t *out) {
    if (in == 0 || out == 0 || in->dialog_56c6a0 == 0) return -1;
    memset(out, 0, sizeof(*out));
    if (*in->dialog_56c6a0 != 0) {
        out->enddialog_calls = 1;
        out->dialog = *in->dialog_56c6a0;
        out->result_arg = 0;
    }
    return 1;
}

int32_t gpm2_network_slot_global_free(int32_t slot,
                                      const gpm2_network_slot_global_free_in_t *in,
                                      gpm2_network_slot_global_free_out_t *out) {
    uint8_t *record;
    uint32_t active;
    uint32_t handle;
    uint32_t zero = 0;
    if (in == 0 || out == 0 || in->table_55d430 == 0 || slot < 0 ||
        slot > (in->table_capacity - 0x20) / 50) return -1;
    memset(out, 0, sizeof(*out));
    record = in->table_55d430 + slot * 50;
    memcpy(&active, record, 4);
    if (active == 0) return 0;
    memcpy(&handle, record + 0x1c, 4);
    out->globalfree_calls = 1;
    out->globalfree_handle = handle;
    memcpy(record, &zero, 4);
    return 1;
}

int32_t gpm2_network_window_position(uint32_t window, uint32_t parent,
                                     const gpm2_network_window_position_in_t *in,
                                     gpm2_network_window_position_out_t *out) {
    int32_t adjusted_right;
    int32_t adjusted_bottom;
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    out->getclientrect_windows[0] = parent;
    out->getclientrect_windows[1] = window;
    out->getclientrect_calls = 2;
    out->metric_calls[0] = 8;
    out->metric_calls[1] = 4;
    out->metric_calls[2] = 7;
    adjusted_bottom = in->child_rect.bottom + in->metric8 * 2 + in->metric4;
    adjusted_right = in->child_rect.right + in->metric7 * 2;
    out->desktop_calls = 1;
    out->setwindowpos_calls = 1;
    out->setwindowpos_window = window;
    out->x = (in->desktop_rect.right - adjusted_right) / 2;
    out->y = (in->desktop_rect.bottom - adjusted_bottom) / 3;
    out->cx = 0;
    out->cy = 0;
    out->flags = 1;
    return 1;
}

static uint32_t network_read_u32(const uint8_t *bytes) {
    uint32_t value;
    memcpy(&value, bytes, 4);
    return value;
}

static void network_write_u32(uint8_t *bytes, uint32_t value) {
    memcpy(bytes, &value, 4);
}

static void network_self_send_event(gpm2_network_self_message_out_t *out, int32_t type,
                                    uint32_t target, uint32_t var1, uint32_t var2) {
    int32_t index = out->networksend_calls++;
    out->networksend_types[index] = type;
    out->networksend_targets[index] = target;
    out->networksend_var1[index] = var1;
    out->networksend_var2[index] = var2;
}

int32_t gpm2_network_self_message(const uint8_t *header, uint8_t *payload,
                                  const gpm2_network_self_message_in_t *in,
                                  gpm2_network_self_message_out_t *out) {
    uint32_t type;
    uint32_t sender;
    if (header == 0 || payload == 0 || in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    type = network_read_u32(header + 2);
    sender = network_read_u32(header + 0xa);
    out->case_type = (int32_t)type;
    switch (type) {
    case 0:
        out->sendmessage_messages[0] = 0x180;
        out->sendmessage_wparams[0] = 0;
        out->sendmessage_messages[1] = 0x186;
        out->sendmessage_wparams[1] = in->sendmessage_result;
        out->sendmessage_calls = 2;
        if (sender != in->own_player_57b2e6) {
            if (in->beep_enabled_71b958 != 0) out->messagebeep_calls = 1;
            if (in->top_enabled_71b95c != 0) out->bringwindowtop_calls = 1;
            if (in->position_enabled_71b960 != 0) {
                out->position_calls = 1;
                if (gpm2_network_window_position(in->dialog_window_57b2d2, in->main_window_6e932c,
                                                 &in->position, &out->position) < 0) return -1;
            }
        }
        break;
    case 3: {
        if (in->callback_first_57b2f2 != 0) out->callback_slots[out->callback_events++] = 1;
        network_self_send_event(out, 4, sender, in->callback_local[0], 0);
        out->networksend_var1_is_local[out->networksend_calls - 1] = 1;
        break;
    }
    case 4: {
        uint32_t offset;
        if (in->value_55d540 == 0 || in->limit_55d548 == 0 || in->count_55d54c == 0 ||
            in->queue_55d530 == 0) return -1;
        network_write_u32(payload + 0x14, 1);
        network_write_u32(payload + 0x10, *in->value_55d540);
        offset = 0x20 + sender * 24;
        if (sender > 8 || offset + 24 > (uint32_t)in->queue_capacity) return -1;
        memcpy(in->queue_55d530 + offset, payload, 24);
        out->queue_copy_calls = 1;
        (*in->count_55d54c)++;
        if (*in->limit_55d548 <= *in->count_55d54c && in->queue_callback_55d5b0 != 0 &&
            *in->limit_55d548 != 0) out->queue_callback_calls = 1;
        break;
    }
    case 5: {
        if (in->callback_third_57b2fa != 0) out->callback_slots[out->callback_events++] = 3;
        network_self_send_event(out, 6, sender, in->callback_local[3], in->callback_local[0]);
        break;
    }
    case 6:
        if (in->custom_55dbb0 != 0) out->callback_slots[out->callback_events++] = 4;
        break;
    case 7:
        if (in->callback_first_57b2f2 != 0) out->callback_slots[out->callback_events++] = 1;
        break;
    case 8: {
        uint32_t slot;
        uint32_t count;
        uint32_t byte_index;
        gpm2_network_slot_global_free_in_t free_in;
        gpm2_network_dialog_end_in_t end_in;
        if (in->slots_55d430 == 0 || in->dialog_56c6a0 == 0) return -1;
        slot = network_read_u32(payload);
        if (slot >= 0x1000000u) return -1;
        byte_index = slot * 50 + sender + 0x14;
        if (slot * 50 + 0x22 > (uint32_t)in->slot_capacity || byte_index >= (uint32_t)in->slot_capacity) return -1;
        in->slots_55d430[byte_index] = 1;
        count = network_read_u32(in->slots_55d430 + slot * 50 + 0xc) - 1;
        network_write_u32(in->slots_55d430 + slot * 50 + 0xc, count);
        if (count == 0) {
            memset(&free_in, 0, sizeof(free_in));
            free_in.table_55d430 = in->slots_55d430;
            free_in.table_capacity = in->slot_capacity;
            out->slot_free_calls = 1;
            if (gpm2_network_slot_global_free((int32_t)slot, &free_in, &out->slot_free) < 0) return -1;
            if ((in->slots_55d430[slot * 50 + 0x21] & 1) != 0) {
                memset(&end_in, 0, sizeof(end_in));
                end_in.dialog_56c6a0 = in->dialog_56c6a0;
                out->dialog_end_calls = 1;
                if (gpm2_network_dialog_end(&end_in, &out->dialog_end) < 0) return -1;
            }
        }
        break;
    }
    case 10:
        network_self_send_event(out, 9, sender, network_read_u32(payload), 0);
        break;
    case 1:
    case 9:
        break;
    case 2:
    default:
        if (in->callback_57b2f6 != 0) out->callback_slots[out->callback_events++] = 2;
        break;
    }
    return 1;
}

static int32_t gpm2_network_payload_select(uint32_t type, const gpm2_network_send_in_t *in,
                                           uint8_t *scalar, uint8_t **payload,
                                           int32_t *size) {
    *payload = in->payload;
    switch (type) {
    case 0: {
        int32_t length = 0;
        if (in->payload == 0) return -1;
        while (length < in->payload_capacity && in->payload[length] != 0) length++;
        if (length == in->payload_capacity) return -1;
        *size = length + 1;
        return 1;
    }
    case 1: *size = 0; return 1;
    case 3: case 7: *size = 0x84; break;
    case 4: *size = 0x18; break;
    case 5: *size = 0x1c; break;
    case 6: *size = (int32_t)in->var2; break;
    case 8: case 10:
        network_write_u32(scalar, in->var1);
        *payload = scalar;
        *size = 4;
        return 1;
    case 9:
        *size = (int32_t)in->type9_payload_size;
        break;
    default:
        *size = (int32_t)in->var2;
        break;
    }
    if (*size < 0 || *size > in->payload_capacity || (*size != 0 && in->payload == 0)) return -1;
    return 1;
}

int32_t gpm2_network_send(uint32_t type, uint32_t priority, int32_t target, uint32_t flags,
                          const gpm2_network_send_in_t *in, gpm2_network_send_out_t *out) {
    uint32_t slots[7];
    gpm2_network_player_slots_reset_in_t slots_in;
    uint8_t scalar[4] = {0, 0, 0, 0};
    uint8_t *payload = 0;
    int32_t payload_size = 0;
    int32_t start;
    int32_t end;
    int32_t recipient;
    uint8_t header[18];
    uint8_t packet[2048];
    if (in == 0 || out == 0 || in->reentry_71b9e0 == 0 || in->send_state_55dc00 == 0) return -1;
    memset(out, 0, sizeof(*out));
    memset(header, 0, sizeof(header));
    if (in->suppress_71b944 == 0 && in->mode_57b2ee == 1) return 0;
    if (*in->reentry_71b9e0 == 0) *in->reentry_71b9e0 = 1;
    if (in->mode_57b2ee == 0x63 || in->mode_57b2ee == 1) {
        if (in->interface_57b2ca == 0 || in->interface_child_present == 0) return 0;
        if (priority == 2 && in->flood_count_57b294 > 0x1e) return 0;
    }
    memset(slots, 0, sizeof(slots));
    memset(&slots_in, 0, sizeof(slots_in));
    slots_in.slots_55dbe4 = slots;
    slots_in.slot_count = 7;
    if (gpm2_network_player_slots_reset(&slots_in, &out->slot_reset) < 0) return -1;
    if (in->mode_57b2ee == 0x63 || in->mode_57b2ee == 1) out->interface_flush_calls = 1;
    *in->send_state_55dc00 = 0;
    switch (target) {
    case 0xfb: case 0xfe: start = 0; end = (int32_t)in->player_count_57b2ea - 1; break;
    case 0xfc: start = 0; end = 0; break;
    case 0xfd: start = 1; end = (int32_t)in->player_count_57b2ea - 1; break;
    case 0xff: start = (int32_t)in->own_player_57b2e6; end = start; break;
    default:
        start = target; end = target;
        if (target < 0 || (uint32_t)target >= in->player_count_57b2ea) {
            *in->send_state_55dc00 = 0;
            return 0;
        }
        break;
    }
    out->recipient_start = start;
    out->recipient_end = end;
    if (gpm2_network_payload_select(type, in, scalar, &payload, &payload_size) < 0) return -1;
    out->payload_size = payload_size;
    if (payload_size + 0x13 > (int32_t)sizeof(packet)) return -1;
    header[0] = 0x1f;
    header[1] = in->header_byte1;
    network_write_u32(header + 2, type);
    network_write_u32(header + 6, (uint32_t)payload_size);
    network_write_u32(header + 10, in->own_player_57b2e6);
    memcpy(header + 14, in->header_tail, 4);
    memcpy(out->header, header, sizeof(header));
    if (type == 3) {
        if (payload == 0 || in->queue_55d530 == 0 || in->type3copy_56c6b0 == 0 ||
            in->limit_55d548 == 0 || in->queue_capacity < 0x84 || in->type3copy_capacity < 0x84) return -1;
        for (recipient = start; recipient <= end; recipient++) {
            if ((uint32_t)recipient != in->own_player_57b2e6 || target != 0xfe) {
                uint32_t count = network_read_u32(payload + 0x18) + 1;
                network_write_u32(payload + 0x18, count);
                if (!in->payload_is_queue_55d530) (*in->limit_55d548)++;
            }
        }
        memcpy(in->type3copy_56c6b0, in->queue_55d530, 0x84);
    } else if (in->type3copy_56c6b0 != 0 && in->type3copy_capacity >= 0x20) {
        network_write_u32(in->type3copy_56c6b0 + 0x18, 0);
        network_write_u32(in->type3copy_56c6b0 + 0x1c, 0);
    }
    for (recipient = start; recipient <= end; recipient++) {
        if ((uint32_t)recipient == in->own_player_57b2e6) {
            if (target != 0xfe) {
                gpm2_network_self_message_in_t self_in;
                if (in->self == 0) return -1;
                self_in = *in->self;
                out->self_calls++;
                if (gpm2_network_self_message(header, (uint8_t *)payload, &self_in, &out->self) < 0) return -1;
            }
        } else {
            int32_t index = out->remote_send_calls;
            int32_t status;
            if ((uint32_t)recipient >= (uint32_t)in->player_id_count ||
                in->own_player_57b2e6 >= (uint32_t)in->player_id_count) return -1;
            packet[0] = 0;
            memcpy(packet + 1, header, 0x12);
            if (payload_size != 0) memcpy(packet + 0x13, payload, (size_t)payload_size);
            status = gpm2_network_directplay_send(in->player_ids[in->own_player_57b2e6],
                                                  in->player_ids[recipient], 1, packet,
                                                  (uint32_t)(payload_size + 0x13),
                                                  &in->directplay, &out->directplay);
            out->remote_send_calls++;
            out->remote_recipients[index] = recipient;
            out->remote_packet_sizes[index] = payload_size + 0x13;
            out->direct_statuses[index] = status;
            if (status < 0) {
                out->failure_diagnostic_calls++;
            } else {
                if (in->callback_57b2f6 == 0) return -1;
                out->success_callback_events++;
            }
        }
    }
    *in->reentry_71b9e0 = 0;
    if ((flags & 8) != 0 || type == 9) {
        out->unlock_calls = 1;
        out->unlock_handle = in->unlock_handle;
    }
    return (int32_t)network_read_u32(header + 14);
}

static int32_t network_state_write(gpm2_network_state_flag_out_t *out,
                                   uint32_t table_counter, uint32_t flag) {
    if (out == 0) return -1;
    out->value_54e6b8 = table_counter;
    out->value_55dc0c = flag;
    return 1;
}

int32_t gpm2_network_state_flag_set(gpm2_network_state_flag_out_t *out) {
    return network_state_write(out, out != 0 ? out->value_54e6b8 : 0, 1);
}

int32_t gpm2_network_state_flag_clear(gpm2_network_state_flag_out_t *out) {
    return network_state_write(out, out != 0 ? out->value_54e6b8 : 0, 0);
}

int32_t gpm2_network_message_worker_close(const gpm2_network_message_worker_close_in_t *in,
                                          gpm2_network_message_worker_close_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    out->worker_after = 0;
    out->thread_after = in->thread_71b9f4;
    out->pending_after = in->pending_71b9f8;
    if (in->thread_71b9f4 != 0) {
        out->close_calls = 1;
        if (in->close_result != 0) out->thread_after = 0;
    }
    if (in->network_mode_57b2ee != 0) {
        if (in->pending_71b9f8 != 0) out->helper_533c90_calls = 1;
        out->cursor_restore_calls = 1;
        out->cursor_restore_arg = 0x7f00;
        out->helper_507c30_calls = 1;
        if (in->helper_507c30_result == 0) {
            gpm2_network_state_flag_out_t flag_out;
            memset(&flag_out, 0, sizeof(flag_out));
            if (gpm2_network_state_flag_clear(&flag_out) < 0) return -1;
            out->flag_clear_calls = 1;
        }
    }
    out->pending_after = 0;
    return 1;
}

static int32_t network_system_message_send(uint32_t type,
                                           const gpm2_network_system_message_in_t *in,
                                           gpm2_network_system_message_out_t *out) {
    if (in == 0 || out == 0 || in->message_6dc7e0 == 0) return -1;
    memset(out, 0, sizeof(*out));
    out->network_send_calls = 1;
    out->type = type;
    out->priority = 0;
    out->target = 0xfd;
    out->flags = 0;
    out->payload_size = 2;
    if (in->network_send != 0) {
        gpm2_network_send_in_t network_in = *in->network_send;
        network_in.payload = (uint8_t *)in->message_6dc7e0;
        network_in.payload_capacity = 2;
        network_in.var2 = 2;
        out->network_reconstructed = 1;
        if (gpm2_network_send((int32_t)type, 0, 0xfd, 0, &network_in, &out->network) < 0) return -1;
    }
    return 1;
}

int32_t gpm2_network_system_message_fa(const gpm2_network_system_message_in_t *in,
                                       gpm2_network_system_message_out_t *out) {
    return network_system_message_send(0xfa, in, out);
}

int32_t gpm2_network_system_message_fb(const gpm2_network_system_message_in_t *in,
                                       gpm2_network_system_message_out_t *out) {
    return network_system_message_send(0xfb, in, out);
}

int32_t gpm2_network_message_worker_callback(uint32_t arg1, uint32_t arg2,
                                             uint32_t arg3, uint32_t arg4,
                                             const gpm2_network_message_worker_callback_in_t *in,
                                             gpm2_network_message_worker_callback_out_t *out) {
    int32_t special;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    out->close_reconstructed = 1;
    if (gpm2_network_message_worker_close(&in->close, &out->close) < 0) return -1;
    out->pending_after = 1;
    special = in->mode_byte_6e8ef0 == 0xa && in->value_6be6f0 == 0x51e690u;
    if (!special) {
        gpm2_network_state_flag_out_t flag_out;
        memset(&flag_out, 0, sizeof(flag_out));
        out->helper_533c90_calls = 1;
        out->helper_533c90_arg = 1;
        out->cursor_override_calls = 1;
        out->cursor_override_arg = 0x7f02;
        if (gpm2_network_state_flag_set(&flag_out) < 0) return -1;
        out->state_flag_set_calls = 1;
    }
    return 1;
}

int32_t gpm2_network_game_state_reset(int32_t arg, const gpm2_network_game_state_reset_in_t *in,
                                      gpm2_network_game_state_reset_out_t *out) {
    uint8_t state;
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    state = in->state_66dc37;
    out->worker_close_calls = 1;
    out->helper_50b040_calls = 1;
    out->mode_value = state == 5 ? 0 : 3;
    if (arg != 0 && state >= 4) out->ui_flag_661137 = 1;
    if (in->network_mode_57b2ee == 0) out->network_helper_calls = 1;
    if (state == 4) out->mode_value = 1;
    if (state != 5) out->helper_51f7a0_calls = 1;
    if (state != 3) {
        if (state == 5 || state == 4) out->helper_487f10_calls = 1;
    }
    if (state == 1) out->state1_reset = 1;
    if (state < 4 && in->record_count_66d26a > 0) {
        int32_t i;
        if (in->records_638ba8 == 0 || (int32_t)in->record_count_66d26a * 0x606 > in->record_capacity) return -1;
        for (i = 0; i < in->record_count_66d26a; i++) {
            in->records_638ba8[i * 0x606 + 0x16] = 0;
            out->record_clear_calls++;
        }
    }
    if ((in->flags_6b4756 & 4) != 0 && state == 4 && in->flag_67d9c6 == 0 &&
        ((in->flags_6b4756 & 0x10) != 0 || (in->flags_6b4756 & 8) != 0)) {
        out->special_transition = 1;
        state = 4;
        out->state_after = state;
        out->flag_67d9c6 = 1;
        out->helper_5191d0_calls = 1;
    } else {
        out->final_helper_calls = 1;
        out->state_after = state;
    }
    return 1;
}

static int32_t small_state_forwarder_result(gpm2_small_state_forwarders_out_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_ui_helper40b0a0_forward_a(gpm2_small_state_forwarders_out_t *out) {
    if (small_state_forwarder_result(out) < 0) return -1;
    out->helper_calls = 1;
    return 1;
}

int32_t gpm2_ui_helper40b0a0_forward_b(gpm2_small_state_forwarders_out_t *out) {
    if (small_state_forwarder_result(out) < 0) return -1;
    out->helper_calls = 1;
    return 1;
}

int32_t gpm2_state_flag_715084_clear(gpm2_small_state_forwarders_out_t *out) {
    if (small_state_forwarder_result(out) < 0) return -1;
    out->flag_after = 0;
    return 1;
}

static int32_t wave204_noop_result(gpm2_compiled_out_noop_out_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    out->calls = 1;
    return 1;
}

int32_t gpm2_noop_407550(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_409c40(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_410f40(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4127a0(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4148b0(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_430ce0(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_431870(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_43bc70(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4a1430(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4a1440(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4a1840(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4b3600(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4b3610(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4b3640(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4b3650(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4b3660(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4b3ba0(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4ccce0(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4ee6c0(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4f8620(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_4fbcb0(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_536cd0(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_noop_537950(gpm2_compiled_out_noop_out_t *out) { return wave204_noop_result(out); }

int32_t gpm2_forward_4757b0(gpm2_small_state_forwarders_out_t *out) {
    if (small_state_forwarder_result(out) < 0) return -1;
    out->helper_calls = 1;
    return 1;
}

int32_t gpm2_forward_4d71a0(gpm2_small_state_forwarders_out_t *out) {
    if (small_state_forwarder_result(out) < 0) return -1;
    out->helper_calls = 1;
    return 1;
}

int32_t gpm2_forward_4e8400(gpm2_small_state_forwarders_out_t *out) {
    if (small_state_forwarder_result(out) < 0) return -1;
    out->helper_calls = 1;
    return 1;
}

int32_t gpm2_forward_4eea60(gpm2_small_state_forwarders_out_t *out) {
    if (small_state_forwarder_result(out) < 0) return -1;
    out->helper_calls = 1;
    return 1;
}

int32_t gpm2_forward_4ef280(gpm2_small_state_forwarders_out_t *out) {
    if (small_state_forwarder_result(out) < 0) return -1;
    out->helper_calls = 1;
    return 1;
}

int32_t gpm2_forward_4ef350(gpm2_small_state_forwarders_out_t *out) {
    if (small_state_forwarder_result(out) < 0) return -1;
    out->helper_calls = 1;
    return 1;
}

int32_t gpm2_forward_50c5f0(gpm2_small_state_forwarders_out_t *out) {
    if (small_state_forwarder_result(out) < 0) return -1;
    out->helper_calls = 1;
    return 1;
}

int32_t gpm2_forward_514a40(gpm2_small_state_forwarders_out_t *out) {
    if (small_state_forwarder_result(out) < 0) return -1;
    out->helper_calls = 1;
    return 1;
}

static int32_t ui_small_wrapper_begin(gpm2_ui_small_wrappers_out_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_ui_itoa_decimal(int32_t value, gpm2_ui_small_wrappers_out_t *out) {
    if (ui_small_wrapper_begin(out) < 0) return -1;
    out->itoa_calls = 1;
    out->itoa_value = value;
    out->itoa_radix = 10;
    out->itoa_buffer = 0x6dbc60;
    return 1;
}

int32_t gpm2_ui_main_window_show3(uint32_t window, gpm2_ui_small_wrappers_out_t *out) {
    if (ui_small_wrapper_begin(out) < 0) return -1;
    out->show_calls = 1;
    out->show_args[0] = window;
    out->show_args[1] = 3;
    return 1;
}

static int32_t ui_three_arg_wrapper(uint32_t a, uint32_t b, uint32_t c, int32_t which,
                                    gpm2_ui_small_wrappers_out_t *out) {
    if (ui_small_wrapper_begin(out) < 0) return -1;
    if (which == 0x407700) {
        out->helper407700_calls = 1;
        out->helper407700_args[0] = a;
        out->helper407700_args[1] = b;
        out->helper407700_args[2] = c;
    } else {
        out->helper4077d0_calls = 1;
        out->helper4077d0_args[0] = a;
        out->helper4077d0_args[1] = b;
        out->helper4077d0_args[2] = c;
    }
    return 1;
}

int32_t gpm2_ui_helper407700_one(uint32_t a, uint32_t b, gpm2_ui_small_wrappers_out_t *out) { return ui_three_arg_wrapper(a, b, 1, 0x407700, out); }

int32_t gpm2_ui_helper407700_zero(uint32_t a, uint32_t b, gpm2_ui_small_wrappers_out_t *out) { return ui_three_arg_wrapper(a, b, 0, 0x407700, out); }

int32_t gpm2_ui_helper4077d0_zero(uint32_t a, uint32_t b, gpm2_ui_small_wrappers_out_t *out) { return ui_three_arg_wrapper(a, b, 0, 0x4077d0, out); }

int32_t gpm2_ui_helper4077d0_one(uint32_t a, uint32_t b, gpm2_ui_small_wrappers_out_t *out) { return ui_three_arg_wrapper(a, b, 1, 0x4077d0, out); }

static int32_t lookup_wrapper_begin(gpm2_lookup_wrapper_out_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_ui_helper40fae0_table(uint32_t arg, gpm2_lookup_wrapper_out_t *out) {
    if (lookup_wrapper_begin(out) < 0) return -1;
    out->helper40fae0_calls = 1;
    out->helper40fae0_args[0] = 0x715a38;
    out->helper40fae0_args[1] = arg;
    return 1;
}

static int32_t lookup_signed_word(uint32_t index, const gpm2_lookup_wrapper_in_t *in,
                                  gpm2_lookup_wrapper_out_t *out) {
    uint32_t offset;
    if (in == 0 || in->table == 0 || lookup_wrapper_begin(out) < 0) return -1;
    offset = index * 2u;
    if (offset + 1 >= (uint32_t)in->table_capacity) return -1;
    out->lookup_index = (int32_t)index;
    return (int16_t)((uint16_t)in->table[offset] | ((uint16_t)in->table[offset + 1] << 8));
}

int32_t gpm2_lookup_word_71615a(uint32_t index, const gpm2_lookup_wrapper_in_t *in, gpm2_lookup_wrapper_out_t *out) { return lookup_signed_word(index, in, out); }

int32_t gpm2_lookup_word_7161fa(uint32_t index, const gpm2_lookup_wrapper_in_t *in, gpm2_lookup_wrapper_out_t *out) { return lookup_signed_word(index, in, out); }

int32_t gpm2_ui_remapfli_update(int32_t arg, const gpm2_ui_remapfli_in_t *in, gpm2_ui_remapfli_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    out->helper40fae0_calls = 1;
    out->helper40fae0_args[0] = 0x715a18;
    out->helper40fae0_args[1] = 0;
    if (arg != 0) {
        out->wingbitblt_calls = 1;
        out->wingbitblt_args[0] = in->window_device_context_6dacd0;
        out->wingbitblt_args[1] = 0;
        out->wingbitblt_args[2] = 0;
        out->wingbitblt_args[3] = 0x280;
        out->wingbitblt_args[4] = 0x1cc;
        out->wingbitblt_args[5] = in->wing_memory_context_6f7380;
        out->wingbitblt_args[6] = 0;
        out->wingbitblt_args[7] = 0;
    }
    return 1;
}

int32_t gpm2_ui_framebuffer_fill10(const gpm2_ui_framebuffer_fill_in_t *in, gpm2_ui_framebuffer_fill_out_t *out) {
    if (in == 0 || in->framebuffer_6dd4f4 == 0 || out == 0) return -1;
    if (in->framebuffer_capacity < 0x47b80) return -1;
    memset(out, 0, sizeof(*out));
    out->memset_calls = 1;
    out->memset_args[0] = (uint32_t)(uintptr_t)in->framebuffer_6dd4f4;
    out->memset_args[1] = 10;
    out->memset_args[2] = 0x47b80;
    memset(in->framebuffer_6dd4f4, 10, 0x47b80);
    out->bytes_written = 0x47b80;
    return 1;
}

int32_t gpm2_ui_cheat_mode_text_update(const gpm2_ui_cheat_mode_text_in_t *in, gpm2_ui_cheat_mode_text_out_t *out) {
    const char *source;
    uint32_t length;
    if (in == 0 || in->text_6dd6f4 == 0 || out == 0) return -1;
    source = in->cheat_flag_6ba644 == 0 ? "Cheat Mode: Off" : "Cheat Mode: On";
    length = (uint32_t)strlen(source) + 1u;
    if (in->text_capacity < length) return -1;
    memset(out, 0, sizeof(*out));
    out->strcpy_calls = 1;
    out->strcpy_destination = 0x6dd6f4;
    out->strcpy_source = in->cheat_flag_6ba644 == 0 ? 0x715a54 : 0x715a44;
    race_copy_c_string(in->text_6dd6f4, source);
    out->copied_bytes = length;
    return 1;
}

int32_t gpm2_ui_conditional_mode_dispatch(const gpm2_ui_conditional_mode_dispatch_in_t *in, gpm2_ui_conditional_mode_dispatch_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    if (in->dword_717610 != 0) {
        if (in->word_645d02 == 10) out->helper4c3df0_calls = 1;
        else out->helper4cf1e0_calls = 1;
    }
    return 1;
}

int32_t gpm2_ui_photo_filename_format(const gpm2_ui_photo_filename_in_t *in, gpm2_ui_photo_filename_out_t *out) {
    int32_t helper_arg;
    int32_t character;
    if (in == 0 || in->dest == 0 || out == 0) return -1;
    if (in->dest_capacity < 10) return -1;
    memset(out, 0, sizeof(*out));
    helper_arg = (int32_t)in->word_6dc7e0;
    character = in->helper4108b0_result + 0x61;
    out->helper4108b0_calls = 1;
    out->helper4108b0_arg = helper_arg;
    out->sprintf_calls = 1;
    out->sprintf_format = 0x715c08;
    out->sprintf_value = character;
    out->result_character = character & 0xff;
    sprintf_s(in->dest, in->dest_capacity, "phot%c.pcx", character);
    return 1;
}

int32_t gpm2_ui_mode0_refresh_chain(gpm2_ui_mode0_refresh_chain_out_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    out->helper406e20_calls = 1;
    out->helper406e20_arg = 0;
    out->helper523390_calls = 1;
    out->helper5270a0_calls = 1;
    return 1;
}

static int32_t word_table_begin(const gpm2_word_table_in_t *in, gpm2_word_table_out_t *out) {
    if (in == 0 || in->table == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

static int32_t word69f3e0_offset(int32_t index1, int32_t index2) {
    return index1 * 0xe78 + index2 * 0x1c;
}

static int32_t word_table_bounds(int32_t byte_offset, const gpm2_word_table_in_t *in) {
    if (byte_offset < 0) return -1;
    if ((uint32_t)byte_offset + 1u >= (uint32_t)in->table_capacity) return -1;
    return 1;
}

int32_t gpm2_word69f3e0_read(int32_t index1, int32_t index2, const gpm2_word_table_in_t *in, gpm2_word_table_out_t *out) {
    int32_t byte_offset;
    if (word_table_begin(in, out) < 0) return -1;
    byte_offset = word69f3e0_offset(index1, index2);
    if (word_table_bounds(byte_offset, in) < 0) return -1;
    out->byte_offset = byte_offset;
    out->index1 = index1;
    out->index2 = index2;
    return (int16_t)((uint16_t)in->table[byte_offset] | ((uint16_t)in->table[byte_offset + 1] << 8));
}

uint32_t gpm2_word69f3e0_write(int32_t index1, int32_t index2, uint32_t value, const gpm2_word_table_in_t *in, gpm2_word_table_out_t *out) {
    int32_t byte_offset;
    if (word_table_begin(in, out) < 0) return 0xffffffffu;
    byte_offset = word69f3e0_offset(index1, index2);
    if (word_table_bounds(byte_offset, in) < 0) return 0xffffffffu;
    in->table[byte_offset] = (uint8_t)value;
    in->table[byte_offset + 1] = (uint8_t)(value >> 8);
    out->byte_offset = byte_offset;
    out->index1 = index1;
    out->index2 = index2;
    out->value = value;
    return value;
}

static uint32_t word_pair_write(int32_t index, uint32_t value, const gpm2_word_table_in_t *in, gpm2_word_table_out_t *out) {
    int32_t byte_offset;
    if (word_table_begin(in, out) < 0) return 0xffffffffu;
    byte_offset = index * 2;
    if (word_table_bounds(byte_offset, in) < 0) return 0xffffffffu;
    in->table[byte_offset] = (uint8_t)value;
    in->table[byte_offset + 1] = (uint8_t)(value >> 8);
    out->byte_offset = byte_offset;
    out->index1 = index;
    out->value = value;
    return value;
}

uint32_t gpm2_word71615a_write(int32_t index, uint32_t value, const gpm2_word_table_in_t *in, gpm2_word_table_out_t *out) { return word_pair_write(index, value, in, out); }

uint32_t gpm2_word7161fa_write(int32_t index, uint32_t value, const gpm2_word_table_in_t *in, gpm2_word_table_out_t *out) { return word_pair_write(index, value, in, out); }

static int32_t ui336_begin(gpm2_ui_wave336_out_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

static void ui336_event(gpm2_ui_wave336_out_t *out, uint32_t helper,
                        uint32_t a0, uint32_t a1, uint32_t a2,
                        uint32_t a3, uint32_t a4, uint32_t a5) {
    gpm2_ui_wave336_event_t *event;
    if (out->event_count < 0 || out->event_count >= 8) return;
    event = out->events + out->event_count++;
    event->helper = helper;
    event->args[0] = a0;
    event->args[1] = a1;
    event->args[2] = a2;
    event->args[3] = a3;
    event->args[4] = a4;
    event->args[5] = a5;
}

int32_t gpm2_ui_callback411780(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out) {
    if (in == 0 || ui336_begin(out) < 0) return -1;
    ui336_event(out, 0x4119f0, 0, 0, 0, 0, 0, 0);
    ui336_event(out, 0x50ab30, 0, 0, 0, 0, 0, 0);
    ui336_event(out, 0x509e50, 0x7f00, 0, 0, 0, 0, 0);
    ui336_event(out, 0x4117b0, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_ui_callback411980(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out) {
    if (in == 0 || ui336_begin(out) < 0) return -1;
    ui336_event(out, 0x4119f0, 0, 0, 0, 0, 0, 0);
    ui336_event(out, 0x504cf0, 0, 0, 0, 0, 0, 0);
    ui336_event(out, 0x72087c, in->main_window_6e932c, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_ui_callback4119b0(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out) {
    if (in == 0 || ui336_begin(out) < 0) return -1;
    ui336_event(out, 0x4119f0, 0, 0, 0, 0, 0, 0);
    ui336_event(out, 0x4112e0, 0, 0, 0, 0, 0, 0);
    if (in->palette_probe_result != 0) ui336_event(out, 0x4a2100, 0x407550, 0, 0, 0, 0, 0);
    ui336_event(out, 0x504cf0, 0, 0, 0, 0, 0, 0);
    ui336_event(out, 0x43b8a0, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_ui_timer_cleanup4119f0(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out) {
    if (in == 0 || ui336_begin(out) < 0) return -1;
    out->final_7153f4 = 0;
    out->final_timer_7153f8 = in->timer_7153f8;
    if (in->timer_7153f8 != 0) {
        ui336_event(out, 0x720884, 0, in->timer_7153f8, 0, 0, 0, 0);
        if (in->killtimer_result != 0) out->final_timer_7153f8 = 0;
    }
    return 1;
}

int32_t gpm2_ui_callback411b50(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out) {
    if (in == 0 || ui336_begin(out) < 0) return -1;
    ui336_event(out, 0x4119f0, 0, 0, 0, 0, 0, 0);
    ui336_event(out, 0x509e50, 0x7f00, 0, 0, 0, 0, 0);
    ui336_event(out, 0x50ab30, 0, 0, 0, 0, 0, 0);
    ui336_event(out, 0x411ac0, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_ui_mtcstrip_load411cd0(gpm2_ui_wave336_out_t *out) {
    if (ui336_begin(out) < 0) return -1;
    ui336_event(out, 0x403340, 0x715c34, 0x6b7610, 0x1f40, 0, 0, 0);
    return 1;
}

int32_t gpm2_ui_mtcstrip_draw411d00(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out) {
    if (in == 0 || ui336_begin(out) < 0) return -1;
    ui336_event(out, 0x412380, in->framebuffer_58aa10, 0x6b7690, 0, 0x280, 0x15, 0);
    return 1;
}

int32_t gpm2_ui_text_prepare411d30(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out) {
    size_t base_length, arg_length;
    if (in == 0 || in->base_text_6dadf0 == 0 || in->arg1_text == 0 || ui336_begin(out) < 0) return -1;
    base_length = strlen(in->base_text_6dadf0);
    arg_length = strlen(in->arg1_text);
    if (base_length + arg_length >= sizeof(out->concatenated)) return -1;
    ui336_event(out, 0x539b8e, 0, 0x6dadf0, 0, 0, 0, 0);
    race_copy_c_string((uint8_t *)out->concatenated, in->base_text_6dadf0);
    ui336_event(out, 0x539bac, 0, 0, 0, 0, 0, 0);
    memcpy(out->concatenated + base_length, in->arg1_text, arg_length + 1u);
    ui336_event(out, 0x411d80, in->arg1, in->arg2, 0, 0, 0, 0);
    return 1;
}

static int32_t ui336_framebuffer_copy(uint8_t *dest, const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out) {
    if (in == 0 || dest == 0 || in->framebuffer_6dd4f4 == 0 || ui336_begin(out) < 0) return -1;
    if (in->copy_capacity < 0x47b80) return -1;
    ui336_event(out, 0x539be2, (uint32_t)(uintptr_t)dest, (uint32_t)(uintptr_t)in->framebuffer_6dd4f4, 0x47b80, 0, 0, 0);
    memcpy(dest, in->framebuffer_6dd4f4, 0x47b80);
    out->bytes_copied = 0x47b80;
    return 1;
}

int32_t gpm2_ui_framebuffer_to_background4126e0(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out) {
    if (in == 0) return -1;
    return ui336_framebuffer_copy(in->background_6b75f0, in, out);
}

int32_t gpm2_ui_framebuffer_to_buffer412720(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out) {
    if (in == 0) return -1;
    return ui336_framebuffer_copy(in->buffer_67d820, in, out);
}

static int32_t wave337_begin(gpm2_wave337_out_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

static void wave337_event(gpm2_wave337_out_t *out, uint32_t helper,
                          uint32_t a0, uint32_t a1, uint32_t a2,
                          uint32_t a3, uint32_t a4, uint32_t a5) {
    gpm2_ui_wave336_event_t *event;
    if (out->event_count < 0 || out->event_count >= 8) return;
    event = out->events + out->event_count++;
    event->helper = helper;
    event->args[0] = a0;
    event->args[1] = a1;
    event->args[2] = a2;
    event->args[3] = a3;
    event->args[4] = a4;
    event->args[5] = a5;
}

int32_t gpm2_ui_timer_pair_close450620(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out) {
    if (in == 0 || wave337_begin(out) < 0) return -1;
    wave337_event(out, 0x720884, in->main_window_6e932c, 10, 0, 0, 0, 0);
    wave337_event(out, 0x720884, in->main_window_6e932c, 0xb, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_conditional_shutdown_chain4aae50(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out) {
    if (in == 0 || wave337_begin(out) < 0) return -1;
    if (in->dword_717610 != 0) {
        wave337_event(out, 0x4aae80, 0, 0, 0, 0, 0, 0);
        wave337_event(out, 0x526e60, 0, 0, 0, 0, 0, 0);
        wave337_event(out, 0x50b100, 0, 0, 0, 0, 0, 0);
    }
    return 1;
}

int32_t gpm2_cfgmain_screen_draw444d80(gpm2_wave337_out_t *out) {
    if (wave337_begin(out) < 0) return -1;
    wave337_event(out, 0x411de0, 0x717298, 0, 0, 0x280, 0x1cc, 0x14);
    return 1;
}

int32_t gpm2_records_load_or_default4e5490(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out) {
    if (in == 0 || wave337_begin(out) < 0) return -1;
    wave337_event(out, 0x403340, 0x71abc8, 0x5be7c0, 0x3c2, 0, 0, 0);
    if (in->loader_result == 0) wave337_event(out, 0x4e54c0, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_state_reset_chain4c3dc0(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out) {
    if (in == 0 || wave337_begin(out) < 0) return -1;
    wave337_event(out, 0x50ab30, 0, 0, 0, 0, 0, 0);
    out->final_byte_5ca008 = in->byte_5ca098;
    out->final_dword_5ca098 = 0;
    out->final_byte_5ca094 = 0xff;
    wave337_event(out, 0x4c3df0, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_dispatch_mode32_reset465a70(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out) {
    if (in == 0 || wave337_begin(out) < 0) return -1;
    out->final_mode_715078 = in->mode_715078;
    out->final_717610 = 0;
    if (in->mode_715078 == 0x20) {
        out->final_717610 = 8;
        wave337_event(out, in->dispatch_695f04, 0, 0, 0, 0, 0, 0);
        out->final_mode_715078 = 0;
    }
    return 1;
}

int32_t gpm2_chasbutt_load4d0100(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out) {
    if (in == 0 || wave337_begin(out) < 0) return -1;
    out->final_6dc704 = in->data_buffer_6e8ed0;
    wave337_event(out, 0x403340, 0x7199e0, in->data_buffer_6e8ed0, 0x2940, 0, 0, 0);
    wave337_event(out, 0x4d0300, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_record44_copy4cbc60(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out) {
    uint32_t byte_offset;
    if (in == 0 || in->copy_source == 0 || in->copy_table == 0 || wave337_begin(out) < 0) return -1;
    byte_offset = (uint32_t)in->index_5ca008 * 0x2c;
    if ((uint64_t)byte_offset + 0x2c > in->copy_table_capacity) return -1;
    memcpy((uint8_t *)in->copy_table + byte_offset, in->copy_source, 0x2c);
    out->copied_dwords = 11;
    out->final_dword_5ca098 = in->dword_5ca098 + 1;
    out->final_byte_5ca008 = (uint8_t)(in->index_5ca008 + 1);
    return 1;
}

int32_t gpm2_allocation_free4a3d20(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out) {
    if (in == 0 || wave337_begin(out) < 0) return -1;
    out->final_allocation_66e53c = (uint32_t)(uintptr_t)in->allocation_66e53c;
    if (in->allocation_66e53c != 0) {
        wave337_event(out, 0x539b94, (uint32_t)(uintptr_t)in->allocation_66e53c, 0, 0, 0, 0, 0);
        out->final_638ba8 = 0;
        out->final_allocation_66e53c = 0;
    }
    return 1;
}

uint32_t gpm2_table_cell_address42aef0(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out) {
    uint32_t offset;
    if (in == 0 || wave337_begin(out) < 0) return 0;
    offset = (uint32_t)in->index1 * 0xe78u + ((uint32_t)in->index2 + 4u) * 0x34u;
    out->result = offset;
    out->result_offset = offset;
    return offset;
}

static int32_t wave338_begin(gpm2_wave338_out_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

static void wave338_event(gpm2_wave338_out_t *out, uint32_t helper,
                          uint32_t a0, uint32_t a1, uint32_t a2,
                          uint32_t a3, uint32_t a4, uint32_t a5) {
    gpm2_ui_wave336_event_t *event;
    if (out->event_count < 0 || out->event_count >= 12) return;
    event = out->events + out->event_count++;
    event->helper = helper;
    event->args[0] = a0;
    event->args[1] = a1;
    event->args[2] = a2;
    event->args[3] = a3;
    event->args[4] = a4;
    event->args[5] = a5;
}

int32_t gpm2_framebuffer_rows_copy407ee0(const gpm2_wave338_in_t *in, gpm2_wave338_out_t *out) {
    uint32_t offset, size;
    if (in == 0 || in->framebuffer == 0 || in->background == 0 || wave338_begin(out) < 0) return -1;
    if (in->row_start < 0 || in->row_end < in->row_start) return -1;
    offset = (uint32_t)in->row_start * 0x280u;
    size = (uint32_t)(in->row_end - in->row_start) * 0x280u;
    if ((uint64_t)offset + size > in->copy_capacity) return -1;
    wave338_event(out, 0x539be2, (uint32_t)(uintptr_t)(in->framebuffer + offset), (uint32_t)(uintptr_t)(in->background + offset), size, 0, 0, 0);
    memcpy(in->framebuffer + offset, in->background + offset, size);
    out->bytes_copied = (int32_t)size;
    return 1;
}

int32_t gpm2_ui_shutdown_chain530fa0(gpm2_wave338_out_t *out) {
    if (wave338_begin(out) < 0) return -1;
    wave338_event(out, 0x4aa220, 0, 0, 0, 0, 0, 0);
    wave338_event(out, 0x4aae80, 0, 0, 0, 0, 0, 0);
    wave338_event(out, 0x44d6a0, 0, 0, 0x280, 0x1cc, 0, 0);
    return 1;
}

int32_t gpm2_ui_rect_draw4129e0(const gpm2_wave338_in_t *in, gpm2_wave338_out_t *out) {
    int32_t i;
    if (in == 0 || in->rect == 0 || wave338_begin(out) < 0) return -1;
    for (i = 0; i < 4; i++) out->rect_6b7600[i] = in->rect[i];
    wave338_event(out, 0x411de0, in->draw_source, 0, 0, 0x280, 0x1cc, in->draw_flags | 0x200u);
    return 1;
}

int32_t gpm2_ui_allocations_reset4a7780(const gpm2_wave338_in_t *in, gpm2_wave338_out_t *out) {
    if (in == 0 || wave338_begin(out) < 0) return -1;
    wave338_event(out, 0x4a3d20, 0, 0, 0, 0, 0, 0);
    wave338_event(out, 0x4a3cf0, 0, 0, 0, 0, 0, 0);
    wave338_event(out, 0x539c66, 0x27, 0x606, 0, 0, 0, 0);
    out->final_alloc_638ba8 = in->alloc_cars;
    out->final_alloc_66e53c = in->alloc_cars;
    wave338_event(out, 0x539c66, 1, 0x47b80, 0, 0, 0, 0);
    out->final_alloc_67d820 = in->alloc_framebuffer;
    out->final_alloc_66e538 = in->alloc_framebuffer;
    return 1;
}

int32_t gpm2_ui_mode_close44fa20(const gpm2_wave338_in_t *in, gpm2_wave338_out_t *out) {
    if (in == 0 || wave338_begin(out) < 0) return -1;
    out->final_mode_717610 = in->mode_717610;
    if (in->mode_715078 != 0 && in->mode_717610 != 9999) {
        wave338_event(out, 0x44eb90, in->mode_717610, 0, 0, 0, 0, 0);
        wave338_event(out, in->dispatch_695f04, 0, 0, 0, 0, 0, 0);
        out->final_mode_717610 = 9999;
    }
    out->final_mode_715078 = 0;
    return 1;
}

int32_t gpm2_timer_dispatch4505d0(const gpm2_wave338_in_t *in, gpm2_wave338_out_t *out) {
    if (in == 0 || wave338_begin(out) < 0) return -1;
    wave338_event(out, 0x720880, in->main_window_6e932c, 10, 500, 0, 0, 0);
    wave338_event(out, in->byte_6e8ef0 == 10 ? in->dispatch_6be6f4 : in->dispatch_695f04, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_dumgame_setup52aa10(const gpm2_wave338_in_t *in, gpm2_wave338_out_t *out) {
    int32_t mode;
    if (in == 0 || wave338_begin(out) < 0) return -1;
    mode = (int32_t)in->word_645d00;
    wave338_event(out, 0x50ac70, 0, 0, 0, 0, 0, 0);
    wave338_event(out, 0x4f8bf0, 0, 0, 0, 0, 0, 0);
    out->final_67db2a = 0;
    out->final_69c994 = (uint32_t)mode;
    out->intermediate_6dc704 = in->data_buffer_6e8ed0;
    out->final_6dc704 = in->data_buffer_6be738;
    wave338_event(out, 0x411d80, 0x71c548, 4, 0, 0, 0, 0);
    wave338_event(out, 0x52aa70, (uint32_t)mode, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_record26_append522d30(const gpm2_wave338_in_t *in, gpm2_wave338_out_t *out) {
    int16_t count;
    if (in == 0 || in->record == 0 || in->new_record == 0 || wave338_begin(out) < 0) return -1;
    count = *(int16_t *)(in->record + 0x30c);
    out->result = count < 30;
    if (count < 30) {
        wave338_event(out, 0x539be2, (uint32_t)(uintptr_t)(in->record + count * 0x1a), (uint32_t)(uintptr_t)in->new_record, 0x1a, 0, 0, 0);
        memcpy(in->record + count * 0x1a, in->new_record, 0x1a);
        *(int16_t *)(in->record + 0x30c) = (int16_t)(count + 1);
        out->bytes_copied = 0x1a;
    }
    return out->result;
}

int32_t gpm2_compare_offset4_4e2610(const gpm2_wave339_in_t *in) {
    if (in == 0) return 0;
    return in->left_value - in->right_value;
}

int32_t gpm2_noop4e83e0(void) { return 1; }

int32_t gpm2_noop4d6ed0(void) { return 1; }

int32_t gpm2_equals_two49d370(int32_t value) { return value == 2; }

int32_t gpm2_noop47d490(void) { return 1; }

static int32_t wave339_offset_valid(const gpm2_wave339_in_t *in, uint32_t offset, uint32_t width) {
    return in != 0 && in->table != 0 && (uint64_t)offset + width <= in->table_capacity;
}

uint8_t gpm2_table69f977_read46eef0(const gpm2_wave339_in_t *in) {
    uint32_t offset;
    if (in == 0) return 0;
    offset = (uint32_t)in->arg1 * 0xe78u;
    if (!wave339_offset_valid(in, offset, 1)) return 0;
    return in->table[offset];
}

uint8_t gpm2_table69f978_read46ee70(const gpm2_wave339_in_t *in) {
    uint32_t offset;
    if (in == 0) return 0;
    offset = (uint32_t)in->arg1 * 0xe78u + (uint32_t)in->arg2 + (uint32_t)in->arg3 * 3u;
    if (!wave339_offset_valid(in, offset, 1)) return 0;
    return in->table[offset];
}

int32_t gpm2_table69f136_limit4c1760(const gpm2_wave339_in_t *in) {
    uint32_t offset;
    if (in == 0) return 0;
    offset = (uint32_t)in->arg1 * 0xe78u;
    if (!wave339_offset_valid(in, offset, 4)) return 0;
    return in->arg2 <= (int32_t)race_record_read_u32(in->table, (int32_t)offset);
}

uint8_t gpm2_table69ef14_read42ae40(const gpm2_wave339_in_t *in) {
    uint32_t offset;
    if (in == 0) return 0;
    offset = (uint32_t)in->arg1 * 0xe78u + ((uint32_t)in->arg2 + 4u) * 0x34u;
    if (!wave339_offset_valid(in, offset, 1)) return 0;
    return in->table[offset];
}

int32_t gpm2_table6b47f4_threshold4e2710(const gpm2_wave339_in_t *in) {
    uint32_t offset;
    int16_t value;
    if (in == 0) return 0;
    offset = (uint32_t)in->arg1 * 0x1b0u + (uint32_t)in->arg2 * 0x90u;
    if (!wave339_offset_valid(in, offset, 2)) return 0;
    value = race_record_read_s16(in->table, (int32_t)offset);
    return in->base_value + 100 < (int32_t)value;
}

static int32_t wave340_begin(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

static int32_t wave340_table_offset(const gpm2_wave340_in_t *in, uint32_t offset, uint32_t width) {
    return in->table != 0 && (uint64_t)offset + width <= in->table_capacity;
}

int32_t gpm2_table69f339_below5_417310(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out) {
    uint32_t offset;
    if (wave340_begin(in, out) < 0) return -1;
    offset = (uint32_t)in->arg1 * 0xe78u + (uint32_t)in->arg2;
    if (!wave340_table_offset(in, offset, 1)) return -1;
    out->byte_result = in->table[offset];
    out->result = out->byte_result < 5;
    return 1;
}

int32_t gpm2_table69eb35_equals4522f0(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out) {
    uint32_t offset;
    if (wave340_begin(in, out) < 0) return -1;
    offset = (uint32_t)in->arg1 * 0xe78u;
    if (!wave340_table_offset(in, offset, 1)) return -1;
    out->byte_result = in->table[offset];
    out->result = out->byte_result == (uint8_t)in->arg2;
    return 1;
}

int32_t gpm2_table6b47f4_scaled46d020(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out) {
    uint32_t offset;
    int32_t value;
    if (wave340_begin(in, out) < 0) return -1;
    offset = (uint32_t)in->arg1 * 0x1b0u + (uint32_t)in->arg2 * 0x90u;
    if (!wave340_table_offset(in, offset, 2)) return -1;
    value = race_record_read_s16(in->table, (int32_t)offset);
    out->result = 0x84 - (value - 500) / 2;
    return 1;
}

uint8_t gpm2_car_table_read522490(const gpm2_wave340_in_t *in) {
    uint32_t offset;
    if (in == 0) return 0;
    offset = (uint32_t)in->arg1 * 0x606u + 0x5a0u;
    if (!wave340_table_offset(in, offset, 1)) return 0;
    return in->table[offset];
}

int32_t gpm2_framebuffer_from_background412760(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out) {
    if (wave340_begin(in, out) < 0 || in->framebuffer == 0 || in->background == 0) return -1;
    memcpy(in->framebuffer, in->background, 0x47b80);
    out->bytes_copied = 0x47b80;
    return 1;
}

int32_t gpm2_table_name_copy46ec70(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out) {
    uint32_t offset;
    size_t size;
    if (wave340_begin(in, out) < 0 || in->text == 0) return -1;
    offset = (uint32_t)in->arg1 * 0xe78u + (uint32_t)in->arg2 * 0x42u;
    size = strlen(in->text) + 1u;
    if (!wave340_table_offset(in, offset, (uint32_t)size)) return -1;
    memcpy(in->table + offset, in->text, size);
    out->bytes_copied = (int32_t)size;
    return 1;
}

int32_t gpm2_table69f978_clear46edc0(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out) {
    uint32_t offset;
    if (wave340_begin(in, out) < 0) return -1;
    offset = (uint32_t)in->arg1 * 0xe78u + (uint32_t)in->arg2 + (uint32_t)in->arg3 * 3u;
    if (!wave340_table_offset(in, offset, 1)) return -1;
    in->table[offset] = 0;
    out->result = 1;
    return 1;
}

int32_t gpm2_table69f977_write46ef20(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out) {
    uint32_t offset;
    if (wave340_begin(in, out) < 0) return -1;
    offset = (uint32_t)in->arg1 * 0xe78u;
    if (!wave340_table_offset(in, offset, 1)) return -1;
    in->table[offset] = (uint8_t)in->arg2;
    out->result = 1;
    return 1;
}

static int32_t wave340_copy_fixed(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out) {
    if (wave340_begin(in, out) < 0 || in->dest == 0 || in->source == 0) return -1;
    memcpy(in->dest, in->source, in->copy_size);
    out->bytes_copied = (int32_t)in->copy_size;
    return 1;
}

int32_t gpm2_copy_to5ca010_4cb710(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out) { return wave340_copy_fixed(in, out); }

int32_t gpm2_copy_to5c94e0_4cb730(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out) { return wave340_copy_fixed(in, out); }

static int32_t wave341_valid(const gpm2_wave341_in_t *in, uint32_t offset, uint32_t width) {
    return in != 0 && in->table != 0 && (uint64_t)offset + width <= in->table_capacity;
}

static int32_t wave341_count_stride(const gpm2_wave341_in_t *in, int32_t count, uint32_t stride, uint8_t wanted, int32_t negate) {
    int32_t i, total = 0;
    if (!wave341_valid(in, (uint32_t)(count - 1) * stride, 1)) return 0;
    for (i = 0; i < count; i++) {
        int32_t match = in->table[(uint32_t)i * stride] == wanted;
        if (negate) match = !match;
        total += match;
    }
    return total;
}

int32_t gpm2_count_type1_4ab610(const gpm2_wave341_in_t *in) { return wave341_count_stride(in, 13, 0xe78, 1, 0); }

int32_t gpm2_count_type2_4ab680(const gpm2_wave341_in_t *in) { return wave341_count_stride(in, 13, 0xe78, 2, 0); }

int32_t gpm2_count_not_type2_4ab6f0(const gpm2_wave341_in_t *in) { return wave341_count_stride(in, 13, 0xe78, 2, 1); }

int32_t gpm2_count_type0_4ab760(const gpm2_wave341_in_t *in) { return wave341_count_stride(in, 13, 0xe78, 0, 0); }

static int32_t wave341_count6(const gpm2_wave341_in_t *in, uint8_t wanted) {
    uint32_t base;
    int32_t i, total = 0;
    if (in == 0) return 0;
    base = (uint32_t)in->arg1 * 0xe78u;
    if (!wave341_valid(in, base + 5, 1)) return 0;
    for (i = 0; i < 6; i++) total += in->table[base + (uint32_t)i] == wanted;
    return total;
}

int32_t gpm2_count6_type2_4617c0(const gpm2_wave341_in_t *in) { return wave341_count6(in, 2); }

int32_t gpm2_count6_type0_461830(const gpm2_wave341_in_t *in) { return wave341_count6(in, 0); }

int32_t gpm2_count_nonzero_stride_41a890(const gpm2_wave341_in_t *in) {
    int32_t i, total = 0;
    if (!wave341_valid(in, (0x4e - 1) * 0xae, 1)) return 0;
    for (i = 0; i < 0x4e; i++) total += in->table[(uint32_t)i * 0xae] != 0;
    return total;
}

int32_t gpm2_sum_matching_word_47bae0(const gpm2_wave341_in_t *in) {
    int32_t i, total = 0;
    if (!wave341_valid(in, (0x1a - 1) * 0x1a + 2, 4)) return 0;
    for (i = 0; i < 0x1a; i++) {
        uint32_t offset = (uint32_t)i * 0x1a;
        if (race_record_read_s16(in->table, (int32_t)offset) == in->arg1)
            total += (int32_t)race_record_read_u32(in->table, (int32_t)offset + 2);
    }
    return total;
}

int32_t gpm2_sum_zero_flags_47df70(const gpm2_wave341_in_t *in) {
    uint32_t base;
    int32_t i, total = 0;
    if (in == 0) return 0;
    base = (uint32_t)in->arg1 * 0xe78u;
    if (!wave341_valid(in, base + 0x2f4 + 19 * 4, 4)) return 0;
    for (i = 0; i < 0x14; i++) {
        if (in->table[base + 0x2e0 + (uint32_t)i] == 0)
            total += (int32_t)race_record_read_u32(in->table, (int32_t)(base + 0x2f4 + (uint32_t)i * 4));
    }
    return total;
}

int32_t gpm2_sum_active_entries_47e000(const gpm2_wave341_in_t *in) {
    uint32_t base;
    int32_t i, total = 0;
    if (in == 0) return 0;
    base = (uint32_t)in->arg1 * 0xe78u;
    if (!wave341_valid(in, base + 0x20e + 29 * 4, 4)) return 0;
    for (i = 0; i < 0x1e; i++) {
        if (in->table[base + 0x1f0 + (uint32_t)i] != 0xff)
            total += (int32_t)race_record_read_u32(in->table, (int32_t)(base + 0x20e + (uint32_t)i * 4));
    }
    return total;
}

static int32_t wave342_valid(const gpm2_wave342_in_t *in, uint32_t offset, uint32_t width) {
    return in != 0 && in->table != 0 && (uint64_t)offset + width <= in->table_capacity;
}

static int32_t wave342_begin(const gpm2_wave342_in_t *in, gpm2_wave342_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_next_type1_4449a0(const gpm2_wave342_in_t *in, gpm2_wave342_out_t *out) {
    int32_t index;
    if (wave342_begin(in, out) < 0 || !wave342_valid(in, 13 * 0xe78, 1)) return -1;
    index = in->arg1;
    do {
        index++;
        if (index >= 0 && index <= 13 && in->table[(uint32_t)index * 0xe78] == 1) {
            out->result = index;
            return 1;
        }
    } while (index < 13);
    out->result = 0;
    return 1;
}

int32_t gpm2_stride62_value4a76f0(const gpm2_wave342_in_t *in) {
    uint32_t offset, value;
    if (in == 0) return 0;
    offset = (uint32_t)in->arg1 * 0x62u;
    if (!wave342_valid(in, offset + 2, 1)) return 0;
    value = in->table[offset];
    if (in->table[offset + 2] == 1) value += 2;
    return (int32_t)((uint32_t)in->table[offset + 1] * value * 1000u);
}

int32_t gpm2_dead_type_scan4c3bb0(const gpm2_wave342_in_t *in, gpm2_wave342_out_t *out) {
    if (wave342_begin(in, out) < 0 || !wave342_valid(in, 12 * 0xe78, 1)) return -1;
    out->scan_count = 0;
    while (out->scan_count < 13 && in->table[(uint32_t)out->scan_count * 0xe78] != (uint8_t)in->arg1) out->scan_count++;
    return 1;
}

int32_t gpm2_conditional_increment4d1d60(const gpm2_wave342_in_t *in) {
    int32_t result;
    if (in == 0) return 0;
    result = in->arg1;
    if (in->byte_645fca >= 2 && result < 1) result++;
    return result;
}

int32_t gpm2_base_plus_five4e2bd0(const gpm2_wave342_in_t *in) {
    int32_t result;
    if (in == 0) return 0;
    result = in->byte_6ac4d1;
    if (in->dword_645fca >= 2) result += 5;
    return result;
}

static int32_t wave342_subtract_bytes(const gpm2_wave342_in_t *in, int32_t count, uint32_t stride, uint32_t extra) {
    int32_t i, result = 100;
    uint32_t base;
    if (in == 0) return 0;
    base = (uint32_t)in->arg1 * 0xe78u + extra;
    if (!wave342_valid(in, base + (uint32_t)(count - 1) * stride, 1)) return 0;
    for (i = 0; i < count; i++) result -= in->table[base + (uint32_t)i * stride];
    return result;
}

int32_t gpm2_subtract26_offset407cc0(const gpm2_wave342_in_t *in) {
    if (in == 0) return 0;
    return wave342_subtract_bytes(in, 26, 6, (uint32_t)in->arg2);
}

int32_t gpm2_subtract19_461fe0(const gpm2_wave342_in_t *in) { return wave342_subtract_bytes(in, 19, 1, 0); }

int32_t gpm2_subtract26_47f2a0(const gpm2_wave342_in_t *in) { return wave342_subtract_bytes(in, 26, 6, 0); }

int32_t gpm2_car_words_reset489770(const gpm2_wave342_in_t *in) {
    int32_t i;
    if (!wave342_valid(in, 0x26 * 0x606 + 0x594, 2)) return -1;
    for (i = 0; i < 0x27; i++) {
        uint32_t base = (uint32_t)i * 0x606;
        race_record_write_s16(in->table, (int32_t)(base + 0x57c), -1);
        race_record_write_s16(in->table, (int32_t)(base + 0x588), -1);
        race_record_write_s16(in->table, (int32_t)(base + 0x594), -1);
    }
    return 1;
}

int32_t gpm2_empty_nested_loops4d2020(void) { return 1; }

int32_t gpm2_records_default4e54c0(const gpm2_wave342_in_t *in, gpm2_wave342_out_t *out) {
    int32_t i;
    if (wave342_begin(in, out) < 0 || !wave342_valid(in, 0x3c0, 2)) return -1;
    race_record_write_s16(in->table, 0x3c0, 0);
    for (i = 0; i < 0x10; i++) {
        uint32_t base = (uint32_t)i * 0x3c;
        race_record_write_s16(in->table, (int32_t)(base + 0x2a), 0xff);
        race_record_write_s16(in->table, (int32_t)(base + 0x2c), 0);
        race_record_write_s16(in->table, (int32_t)(base + 0x2e), 0);
        in->table[base + 0x3a] = 0;
    }
    out->result = 1;
    return 1;
}

int32_t gpm2_clamped_mode_value4e2c10(const gpm2_wave342_in_t *in) {
    int32_t result;
    if (in == 0) return 0;
    result = in->byte_6ac4d1 + 7;
    if (in->dword_645fca >= 2) result += 5;
    if (result > 0x57) result = 0x57;
    return result;
}

int32_t gpm2_membership_low4c3a00(int32_t value) {
    return value == 2 || value == 0 || value == 1 || value == 5 || value == 6 || value == 8;
}

int32_t gpm2_membership_high4ce4c0(int32_t value) {
    return !(value == 8 || value == 0x10 || value == 9);
}

static int32_t wave343_begin(gpm2_wave343_out_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

static void wave343_event(gpm2_wave343_out_t *out, uint32_t helper, uint32_t a0, uint32_t a1) {
    gpm2_ui_wave336_event_t *event;
    if (out->event_count < 0 || out->event_count >= 6) return;
    event = out->events + out->event_count++;
    memset(event, 0, sizeof(*event));
    event->helper = helper;
    event->args[0] = a0;
    event->args[1] = a1;
}

int32_t gpm2_record240_append4e77e0(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out) {
    int16_t count;
    if (in == 0 || in->record == 0 || in->new_record == 0 || wave343_begin(out) < 0) return -1;
    if (in->record_capacity < 0x3662) return -1;
    count = *(int16_t *)(in->record + 0x3660);
    out->result = count < 0x3a;
    if (out->result) {
        uint32_t offset = (uint32_t)count * 0xf0;
        if ((uint64_t)offset + 0xf0 > in->record_capacity) return -1;
        memcpy(in->record + offset, in->new_record, 0xf0);
        *(int16_t *)(in->record + 0x3660) = (int16_t)(count + 1);
        out->bytes_copied = 0xf0;
    }
    return out->result;
}

int32_t gpm2_clear4_records536d70(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i;
    if (in == 0 || wave343_begin(out) < 0 || in->table == 0 || in->table_capacity < 3 * 0x46 + 0x19) return -1;
    for (i = 0; i < 4; i++) {
        uint32_t base = (uint32_t)i * 0x46;
        in->table[base] = 0;
        memset(in->table + base + 0x14, 0, 4);
        in->table[base + 0x18] = 0;
    }
    return 1;
}

int32_t gpm2_expand_bytes4d1fa0(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out) {
    int32_t row, col;
    if (in == 0 || in->source == 0 || in->dest == 0 || wave343_begin(out) < 0) return -1;
    for (row = 0; row < 0x13; row++) {
        for (col = 0; col < 0x10; col++) {
            uint32_t value = in->source[row * 0x10 + col];
            memcpy(in->dest + row * 0x68 + col * 4, &value, 4);
        }
    }
    out->bytes_copied = 0x13 * 0x10 * 4;
    return 1;
}

int32_t gpm2_free_alt_allocation4a3cf0(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out) {
    if (in == 0 || wave343_begin(out) < 0) return -1;
    out->final_allocation_66e538 = (uint32_t)(uintptr_t)in->allocation;
    if (in->allocation != 0) {
        wave343_event(out, 0x539b94, (uint32_t)(uintptr_t)in->allocation, 0);
        out->final_allocation_66e538 = 0;
    }
    return 1;
}

int32_t gpm2_timer_state_cleanup4a3e30(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out) {
    if (in == 0 || wave343_begin(out) < 0) return -1;
    out->final_66d108 = in->dword_66d108;
    out->final_timer_67d824 = in->timer_67d824;
    if (in->dword_66d108 != 0) {
        out->final_66d108 = 0;
        if (in->timer_67d824 != 0) wave343_event(out, 0x720884, 0, in->timer_67d824);
        out->final_timer_67d824 = 0;
    }
    return 1;
}

int32_t gpm2_conditional_flag_set450010(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out) {
    uint8_t *table;
    uint32_t offset;
    if (in == 0 || wave343_begin(out) < 0) return -1;
    if (in->arg1 == -1) return 1;
    table = in->byte_6e8ef0 == 11 ? in->table : in->table2;
    offset = (uint32_t)in->arg1 * 0x40u;
    if (table == 0 || (uint64_t)offset + 4 > (in->byte_6e8ef0 == 11 ? in->table_capacity : in->table2_capacity)) return -1;
    table[offset] |= 1;
    out->final_flags = race_record_read_u32(table, (int32_t)offset);
    return 1;
}

int32_t gpm2_state_reset450a70(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i;
    if (in == 0 || wave343_begin(out) < 0) return -1;
    if (in->byte_690a04 != 0) {
        for (i = 0; i < 5; i++) out->final_values[i] = 0xffffffffu;
        out->final_values[5] = 0;
    }
    return 1;
}

int32_t gpm2_car_words_copy487020(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i;
    if (in == 0 || wave343_begin(out) < 0 || in->table == 0 || in->table_capacity < 0x26 * 0x606 + 0x504) return -1;
    for (i = 0; i < 0x27; i++) {
        uint32_t base = (uint32_t)i * 0x606;
        memmove(in->table + base + 0xc, in->table + base + 0x502, 2);
    }
    out->final_645dda = in->byte_6b1fac;
    out->final_638ba7 = in->byte_6b1ca2;
    return 1;
}

int32_t gpm2_conditional_nine_or_six487130(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out) {
    if (in == 0 || wave343_begin(out) < 0) return -1;
    out->result = (in->byte_66d3b6 < 2 && in->byte_645fca < 2) ? 9 : 6;
    return out->result;
}

int32_t gpm2_nested_table_predicate42b2c0(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t offset, value;
    if (in == 0 || wave343_begin(out) < 0 || in->table == 0 || in->table2 == 0) return -1;
    offset = (uint32_t)in->arg1 * 0xaeu;
    if ((uint64_t)offset >= in->table_capacity) return -1;
    value = in->table[offset];
    out->result = 1;
    if (value < 13) {
        uint32_t nested = value * 0xe78u;
        if ((uint64_t)nested >= in->table2_capacity) return -1;
        if (in->table2[nested] != 2) out->result = 0;
    }
    return out->result;
}

int32_t gpm2_pair_scan49d7a0(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out) {
    int32_t index = 0;
    if (in == 0 || wave343_begin(out) < 0 || in->table == 0) return -1;
    while (index < in->limit_66d3b4) {
        uint32_t offset = (uint32_t)index * 2u;
        if ((uint64_t)offset + 4 > in->table_capacity) return -1;
        if (race_record_read_s16(in->table, (int32_t)offset) == in->arg1 && race_record_read_s16(in->table, (int32_t)offset + 2) == in->arg2) {
            out->result = index;
            return index;
        }
        index += 2;
    }
    out->result = in->limit_66d3b4;
    return out->result;
}

static int32_t wave344_valid(const gpm2_wave344_in_t *in, uint32_t offset, uint32_t width) {
    return in != 0 && in->table != 0 && (uint64_t)offset + width <= in->table_capacity;
}

int32_t gpm2_nested_scaled_value4568d0(const gpm2_wave344_in_t *in) {
    int32_t index, value;
    if (in == 0 || in->table == 0 || in->table2 == 0) return 0;
    index = (int32_t)in->index_69eb24;
    if ((uint64_t)(uint32_t)index * 2 + 2 > in->table_capacity) return 0;
    index = race_record_read_s16(in->table, index * 2);
    if ((uint64_t)(uint32_t)index * 0x94 + 1 > in->table2_capacity) return 0;
    value = in->table2[(uint32_t)index * 0x94] + 1;
    return value * in->arg1 / 100;
}

int32_t gpm2_table_quotient_sum474e70(const gpm2_wave344_in_t *in) {
    uint32_t base, a, b, c, d;
    if (in == 0) return 0;
    base = (uint32_t)in->arg1 * 0xe78u;
    if (!wave344_valid(in, base + 0xc, 4)) return 0;
    a = race_record_read_u32(in->table, (int32_t)base);
    b = race_record_read_u32(in->table, (int32_t)base + 4);
    c = race_record_read_u32(in->table, (int32_t)base + 8);
    d = race_record_read_u32(in->table, (int32_t)base + 0xc);
    if (b == 0 || d == 0) return 0;
    return (int32_t)(a / b + c / d);
}

static int32_t wave344_scaled46(const gpm2_wave344_in_t *in) {
    uint32_t offset;
    int32_t value;
    if (in == 0) return 0;
    offset = (uint32_t)in->arg1 * 0x1b0u + (uint32_t)in->arg2 * 0x90u;
    if (!wave344_valid(in, offset, 2)) return 0;
    value = race_record_read_s16(in->table, (int32_t)offset) - in->base_69cefa;
    return value / 10;
}

int32_t gpm2_table_scaled_offset4e26c0(const gpm2_wave344_in_t *in) { return wave344_scaled46(in) + 0x37; }

int32_t gpm2_table_scaled_threshold4e2c60(const gpm2_wave344_in_t *in) { return wave344_scaled46(in) > 4; }

static int32_t wave344_empty_delay(int32_t count) {
    int32_t iterations = 0;
    while (count != 0 && iterations < 0x100000) {
        count--;
        iterations++;
    }
    return iterations;
}

int32_t gpm2_empty_delay53a1d0(const gpm2_wave344_in_t *in) { return in == 0 ? 0 : wave344_empty_delay(in->arg1); }

int32_t gpm2_empty_delay53da80(const gpm2_wave344_in_t *in) { return in == 0 ? 0 : wave344_empty_delay(in->arg1); }

int32_t gpm2_endian_bytes53b940(const gpm2_wave344_in_t *in) {
    if (!wave344_valid(in, 0x73, 1)) return 0;
    return (int32_t)((uint32_t)in->table[0x70] + ((((uint32_t)in->table[0x73] * 0x100u + in->table[0x72]) * 0x100u + in->table[0x71]) * 0x100u));
}

int32_t gpm2_conditional_word_subtract45c000(const gpm2_wave344_in_t *in) {
    uint32_t offset;
    int32_t value;
    if (in == 0) return 0;
    if (in->byte_66dc37 == 0 || in->word_645d02 != 5) return 1;
    offset = (uint32_t)in->arg1 * 0x62u;
    if (!wave344_valid(in, offset, 2)) return 0;
    value = race_record_read_s16(in->table, (int32_t)offset);
    if (value < in->arg2) return 0;
    race_record_write_s16(in->table, (int32_t)offset, (int16_t)(value - in->arg2));
    return 1;
}

int32_t gpm2_randomized_low_bound427750(const gpm2_wave344_in_t *in) {
    int32_t value;
    if (in == 0) return 0;
    value = 1 - in->arg1;
    if (value > 0x30) value = in->rand_result * 0x30 / 0x7fff;
    return value + 0x30;
}

int32_t gpm2_variable_subtract_sum476ab0(const gpm2_wave344_in_t *in) {
    uint32_t base;
    int32_t i, count, result = 100;
    if (in == 0) return 0;
    base = (uint32_t)in->arg1 * 0xe78u + (uint32_t)in->arg2 * 0x18u;
    if (!wave344_valid(in, base, 2)) return 0;
    count = race_record_read_s16(in->table, (int32_t)base);
    for (i = 0; i < count; i++) {
        if (!wave344_valid(in, base + 2 + (uint32_t)i * 2, 2)) return result;
        result -= race_record_read_s16(in->table, (int32_t)(base + 2 + (uint32_t)i * 2));
    }
    return result;
}

int32_t gpm2_scan_table41d4d0(const gpm2_wave344_in_t *in) {
    int32_t i;
    uint32_t base;
    if (in == 0) return -1;
    base = (uint32_t)(in->arg1 - 4) * 0x34u;
    for (i = 0; i < 13; i++) {
        uint32_t offset = base + (uint32_t)i * 0xe78u;
        if (!wave344_valid(in, offset, 1)) return 0xe;
        if ((uint32_t)in->table[offset] == (uint32_t)in->arg2) return i;
    }
    return 0xe;
}

int32_t gpm2_scan_dword_table44ff50(const gpm2_wave344_in_t *in) {
    int32_t i;
    if (in == 0) return -1;
    for (i = 0; i < in->limit_71760c; i++) {
        uint32_t offset = (uint32_t)i * 0x40u;
        if (!wave344_valid(in, offset, 4)) return -1;
        if ((int32_t)race_record_read_u32(in->table, (int32_t)offset) == in->arg1) return i;
    }
    return -1;
}

int32_t gpm2_count_type_filter452350(const gpm2_wave344_in_t *in) {
    int32_t i, total = 0;
    if (!wave344_valid(in, 12 * 0xe78 + 6, 1)) return 0;
    for (i = 0; i < 13; i++) {
        uint32_t offset = (uint32_t)i * 0xe78u;
        if (in->table[offset] == (uint8_t)in->arg1 && in->table[offset + 6] != 2) total++;
    }
    return total;
}

int32_t gpm2_table_ratios_reset4724d0(const gpm2_wave344_in_t *in) {
    int32_t i;
    if (!wave344_valid(in, 12 * 0xe78 + 0x14, 4)) return -1;
    for (i = 0; i < 13; i++) {
        uint32_t base = (uint32_t)i * 0xe78u;
        race_record_write_u32(in->table, (int32_t)base, 0);
        race_record_write_u32(in->table, (int32_t)base + 4, 0);
        race_record_write_u32(in->table, (int32_t)base + 8, 0);
        race_record_write_u32(in->table, (int32_t)base + 0xc, 1);
        race_record_write_u32(in->table, (int32_t)base + 0x10, 1);
        race_record_write_u32(in->table, (int32_t)base + 0x14, 1);
    }
    return 1;
}

int32_t gpm2_scan_type5_4cf360(const gpm2_wave344_in_t *in) {
    int32_t i;
    if (!wave344_valid(in, 12 * 0xe78, 1)) return -1;
    for (i = 0; i < 13; i++) if (in->table[(uint32_t)i * 0xe78] == 5) return i;
    return -1;
}

static int32_t wave345_begin(gpm2_wave343_out_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

static void wave345_event(gpm2_wave343_out_t *out, uint32_t helper, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    gpm2_ui_wave336_event_t *event;
    if (out->event_count < 0 || out->event_count >= 320) return;
    event = out->events + out->event_count++;
    memset(event, 0, sizeof(*event));
    event->helper = helper;
    event->args[0] = a0; event->args[1] = a1; event->args[2] = a2;
    event->args[3] = a3; event->args[4] = a4; event->args[5] = a5;
}

static int32_t wave345_ok(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    return in != 0 && wave345_begin(out) == 1;
}

int32_t gpm2_forward_type2_4555a0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_ok(in, out)) return -1;
    wave345_event(out, 0x4555d0, 2, (uint32_t)in->arg[0], (uint32_t)in->arg[1], (uint32_t)in->arg[2], 1, 0);
    return 1;
}

int32_t gpm2_load_mbex42cbf0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_ok(in, out)) return -1;
    wave345_event(out, 0x403340, 0x716328, 0x6f7378, 0x3de0, 0, 0, 0);
    return 1;
}

int32_t gpm2_forward_five44b000(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_ok(in, out)) return -1;
    wave345_event(out, 0x409ad0, (uint32_t)in->arg[0], (uint32_t)in->arg[1], (uint32_t)in->arg[2], (uint32_t)in->arg[3], (uint32_t)in->arg[4], 0);
    return 1;
}

int32_t gpm2_load_hotbutts42bf40(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_ok(in, out)) return -1;
    wave345_event(out, 0x403340, 0x7162e8, 0x6f7350, 0xd480, 0, 0, 0);
    return 1;
}

int32_t gpm2_load_mainbutt42cbc0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_ok(in, out)) return -1;
    wave345_event(out, 0x403340, 0x716318, 0x6be73c, 0xce40, 0, 0, 0);
    return 1;
}

int32_t gpm2_invoke_active47a030(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_ok(in, out)) return -1;
    wave345_event(out, 0x47a060, (uint32_t)in->value_6dc7e0, 0, (uint32_t)in->value_69c99c, 0xffffffffu, 1, 0);
    return 1;
}

static int32_t wave345_format(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out, uint32_t first, uint32_t result, uint32_t third, uint32_t fourth) {
    if (!wave345_ok(in, out)) return -1;
    wave345_event(out, 0x4a6450, first, result, third, fourth, 0, 0);
    return (int32_t)result;
}

int32_t gpm2_format_state4a63f0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) { return wave345_format(in, out, (uint32_t)in->value_69c874, 0x69eaf0, (uint32_t)in->arg[0], (uint32_t)in->arg[1]); }
int32_t gpm2_format_state4a6420(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) { return wave345_format(in, out, (uint32_t)in->value_69c874, 0x69eb10, (uint32_t)in->arg[0], (uint32_t)in->arg[1]); }
int32_t gpm2_format_mode4a6370(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) { return wave345_format(in, out, (uint32_t)in->value_697438, 0x69eaf0, 0x718b5c, (uint32_t)in->arg[0]); }
int32_t gpm2_format_mode4a63b0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) { return wave345_format(in, out, (uint32_t)in->value_697438, 0x69eb10, 0x718b60, (uint32_t)in->arg[0]); }

int32_t gpm2_draw_team_cell45f640(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t cell;
    if (!wave345_ok(in, out)) return -1;
    cell = (uint32_t)(in->value_69c994 * 0x1b0 + in->value_69c998 * 0x90 + 0x6b47ea);
    wave345_event(out, 0x406de0, cell, 0x21, 0xd7, 0, 0xb, 0);
    return 1;
}

int32_t gpm2_hash_mixer53a220(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t offset;
    uint16_t value;
    if (!wave345_ok(in, out) || in->table == 0) return 0;
    offset = ((uint32_t)(in->arg[1] & 0xff) * 2u) ^ (((uint32_t)(uint16_t)in->arg[0] >> 7) & 0xfffffffeu);
    if ((uint64_t)offset + 2 > in->table_capacity) return 0;
    value = (uint16_t)race_record_read_u32(in->table, (int32_t)offset);
    out->result = (uint16_t)(value ^ ((uint16_t)in->arg[0] << 8));
    return out->result;
}

int32_t gpm2_chain_pair4428c0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_ok(in, out)) return -1;
    wave345_event(out, 0x4428f0, (uint32_t)in->arg[0], 0, 0, 0, 0, 0);
    wave345_event(out, 0x442b50, (uint32_t)in->arg[0], 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_clear_and_refresh494860(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_ok(in, out)) return -1;
    wave345_event(out, 0x49d850, 0, 0, 0x280, 400, 0, 0);
    wave345_event(out, 0x481230, 0, 0, 0, 0, 0, 0);
    return 1;
}

static int32_t wave345_mode29(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out, uint32_t helper, uint32_t a0, uint32_t a1) {
    if (!wave345_ok(in, out)) return -1;
    wave345_event(out, 0x40bd30, 0x1d, 0, 0, 0, 0, 0);
    wave345_event(out, helper, a0, a1, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_mode29_draw4d2660(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) { return wave345_mode29(in, out, 0x4d2dd0, (uint32_t)in->value_69c994, 0); }
int32_t gpm2_mode29_bytes4de820(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) { return wave345_mode29(in, out, 0x4d85a0, in->byte_5c9489, in->byte_5c9488); }
int32_t gpm2_mode29_values4d7af0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) { return wave345_mode29(in, out, 0x4d85a0, (uint32_t)in->value_6dc7e0, (uint32_t)in->value_69c99c); }

int32_t gpm2_load_radgfx477e70(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_ok(in, out)) return -1;
    wave345_event(out, 0x403340, 0x717e7c, 0x6e8ed0, 5000, 0, 0, 0);
    wave345_event(out, 0x477ea0, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_paired_draw473050(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_ok(in, out)) return -1;
    wave345_event(out, 0x473090, (uint32_t)in->arg[0], (uint32_t)in->arg[1], 0, (uint32_t)in->arg[3], 0, 0);
    wave345_event(out, 0x472f60, (uint32_t)in->arg[2], (uint32_t)in->arg[3], 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_name_copy44f4a0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t offset;
    size_t length;
    if (!wave345_ok(in, out) || in->table == 0 || in->string == 0) return -1;
    offset = (uint32_t)in->arg[0] * 0x32u;
    length = strlen(in->string) + 1;
    if ((uint64_t)offset + length > in->table_capacity) return -1;
    memcpy(in->table + offset, in->string, length);
    wave345_event(out, 0x44eb90, (uint32_t)in->arg[0], 0, 0, 0, 0, 0);
    out->bytes_copied = (int32_t)length;
    return 1;
}

int32_t gpm2_qualdlog_draw494050(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_ok(in, out)) return -1;
    wave345_event(out, 0x411d80, 0x718938, 0x34, 0, 0, 0, 0);
    wave345_event(out, 0x406de0, 0x661140, 0x14, 0x78, 0, 0xdc, 0);
    return 1;
}

int32_t gpm2_copy_framebuffer_pixel49d810(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t offset;
    if (!wave345_ok(in, out) || in->source == 0 || in->dest == 0) return -1;
    offset = (uint32_t)in->arg[1] * 0x280u + (uint32_t)in->arg[0];
    if ((uint64_t)offset >= in->copy_capacity) return -1;
    in->dest[offset] = in->source[offset];
    return 1;
}

static int32_t wave345_button_call(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out, uint32_t helper) {
    if (!wave345_ok(in, out)) return 0;
    wave345_event(out, helper, (uint32_t)in->arg[0], (uint32_t)in->arg[1], (uint32_t)in->arg[2], (uint32_t)in->arg[3], (uint32_t)in->arg[4], 0);
    return in->count_71760c > 0 && in->table != 0 && (uint64_t)(uint32_t)(in->count_71760c - 1) * 0x40u + 0x1c <= in->table_capacity;
}

int32_t gpm2_button_kind9_44e980(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_button_call(in, out, 0x44e800)) return -1;
    race_record_write_u32(in->table, (in->count_71760c - 1) * 0x40, 9);
    return 1;
}

int32_t gpm2_button_payload44e7c0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_button_call(in, out, 0x44e800)) return -1;
    race_record_write_u32(in->table, (in->count_71760c - 1) * 0x40 + 0x18, (uint32_t)in->arg[5]);
    return 1;
}

int32_t gpm2_button_kind11_44e780(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_button_call(in, out, 0x44e7c0)) return -1;
    race_record_write_u32(in->table, (in->count_71760c - 1) * 0x40, 0xb);
    return 1;
}

int32_t gpm2_button_kind10_44e9c0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave345_button_call(in, out, 0x44e800)) return -1;
    race_record_write_u32(in->table, (in->count_71760c - 1) * 0x40, 10);
    out->final_flags = in->flags_690a00 | 0x10;
    return 1;
}

static int32_t wave346_ok(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    return in != 0 && wave345_begin(out) == 1;
}

int32_t gpm2_conditional_refresh444db0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    if (in->mode_717610 == 1) wave345_event(out, 0x444fd0, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_mode13_chain47e7d0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    wave345_event(out, 0x47e770, 0, 0, 0, 0, 0, 0);
    wave345_event(out, 0x40bd30, 0xd, 0, 0, 0, 0, 0);
    wave345_event(out, 0x47e8e0, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_shutdown_chain4a8f00(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    wave345_event(out, 0x4f50e0, 0, 0, 0, 0, 0, 0);
    wave345_event(out, 0x4ab0e0, 0, 0, 0, 0, 0, 0);
    out->final_values[0] = 1;
    return 1;
}

int32_t gpm2_timed_draw465570(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    wave345_event(out, 0x411d00, 0, 0, 0, 0, 0, 0);
    out->final_values[0] = 10;
    wave345_event(out, 0x403d00, (uint32_t)in->arg[0], 0x140, 4, 7, 0, 0);
    return 1;
}

int32_t gpm2_restore_video44ea90(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    wave345_event(out, 0x509e50, 0x7f02, 0, 0, 0, 0, 0);
    wave345_event(out, 0x44ead0, (uint32_t)in->arg[0], 0, 0, 0, 0, 0);
    wave345_event(out, 0x509e50, 0x7f00, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_dialog_setup44e0e0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    out->final_values[0] = 1;
    wave345_event(out, 0x4f50e0, 0, 0, 0, 0, 0, 0);
    wave345_event(out, 0x44e120, (uint32_t)in->arg[0], (uint32_t)in->arg[1], (uint32_t)in->arg[2], 1, 0, 0);
    return 1;
}

int32_t gpm2_load_helmet414540(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    wave345_event(out, 0x414580, (uint32_t)in->arg[0], 0, 0, 0, 0, 0);
    wave345_event(out, 0x403460, 0x715cf4, 0x713cf0, 0x1000, (uint32_t)in->helper_result[0], 0, 0);
    return 1;
}

int32_t gpm2_triple_draw443340(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    wave345_event(out, 0x407d40, (uint32_t)in->arg[0], 0, 0, 0, 0, 0);
    wave345_event(out, 0x409ad0, (uint32_t)in->arg[1], (uint32_t)in->arg[2], (uint32_t)in->arg[3], 0x10, (uint32_t)in->arg[4], 0);
    wave345_event(out, 0x4039a0, (uint32_t)in->arg[0], (uint32_t)in->arg[1], (uint32_t)in->arg[2], 0, 0, 0);
    return 1;
}

int32_t gpm2_conditional_mode11_4cf1b0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    if (in->mode_717610 == 1) {
        out->final_values[0] = 0xb;
        wave345_event(out, 0x4e4e90, 0, 0, 0, 0, 0, 0);
    }
    return 1;
}

int32_t gpm2_set_editor_index43be10(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    if ((int8_t)in->arg[0] != -1) out->final_values[0] = (int16_t)in->arg[0];
    wave345_event(out, 0x44ead0, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_conditional_sound_restore494090(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    if (in->state_715090 == 0) {
        wave345_event(out, 0x406e20, 0, 0, 0, 0, 0, 0);
        wave345_event(out, 0x509e50, 0x7f02, 0, 0, 0, 0, 0);
    }
    return 1;
}

int32_t gpm2_zero_input_write44c7c0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    if (in->arg[0] == 0) wave345_event(out, 0x506c40, 0xf, 0, 0xfe, 0, 0x44c7c0, 1);
    return 1;
}

int32_t gpm2_write_four_and_refresh4d65c0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    wave345_event(out, 0x506c40, 0xfc, 0, 0xfe, 0, 0x4d65c0, 4);
    wave345_event(out, 0x4d6600, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_loop_five_slots41b640(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i;
    if (!wave346_ok(in, out)) return -1;
    for (i = 1; i < 6; i++) wave345_event(out, 0x41d970, (uint32_t)i, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_loop_three_rows46eeb0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i;
    if (!wave346_ok(in, out)) return -1;
    for (i = 0; i < 3; i++) wave345_event(out, 0x46ee00, (uint32_t)in->arg[0], (uint32_t)i, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_conditional_menu_close44ac00(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    if (in->byte_6e8ef0 == 10 && in->callback_6be6f0 == 0x44a4c0) {
        wave345_event(out, 0x406e20, 0, 0, 0, 0, 0, 0);
        wave345_event(out, 0x44ac50, (uint32_t)in->value_697444, 2, 0, 0, 0, 0);
    }
    return 1;
}

int32_t gpm2_two_line_measure4e4810(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    wave345_event(out, 0x4039a0, (uint32_t)in->arg[0], (uint32_t)in->arg[2], (uint32_t)in->arg[3], 4, 0, 0);
    wave345_event(out, 0x4039a0, (uint32_t)in->arg[1], (uint32_t)(in->helper_result[0] + 3), (uint32_t)in->arg[3], 6, 0, 0);
    out->result = in->helper_result[1];
    return out->result;
}

int32_t gpm2_conditional_restore4a2050(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    wave345_event(out, 0x4f5540, 0, 0, 0, 0, 0, 0);
    wave345_event(out, 0x4a2100, (uint32_t)in->arg[0], 0, 0, 0, 0, 0);
    if (in->arg[1] != 0) wave345_event(out, 0x4f55b0, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_editor_index_chain43d670(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    if ((int8_t)in->arg[0] != -1) {
        out->final_values[0] = (int16_t)in->arg[0];
        wave345_event(out, 0x43d790, 0, 0, 0, 0, 0, 0);
    }
    wave345_event(out, 0x43cf50, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_conditional_rect44f4e0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave346_ok(in, out)) return -1;
    wave345_event(out, 0x405af0, 4, 0, 0, 0, 0, 0);
    wave345_event(out, 0x407920, 0, 0, 0, 0, 0, 0);
    if (((uint8_t)in->arg[0] & 4) == 0) wave345_event(out, 0x44d670, 0, 0, 0x280, 0x1cb, 0, 0);
    return 1;
}

int32_t gpm2_selected_scroll517140(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    int32_t index;
    if (!wave346_ok(in, out)) return -1;
    wave345_event(out, 0x44fce0, 0, 0, 0, 0, 0, 0);
    index = in->helper_result[0];
    if (index != 9999) {
        uint32_t offset = (uint32_t)index * 0x40u;
        int32_t value;
        if (in->table == 0 || (uint64_t)offset + 4 > in->table_capacity) return -1;
        value = (int32_t)race_record_read_u32(in->table, (int32_t)offset);
        wave345_event(out, 0x512ff0, (uint32_t)(value + 400), 0, 0, 0, 0, 0);
    }
    return 1;
}

static int32_t wave346_mark_six(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out, uint8_t value) {
    int32_t i;
    uint32_t base;
    if (!wave346_ok(in, out) || in->table == 0) return -1;
    base = (uint32_t)in->arg[0] * 0xe78u + (uint32_t)in->arg[1];
    for (i = 0; i < 6; i++) {
        if ((uint64_t)base + (uint32_t)i * 3 >= in->table_capacity) return -1;
        in->table[base + (uint32_t)i * 3] = value;
    }
    wave345_event(out, 0x46efc0, (uint32_t)in->arg[0], (uint32_t)in->arg[1], 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_mark_six_one46ed50(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) { return wave346_mark_six(in, out, 1); }
int32_t gpm2_mark_six_zero46ee00(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) { return wave346_mark_six(in, out, 0); }

int32_t gpm2_default_driver42a010(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    static const char name[] = "Malcolm Dugdale";
    uint32_t row;
    if (!wave346_ok(in, out) || in->table == 0) return -1;
    row = (uint32_t)in->value_6dc7e0 * 0xe78u;
    if ((uint64_t)row + sizeof(name) >= in->table_capacity) return -1;
    memcpy(in->table + row + 1, name, sizeof(name));
    in->table[row] = 0;
    out->final_values[0] = 4;
    out->final_values[1] = 0;
    wave345_event(out, 0x424860, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_time_serial53d950(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out) {
    int32_t serial;
    if (!wave346_ok(in, out)) return -1;
    wave345_event(out, 0x53d610, (uint32_t)in->arg[0], (uint32_t)in->arg[1], (uint32_t)in->arg[2], 0, 0, 0);
    serial = in->helper_result[0] - 0x253d8c;
    out->result = serial >= 0 ? in->arg[3] * 0xe10 + serial * 0x15180 + in->arg[4] * 0x3c + in->arg[5] : 0;
    return out->result;
}

static int32_t wave347_ok(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    return in != 0 && wave345_begin(out) == 1;
}

static int32_t wave347_mem(const gpm2_wave347_in_t *in, uint32_t offset, uint32_t width) {
    return in->table != 0 && (uint64_t)offset + width <= in->table_capacity;
}

int32_t gpm2_date_serial53d610(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    int32_t a, b, c;
    if (!wave347_ok(in, out)) return 0;
    a = (0xe - in->arg[1]) / 0xc;
    b = ((in->arg[1] - 0xe) / 0xc + in->arg[0] + 0x12c0) * 0x5b5;
    c = (((a - in->arg[0]) - 0x1324) / 100) * 3;
    b = (b + ((b >> 31) & 3)) >> 2;
    c = (c + ((c >> 31) & 3)) >> 2;
    out->result = b + c + ((in->arg[1] + a * 0xc - 2) * 0x16f) / 0xc - 0x7d4b + in->arg[2];
    return out->result;
}

int32_t gpm2_path_basename53c460(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    const char *p;
    if (!wave347_ok(in, out) || in->string == 0) return -1;
    p = strrchr(in->string, '\\');
    if (p == 0) p = strrchr(in->string, ':');
    out->result = p == 0 ? 0 : (int32_t)(p + 1 - in->string);
    return out->result;
}

int32_t gpm2_table_entry_address408860(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    int8_t index;
    if (!wave347_ok(in, out)) return 0;
    index = (int8_t)in->arg[0];
    out->result = (index >= 0 && index < 0x4f) ? 0x6b1620 + index * 0x15 : 0x6b3940 + (int8_t)(-1 - index) * 0x14;
    return out->result;
}

int32_t gpm2_collect_active41a8f0(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i, count = 0;
    if (!wave347_ok(in, out) || in->table == 0 || in->dest == 0) return -1;
    for (i = 0; i < 0x4e; i++) {
        uint32_t base = (uint32_t)i * 0xaeu;
        if ((uint64_t)base + 0x6a >= in->table_capacity) return -1;
        if (in->table[base + 0x6a] != 0 && in->table[base] < 0xd) {
            if ((uint32_t)count >= in->dest_capacity) return -1;
            in->dest[count++] = (uint8_t)i;
        }
    }
    out->result = count;
    return count;
}

int32_t gpm2_random_lock464470(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    int32_t result;
    if (!wave347_ok(in, out)) return -1;
    result = !(in->rand_result * 10 / 0x7fff < 4 || in->byte_680396 == 1);
    if (result == 0) out->final_values[0] = 1;
    else out->final_values[0] = in->byte_680396;
    out->result = result;
    return result;
}

int32_t gpm2_available_bits4c9870(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i;
    uint32_t matrix, flags;
    uint16_t value = 0;
    if (!wave347_ok(in, out) || in->table == 0 || in->table2 == 0) return -1;
    matrix = (uint32_t)in->arg[0] * 0x1b0u + (uint32_t)in->arg[1] * 0x90u;
    flags = (uint32_t)in->arg[0] * 0xe78u;
    if (!wave347_mem(in, flags + 8, 1) || (uint64_t)matrix + 2 > in->table2_capacity) return -1;
    race_record_write_u32(in->table2, (int32_t)matrix, race_record_read_u32(in->table2, (int32_t)matrix) & 0xffff0000u);
    for (i = 0; i < 9; i++) if (((1u << i) & in->mask_69cefc) == 0 && in->table[flags + i] != 0) value = (uint16_t)(value | (uint16_t)(1u << i));
    race_record_write_u32(in->table2, (int32_t)matrix, (race_record_read_u32(in->table2, (int32_t)matrix) & 0xffff0000u) | value);
    return 1;
}

int32_t gpm2_race_words_reset52bc30(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i;
    if (!wave347_ok(in, out) || in->table == 0 || in->table_capacity < 0x5e) return -1;
    for (i = 0; i < 3; i++) race_record_write_s16(in->table, i * 2, -1);
    race_record_write_s16(in->table, 0xa + 0x27 * 2, -1);
    race_record_write_s16(in->table, 6, 0);
    race_record_write_s16(in->table, 8, 0);
    race_record_write_s16(in->table, 0x5c, 0);
    return 1;
}

int32_t gpm2_lookup_rect409ba0(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    int32_t x, y;
    if (!wave347_ok(in, out) || in->dest == 0 || in->table == 0) return -1;
    for (y = 0; y < in->arg[3]; y++) for (x = 0; x < in->arg[2]; x++) {
        uint32_t pos = (uint32_t)(in->arg[1] + y) * 0x280u + (uint32_t)in->arg[0] + (uint32_t)x;
        uint32_t lookup;
        if ((uint64_t)pos >= in->dest_capacity) return -1;
        lookup = (uint32_t)in->arg[4] + in->dest[pos];
        if ((uint64_t)lookup >= in->table_capacity) return -1;
        in->dest[pos] = in->table[lookup];
    }
    return 1;
}

int32_t gpm2_distance_defaults430c60(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i;
    if (!wave347_ok(in, out) || in->table == 0 || in->table_capacity < 0x1a2) return -1;
    for (i = 0; i < 0x10; i++) race_record_write_u32(in->table, i * 0x20, (race_record_read_u32(in->table, i * 0x20) & 0xffff0000u) | 1000);
    race_record_write_s16(in->table, 0, 1500);
    race_record_write_s16(in->table, 0xc0, 1400);
    race_record_write_s16(in->table, 0x160, 1300);
    race_record_write_s16(in->table, 0x40, 1300);
    race_record_write_s16(in->table, 0x180, 1300);
    race_record_write_s16(in->table, 0x1a0, 1300);
    race_record_write_s16(in->table, 0x100, 1100);
    return 1;
}

int32_t gpm2_editor_mode_costs43d790(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave347_ok(in, out)) return -1;
    if (in->mode_716250 == 0) { out->final_values[0] = 0x24; out->final_values[1] = 0x24; }
    else if (in->mode_716250 == 1) { out->final_values[0] = 0x7b; out->final_values[1] = 0xa3; }
    else if (in->mode_716250 == 2) { out->final_values[0] = 0x7c; out->final_values[1] = 0xa5; }
    return 1;
}

int32_t gpm2_car_status_boolean4aba40(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t offset;
    int32_t value;
    if (!wave347_ok(in, out) || in->table == 0) return 0;
    offset = (uint32_t)in->base_638ba8 + (uint32_t)in->arg[0] * 0x606u + 6;
    if (!wave347_mem(in, offset, 2)) return 0;
    value = race_record_read_s16(in->table, (int32_t)offset);
    out->result = (int32_t)((uint32_t)value & 0xffffff00u);
    if (value == 0x84 || value == 0x85 || value == 0x86) out->result |= 1;
    return out->result;
}

int32_t gpm2_weighted_staff_score4c1580(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    int32_t index, i, result;
    uint32_t base;
    if (!wave347_ok(in, out) || in->table == 0) return 0;
    index = in->arg[0];
    if (index < 0 || index > 0x1f) index = 0;
    base = (uint32_t)index * 0x4cu;
    if (!wave347_mem(in, base + 0x14, 2)) return 0;
    result = (int8_t)in->table[base] * 0x32;
    for (i = 0; i < 5; i++) result += race_record_read_s16(in->table, (int32_t)base + 0xc + i * 2) * (i + 1) * 0x14;
    out->result = result;
    return result;
}

int32_t gpm2_table_predicate429720(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t base;
    if (!wave347_ok(in, out)) return 0;
    base = (uint32_t)in->arg[0] * 0xaeu;
    if (!wave347_mem(in, base + 8, 1)) return 0;
    out->result = in->table[base] >= 0xe || in->table[base + 8] < 9;
    return out->result;
}

int32_t gpm2_all_zero_scan464eb0(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i;
    uint32_t base;
    if (!wave347_ok(in, out)) return 0;
    base = (uint32_t)in->arg[0] * 0x1b0u + (uint32_t)in->arg[1] * 0x90u;
    for (i = 0; i < 0x13; i++) {
        if (!wave347_mem(in, base + (uint32_t)i * 2, 2)) return 0;
        if (race_record_read_s16(in->table, (int32_t)(base + (uint32_t)i * 2)) != 0) return 0;
    }
    return 1;
}

int32_t gpm2_cost_threshold49d1f0(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t base;
    int32_t limit;
    if (!wave347_ok(in, out)) return 0;
    base = (uint32_t)in->arg[0] * 0x1b0u + (uint32_t)in->arg[1] * 0x90u;
    if (!wave347_mem(in, base + 0x28, 2)) return 0;
    limit = in->table[base] * 0x19 + 0x294;
    if (race_record_read_s16(in->table, (int32_t)base + 0x28) == 6) limit += 10;
    else if (race_record_read_s16(in->table, (int32_t)base + 0x28) == 5) limit += 20;
    out->result = in->arg[2] <= limit;
    return out->result;
}

int32_t gpm2_range_class4d1da0(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave347_ok(in, out)) return -1;
    out->result = in->arg[0] < 0x3d ? (in->arg[0] < 0x1f ? 2 : 1) : 0;
    return out->result;
}

int32_t gpm2_bit8_toggle40e580(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    uint16_t flags;
    if (!wave347_ok(in, out)) return -1;
    flags = (uint16_t)in->arg[0];
    if ((flags & 8) != 0) flags = (uint16_t)(flags & 0xfff7);
    else {
        flags = (uint16_t)(flags | 8);
        out->final_values[1] = out->final_values[2] = out->final_values[3] = out->final_values[4] = 0;
    }
    out->final_values[0] = flags;
    return 1;
}

int32_t gpm2_finance_cost4cff40(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out) {
    int32_t result;
    uint32_t matrix;
    if (!wave347_ok(in, out)) return 0;
    result = in->byte_6adb1e * 10000 + 250000;
    matrix = (uint32_t)in->arg[0] * 0x1b0u + (uint32_t)in->arg[1] * 0x90u;
    if (in->arg[1] < 3 && wave347_mem(in, matrix, 2) && race_record_read_s16(in->table, (int32_t)matrix) == -1) {
        uint32_t row = (uint32_t)in->arg[0] * 0xe78u;
        uint32_t type;
        if (in->dest == 0 || in->table2 == 0 || (uint64_t)row >= in->dest_capacity) return result;
        type = in->dest[row];
        if ((uint64_t)type * 0x20 + 4 <= in->table2_capacity) result += (int32_t)race_record_read_u32(in->table2, (int32_t)(type * 0x20));
    }
    out->result = result;
    return result;
}

static int32_t wave348_ok(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { return in != 0 && wave345_begin(out) == 1; }
int32_t gpm2_race_mode_select467da0(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { if (!wave348_ok(in,out)) return -1; wave345_event(out,0x465780,(uint32_t)(in->state1==1?4:3),0,0,0,0,0); return 1; }
int32_t gpm2_mainmenu_reset449e00(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { if (!wave348_ok(in,out)) return -1; wave345_event(out,0x40fba0,10,0,0,0,0,0); wave345_event(out,0x4126e0,0,0,0,0,0,0); wave345_event(out,0x44d6a0,0,0,0x280,0x1cc,0,0); out->final_values[0]=out->final_values[1]=0; wave345_event(out,0x449e50,0,0,0,0,0,0); return 1; }
int32_t gpm2_track_edit_select4d6120(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { if (!wave348_ok(in,out)) return -1; if(in->arg[0]==0)wave345_event(out,0x4ce500,0,0,0,0,0,0); else if(in->arg[0]==1){uint32_t o=(uint32_t)in->state2*0xe78u;if(in->table==0||(uint64_t)o+4>in->table_capacity)return -1;race_record_write_u32(in->table,(int32_t)o,0);} return 1; }
int32_t gpm2_mode99_slot_loop43fe10(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { int32_t i;if(!wave348_ok(in,out))return -1;wave345_event(out,0x40bd30,99,0,0,0,0,0);wave345_event(out,0x411340,1,0,0,0,0,0);for(i=0;i<0x18;i++)wave345_event(out,0x43fe60,(uint32_t)i,0,0,0,0,0);return 1; }
int32_t gpm2_track_redraw_loop4d62f0(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { int32_t i;if(!wave348_ok(in,out))return -1;wave345_event(out,0x412760,0,0,0,0,0,0);for(i=0;i<in->count;i++)wave345_event(out,0x4d64d0,(uint32_t)i,0,0,0,0,0);wave345_event(out,0x4d6340,0,0,0,0,0,0);return 1; }
int32_t gpm2_track_timer_cleanup4d6600(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { if(!wave348_ok(in,out))return -1;if(in->state1!=0&&in->state2!=0){wave345_event(out,0x720884,0,(uint32_t)in->state1,0,0,0,0);out->final_values[0]=0;}else out->final_values[0]=(uint32_t)in->state1;wave345_event(out,0x40b0a0,0,0,0,0,0,0);return 1; }
int32_t gpm2_conditional_car_loop48a030(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { int32_t i;if(!wave348_ok(in,out))return -1;if((in->flag&8)!=0)for(i=0;(uint16_t)i<in->limit;i++)wave345_event(out,0x48a090,(uint32_t)(uint8_t)i,0,0,0,0,0);return 1; }
int32_t gpm2_matching_buttons44ffb0(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { int32_t i;if(!wave348_ok(in,out)||in->table==0)return -1;for(i=0;i<in->count;i++){uint32_t o=(uint32_t)i*0x40u;if((uint64_t)o+4>in->table_capacity)return -1;if((int32_t)race_record_read_u32(in->table,(int32_t)o)==in->arg[0])wave345_event(out,0x450270,(uint32_t)i,(uint32_t)in->arg[1],0,0,0,0);}return 1; }
int32_t gpm2_three_zero_scan464e40(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { int32_t i;if(!wave348_ok(in,out))return -1;for(i=0;i<3;i++){wave345_event(out,0x464eb0,(uint32_t)in->arg[0],(uint32_t)i,0,0,0,0);if(in->helper_result[i]==0)return 0;}return 1; }
int32_t gpm2_nested_pair_loop430b50(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { int32_t a,b;if(!wave348_ok(in,out))return -1;for(a=0;a<13;a++)for(b=0;b<3;b++)wave345_event(out,0x430bb0,(uint32_t)a,(uint32_t)b,0,0,0,0);return 1; }
int32_t gpm2_mtcstrip_mode10_429f90(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { if(!wave348_ok(in,out))return -1;if(in->state1==10){wave345_event(out,0x411d80,0x715f44,0x24,0,0,0,0);out->final_values[0]=10;wave345_event(out,0x7208a0,0x2210,0x6dace0,0xff,0,0,0);wave345_event(out,0x403d00,0x6dace0,300,4,7,0,0);}return 1; }
int32_t gpm2_track_dialog_setup4d6290(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { if(!wave348_ok(in,out))return -1;wave345_event(out,0x40fba0,0xb,0,0,0,0,0);wave345_event(out,0x4126e0,0,0,0,0,0,0);wave345_event(out,0x44e0e0,0x4d62f0,0x4d65c0,0x4d6660,0,0,0);wave345_event(out,0x44ead0,0,0,0,0,0,0);out->final_values[0]=0x4d6e60;out->final_values[1]=(uint32_t)in->helper_result[0];wave345_event(out,0x720880,0,1,500,0x4d6e60,0,0);return 1; }
int32_t gpm2_pit_resources4618a0(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { if(!wave348_ok(in,out))return -1;out->final_values[0]=0;out->final_values[1]=9;out->final_values[2]=(uint32_t)in->state1;wave345_event(out,0x403340,0x717a50,(uint32_t)in->state1,0x7bc0,0,0,0);wave345_event(out,0x403340,0x717a60,0x6f7344,0xa00,0,0,0);wave345_event(out,0x461900,0,0,0,0,0,0);return 1; }
int32_t gpm2_button_row_loop42a450(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { int32_t i;if(!wave348_ok(in,out))return -1;wave345_event(out,0x44af20,(uint32_t)(in->state1+0x14),0x41,(uint32_t)(in->state2-0x28),0xee,1,0);for(i=2;i<in->count;i++)wave345_event(out,0x42a4c0,(uint32_t)i,0,0,0,0,0);wave345_event(out,0x42a680,0,0,0,0,0,0);return 1; }
int32_t gpm2_sponsor_branch47b000(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { if(!wave348_ok(in,out))return -1;if(in->state1==0)wave345_event(out,0x406e20,0,0,0,0,0,0);else{wave345_event(out,0x406e20,4,0,0,0,0,0);wave345_event(out,0x47bb50,0,0,0,0,0,0);}return 1; }
int32_t gpm2_sponsor_branch47c640(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { if(!wave348_ok(in,out))return -1;if(in->state1==0)wave345_event(out,0x406e20,0,0,0,0,0,0);else{wave345_event(out,0x406e20,4,0,0,0,0,0);wave345_event(out,0x47a9f0,0,0,0,0,0,0);}return 1; }
int32_t gpm2_sound_branch428180(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { if(!wave348_ok(in,out))return -1;wave345_event(out,0x406e20,0,0,0,0,0,0);wave345_event(out,0x41d550,(uint32_t)(in->state1==0),0,0,0,0,0);return 1; }
int32_t gpm2_sound_menu_branch4289f0(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { if(!wave348_ok(in,out))return -1;if(in->state1==0){wave345_event(out,0x406e20,4,0,0,0,0,0);wave345_event(out,0x429910,0,0,0,0,0,0);}else if(in->state1==1)wave345_event(out,0x406e20,0,0,0,0,0,0);return 1; }
int32_t gpm2_callback_branch46ec20(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { if(!wave348_ok(in,out))return -1;if(in->state1==0x4544d0)wave345_event(out,0x453b20,0,0,0,0,0,0);else if(in->state1==0x457870)wave345_event(out,0x453a20,0,0,0,0,0,0);wave345_event(out,0x44ea90,0,0,0,0,0,0);return 1; }
int32_t gpm2_icon_draw46af70(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out) { if(!wave348_ok(in,out))return -1;if(in->arg[0]!=0)wave345_event(out,0x49d850,8,0xca,0xe,0xaa,0,0);wave345_event(out,0x4091c0,1,8,(uint32_t)in->state1,0x10,0xc,(uint32_t)(in->state2+0x9060));if(in->arg[0]!=0)wave345_event(out,0x44d6a0,8,0xca,0xe,0xaa,0,0);return 1; }
static int32_t wave355_ok(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){return in!=0&&wave345_begin(out)==1;}
int32_t gpm2_table_forward_screen46f210(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){uint32_t r,o;if(!wave355_ok(in,out)||in->table==0)return -1;r=(uint32_t)in->arg[0];o=r*0x40u;if((uint64_t)r*0x10+12>in->table_capacity||(uint64_t)o+0x24>in->table_capacity)return -1;out->final_values[0]=race_record_read_u32(in->table,r*0x10);out->final_values[1]=race_record_read_u32(in->table,r*0x10+4);out->final_values[2]=race_record_read_u32(in->table,r*0x10+8);out->final_values[3]=race_record_read_u32(in->table,(int32_t)o+0xc);out->final_values[4]=race_record_read_u32(in->table,(int32_t)o+0x20);out->final_values[5]=(uint32_t)in->arg[1];out->final_values[6]=(uint32_t)in->arg[2];out->final_values[7]=race_record_read_u32(in->table,(int32_t)o+0x1c)|(uint32_t)in->arg[3];out->final_values[8]=(uint32_t)in->arg[0];wave345_event(out,0x46f8b0,0,0,0,0,0,0);return 1;}
static uint32_t wave355_button_row(const gpm2_wave355_in_t *in){return (uint32_t)(in->value_71760c-1)*0x40u;}
int32_t gpm2_button_relative_size44e800(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){uint32_t o;if(!wave355_ok(in,out)||in->table==0)return -1;o=wave355_button_row(in);if((uint64_t)o+0x10>in->table_capacity)return -1;wave345_event(out,0x44e240,(uint32_t)in->arg[0],0x717624,(uint32_t)in->arg[1],(uint32_t)in->arg[2],0,4);race_record_write_u32(in->table,(int32_t)o+8,race_record_read_u32(in->table,(int32_t)o)+(uint32_t)in->arg[3]);race_record_write_u32(in->table,(int32_t)o+0xc,race_record_read_u32(in->table,(int32_t)o+4)+(uint32_t)in->arg[4]);return 1;}
int32_t gpm2_button_grid_size44e900(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){uint32_t o;if(!wave355_ok(in,out)||in->table==0)return -1;o=wave355_button_row(in);if((uint64_t)o+0x10>in->table_capacity)return -1;wave345_event(out,0x44e240,(uint32_t)in->arg[0],0x71762c,(uint32_t)in->arg[1],(uint32_t)in->arg[2],0,(uint32_t)in->arg[4]|4);race_record_write_u32(in->table,(int32_t)o+8,race_record_read_u32(in->table,(int32_t)o)+(uint32_t)in->arg[3]*0x20u);race_record_write_u32(in->table,(int32_t)o+0xc,race_record_read_u32(in->table,(int32_t)o+4)+0x20);return 1;}
int32_t gpm2_button_absolute_rect44ea10(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){uint32_t o;if(!wave355_ok(in,out)||in->table==0)return -1;o=wave355_button_row(in);if((uint64_t)o+0x10>in->table_capacity)return -1;wave345_event(out,0x44e240,(uint32_t)in->arg[0],0x717630,(uint32_t)in->arg[1],(uint32_t)in->arg[2],0,4);race_record_write_u32(in->table,(int32_t)o,(uint32_t)in->arg[1]);race_record_write_u32(in->table,(int32_t)o+4,(uint32_t)in->arg[2]);race_record_write_u32(in->table,(int32_t)o+8,(uint32_t)in->arg[3]);race_record_write_u32(in->table,(int32_t)o+0xc,(uint32_t)in->arg[4]);return 1;}
static uint32_t wave355_screen_row(const gpm2_wave355_in_t *in){return (uint32_t)(in->value_715088-1);}
int32_t gpm2_screen_grid_size44e880(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){uint32_t r,o;if(!wave355_ok(in,out)||in->table==0)return -1;r=wave355_screen_row(in);o=r*0x40u;if((uint64_t)r*0x10+12>in->table_capacity||(uint64_t)o+0x10>in->table_capacity)return -1;wave345_event(out,0x405f00,(uint32_t)in->arg[0],0x717628,(uint32_t)in->arg[1],(uint32_t)in->arg[2],0,(uint32_t)in->arg[4]|4);race_record_write_u32(in->table,r*0x10+8,race_record_read_u32(in->table,r*0x10)+(uint32_t)in->arg[3]*0x20u);race_record_write_u32(in->table,(int32_t)o+0xc,race_record_read_u32(in->table,r*0x10+4)+0x20);return 1;}
int32_t gpm2_screen_absolute_rect4066f0(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){uint32_t r,o;if(!wave355_ok(in,out)||in->table==0)return -1;r=wave355_screen_row(in);o=r*0x40u;if((uint64_t)r*0x10+12>in->table_capacity||(uint64_t)o+0x10>in->table_capacity)return -1;wave345_event(out,0x405f00,(uint32_t)in->arg[0],0x7152d0,(uint32_t)in->arg[1],(uint32_t)in->arg[2],0,4);race_record_write_u32(in->table,r*0x10,(uint32_t)in->arg[1]);race_record_write_u32(in->table,r*0x10+4,(uint32_t)in->arg[2]);race_record_write_u32(in->table,r*0x10+8,(uint32_t)in->arg[3]);race_record_write_u32(in->table,(int32_t)o+0xc,(uint32_t)in->arg[4]);return 1;}
static int32_t wave355_format_forward(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out,uint32_t target){if(!wave355_ok(in,out))return -1;wave345_event(out,0x4a6450,(uint32_t)in->value_69c874,0,(uint32_t)in->arg[0],(uint32_t)in->arg[1],0,0);wave345_event(out,target,0,(uint32_t)in->arg[2],(uint32_t)in->arg[3],(uint32_t)in->arg[4],(uint32_t)in->arg[5],0);return 1;}
int32_t gpm2_format_forward4a6290(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){return wave355_format_forward(in,out,0x443340);}
int32_t gpm2_format_forward_alt4a6300(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){return wave355_format_forward(in,out,0x4433b0);}
int32_t gpm2_icon_marker_draw4d6460(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){uint32_t o,x,y;if(!wave355_ok(in,out)||in->table==0)return -1;o=(uint32_t)in->arg[0]*0xcu;if((uint64_t)o+8>in->table_capacity)return -1;x=race_record_read_u32(in->table,(int32_t)o);y=race_record_read_u32(in->table,(int32_t)o+4);wave345_event(out,0x49d850,x,y,0x10,0x10,0,0);if(in->arg[1]!=0)wave345_event(out,0x44d6a0,x,y,0x10,0x10,0,0);return 1;}
int32_t gpm2_car_status_init4870a0(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){uint32_t o;if(!wave355_ok(in,out)||in->table==0)return -1;o=(uint32_t)in->arg[0]*0x606u;if((uint64_t)o+0x51a>in->table_capacity)return -1;wave345_event(out,0x487130,0,0,0,0,0,0);in->table[o+0x517]=(uint8_t)in->helper_result[0];in->table[o+0x519]=100;in->table[o+0x518]=0;in->table[o+0x511]=0;return 1;}
int32_t gpm2_stream_guard53a4c0(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){if(!wave355_ok(in,out)||in->table==0)return 0;if(in->table_capacity>=0x48&&race_record_read_u32(in->table,0x44)!=0){wave345_event(out,0x53b700,0,0,0,0,0,0);if(in->helper_result[0]==0)return (int32_t)0xfffffd96u;}return 0;}
int32_t gpm2_track_config_send4d6240(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){if(!wave355_ok(in,out))return -1;wave345_event(out,0x506c40,0xfe,0,0xfb,0,0,0x40);return 1;}
int32_t gpm2_centred_heading46d880(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){if(!wave355_ok(in,out))return -1;out->final_values[0]=0xb;wave345_event(out,0x7208a0,0x3b73,0x6dace0,0xff,0,0,0);wave345_event(out,0x4039a0,0x6dace0,(uint32_t)(in->value_6e5864+0x1e),(uint32_t)(in->value_6e5868+1),0,0,0);return 1;}
int32_t gpm2_stripe_draw_loop4a1880(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){int32_t i;if(!wave355_ok(in,out))return -1;for(i=0;i<0x10e;i++)wave345_event(out,0x405530,(uint32_t)(0x17+i),0xac,(uint32_t)(0x17+i),0xb6,0,0);return 1;}
static int32_t wave355_file_dialog(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out,uint32_t flags,uint32_t api){if(!wave355_ok(in,out))return -1;out->final_values[0]=(uint32_t)in->arg[0];out->final_values[3]=(uint32_t)(in->value_53e1ac_state==0||in->value_53e1ac_state==1);out->final_values[1]=(uint32_t)in->arg[2];out->final_values[2]=flags;wave345_event(out,api,0x53e190,0,0,0,0,0);return 1;}
int32_t gpm2_save_dialog4ad480(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){return wave355_file_dialog(in,out,2,0x6f000020u);}
int32_t gpm2_open_dialog4ad420(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){return wave355_file_dialog(in,out,0x1004,0x6f000021u);}
int32_t gpm2_options_resources4d21d0(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){if(!wave355_ok(in,out))return -1;out->final_values[0]=(uint32_t)in->value_6e8ed0;out->final_values[1]=0;out->final_values[2]=0;wave345_event(out,0x403340,0x719f28,0x713cf0,0xc78,0,0,0);wave345_event(out,0x403340,0x719f38,(uint32_t)in->value_6e8ed0,0x14a0,0,0,0);wave345_event(out,0x4d2240,0,0,0,0,0,0);wave345_event(out,0x45c0a0,0,0,0,0,0,0);return 1;}
static int32_t wave355_confirm(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out,uint32_t a,uint32_t b,uint32_t mode){if(!wave355_ok(in,out))return -1;out->final_values[0]=(uint32_t)in->value_6e8b04;wave345_event(out,0x7208a0,0x242c,0x6dace0,0xff,0,0,0);wave345_event(out,0x405b30,0x6dace0,0x140,0xdc,0,a,b);out->final_values[1]=0x10e;out->final_values[2]=0xd8;wave345_event(out,0x405c90,mode,0,0,0,0,0);wave345_event(out,0x406770,0,0,0,0,0,0);return 1;}
int32_t gpm2_confirm_mode453320(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){return wave355_confirm(in,out,0x4533b0,0x453480,1);}
int32_t gpm2_confirm_mode_alt4534a0(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){return wave355_confirm(in,out,0x453530,0x453760,0x10);}
int32_t gpm2_animated_button4a8000(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){int32_t v;if(!wave355_ok(in,out))return -1;wave345_event(out,0x49d850,(uint32_t)in->value_69c994,100,0x46,0x3c,0,0);wave345_event(out,0x4091c0,(uint32_t)in->value_718794,(uint32_t)in->value_69c994,100,0x46,0x3c,(uint32_t)in->value_713cf0);v=in->value_718794+1;if(v==6)v=0;out->final_values[0]=(uint32_t)v;wave345_event(out,0x44d6a0,(uint32_t)in->value_69c994,100,0x46,0x3c,0,0);return 1;}
int32_t gpm2_two_part_heading4733b0(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){if(!wave355_ok(in,out))return -1;wave345_event(out,0x40bd30,0x18,0,0,0,0,0);wave345_event(out,0x7208a0,0x3afe,0x6dace0,0xff,0,0,0);wave345_event(out,0x406de0,0x6dace0,0x1e,0x40,4,0xb,0);wave345_event(out,0x7208a0,0x3aff,0x6dace0,0xff,0,0,0);wave345_event(out,0x406de0,0x6dace0,(uint32_t)(in->helper_result[0]+10),0x40,6,0xb,0);wave345_event(out,0x473450,0,0,0,0,0,0);return 1;}
int32_t gpm2_formatted_resource_draw418f70(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){if(!wave355_ok(in,out))return -1;out->final_values[0]=0xb;wave345_event(out,0x7208a0,0x1feb,0x6dace0,0xff,0,0,0);wave345_event(out,0x4a63f0,0x715d64,(uint32_t)in->value_6b7414,(uint32_t)in->value_69c920,0,0,0);wave345_event(out,0x6f000024u,(uint32_t)in->helper_result[0],0,0,0,0,0);wave345_event(out,0x4039a0,0,(uint32_t)(in->value_6e8eec+0x19),100,0,0,0);return 1;}
int32_t gpm2_editor_mode_register4de790(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){if(!wave355_ok(in,out))return -1;out->final_values[0]=(uint32_t)in->arg[0];out->final_values[1]=(uint32_t)in->arg[1];out->final_values[2]=(uint32_t)in->arg[1];wave345_event(out,0x44e0e0,0x4de820,0x4de850,0x40bd00,0,0,0);wave345_event(out,0x44e240,1,0x71a8c0,0x23a,0x167,0,0x402e);wave345_event(out,0x44e240,2,0x71a8c4,0x23a,0x199,0,0x400d);wave345_event(out,0x44ead0,0,0,0,0,0,0);return 1;}
int32_t gpm2_track_countdown4d6e60(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){uint32_t o,v;if(!wave355_ok(in,out)||in->table==0)return -1;wave345_event(out,0x4d64d0,(uint32_t)in->value_5c9490,1,0,0,0,0);out->final_values[0]=(uint32_t)(1-in->value_719f20);o=(uint32_t)in->value_5c9490*0xcu;if((uint64_t)o+4>in->table_capacity)return -1;v=race_record_read_u32(in->table,(int32_t)o)-1;wave345_event(out,0x4d6340,1,0,0,0,0,0);if(v==0)v=100;race_record_write_u32(in->table,(int32_t)o,v);return 1;}
int32_t gpm2_message_pump53a630(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){int32_t i=0;if(!wave355_ok(in,out))return -1;for(;;){wave345_event(out,0x6f000022u,0,0,0,1,0,0);if(in->helper_result[i]==0)break;wave345_event(out,0x6f000023u,0,0,0,0,0,0);wave345_event(out,0x6f000025u,0,0,0,0,0,0);i++;if(i>=10)break;}return 0;}
int32_t gpm2_style_add5378f0(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){if(!wave355_ok(in,out))return -1;if(((uint32_t)in->helper_result[0]&0x80000u)==0){uint32_t v=(uint32_t)in->helper_result[1]+0x80000u;wave345_event(out,0x6f000015u,(uint32_t)in->arg[0],0xfffffff0u,0,0,0,0);wave345_event(out,0x6f000015u,(uint32_t)in->arg[0],0xfffffff0u,0,0,0,0);wave345_event(out,0x6f000016u,(uint32_t)in->arg[0],0xfffffff0u,v,0,0,0);wave345_event(out,0x6f000026u,(uint32_t)in->arg[0],0,0,0x401,0,0);}return 1;}
int32_t gpm2_style_remove537890(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){if(!wave355_ok(in,out))return -1;if(((uint32_t)in->helper_result[0]&0x80000u)!=0){uint32_t v=(uint32_t)in->helper_result[1]-0x80000u;wave345_event(out,0x6f000015u,(uint32_t)in->arg[0],0xfffffff0u,0,0,0,0);wave345_event(out,0x6f000015u,(uint32_t)in->arg[0],0xfffffff0u,0,0,0,0);wave345_event(out,0x6f000016u,(uint32_t)in->arg[0],0xfffffff0u,v,0,0,0);wave345_event(out,0x6f000026u,(uint32_t)in->arg[0],0,0,0x401,0,0);}return 1;}
int32_t gpm2_speed_labels524fb0(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){if(!wave355_ok(in,out))return -1;wave345_event(out,0x40fba0,10,0,0,0,0,0);out->final_values[0]=0xb;wave345_event(out,0x4039a0,0x71c448,3,0x14,0,0,0);wave345_event(out,0x4039a0,0x71c454,3,0x2d,0,0,0);wave345_event(out,0x4039a0,0x71c460,3,0x73,0,0,0);wave345_event(out,0x4039a0,0x71c464,3,0x91,0,0,0);wave345_event(out,0x4126e0,0,0,0,0,0,0);wave345_event(out,0x5250f0,0,0,0,0,0,0);return 1;}
int32_t gpm2_sixteen_button_redraw452e80(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){int32_t i;if(!wave355_ok(in,out))return -1;wave345_event(out,0x7208a0,0x3afc,0x6dace0,0xff,0,0,0);wave345_event(out,0x406de0,0x6dace0,0x14,0x1e,0,0xdc,0);wave345_event(out,0x44ad40,2,(uint32_t)(in->value_715088-1),0,0,0,0);for(i=0;i<16;i++)wave345_event(out,0x452f10,(uint32_t)i,0,0,0,0,0);return 1;}
int32_t gpm2_global_handle_release408210(const gpm2_wave355_in_t *in,gpm2_wave343_out_t *out){int32_t i;if(!wave355_ok(in,out)||in->table==0)return -1;for(i=0;i<14;i++){if((uint64_t)i>=in->table_capacity)return -1;if(in->table[i]!=0){wave345_event(out,0x6f000027u,in->table[i],0,0,0,0,0);wave345_event(out,0x6f000028u,in->table[i],0,0,0,0,0);in->table[i]=0;}}return 1;}
static int32_t wave356_ok(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    return in != 0 && wave345_begin(out) == 1;
}

static int32_t wave356_can_read(const gpm2_wave356_in_t *in, uint32_t offset, uint32_t length) {
    return in->table != 0 && (uint64_t)offset + length <= in->table_capacity;
}

static int32_t wave356_can_write(const gpm2_wave356_in_t *in, uint32_t offset, uint32_t length) {
    return wave356_can_read(in, offset, length);
}

int32_t gpm2_resource_heading43bc80(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave356_ok(in, out)) return -1;
    wave345_event(out, 0x40bd30, 0x63, 0, 0, 0, 0, 0);
    wave345_event(out, 0x411410, 0x16, 0xd8, 0, 0, 0, 0);
    out->final_values[0] = 0xb;
    wave345_event(out, 0x7208a0, in->instance_6f7348, 0x113a, 0x6dace0, 0xff, 0, 0);
    wave345_event(out, 0x4039a0, 0x6dace0, 0x22, 0x22, 4, 0, 0);
    return 1;
}

int32_t gpm2_dplay_data_send44cfd0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    uint8_t packet[16];
    uint32_t offset;
    uint32_t target;
    if (!wave356_ok(in, out) || in->bytes_69c930 == 0) return -1;
    offset = in->dword_57b2e6 * 0x22u;
    if (!wave356_can_read(in, offset, 4)) return -1;
    target = race_record_read_u32(in->table, (int32_t)offset);
    memset(packet, 0, sizeof(packet));
    packet[0] = 2;
    packet[1] = in->byte_57b2ea;
    memcpy(packet + 2, in->bytes_69c930, 14);
    wave345_event(out, 0x509b10, 0x717528, 0, 0, 0, 0, 0);
    wave345_event(out, 0x539be2, (uint32_t)(uintptr_t)packet, 0x69c930, 0xe, 0, 0, 0);
    wave345_event(out, 0x538510, target, 0, 1, (uint32_t)(uintptr_t)packet, 0x10, 0);
    if (in->table2 != 0 && in->table2_capacity >= sizeof(packet)) memcpy(in->table2, packet, sizeof(packet));
    out->final_values[0] = offset;
    return 1;
}

int32_t gpm2_device_context_cleanup44e090(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave356_ok(in, out)) return -1;
    if (in->arg[0] != 0 && in->object_717604 != 0) {
        wave345_event(out, 0x720590, (uint32_t)in->arg[0], in->object_717604, 0, 0, 0, 0);
        wave345_event(out, 0x720584, (uint32_t)in->helper_result[0], 0, 0, 0, 0, 0);
        wave345_event(out, 0x720578, (uint32_t)in->arg[0], 0, 0, 0, 0, 0);
    }
    return 1;
}

int32_t gpm2_matching_record_scan44fee0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    int32_t index;
    int32_t result;
    if (!wave356_ok(in, out)) return -1;
    result = (int32_t)in->uninitialized_seed;
    if (in->count_71760c > 0) {
        if (in->table == 0 || (uint64_t)(uint32_t)in->count_71760c * 0x40u > in->table_capacity) return -1;
        for (index = 0; index < in->count_71760c; index++) {
            if ((int32_t)race_record_read_u32(in->table, index * 0x40) == in->arg[0]) {
                wave345_event(out, 0x450160, (uint32_t)index, (uint32_t)in->arg[1], 0, 0, 0, 0);
                result = index;
            }
        }
    }
    out->result = (uint32_t)result;
    return result;
}

int32_t gpm2_network_word_state46f100(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t payload[3];
    uint32_t offset;
    int16_t value;
    if (!wave356_ok(in, out)) return -1;
    if (in->dword_57b2ee == 0) return 1;
    offset = (uint32_t)in->arg[1] * 0x90u + (uint32_t)in->arg[0] * 0x1b0u;
    if (!wave356_can_read(in, offset, 2)) return -1;
    value = race_record_read_s16(in->table, (int32_t)offset);
    payload[0] = (uint32_t)in->arg[0];
    payload[1] = (uint32_t)in->arg[1];
    payload[2] = (uint32_t)(int32_t)value;
    out->final_values[0] = payload[0];
    out->final_values[1] = payload[1];
    out->final_values[2] = payload[2];
    wave345_event(out, 0x506c40, 0x6c, 0, 0xfe, 0, (uint32_t)(uintptr_t)payload, 0xc);
    return 1;
}

int32_t gpm2_april_first_loader47e2f0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave356_ok(in, out)) return -1;
    wave345_event(out, 0x539b88, 0, 0, 0, 0, 0, 0);
    wave345_event(out, 0x539c5a, 0, 0, 0, 0, 0, 0);
    out->final_values[0] = (uint32_t)in->tm_mon;
    out->final_values[1] = (uint32_t)in->tm_mday;
    if (in->tm_mon == 3 && in->tm_mday == 1) {
        wave345_event(out, 0x403340, 0x7186b0, in->buffer_713cf0, 0x6900, 0, 0, 0);
    }
    return 1;
}

int32_t gpm2_sponsor_assets47e770(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave356_ok(in, out)) return -1;
    wave345_event(out, 0x47e7f0, 0, 0, 0, 0, 0, 0);
    out->final_values[0] = 0;
    out->final_values[1] = in->buffer_6e8ed0;
    wave345_event(out, 0x403340, 0x7186c0, in->buffer_6e8ed0, 0xa500, 0, 0, 0);
    wave345_event(out, 0x403340, 0x7186d0, in->buffer_6e8ed0 + 0xa500u, 0x300, 0, 0, 0);
    return 1;
}

int32_t gpm2_sponsor_screen_dispatch47f430(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t helper = 0;
    if (!wave356_ok(in, out)) return -1;
    wave345_event(out, 0x47e770, 0, 0, 0, 0, 0, 0);
    switch ((uint32_t)in->arg[0]) {
    case 0: helper = 0x47e7d0; break;
    case 1: helper = 0x47f7e0; break;
    case 2: helper = 0x4793d0; break;
    case 3: helper = 0x47c680; break;
    default: break;
    }
    if (helper != 0) wave345_event(out, helper, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_two_part_text4a4260(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    int32_t next_x;
    if (!wave356_ok(in, out)) return -1;
    out->final_values[0] = (uint32_t)in->arg[2] & 0xffu;
    next_x = in->helper_result[0] + 3;
    wave345_event(out, 0x4039a0, (uint32_t)in->arg[0], (uint32_t)in->arg[4], (uint32_t)in->arg[5], (uint32_t)in->arg[6], 0, 0);
    out->final_values[1] = (uint32_t)in->arg[3] & 0xffu;
    out->final_values[2] = (uint32_t)next_x;
    wave345_event(out, 0x4039a0, (uint32_t)in->arg[1], (uint32_t)next_x, (uint32_t)in->arg[5], (uint32_t)in->arg[6], 0, 0);
    return 1;
}

int32_t gpm2_right_aligned_formatted_text4a6230(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    uint8_t formatted[120];
    int32_t x;
    if (!wave356_ok(in, out)) return -1;
    memset(formatted, 0, sizeof(formatted));
    wave345_event(out, 0x4a6450, in->mode_69c874, (uint32_t)(uintptr_t)formatted, (uint32_t)in->arg[0], (uint32_t)in->arg[1], 0, 0);
    wave345_event(out, 0x407d40, (uint32_t)(uintptr_t)formatted, (uint32_t)in->arg[4], (uint32_t)in->arg[3], (uint32_t)in->arg[4], 0, 0);
    x = in->arg[2] - in->helper_result[0];
    out->final_values[0] = (uint32_t)in->helper_result[0];
    out->final_values[1] = (uint32_t)x;
    wave345_event(out, 0x4039a0, (uint32_t)(uintptr_t)formatted, (uint32_t)x, (uint32_t)in->arg[3], (uint32_t)in->arg[4], 0, 0);
    return 1;
}

int32_t gpm2_font_general_assets4d7f00(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave356_ok(in, out)) return -1;
    out->final_values[1] = in->buffer_6e8ed0;
    wave345_event(out, 0x403340, 0x71a85c, 0x705cf0, 0xe000, 0, 0, 0);
    wave345_event(out, 0x403340, 0x71a86c, in->buffer_6e8ed0, 0xb9a0, 0, 0, 0);
    out->final_values[0] = 0;
    wave345_event(out, 0x4d7f60, 0, 0, 0, 0, 0, 0);
    return 1;
}

int32_t gpm2_commentary_network_forward4e5950(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t payload[3];
    if (!wave356_ok(in, out)) return -1;
    wave345_event(out, 0x4e59b0, (uint32_t)in->arg[0], (uint32_t)in->arg[1], (uint32_t)in->arg[2], 0, 0, 0);
    if (in->dword_57b2ee != 0) {
        payload[0] = (uint32_t)in->arg[0];
        payload[1] = (uint32_t)in->arg[1];
        payload[2] = (uint32_t)in->arg[2];
        out->final_values[0] = payload[0];
        out->final_values[1] = payload[1];
        out->final_values[2] = payload[2];
        wave345_event(out, 0x506c40, 0x51, 0, 0xfe, 0, (uint32_t)(uintptr_t)payload, 0xc);
    }
    return 1;
}

int32_t gpm2_stack_probe539c98(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t size;
    uint32_t base;
    uint32_t count;
    if (!wave356_ok(in, out)) return -1;
    size = (uint32_t)in->arg[0];
    base = (uint32_t)in->arg[1];
    count = size / 0x1000u + 1u;
    out->final_values[0] = count;
    out->final_values[1] = base - size;
    out->final_values[2] = size % 0x1000u == 0;
    out->result = count;
    return (int32_t)count;
}

int32_t gpm2_runtime_record_initialize53b8b0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t object_pointer;
    uint32_t method;
    if (!wave356_ok(in, out) || !wave356_can_write(in, 0, 0x90) || in->table2 == 0 || in->table2_capacity < 4) return -1;
    race_record_write_u32(in->table, 0x88, in->table[0x73]);
    race_record_write_u32(in->table, 0x8c, in->table[0x72]);
    wave345_event(out, 0x53b050, race_record_read_u32(in->table, 4), 0, 0, 0, 0, 0);
    object_pointer = (uint32_t)in->helper_result[0];
    race_record_write_u32(in->table, 0, object_pointer);
    method = race_record_read_u32(in->table2, 0);
    wave345_event(out, method, object_pointer, 0, 0, 0, 0, 0);
    return in->helper_result[1] == 0 ? 0 : 1;
}

int32_t gpm2_runtime_dword_report53b8f0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    uint8_t bytes[4];
    uint32_t value;
    if (!wave356_ok(in, out) || !wave356_can_read(in, 0, 0x10)) return -1;
    wave345_event(out, 0x53bf40, (uint32_t)(uintptr_t)in->table, 0, 0, 0, 0, 0);
    if (in->helper_result[0] == 0) {
        value = race_record_read_u32(in->table, 0xc);
        bytes[0] = (uint8_t)value;
        bytes[1] = (uint8_t)(value >> 8);
        bytes[2] = (uint8_t)(value >> 16);
        bytes[3] = (uint8_t)(value >> 24);
        out->final_values[0] = bytes[0];
        out->final_values[1] = bytes[1];
        out->final_values[2] = bytes[2];
        out->final_values[3] = bytes[3];
        wave345_event(out, 0x53cd50, (uint32_t)in->arg[1], (uint32_t)(uintptr_t)bytes, bytes[0], bytes[1], bytes[2], bytes[3]);
    }
    return 1;
}

int32_t gpm2_runtime_header_type53c880(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    int32_t result = 0;
    int32_t sequence = 0;
    int32_t iterations;
    if (!wave356_ok(in, out) || !wave356_can_write(in, 0, 0x60)) return -1;
    for (iterations = 0; iterations < 8; iterations++) {
        result = in->helper_result[sequence++];
        wave345_event(out, 0x53ca30, (uint32_t)(uintptr_t)in->table, 0, 0, 0, 0, 0);
        if (result != 0x2a) break;
    }
    if (iterations >= 8) return -1;
    if (result == 0x18) {
        result = in->helper_result[sequence++];
        wave345_event(out, 0x53ca30, (uint32_t)(uintptr_t)in->table, 0, 0, 0, 0, 0);
        if (result < 0) wave345_event(out, 0x53c080, (uint32_t)(uintptr_t)in->table, 0x71f428, (uint32_t)result, 0, 0, 0);
        return result;
    }
    if (result < 0) {
        wave345_event(out, 0x53c080, (uint32_t)(uintptr_t)in->table, 0x71f408, (uint32_t)result, 0, 0, 0);
        return result;
    }
    race_record_write_u32(in->table, 0x5c, race_record_read_u32(in->table, 0x5c) + 1u);
    return 0;
}

int32_t gpm2_runtime_next_char53ca30(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t channel;
    int32_t sequence = 0;
    int32_t iterations;
    int32_t result;
    if (!wave356_ok(in, out) || !wave356_can_read(in, 0, 0x38)) return -1;
    channel = race_record_read_u32(in->table, 0x28);
    for (iterations = 0; iterations < 8; iterations++) {
        result = in->helper_result[sequence++];
        wave345_event(out, 0x53d600, channel, 0, 0, 0, 0, 0);
        if (result != 0) {
            result = in->helper_result[sequence++];
            wave345_event(out, 0x53bf40, (uint32_t)(uintptr_t)in->table, 0, 0, 0, 0, 0);
            if (result != 0) return (int32_t)race_record_read_u32(in->table, 0x34);
        }
        result = in->helper_result[sequence++];
        wave345_event(out, 0x53d5b0, channel, 0x9c4, 0, 0, 0, 0);
        if (result < 0) return result;
        result &= 0x7f;
        if (result != 0x13 && result != 0x11) return result;
    }
    return -1;
}

int32_t gpm2_runtime_escape_byte53ccf0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    uint8_t value;
    int32_t escaped;
    if (!wave356_ok(in, out) || !wave356_can_write(in, 0, 2)) return -1;
    value = (uint8_t)in->arg[0];
    escaped = value == 0x18 || value == 0x0d || value == 0x10 || value == 0x11 || value == 0x13 ||
        value == 0x8d || value == 0x90 || value == 0x91 || value == 0x93;
    if (!escaped) {
        in->table[0] = value;
        return 1;
    }
    in->table[0] = 0x18;
    in->table[1] = (uint8_t)(value ^ 0x40u);
    return 2;
}

int32_t gpm2_runtime_wait_receive53d5b0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t tick0;
    uint32_t deadline;
    uint32_t method;
    int32_t sequence = 0;
    int32_t tick_index = 0;
    int32_t iterations;
    int32_t result;
    if (!wave356_ok(in, out) || !wave356_can_write(in, 0, 0x54)) return -1;
    tick0 = in->tick_values[tick_index++];
    deadline = (uint32_t)in->arg[0] + tick0;
    out->final_values[0] = tick0;
    out->final_values[1] = deadline;
    wave345_event(out, 0x53a690, 0, 0, 0, 0, 0, 0);
    for (iterations = 0; iterations < 8; iterations++) {
        method = race_record_read_u32(in->table, 0x50);
        result = in->helper_result[sequence++];
        wave345_event(out, method, (uint32_t)(uintptr_t)in->table, 0, 0, 0, 0, 0);
        if (result != 0) {
            method = race_record_read_u32(in->table, 0x1c);
            result = in->helper_result[sequence++];
            wave345_event(out, method, (uint32_t)(uintptr_t)in->table, 0, 0, 0, 0, 0);
            return result;
        }
        result = in->helper_result[sequence++];
        wave345_event(out, in->pump_71ed8c, (uint32_t)(uintptr_t)in->table, 0, 0, 0, 0, 0);
        if (result < 0) {
            race_record_write_u32(in->table, 0xc, (uint32_t)result);
            return result;
        }
        if (in->arg[0] != -1) {
            uint32_t now = in->tick_values[tick_index < 8 ? tick_index++ : 7];
            wave345_event(out, 0x53a690, 0, 0, 0, 0, 0, 0);
            if ((int32_t)now >= (int32_t)deadline) return -8;
        }
    }
    return -1;
}

int32_t gpm2_runtime_wait_pump53d9f0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t deadline;
    int32_t sequence = 0;
    int32_t tick_index = 0;
    int32_t iterations;
    int32_t result;
    if (!wave356_ok(in, out)) return -1;
    deadline = (uint32_t)in->arg[0] + in->tick_values[tick_index++];
    wave345_event(out, 0x53a690, 0, 0, 0, 0, 0, 0);
    for (iterations = 0; iterations < 8; iterations++) {
        uint32_t now = in->tick_values[tick_index < 8 ? tick_index++ : 7];
        wave345_event(out, 0x53a690, 0, 0, 0, 0, 0, 0);
        if ((int32_t)now >= (int32_t)deadline) return 0;
        result = in->helper_result[sequence++];
        wave345_event(out, in->pump_71ed8c, (uint32_t)(uintptr_t)in->table, 0, 0, 0, 0, 0);
        if (result < 0) return result;
    }
    return -1;
}

int32_t gpm2_runtime_read_retry53da20(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t method;
    int32_t sequence = 0;
    int32_t iterations;
    int32_t result;
    if (!wave356_ok(in, out) || !wave356_can_read(in, 0, 0x60)) return -1;
    method = race_record_read_u32(in->table, 0x5c);
    for (iterations = 0; iterations < 8; iterations++) {
        result = in->helper_result[sequence++];
        wave345_event(out, method, 0x40, (uint32_t)(uintptr_t)in->table, 0, 0, 0, 0);
        if (result >= 0 || result == -8) {
            if (race_record_read_u32(in->table, 0x18) == 0) return 0;
        } else {
            return result;
        }
    }
    return -1;
}

static int32_t wave354_ok(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){return in!=0&&wave345_begin(out)==1;}
int32_t gpm2_dde_post_advise535470(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;wave345_event(out,0x6f000010u,(uint32_t)in->arg[0],(uint32_t)in->arg[1],(uint32_t)in->arg[2],0,0,0);return 1;}
int32_t gpm2_load_string_copy47e090(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){size_t n;if(!wave354_ok(in,out))return -1;wave345_event(out,0x7208a0,(uint32_t)(in->arg[0]+0x901),0x6dace0,0xff,0,0,0);if(in->string!=0&&in->string_out!=0){n=strlen(in->string)+1;memcpy(in->string_out,in->string,n);}return 1;}
int32_t gpm2_edit_text_dialog4130c0(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;out->final_values[0]=0x413100;wave345_event(out,0x6f000011u,0x715cc4,0x413100,0,0,0,0);return 1;}
int32_t gpm2_network_dialog44d190(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;wave345_event(out,0x509e50,0x7f00,0,0,0,0,0);wave345_event(out,0x402aa0,0,0,0,0,0,0);wave345_event(out,0x6f000011u,0x68,0x44d1e0,0,0,0,0);return 1;}
int32_t gpm2_heading_draw43d340(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;wave345_event(out,0x411340,0,0,0,0,0,0);wave345_event(out,0x7208a0,0x1178,0x6dace0,0xff,0,0,0);wave345_event(out,0x406de0,0x6dace0,0x14,0x23,0,0xdc,0);return 1;}
static int32_t wave354_number_label(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out,int32_t wide){if(!wave354_ok(in,out))return -1;if(in->string_out!=0){if(wide)sprintf_s((char*)in->string_out,20,"%ld",(long)in->arg[0]);else sprintf_s((char*)in->string_out,20,"%d",in->arg[0]);}wave345_event(out,0x4433b0,0,(uint32_t)in->arg[1],(uint32_t)in->arg[2],(uint32_t)in->arg[3],(uint32_t)in->arg[4],0);return 1;}
int32_t gpm2_decimal_label4432a0(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){return wave354_number_label(in,out,0);}
int32_t gpm2_long_label4432f0(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){return wave354_number_label(in,out,1);}
int32_t gpm2_color_heading428990(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;out->final_values[0]=0xb;wave345_event(out,0x7208a0,0x267a,0x6dace0,0xff,0,0,0);wave345_event(out,0x406de0,0x6dace0,0x14,0x23,0,0xb,0);return 1;}
int32_t gpm2_timearea_draw4488f0(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;wave345_event(out,0x403340,0x717368,0,0x690,0,0,0);wave345_event(out,0x4091c0,0,0xf5,0,0x50,0x15,0x690);return 1;}
int32_t gpm2_track_edit_dialog4d5750(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;out->final_values[0]=0;out->final_values[1]=0x4d5790;wave345_event(out,0x6f000011u,0x71a788,0x4d5790,0,0,0,0);return 1;}
int32_t gpm2_track_mode_register4ce7e0(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;wave345_event(out,0x44e0e0,0x4ce860,0x4cf1b0,0x407550,0,0,0);wave345_event(out,0x44e240,0,0x719944,0x23a,0x199,0,0x400d);wave345_event(out,0x44ead0,0,0,0,0,0,0);return 1;}
int32_t gpm2_driver_edit_dialog4d5000(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;out->final_values[0]=0;out->final_values[1]=0x4d5040;wave345_event(out,0x6f000011u,0x71a758,0x4d5040,0,0,0,0);return 1;}
int32_t gpm2_position_mode_register521050(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;wave345_event(out,0x44e0e0,0x5210b0,0x521710,0x407550,0,0,0);wave345_event(out,0x44e240,0,0x71c308,0x23a,0x199,0,0x400d);wave345_event(out,0x44ead0,0,0,0,0,0,0);return 1;}
int32_t gpm2_formatted_text_draw4a61e0(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;wave345_event(out,0x4a6450,(uint32_t)in->value_69c874,0,(uint32_t)in->arg[0],(uint32_t)in->arg[1],0,0);wave345_event(out,0x4039a0,0,(uint32_t)in->arg[2],(uint32_t)in->arg[3],(uint32_t)in->arg[4],0,0);return 1;}
int32_t gpm2_race_screen_register4eb8a0(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;wave345_event(out,0x4ec420,0,0,0,0,0,0);wave345_event(out,0x44e0e0,0x4eb900,0x4ebcf0,0x407550,0,0,0);wave345_event(out,0x44e240,2,0x71b150,0x23a,0x199,2,0x400d);wave345_event(out,0x44ead0,0,0,0,0,0,0);return 1;}
int32_t gpm2_system_menu_label523290(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;wave345_event(out,0x6f000014u,0,0,0,0,0,0);wave345_event(out,0x7208a0,0x2523,0x6dace0,0xff,0,0,0);wave345_event(out,0x6f000012u,7,0x401,0,0x6dace0,0,0);return 1;}
int32_t gpm2_screen_entry_refresh46f430(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){uint32_t o,v;if(!wave354_ok(in,out)||in->table==0)return -1;out->final_values[0]=0;out->final_values[1]=(uint32_t)in->value_715090;o=(uint32_t)in->arg[0]*0x40u;if((uint64_t)o+4>in->table_capacity)return -1;v=race_record_read_u32(in->table,(int32_t)o);wave345_event(out,0x46f210,(uint32_t)in->arg[0],v,(uint32_t)in->arg[0]*0x32u,2,0,0);return 1;}
int32_t gpm2_button_entry_refresh46f490(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){uint32_t o,v;if(!wave354_ok(in,out)||in->table==0)return -1;out->final_values[0]=0;out->final_values[1]=(uint32_t)in->value_717610;o=(uint32_t)in->arg[0]*0x40u;if((uint64_t)o+4>in->table_capacity)return -1;v=race_record_read_u32(in->table,(int32_t)o);wave345_event(out,0x46f290,(uint32_t)in->arg[0],v,(uint32_t)in->arg[0]*0x32u,2,0,0);return 1;}
int32_t gpm2_confirm_dialog47bb50(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;wave345_event(out,0x7208a0,0x18b0,0x6dace0,0xff,0,0,0);wave345_event(out,0x405b30,0x6dace0,0x1c4,0x13a,0,0x47bbc0,0x47c640);wave345_event(out,0x405c90,1,0,0,0,0,0);wave345_event(out,0x406770,0,0,0,0,0,0);return 1;}
int32_t gpm2_radar_screen_draw4757c0(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;out->final_values[0]=0xb;wave345_event(out,0x7208a0,0x17ed,0x6dace0,0xff,0,0,0);wave345_event(out,0x403d00,0x6dace0,0x140,0x46,0,0,0);wave345_event(out,0x411d80,0x717e14,0x14,0,0,0,0);return 1;}
int32_t gpm2_mode2_screen_register4aa1c0(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;out->final_values[0]=(uint32_t)in->value_6be738;wave345_event(out,0x44e0e0,0x4aa220,0x4aae50,0x407550,0,0,0);wave345_event(out,0x44e240,2,0x718c78,0x23a,0x199,2,0x400d);wave345_event(out,0x44ead0,0,0,0,0,0,0);return 1;}
int32_t gpm2_subclass_window44d950(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;out->final_values[0]=(uint32_t)in->arg[0]&0xffffu;out->final_values[1]=0x44d9a0;out->final_values[2]=(uint32_t)in->helper_result[0];wave345_event(out,0x6f000015u,out->final_values[0],0xfffffffcu,0,0,0,0);wave345_event(out,0x6f000016u,out->final_values[0],0xfffffffcu,0x44d9a0,0,0,0);return 1;}
int32_t gpm2_result_marker_write52ffd0(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){uint32_t o;if(!wave354_ok(in,out))return -1;if(in->arg[1]!=0&&in->value_66dc37==5){o=(uint32_t)in->arg[0]*0x606u+0x21u;if(in->table==0||(uint64_t)o>=in->table_capacity)return -1;wave345_event(out,0x522da0,(uint32_t)in->arg[0],0,0,(uint32_t)(in->arg[1]/1000),(uint32_t)((in->arg[1]%1000)/100),in->table[o]);}return 1;}
int32_t gpm2_handfont_screen424860(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;wave345_event(out,0x403340,0x715edc,0x705cf0,0xe000,0,0,0);wave345_event(out,0x44e0e0,0x4248d0,0x424d10,0x407550,0,0,0);wave345_event(out,0x44e240,0,0x715eec,0x23a,0x199,2,0x400d);wave345_event(out,0x44ead0,0,0,0,0,0,0);return 1;}
int32_t gpm2_pit_sign_negative4d8530(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){uint32_t o;int32_t v;if(!wave354_ok(in,out)||in->table==0)return -1;o=(uint32_t)in->arg[0]*0xb7cu+(uint32_t)in->arg[1]*0x2au;if((uint64_t)o+2>in->table_capacity)return -1;v=race_record_read_s16(in->table,(int32_t)o);if(v<0)v=-v;race_record_write_s16(in->table,(int32_t)o,(int16_t)-v);wave345_event(out,0x4de6b0,(uint32_t)in->arg[0],0,0,0,0,0);return 1;}
int32_t gpm2_money_draw410350(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){uint32_t o,v;if(!wave354_ok(in,out)||in->table==0)return -1;o=(uint32_t)in->value_6dc7e0*0xe78u;if((uint64_t)o+4>in->table_capacity)return -1;v=race_record_read_u32(in->table,(int32_t)o);wave345_event(out,0x406de0,0x715bdc,0x46,0x7b,0,0xb,0);wave345_event(out,0x44af20,(uint32_t)(in->value_6e8eec+0x6f),(uint32_t)(in->value_6be744+0x7b),0x46,0x10,0x400,0);wave345_event(out,0x4a61e0,0x715be4,v,(uint32_t)(in->value_6e8eec+0x6f),(uint32_t)(in->value_6be744+0x7b),0,0);return 1;}
int32_t gpm2_split_windows535250(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){uint32_t packed;int32_t w,h;if(!wave354_ok(in,out))return -1;packed=(uint32_t)in->arg[0];w=(int32_t)(packed&0xffffu);h=((int32_t)(packed>>16))>>1;wave345_event(out,0x6f000017u,0,0,0,(uint32_t)w,(uint32_t)h,1);wave345_event(out,0x6f000017u,0,0,(uint32_t)h,(uint32_t)w,(uint32_t)h,1);return 0;}
int32_t gpm2_optional_format_callback53c080(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out)||in->table==0)return -1;if(in->table_capacity>=0x1c&&race_record_read_u32(in->table,0x18)!=0){wave345_event(out,0x6f000018u,(uint32_t)in->arg[1],0,0,0,0,0);wave345_event(out,0xffff0002u,0,0,0,0,0,0);}return 1;}
int32_t gpm2_practice_screen52f3b0(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;wave345_event(out,0x427b70,0x115,0x25,0x140,200,10,0);wave345_event(out,0x44d6a0,0x115,0x25,0x140,200,0,0);wave345_event(out,0x411d80,0x71c760,0x104,0,0,0,0);wave345_event(out,0x44ead0,0,0,0,0,0,0);wave345_event(out,0x4875a0,0,0,0,0,0,0);return 1;}
int32_t gpm2_colored_text_wrapper427c40(const gpm2_wave354_in_t *in,gpm2_wave343_out_t *out){if(!wave354_ok(in,out))return -1;out->final_values[0]=(uint32_t)in->arg[3];wave345_event(out,0x427c90,(uint32_t)in->arg[0],(uint32_t)(in->arg[1]+in->value_6e8eec),(uint32_t)(in->value_6be744+in->arg[2]),0,0,0);out->final_values[1]=(uint32_t)in->value_6dd4f8;return 1;}
static int32_t wave353_ok(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){return in!=0&&wave345_begin(out)==1;}
int32_t gpm2_hit_scan4074b0(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){int32_t i;if(!wave353_ok(in,out))return 9999;for(i=0;i<in->value_715088;i++){wave345_event(out,0x403630,0,0,0,0,0,0);if(in->helper_result[i]==1)return i;}return 9999;}
static int32_t wave353_flag_test(const gpm2_wave353_in_t *in,uint32_t bit){uint8_t *base;uint32_t o;if(in->arg[0]==-1)return 1;base=in->byte_6e8ef0==11?in->table:in->table2;if(base==0)return 0;o=(uint32_t)in->arg[0]*0x40u;if((uint64_t)o+4>(in->byte_6e8ef0==11?in->table_capacity:in->table2_capacity))return 0;return (race_record_read_u32(base,(int32_t)o)&bit)!=0;}
int32_t gpm2_flag_test450060(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){if(!wave353_ok(in,out))return 0;return wave353_flag_test(in,1);}
int32_t gpm2_flag_test4500e0(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){if(!wave353_ok(in,out))return 0;return wave353_flag_test(in,2);}
int32_t gpm2_inactive_team_scan444910(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){int32_t i;if(!wave353_ok(in,out)||in->table==0)return -1;for(i=0;i<=12;i++){if((uint64_t)i*0xe78>=in->table_capacity)return -1;if(in->table[i*0xe78]!=1){int32_t r=in->helper_result[i];wave345_event(out,0x4449a0,(uint32_t)i,0,0,0,0,0);if(r==0)return 1;wave345_event(out,0x5032e0,(uint32_t)i,(uint32_t)r,0,0,0,0);}}return 1;}
int32_t gpm2_track_eligibility4d14f0(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){uint32_t o;if(!wave353_ok(in,out)||in->table==0)return 0;wave345_event(out,0x4417d0,(uint32_t)in->arg[0],2,0,0,0,0);if(in->helper_result[0]==0)return 0;o=(uint32_t)in->arg[0]*0x1b0u;if((uint64_t)o+0x2a>in->table_capacity)return 0;if(race_record_read_s16(in->table,(int32_t)o+0x1a)<0)return 0;return in->table[o+0x28]!=0;}
int32_t gpm2_button_panel_draw44f3c0(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){uint32_t o,x,y;if(!wave353_ok(in,out)||in->table==0)return -1;if(in->arg[0]==0)return 1;o=(uint32_t)in->arg[0]*0x40u;if((uint64_t)o+8>in->table_capacity)return -1;x=race_record_read_u32(in->table,(int32_t)o);y=race_record_read_u32(in->table,(int32_t)o+4);wave345_event(out,0x4091c0,(uint32_t)((in->arg[1]&0x40)==0),x,y,0x3c,0x2c,0x695f20);if(in->arg[2]!=0)wave345_event(out,0x44d6a0,x,y,0x3c,0x2c,0,0);return 1;}
int32_t gpm2_skip_button_scan4088f0(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){int32_t c=0;uint32_t n=0x70,v;if(!wave353_ok(in,out)||in->table==0)return -1;if(in->value_690a04==0)return 1;do{c++;if((uint64_t)c*0x40+4>in->table_capacity)return -1;v=race_record_read_u32(in->table,c*0x40);}while(v<100);for(;n<(uint32_t)in->arg[1];n++)c++;if(n==(uint32_t)in->arg[1]){if((uint64_t)c*0x40+4>in->table_capacity)return -1;v=race_record_read_u32(in->table,c*0x40);if(v>200)wave345_event(out,0x451200,v-200,0,0,0,0,0);}return 1;}
int32_t gpm2_visible_button_scan44fce0(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){int32_t i;if(!wave353_ok(in,out)||in->table==0)return 9999;for(i=0;i<in->value_71760c;i++){uint32_t o=(uint32_t)i*0x40u;if((uint64_t)o+0x3c>in->table_capacity)return 9999;if((race_record_read_u32(in->table,(int32_t)o+0x38)&1)==0){wave345_event(out,0x403630,0,0,0,0,0,0);if(in->helper_result[i]==1)return i;}}return 9999;}
int32_t gpm2_range_select524f00(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){int32_t v,a,b;if(!wave353_ok(in,out))return -1;wave345_event(out,0x524aa0,0,0,0,0,0,0);v=in->helper_result[0];if(v!=-1){a=in->value_54dfac;b=in->value_54dfc8;if(in->arg[0]==0){a=v;v=b;}b=v;if(b<a){v=a;a=b;b=v;}out->final_values[0]=(uint32_t)a;out->final_values[1]=(uint32_t)b;wave345_event(out,0x524cf0,1,0,0,0,0,0);wave345_event(out,0x525030,0,0,0,0,0,0);}return 1;}
int32_t gpm2_color_text_draw407610(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){uint32_t color=0x24;if(!wave353_ok(in,out))return -1;if(in->value_716250==1)color=0x7b;else if(in->value_716250==2)color=0x7c;wave345_event(out,0x4039a0,color,(uint32_t)in->arg[1],(uint32_t)in->arg[2],(uint32_t)in->arg[3],0,0);wave345_event(out,0x403830,(uint32_t)in->arg[0],(uint32_t)(in->helper_result[0]+5),(uint32_t)in->arg[2],(uint32_t)in->arg[3],0,0);return 1;}
int32_t gpm2_mode34_branch448770(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){if(!wave353_ok(in,out))return -1;if(in->value_697434==1){wave345_event(out,0x406e20,0,0,0,0,0,0);wave345_event(out,0x4875a0,0,0,0,0,0,0);out->final_values[0]=0;wave345_event(out,0x482840,0xffff,1,0,0,0,0);}else{if(in->value_697434==3){wave345_event(out,0x4a2100,0x407550,0,0,0,0,0);wave345_event(out,0x411d80,0x717350,0x104,0,0,0,0);wave345_event(out,0x42bf40,0,0,0,0,0,0);}wave345_event(out,0x406e20,4,0,0,0,0,0);out->final_values[1]=0xff;wave345_event(out,0x40b0a0,0,0,0,0,0,0);wave345_event(out,0x448530,0,0,0,0,0,0);}return 1;}
int32_t gpm2_race_mode_switch477dc0(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){uint32_t h;if(!wave353_ok(in,out))return -1;out->final_values[0]=6;h=in->value_717610==1?0x453c40:in->value_717610==2?0x457140:in->value_717610==3?0x458c60:in->value_717610==4?0x46a170:in->value_717610==5?0x477e50:0;if(in->value_717610==4)out->final_values[1]=0;if(h)wave345_event(out,h,0,0,0,0,0,0);return 1;}
int32_t gpm2_screen_counter448590(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){int32_t n;if(!wave353_ok(in,out))return -1;n=in->value_69c900+1;out->final_values[0]=(uint32_t)n;if(n<in->value_71625a)wave345_event(out,0x448800,0,1,0,0,0,0);else{wave345_event(out,0x4488d0,0,0,0,0,0,0);wave345_event(out,0x40bbf0,0,0,0,0,0,0);if(in->byte_6e8ef0==10)wave345_event(out,0x406e20,4,0,0,0,0,0);wave345_event(out,0x448800,0,1,0,0,0,0);wave345_event(out,0x448630,(uint32_t)(in->value_6ba645==0?0:3),0,0,0,0,0);}return 1;}
int32_t gpm2_network_refresh52a7a0(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){if(!wave353_ok(in,out))return -1;if(in->value_717610!=0){if(in->value_57b2ee!=0)wave345_event(out,0x506c40,0x1d,0,0xfe,0,0,8);if(in->value_67d9d6==0)wave345_event(out,0x519760,0,0,0,0,0,0);else{if(in->value_57b2ee!=0&&in->value_57b2e6!=0)out->final_values[0]=0;wave345_event(out,0x52bcb0,0,0,0,0,0,0);}}return 1;}
int32_t gpm2_threshold_band4e2630(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){uint32_t o;int32_t v,h;if(!wave353_ok(in,out)||in->table==0)return 0;o=(uint32_t)in->arg[0]*0x1b0u+(uint32_t)in->arg[1]*0x90u;if((uint64_t)o+2>in->table_capacity)return 0;wave345_event(out,0x4e26c0,(uint32_t)in->arg[0],(uint32_t)in->arg[1],0,0,0,0);v=race_record_read_s16(in->table,(int32_t)o);h=in->helper_result[0];if(v<h-2){out->final_values[0]=1;return 1;}if(v>h+2){out->final_values[0]=1;return 2;}return 0;}
int32_t gpm2_startup_chain401490(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){static const uint32_t h[9]={0x4b38b0,0x407920,0x407980,0x4488d0,0x4f4ae0,0x504d70,0x403510,0x4a3cf0,0x4a3d20};int i;if(!wave353_ok(in,out))return -1;for(i=0;i<9;i++)wave345_event(out,h[i],0,0,0,0,0,0);if(in->value_6f7380!=0)wave345_event(out,0x44e090,(uint32_t)in->value_6f7380,0,0,0,0,0);if(in->value_715054!=0)wave345_event(out,0x44dee0,0,0,0,0,0,0);wave345_event(out,0x408210,0,0,0,0,0,0);return 1;}
int32_t gpm2_network_mode8_send416e90(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){if(!wave353_ok(in,out))return -1;out->final_values[0]=8;if(in->value_57b2ee==0)wave345_event(out,0x416f20,0,0,0,0,0,0);else{wave345_event(out,0x406e20,4,0,0,0,0,0);wave345_event(out,0x44d6a0,0,0,0x280,0x1cc,0,0);wave345_event(out,0x509ed0,0,0,0,0,0,0);wave345_event(out,0x506b90,0xfe,0,0,0x502670,0,0);}return 1;}
int32_t gpm2_shutdown_chain402a10(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){if(!wave353_ok(in,out))return -1;wave345_event(out,0x504ca0,0,0,0,0,0,0);wave345_event(out,0x4edd10,0,0,0,0,0,0);wave345_event(out,0x4b3f60,0,0,0,0,0,0);wave345_event(out,0x407920,0,0,0,0,0,0);wave345_event(out,0x4076a0,0,0,0,0,0,0);wave345_event(out,0x6f000001u,2,0,0,0,0,0);if(in->value_713cf4!=0)wave345_event(out,0x6f000002u,0xf,0,0,0,0,0);out->final_values[0]=0;wave345_event(out,0x6f000003u,0,0,0,0,0,0);wave345_event(out,0x6f000004u,0,0,0,0,0,0);return 1;}
int32_t gpm2_startup_result_branch411ac0(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){if(!wave353_ok(in,out))return -1;wave345_event(out,0x4103e0,0,0,0,0,0,0);if(in->helper_result[0]==1){wave345_event(out,0x4b3f60,0,0,0,0,0,0);if((in->value_71b944==0&&in->value_57b2ee==1)||in->value_57b2ee==0)wave345_event(out,0x6f000005u,0,0,0,0,0,0);else{wave345_event(out,0x50a830,0,0,0,0,0,0);wave345_event(out,0x4118c0,1,0,0,0,0,0);}}else out->final_values[0]=1;return 1;}
static int32_t wave353_hexdigit(int32_t c){if(c>='0'&&c<='9')return c-'0';if(c>='a'&&c<='f')return c-0x57;return -1;}
int32_t gpm2_hex_pair_parse53ca70(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){int32_t a,b;if(!wave353_ok(in,out))return -1;wave345_event(out,0x53ca30,0,0,0,0,0,0);a=wave353_hexdigit(in->helper_result[0]);if(a<0)return -1;wave345_event(out,0x53ca30,0,0,0,0,0,0);b=wave353_hexdigit(in->helper_result[1]);return b<0?-1:a*16+b;}
int32_t gpm2_position_advance527fb0(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){int32_t n;if(!wave353_ok(in,out))return -1;n=in->value_66d3ac+1;out->final_values[0]=(uint32_t)n;wave345_event(out,0x528050,0,0,0,0,0,0);if(n<in->helper_result[0]){wave345_event(out,0x406e20,4,0,0,0,0,0);wave345_event(out,0x5274b0,0,0,0,0,0,0);}else{if(in->byte_6e8ef0==10)wave345_event(out,0x406e20,0,0,0,0,0,0);wave345_event(out,0x528030,0,0,0,0,0,0);wave345_event(out,0x520e50,0,0,0,0,0,0);if(in->helper_result[1]==0){wave345_event(out,0x5270a0,0,0,0,0,0,0);wave345_event(out,0x523390,0,0,0,0,0,0);wave345_event(out,0x4875a0,0,0,0,0,0,0);}else wave345_event(out,0x517190,0,0,0,0,0,0);}return 1;}
int32_t gpm2_message_class535870(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){static uint8_t yes[256]={0};static int init=0;int32_t v;if(!wave353_ok(in,out))return 0;if(!init){static const int list[]={4,0x17,0x18,0x1d,0x1f,0x20,0x21,0x32,0x3a,0x3c,0x42,0x47,0x4d,0x58,0x59,0x5a,0x62,99,100,0x83,0x84,0x85,0x86,0x88,0x89,0x8a,0xfc};size_t i;for(i=0;i<sizeof(list)/sizeof(list[0]);i++)yes[list[i]]=1;init=1;}v=in->arg[0];return v>=0&&v<256?yes[v]:0;}
int32_t gpm2_menu_mode_branch52bcb0(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){if(!wave353_ok(in,out))return -1;if(in->value_54df34==0)wave345_event(out,0x480420,0,0,0,0,0,0);else{if(in->value_57b2ee!=0)wave345_event(out,0x523130,0,0,0,0,0,0);wave345_event(out,0x532960,0,0,0xc,0,0,0);if(in->value_57b2ee==0||in->value_57b2e6==0)wave345_event(out,0x52bd30,0,0,0,0,0,0);else out->final_values[0]=0;}return 1;}
int32_t gpm2_class_compare4e2aa0(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){uint32_t o;int32_t x,a,b;if(!wave353_ok(in,out)||in->table==0)return 0;o=(uint32_t)in->arg[0]*0x1b0u+(uint32_t)in->arg[1]*0x90u;if((uint64_t)o+2>in->table_capacity)return 0;x=race_record_read_s16(in->table,(int32_t)o);wave345_event(out,0x457d80,(uint32_t)x,0,0,0,0,0);wave345_event(out,0x4d1d60,(uint32_t)in->value_66d16a,0,0,0,0,0);a=in->helper_result[0];b=in->helper_result[1];return b<a?1:a<b?2:0;}
int32_t gpm2_count_matching_pit4de500(const gpm2_wave353_in_t *in,gpm2_wave343_out_t *out){int32_t i,n,total=0;if(!wave353_ok(in,out)||in->table==0||in->table2==0)return 0;if((uint64_t)in->arg[0]*2+2>in->table2_capacity)return 0;n=race_record_read_s16(in->table2,in->arg[0]*2);for(i=0;i<n;i++){uint32_t o=(uint32_t)in->arg[0]*0xb7cu+(uint32_t)i*0x2au;if((uint64_t)o+2>in->table_capacity)return total;if(race_record_read_s16(in->table,(int32_t)o)==in->arg[1])total++;}return total;}
static int32_t wave352_ok(const gpm2_wave352_in_t *in,gpm2_wave343_out_t *out){return in!=0&&wave345_begin(out)==1;}
int32_t gpm2_bounded_random4035a0(const gpm2_wave352_in_t *in,gpm2_wave343_out_t *out){int32_t v;if(!wave352_ok(in,out))return 0;if(in->arg[0]<2)return 0;v=in->rand_result[0]*in->arg[0]/0x8000;return v<0||v>=in->arg[0]?0:v;}
int32_t gpm2_trim_spaces477ad0(const gpm2_wave352_in_t *in,gpm2_wave343_out_t *out){size_t n;int32_t i;if(!wave352_ok(in,out)||in->string==0||in->string_out==0)return -1;n=strlen(in->string);memcpy(in->string_out,in->string,n+1);for(i=(int32_t)n-1;i>=0&&in->string_out[i]==' ';i--)in->string_out[i]=0;return 1;}
int32_t gpm2_clear_mode_selection450770(const gpm2_wave352_in_t *in,gpm2_wave343_out_t *out){if(!wave352_ok(in,out))return -1;if(in->byte_6e8ef0==10){if(in->value_715090!=9999)wave345_event(out,0x406830,(uint32_t)in->value_715090,0,0,0,0,0);out->final_values[0]=9999;wave345_event(out,0x450620,0,0,0,0,0,0);}else if(in->byte_6e8ef0==11){if(in->value_717610!=9999)wave345_event(out,0x44eb90,(uint32_t)in->value_717610,0,0,0,0,0);out->final_values[1]=9999;wave345_event(out,0x450620,0,0,0,0,0,0);}return 1;}
int32_t gpm2_network_mode_write52b4d0(const gpm2_wave352_in_t *in,gpm2_wave343_out_t *out){if(!wave352_ok(in,out))return -1;out->final_values[0]=(uint32_t)in->arg[0];if(in->value_57b2ee==0||in->value_57b2e6==0)wave345_event(out,0x44ead0,0,0,0,0,0,0);else{wave345_event(out,0x509e50,0x7f02,0,0,0,0,0);wave345_event(out,0x506c40,0x1d,0,0xfc,0,0,0xc);}return 1;}
int32_t gpm2_resource_select457e40(const gpm2_wave352_in_t *in,gpm2_wave343_out_t *out){if(!wave352_ok(in,out))return 0;return in->arg[0]==-3?0x26ae:in->arg[0]==0?0x26ad:in->arg[0]==-1?0x26af:in->arg[0]==1?0x26b1:in->arg[0]==2?0x26b2:0x26b0;}
int32_t gpm2_mode_switch453970(const gpm2_wave352_in_t *in,gpm2_wave343_out_t *out){uint32_t h;if(!wave352_ok(in,out))return -1;out->final_values[0]=(uint32_t)in->value_6dc7e0;h=in->arg[0]==0?0x453c40:in->arg[0]==1?0x457140:in->arg[0]==2?0x458c60:in->arg[0]==3?0x46a170:in->arg[0]==4?0x4695a0:in->arg[0]==5?0x4601a0:in->arg[0]==6?0x4618a0:0;if(in->arg[0]==3)out->final_values[1]=0;if(h)wave345_event(out,h,0,0,0,0,0,0);return 1;}
int32_t gpm2_availability469520(const gpm2_wave352_in_t *in,gpm2_wave343_out_t *out){int32_t x;if(!wave352_ok(in,out))return 0;if(in->arg[1]==2)return 1;wave345_event(out,0x4417d0,(uint32_t)in->arg[0],(uint32_t)in->arg[1],0,0,0,0);x=in->helper_result[0];if(x==0)return 0;if((uint64_t)(x-1)*0xae>=in->table2_capacity)return 0;return (char)in->table2[(x-1)*0xae]>=3?1:0;}
int32_t gpm2_mode2_scan4aa140(const gpm2_wave352_in_t *in,gpm2_wave343_out_t *out){int32_t i,found=0;if(!wave352_ok(in,out))return -1;for(i=0;i<in->arg[0];i++){if((uint64_t)i*13>=in->table_capacity)return -1;if(in->table[i*13]==2)found=1;}if(found)wave345_event(out,0x4aa1c0,0,0,0,0,0,0);else{wave345_event(out,0x50b100,0,0,0,0,0,0);wave345_event(out,0x526e60,0,0,0,0,0,0);}return 1;}
int32_t gpm2_hit_encode403630(const gpm2_wave352_in_t *in,gpm2_wave343_out_t *out){uint32_t r;if(!wave352_ok(in,out))return 0;if(in->value_6be730<in->arg[0])r=(uint32_t)in->arg[0]&0xffffff00u;else if(in->arg[2]<in->value_6be730)r=(uint32_t)in->arg[2]&0xffffff00u;else if(in->value_6be734<in->arg[1])r=(uint32_t)in->value_6be734&0xffffff00u;else r=in->arg[3]<in->value_6be734?(uint32_t)(in->value_6be734&0xffffff00):(uint32_t)((in->value_6be734&0xffffff00)|1);return (int32_t)r;}
int32_t gpm2_hit_encode324036a0(const gpm2_wave352_in_t *in,gpm2_wave343_out_t *out){uint32_t r;if(!wave352_ok(in,out))return 0;if(in->value_6be730<in->arg[0])r=(uint32_t)in->arg[0]&0xffffff00u;else if(in->arg[0]+0x20<in->value_6be730)r=(uint32_t)(in->arg[0]+0x20)&0xffffff00u;else if(in->value_6be734<in->arg[1])r=(uint32_t)in->value_6be734&0xffffff00u;else r=in->arg[1]+0x20<in->value_6be734?(uint32_t)((in->arg[1]+0x20)&0xffffff00):(uint32_t)(((in->arg[1]+0x20)&0xffffff00)|1);return (int32_t)r;}
static int32_t wave351_ok(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) { return in != 0 && wave345_begin(out) == 1; }

int32_t gpm2_conditional_callback4a2080(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave351_ok(in,out))return -1;
    wave345_event(out,0x4f5540,0,0,0,0,0,0);wave345_event(out,0x4112e0,0,0,0,0,0,0);
    if(in->helper_result[0]==0)wave345_event(out,0x4a2100,(uint32_t)in->arg[0],0,0,0,0,0);
    else wave345_event(out,0xffff0000u,(uint32_t)in->arg[0],0,0,0,0,0);
    if(in->arg[1]!=0)wave345_event(out,0x4f55b0,0,0,0,0,0,0);
    return 1;
}

int32_t gpm2_mode15_guard46e8c0(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave351_ok(in,out))return 0;
    wave345_event(out,0x4ce4c0,(uint32_t)in->arg[2],0,0,0,0,0);
    if(in->helper_result[0]==0)return 0;
    if(in->arg[2]==15){wave345_event(out,0x4ce400,(uint32_t)in->arg[0],(uint32_t)in->arg[1],15,0,0,0);return in->helper_result[1];}
    return 1;
}

int32_t gpm2_race_bit_refresh524e90(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    int32_t v;
    if(!wave351_ok(in,out))return -1;
    if(in->value_717610==1){v=in->byte_6e8ef0==10?in->value_71508c:in->value_690a00;if((v&1)!=0){wave345_event(out,0x524f00,0,0,0,0,0,0);wave345_event(out,0x5250c0,1,0,0,0,0,0);}}
    return 1;
}

int32_t gpm2_next_active_team40bbf0(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    int32_t n;
    if(!wave351_ok(in,out)||in->table==0)return -1;
    n=in->value_6dc7e0;
    for(;;){n++;if(n==13)n=0;if((uint64_t)n*0xe78>=in->table_capacity)return -1;if(in->table[n*0xe78]==1)break;}
    out->final_values[0]=(uint32_t)n;wave345_event(out,0x40d760,0,0,0,0,0,0);return 1;
}

int32_t gpm2_track_mode_send4d6660(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave351_ok(in,out))return -1;
    if(in->value_57b2e6==0)wave345_event(out,0x4d66d0,0,(uint32_t)in->value_715078,0,0,0,0);
    else wave345_event(out,0x506c40,0xfc,0,0xfc,0,0,0xc);
    return 1;
}

int32_t gpm2_timer_branch4a3d80(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave351_ok(in,out))return -1;
    if(in->value_57b2ee==0||in->value_57b2e6==0||in->value_69c994!=0)wave345_event(out,0x4a3e80,0,0,0,0,0,0);
    else{out->final_values[0]=0x4a3e10;wave345_event(out,0x509ed0,0,0,0,0,0,0);wave345_event(out,0x506b90,0xfc,0,0,0x502670,0,0);}
    return 1;
}

int32_t gpm2_availability_test42b140(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    int32_t idx,a,b;
    if(!wave351_ok(in,out)||in->table==0||in->table_capacity<0x34)return 0;
    wave345_event(out,0x4417d0,(uint32_t)in->arg[0],(uint32_t)in->arg[1],0,0,0,0);
    wave345_event(out,0x42aef0,(uint32_t)in->arg[0],(uint32_t)in->arg[1],0,0,0,0);
    idx=in->helper_result[0]-1;
    if(in->table[0x30]==0||idx<0)return 1;
    if(in->table2==0||(uint64_t)idx*0xae>=in->table2_capacity)return 0;
    a=(int16_t)(uint8_t)in->table2[idx*0xae];b=(int16_t)((uint32_t)in->table[0x32]|((uint32_t)in->table[0x33]<<8));
    return a<b?1:0;
}

int32_t gpm2_four_case_dispatch4415c0(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t h;
    if(!wave351_ok(in,out))return -1;
    h=in->arg[0]==4?0x441650:in->arg[0]==5?0x4416b0:in->arg[0]==6?0x441710:in->arg[0]==7?0x441770:0;
    if(h!=0)wave345_event(out,h,(uint32_t)in->arg[1],0,0,0,0,0);
    return 1;
}

int32_t gpm2_race_screen_setup4a8080(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave351_ok(in,out))return -1;
    if(in->value_717610!=0){
        wave345_event(out,0x4b3430,0,0,0,0,0,0);wave345_event(out,0x4076a0,0,0,0,0,0,0);wave345_event(out,0x407920,0,0,0,0,0,0);wave345_event(out,0x411d80,0x718bd0,0x104,0,0,0,0);
        wave345_event(out,0x4a80f0,0,0,0,0,0,0);wave345_event(out,0x4b82a0,0,0,0,0,0,0);wave345_event(out,0x4a3cf0,0,0,0,0,0,0);out->final_values[0]=0;
        if(in->value_57b2ee!=0)wave345_event(out,0x538980,0,0,0,0,0,0);
    }
    return 1;
}

static int32_t wave351_scan_team(const gpm2_wave351_in_t *in, int32_t dir) {
    int32_t v=in->arg[0],n=0;
    if(in->table==0)return -1;
    for(;;){if(n>12)return -1;v+=dir;if(v==13)v=0;if(v==-1)v=12;if((uint64_t)v*0xe78>=in->table_capacity)return -1;if(in->table[v*0xe78]==(uint8_t)in->arg[1])return v;n++;}
}
int32_t gpm2_next_matching_team4ab510(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) { if(!wave351_ok(in,out))return -1;return wave351_scan_team(in,1); }
int32_t gpm2_prev_matching_team4ab590(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) { if(!wave351_ok(in,out))return -1;return wave351_scan_team(in,-1); }

static int32_t wave351_startup(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out, uint32_t solo, uint32_t callback) {
    if(!wave351_ok(in,out))return -1;
    if(in->value_66dc37!=0)wave345_event(out,0x487760,0,0,0,0,0,0);
    if(in->value_57b2ee==0)wave345_event(out,solo,0,0,0,0,0,0);
    else{wave345_event(out,0x509e50,0x7f02,0,0,0,0,0);wave345_event(out,0x50ab10,0,0,0,0,0,0);wave345_event(out,0x4119f0,0,0,0,0,0,0);out->final_values[0]=callback;out->final_values[1]=2000;}
    return 1;
}
int32_t gpm2_startup_branch411700(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) { return wave351_startup(in,out,0x4117b0,0x411780); }
int32_t gpm2_startup_branch411a40(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) { return wave351_startup(in,out,0x411ac0,0x411b50); }

int32_t gpm2_timer_or_mode_callback4506e0(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave351_ok(in,out))return -1;
    if(in->value_71755c==1)wave345_event(out,0x450770,0,0,0,0,0,0);
    else if(in->byte_6e8ef0==10){wave345_event(out,0x4074b0,0,0,0,0,0,0);if(in->helper_result[0]==in->value_715090)wave345_event(out,0xffff0000u,0,0,0,0,0,0);}
    else if(in->byte_6e8ef0==11){wave345_event(out,0x44fce0,0,0,0,0,0,0);if(in->helper_result[0]==in->value_717610)wave345_event(out,0xffff0001u,0,0,0,0,0,0);}
    return 1;
}

int32_t gpm2_mode_table_dispatch4860d0(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t o,v;
    if(!wave351_ok(in,out)||in->table==0)return -1;
    wave345_event(out,0x411d80,0x718890,0x104,0,0,0,0);out->final_values[0]=(uint32_t)in->value_6dc7e0;
    o=(uint32_t)in->value_717610*0x40u;if((uint64_t)o+4>in->table_capacity)return -1;v=race_record_read_u32(in->table,(int32_t)o);
    if(v==0x20)wave345_event(out,0x453c40,0,0,0,0,0,0);else if(v==0x21)wave345_event(out,0x457140,0,0,0,0,0,0);else if(v==0x22)wave345_event(out,0x458c60,0,0,0,0,0,0);
    return 1;
}

int32_t gpm2_switch_table_lookup41ddc0(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t base;
    if(!wave351_ok(in,out)||in->table==0)return in->arg[0];
    base=in->arg[0]==4?0:in->arg[0]==5?0x3000:in->arg[0]==6?0x6000:in->arg[0]==7?0x9000:0xffffffffu;
    if(base==0xffffffffu)return in->arg[0];
    base+=(uint32_t)in->arg[1]*(in->arg[0]==7?0x4eu:0x4cu);
    if((uint64_t)base+4>in->table_capacity)return in->arg[0];
    return (int32_t)race_record_read_u32(in->table,(int32_t)base);
}

int32_t gpm2_vertical_copy_loop405150(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i,pos=in->arg[0];
    if(!wave351_ok(in,out))return -1;
    out->final_values[1]=(uint32_t)(in->value_6e5718+0x10);
    wave345_event(out,0x408fa0,0x6dc7f0,0,0,0,0,0);
    for(i=0;i<in->arg[2]-2;i++){pos+=0x10;wave345_event(out,0x408fa0,0x6dc7f0,0,0,0,0,0);}
    pos+=0x10;wave345_event(out,0x408fa0,0x6dc7f0,0,0,0,0,0);out->final_values[0]=(uint32_t)pos;return 1;
}

int32_t gpm2_thirteen_button_init447210(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i;
    if(!wave351_ok(in,out))return -1;
    wave345_event(out,0x411340,0,0,0,0,0,0);out->final_values[0]=(uint32_t)in->helper_result[0];
    for(i=0;i<13;i++)wave345_event(out,0x447300,(uint32_t)i,0,0,0,0,0);
    wave345_event(out,0x447270,0,0,0,0,0,0);return 1;
}

int32_t gpm2_conditional_button_state44f460(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave351_ok(in,out))return -1;
    if(in->arg[0]!=0)wave345_event(out,0x44eb90,(uint32_t)in->arg[0],(uint32_t)(in->arg[1]==0?4:0),0,0,0,0);
    return 1;
}

int32_t gpm2_mode99_button_loop446620(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i;
    if(!wave351_ok(in,out))return -1;
    wave345_event(out,0x40bd30,99,0,0,0,0,0);wave345_event(out,0x411340,0,0,0,0,0,0);wave345_event(out,0x44ad40,2,0xe,1,0,0,0);
    for(i=0;i<13;i++)wave345_event(out,0x446680,(uint32_t)i,0,0,0,0,0);
    return 1;
}

int32_t gpm2_network_mode_refresh4a5140(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave351_ok(in,out))return -1;
    if(in->value_57b2ee!=0&&in->value_57b2e6==0)wave345_event(out,0x506c40,0x1d,0,0xfe,0,0,4);
    if(in->value_717610!=0)wave345_event(out,0x4a5360,0,0,0,0,0,0);
    return 1;
}

int32_t gpm2_track_width_write4d1570(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t o;
    if(!wave351_ok(in,out)||in->table==0)return -1;
    wave345_event(out,0x4d14f0,(uint32_t)in->arg[0],0,0,0,0,0);o=(uint32_t)in->arg[0]*0xe78u+2;
    if((uint64_t)o+2>in->table_capacity)return -1;race_record_write_s16(in->table,(int32_t)o,(int16_t)(in->helper_result[0]==0?0:200));return 1;
}

int32_t gpm2_sixteen_item_loop452ae0(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i;
    if(!wave351_ok(in,out))return -1;
    wave345_event(out,0x44ad40,2,0x11,1,0,0,0);wave345_event(out,0x7208a0,0x17a3,0x6dace0,0xff,0,0,0);wave345_event(out,0x406de0,0x6dace0,0x14,0x1e,0,0xdc,0);
    for(i=0;i<16;i++)wave345_event(out,0x452f10,(uint32_t)i,0,0,0,0,0);
    return 1;
}

int32_t gpm2_table_forward_init46f290(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t o;
    if(!wave351_ok(in,out)||in->table==0)return -1;
    o=(uint32_t)in->arg[0]*0x40u;if((uint64_t)o+0x24>in->table_capacity)return -1;
    out->final_values[0]=race_record_read_u32(in->table,(int32_t)o);out->final_values[1]=race_record_read_u32(in->table,(int32_t)o+4);out->final_values[2]=race_record_read_u32(in->table,(int32_t)o+8);out->final_values[3]=race_record_read_u32(in->table,(int32_t)o+0xc);out->final_values[4]=race_record_read_u32(in->table,(int32_t)o+0x20);out->final_values[5]=(uint32_t)in->arg[1];out->final_values[6]=(uint32_t)in->arg[2];out->final_values[7]=race_record_read_u32(in->table,(int32_t)o+0x1c)|(uint32_t)in->arg[3];out->final_values[8]=(uint32_t)in->arg[0];
    wave345_event(out,0x46f8b0,0,0,0,0,0,0);return 1;
}

int32_t gpm2_heading_redraw447270(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave351_ok(in,out))return -1;
    out->final_values[0]=0xdc;wave345_event(out,0x409ad0,0x1d,0x33,0x14a,0x10,0x400,0);wave345_event(out,0x7208a0,(uint32_t)(in->value_69c99c+0x3b34),0x6dace0,0xff,0,0,0);wave345_event(out,0x4039a0,0x6dace0,0x1d,0x33,0,0,0);
    if(in->arg[0]!=0)wave345_event(out,0x44d6a0,0x1d,0x33,0x14a,0x10,0,0);
    return 1;
}
static int32_t wave350_ok(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) { return in != 0 && wave345_begin(out) == 1; }
static int32_t wave350_mem(const gpm2_wave350_in_t *in, uint32_t offset, uint32_t width) { return in->table != 0 && (uint64_t)offset + width <= in->table_capacity; }

int32_t gpm2_button_enable44fe90(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t o;
    if (!wave350_ok(in,out)) return -1;
    o=(uint32_t)in->arg[0]*0x40u;
    if(!wave350_mem(in,o,4)) return -1;
    race_record_write_u32(in->table,(int32_t)o,race_record_read_u32(in->table,(int32_t)o)&0xfffffffcu);
    wave345_event(out,0x44eb90,(uint32_t)in->arg[0],(uint32_t)(in->arg[1]==0?4:0),0,0,0,0);
    return 1;
}

int32_t gpm2_track_length_write4d15d0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t o;
    if (!wave350_ok(in,out)) return -1;
    wave345_event(out,0x4d14f0,(uint32_t)in->arg[0],0,0,0,0,0);
    o=(uint32_t)in->arg[0]*0xe78u;
    if(!wave350_mem(in,o,2)) return -1;
    race_record_write_s16(in->table,(int32_t)o,(int16_t)(in->helper_result[0]==0?0:0x15e));
    return 1;
}

int32_t gpm2_sync_marks46ef50(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    if (!wave350_ok(in,out)) return -1;
    wave345_event(out,0x46eef0,(uint32_t)in->value_6dc7e0,0,0,0,0,0);
    if(in->helper_result[0]!=in->arg[1]) {
        wave345_event(out,0x46eeb0,(uint32_t)in->arg[0],0,0,0,0,0);
        wave345_event(out,0x46eeb0,(uint32_t)in->arg[0],1,0,0,0,0);
        wave345_event(out,0x46eeb0,(uint32_t)in->arg[0],2,0,0,0,0);
        wave345_event(out,0x46ef20,(uint32_t)in->value_6dc7e0,(uint32_t)in->arg[1],0,0,0,0);
    }
    return 1;
}

static int32_t wave350_sum_cost(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out, int32_t fixed) {
    int32_t i,total=0;
    if(!wave350_ok(in,out)) return 0;
    for(i=0;i<in->arg[1] && i<8;i++) {
        wave345_event(out,0x4cff40,(uint32_t)in->value_6dc7e0,(uint32_t)(fixed?10:i),0,0,0,0);
        total+=in->helper_result[i];
    }
    out->result=total;
    return total;
}
int32_t gpm2_sum_fixed_cost4d0030(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) { return wave350_sum_cost(in,out,1); }
int32_t gpm2_sum_indexed_cost4cffd0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) { return wave350_sum_cost(in,out,0); }

int32_t gpm2_random_grid_init4e5700(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave350_ok(in,out)) return -1;
    out->final_values[0]=(uint8_t)(in->rand_result[0]*10/0x7fff);
    out->final_values[1]=(uint16_t)(in->rand_result[1]*10/0x7fff);
    out->final_values[2]=(uint8_t)(in->rand_result[2]*10/0x7fff);
    wave345_event(out,0x4e5330,0,0,0,0,0,0);
    return 1;
}

int32_t gpm2_pit_button_select4d8130(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t o;int32_t v;
    if(!wave350_ok(in,out)) return -1;
    o=(uint32_t)in->arg[0]*0xb7cu+(uint32_t)in->arg[1]*0x2au;
    if(!wave350_mem(in,o,6)) return -1;
    v=race_record_read_s16(in->table,(int32_t)o);if(v<0)v=-v;
    if(v==4 && race_record_read_u32(in->table,(int32_t)o+2)==0)wave345_event(out,0x450270,(uint32_t)in->arg[2],0,0,0,0,0);
    else wave345_event(out,0x450010,(uint32_t)in->arg[2],0,0,0,0,0);
    return 1;
}

int32_t gpm2_table_or_minus42ae80(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t o;
    if(!wave350_ok(in,out)) return 0xffffffffu;
    wave345_event(out,0x42ae40,(uint32_t)in->arg[0],(uint32_t)in->arg[1],0,0,0,0);
    if(in->helper_result[0]==0)return -1;
    o=(uint32_t)(in->arg[1]+4)*0x34u+(uint32_t)in->arg[0]*0xe78u;
    if(!wave350_mem(in,o,1))return -1;
    out->result=in->table[o];
    return out->result;
}

int32_t gpm2_password_flash4d3950(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t color;
    if(!wave350_ok(in,out))return -1;
    color=in->value_69c998==0?0xe0:10;
    out->final_values[0]=(uint32_t)(in->value_69c998==0);
    wave345_event(out,0x40d810,0x71a290,0x140,0x104,color,0,0xc);
    return 1;
}

int32_t gpm2_table_dword42b270(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t o;
    if(!wave350_ok(in,out))return 0;
    wave345_event(out,0x42ae40,(uint32_t)in->arg[0],(uint32_t)in->arg[1],0,0,0,0);
    if(in->helper_result[0]==0)return 0;
    wave345_event(out,0x42aef0,(uint32_t)in->arg[0],(uint32_t)in->arg[1],0,0,0,0);
    o=(uint32_t)in->helper_result[1]+2;
    if(!wave350_mem(in,o,4))return 0;
    out->result=(int32_t)race_record_read_u32(in->table,(int32_t)o);
    return out->result;
}

int32_t gpm2_password_flash_alt4d39c0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t color;
    if(!wave350_ok(in,out))return -1;
    color=in->value_69c998==0?0xf:0xb;
    out->final_values[0]=(uint32_t)(in->value_69c998==0);
    wave345_event(out,0x405530,0x222,0x136,0x227,0x136,color,0);
    wave345_event(out,0x44d6a0,0x222,0x136,5,1,0,0);
    return 1;
}

int32_t gpm2_race_mode_branch4ec130(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave350_ok(in,out))return -1;
    if(in->value_717610==1){
        if(in->value_645d02==0)wave345_event(out,0x4e8400,0,0,0,0,0,0);
        else if(in->value_645d02==10)wave345_event(out,0x4c3df0,0,0,0,0,0,0);
        else wave345_event(out,0x480000,1,0,0,0,0,0);
    }
    return 1;
}

int32_t gpm2_race_menu_select4707e0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave350_ok(in,out))return -1;
    if(in->arg[0]==0)wave345_event(out,0x473290,0,0,0,0,0,0);
    else if(in->arg[0]==1){out->final_values[0]=0;wave345_event(out,0x470860,0,0,0,0,0,0);}
    else if(in->arg[0]==2){out->final_values[1]=1;wave345_event(out,0x472180,0,0,0,0,0,0);}
    return 1;
}

int32_t gpm2_track_mode_init4d2150(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t row;
    if(!wave350_ok(in,out))return -1;
    out->final_values[0]=(uint32_t)in->value_57b2e6;
    if(in->byte_6adb1e==10)out->final_values[1]=0x19;
    else{
        row=(uint32_t)in->value_57b2e6*0xe78u;
        if(!wave350_mem(in,row,4))return -1;
        out->final_values[1]=race_record_read_u32(in->table,(int32_t)row)==0?0x18:0x39;
    }
    wave345_event(out,0x4ce7e0,0,0,0,0,0,0);
    return 1;
}

int32_t gpm2_race_display_mode480000(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    int32_t flags;
    if(!wave350_ok(in,out))return -1;
    flags=in->value_66e508;
    if(in->arg[0]==4||in->arg[0]==8)flags=0;
    else if(in->arg[0]==2)flags|=8;
    out->final_values[0]=(uint32_t)flags;out->final_values[1]=(uint32_t)in->value_6e8ed0;out->final_values[2]=(uint32_t)in->arg[0];
    wave345_event(out,0x4a8720,0,0,0,0,0,0);wave345_event(out,0x518b90,0,0,0,0,0,0);wave345_event(out,0x480090,0,0,0,0,0,0);
    return 1;
}

int32_t gpm2_position_swap470770(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave350_ok(in,out))return -1;
    out->final_values[0]=(uint32_t)in->value_6803a8;out->final_values[1]=(uint32_t)in->value_6803ac;out->final_values[2]=(uint32_t)in->value_6be730;out->final_values[3]=(uint32_t)in->value_6be734;out->final_values[4]=0xc;
    wave345_event(out,0x46f490,(uint32_t)in->arg[0],0,0,0,0,0);wave345_event(out,0x470100,0,0,0,0,0,0);
    return 1;
}

int32_t gpm2_menu_value_refresh4193c0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave350_ok(in,out))return -1;
    if(in->value_715090!=0){
        uint32_t row=(uint32_t)(in->byte_6e8ef0==10?in->value_715090:in->value_717610)*0x40u;
        uint8_t *base=in->byte_6e8ef0==10?in->table:in->table2;
        if(base==0||(uint64_t)row+4>(in->byte_6e8ef0==10?in->table_capacity:in->table2_capacity))return -1;
        out->final_values[0]=race_record_read_u32(base,(int32_t)row);
    }
    wave345_event(out,0x406e20,0,0,0,0,0,0);wave345_event(out,0x417370,0,0,0,0,0,0);wave345_event(out,0x4174c0,0,0,0,0,0,0);
    return 1;
}

int32_t gpm2_race_exit_branch424d10(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave350_ok(in,out))return -1;
    wave345_event(out,0x406e20,4,0,0,0,0,0);
    if(in->value_645d02==10)wave345_event(out,0x4c3df0,0,0,0,0,0,0);
    else if(in->value_6b7420==8)wave345_event(out,0x413200,0,0,0,0,0,0);
    else wave345_event(out,0x41b090,0,0,0,0,0,0);
    return 1;
}

int32_t gpm2_owner_buttons416e20(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    uint32_t helper;
    int32_t i;
    if(!wave350_ok(in,out))return -1;
    helper=in->value_6dc7e0==in->value_6e8b04?0x450270:0x450160;
    for(i=4;i<=6;i++)wave345_event(out,helper,(uint32_t)i,0,0,0,0,0);
    return 1;
}

int32_t gpm2_multiplayer_prompt4793d0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave350_ok(in,out))return -1;
    if(in->value_57b2ee==0)wave345_event(out,0x479430,1,0,0,0,0,0);
    else{wave345_event(out,0x509ed0,0,0,0,0,0,0);wave345_event(out,0x506b90,0xfe,0,0x4793d0,0x502670,0,0);}
    return 1;
}

int32_t gpm2_personnel_resources413200(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave350_ok(in,out))return -1;
    out->final_values[0]=(uint32_t)(in->value_57b2ee==0?in->value_6dc7e0:in->value_57b2e6);
    out->final_values[1]=0;out->final_values[2]=(uint32_t)in->value_6e8ed0;
    wave345_event(out,0x403340,0x715cd0,(uint32_t)in->value_6e8ed0,0x5280,0,0,0);
    wave345_event(out,0x403340,0x715ce0,0x6f7344,0xc004,0,0,0);
    wave345_event(out,0x413280,0,0,0,0,0,0);
    return 1;
}

int32_t gpm2_mtcstrip_loop444ce0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i;
    if(!wave350_ok(in,out))return -1;
    wave345_event(out,0x40bd30,0x2d,0,0,0,0,0);wave345_event(out,0x4126e0,0,0,0,0,0,0);wave345_event(out,0x411d80,0x717288,0x24,0,0,0,0);
    for(i=0;i<0xb;i++)wave345_event(out,0x4452f0,(uint32_t)i,0,0,0,0,0);
    out->final_values[0]=10;wave345_event(out,0x7208a0,0x1248,0x6dace0,0xff,0,0,0);wave345_event(out,0x4039a0,0x6dace0,10,3,7,0,0);
    return 1;
}

int32_t gpm2_first_active_screen4f5050(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i=0;
    if(!wave350_ok(in,out)||in->table==0)return -1;
    while(i<=6){
        uint32_t o=(uint32_t)i*0x555au;
        if((uint64_t)o+8>in->table_capacity)return -1;
        if(race_record_read_u32(in->table,(int32_t)o+4)!=0&&race_record_read_u32(in->table,(int32_t)o)!=0)break;
        i++;
    }
    wave345_event(out,0x4f50e0,(uint32_t)i,0,0,0,0,0);
    return 1;
}

int32_t gpm2_team_name_index535fb0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    int32_t i;
    if(!wave350_ok(in,out)||in->table==0||in->table2==0)return 0;
    for(i=0;i<=0xc;i++){
        uint32_t a=(uint32_t)in->arg[0]*0x46u,b=(uint32_t)i*10u;
        if((uint64_t)a+10>in->table_capacity||(uint64_t)b+10>in->table2_capacity)return 0;
        if(strcmp((char *)in->table+a,(char *)in->table2+b)==0){out->result=i;return i;}
    }
    return 0;
}

int32_t gpm2_front_screen_refresh40ad20(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out) {
    if(!wave350_ok(in,out))return -1;
    wave345_event(out,0x40ac00,0,0,0,0,0,0);
    wave345_event(out,0x40ae50,(uint32_t)in->helper_result[0],0,0,0,0,0);
    if(in->helper_result[0]==9999){
        wave345_event(out,0x409c50,0,0,0,0,0,0);
        if(in->helper_result[1]!=0&&in->value_715074!=in->helper_result[1]){
            wave345_event(out,0x40adf0,0,0,0,0,0,0);
            wave345_event(out,0x44d670,0,0x14,0x280,0x10e,0,0);
            wave345_event(out,0x409cf0,(uint32_t)in->helper_result[1],0,0,0,0,0);
        }
    }
    return 1;
}
int32_t gpm2_helper42a090_counter_increment(const gpm2_lookup_wrapper_in_t *in, gpm2_lookup_wrapper_out_t *out) {
    if (in == 0 || lookup_wrapper_begin(out) < 0) return -1;
    out->helper42a090_calls = 1;
    out->counter_after = in->counter_715ca4 + 1;
    return 1;
}

static int32_t helper443f50_constant(uint32_t value, gpm2_lookup_wrapper_out_t *out) {
    if (lookup_wrapper_begin(out) < 0) return -1;
    out->helper443f50_calls = 1;
    out->helper443f50_arg = value;
    return 1;
}

int32_t gpm2_helper443f50_one(gpm2_lookup_wrapper_out_t *out) { return helper443f50_constant(1, out); }

int32_t gpm2_helper443f50_zero(gpm2_lookup_wrapper_out_t *out) { return helper443f50_constant(0, out); }

static int32_t more_small_begin(gpm2_more_small_wrappers_out_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    out->calls = 1;
    return 1;
}

int32_t gpm2_ui_main_window_show6(uint32_t window, gpm2_more_small_wrappers_out_t *out) {
    if (more_small_begin(out) < 0) return -1;
    out->show_args[0] = window;
    out->show_args[1] = 6;
    return 1;
}

int32_t gpm2_local_constant5(gpm2_more_small_wrappers_out_t *out) {
    if (more_small_begin(out) < 0) return -1;
    out->local_value = 5;
    return 1;
}

int32_t gpm2_large_stack_noop(gpm2_more_small_wrappers_out_t *out) { return more_small_begin(out); }

int32_t gpm2_helper44eaf0_forward(uint32_t arg, gpm2_more_small_wrappers_out_t *out) {
    if (more_small_begin(out) < 0) return -1;
    out->helper44eaf0_arg = arg;
    return 1;
}

static int32_t helper4508f0_constant(uint32_t a, uint32_t b, gpm2_more_small_wrappers_out_t *out) {
    if (more_small_begin(out) < 0) return -1;
    out->helper4508f0_args[0] = a;
    out->helper4508f0_args[1] = b;
    return 1;
}

int32_t gpm2_helper4508f0_type21_enable(gpm2_more_small_wrappers_out_t *out) { return helper4508f0_constant(0x15, 1, out); }

int32_t gpm2_helper4508f0_type21_disable(gpm2_more_small_wrappers_out_t *out) { return helper4508f0_constant(0x15, 0, out); }

int32_t gpm2_helper4508f0_zero_or_flag(gpm2_more_small_wrappers_out_t *out) {
    if (helper4508f0_constant(0, 0, out) < 0) return -1;
    out->flags_after = 1;
    return 1;
}

int32_t gpm2_helper406e20_zero(gpm2_more_small_wrappers_out_t *out) {
    if (more_small_begin(out) < 0) return -1;
    out->helper406e20_arg = 0;
    return 1;
}

static int32_t stateful_small_begin(gpm2_stateful_small_wrappers_out_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_word645d02_clear_helper40b0a0(gpm2_stateful_small_wrappers_out_t *out) {
    if (stateful_small_begin(out) < 0) return -1;
    out->word645d02 = 0;
    out->helper40b0a0_calls = 1;
    return 1;
}

int32_t gpm2_byte6909da_set_helper462e80(uint8_t value, gpm2_stateful_small_wrappers_out_t *out) {
    if (stateful_small_begin(out) < 0) return -1;
    out->byte6909da = value;
    out->helper462e80_calls = 1;
    return 1;
}

int32_t gpm2_helper40b0a0_forward_475710(gpm2_stateful_small_wrappers_out_t *out) {
    if (stateful_small_begin(out) < 0) return -1;
    out->helper40b0a0_calls = 1;
    return 1;
}

int32_t gpm2_cleanup475730_476b50(gpm2_stateful_small_wrappers_out_t *out) {
    if (stateful_small_begin(out) < 0) return -1;
    out->word645d02 = 0;
    out->helper475730_calls = 1;
    out->helper476b50_calls = 1;
    return 1;
}

int32_t gpm2_helper481270_one(gpm2_stateful_small_wrappers_out_t *out) {
    if (stateful_small_begin(out) < 0) return -1;
    out->helper481270_arg = 1;
    return 1;
}

int32_t gpm2_helper4875c0_if_flag(const gpm2_stateful_small_wrappers_in_t *in,
                                  gpm2_stateful_small_wrappers_out_t *out) {
    if (in == 0 || stateful_small_begin(out) < 0) return -1;
    if (in->flag_638cf4 != 0) out->helper4875c0_calls = 1;
    return 1;
}

int32_t gpm2_state69c994_one_helper4a3e80(gpm2_stateful_small_wrappers_out_t *out) {
    if (stateful_small_begin(out) < 0) return -1;
    out->state69c994 = 1;
    out->helper4a3e80_calls = 1;
    return 1;
}

int32_t gpm2_network_close_helper4a3e30(gpm2_stateful_small_wrappers_out_t *out) {
    if (stateful_small_begin(out) < 0) return -1;
    out->network_close_calls = 1;
    out->helper4a3e30_calls = 1;
    return 1;
}

static int32_t media_wrapper_begin(gpm2_media_wrapper_out_t *out) {
    if (out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_chdir_game_data(gpm2_media_wrapper_out_t *out) {
    if (media_wrapper_begin(out) < 0) return -1;
    out->chdir_calls = 1;
    out->chdir_path = 0x6dd3f0;
    return 1;
}

static int32_t sound_flags3(uint32_t sound, gpm2_media_wrapper_out_t *out) {
    if (media_wrapper_begin(out) < 0) return -1;
    out->sound_args[0] = sound;
    out->sound_args[1] = 3;
    return 1;
}

int32_t gpm2_sound_play_flags3(uint32_t sound, gpm2_media_wrapper_out_t *out) { return sound_flags3(sound, out); }

int32_t gpm2_sound_stop_flags3(gpm2_media_wrapper_out_t *out) { return sound_flags3(0, out); }

int32_t gpm2_waveout_close(const gpm2_media_wrapper_in_t *in, gpm2_media_wrapper_out_t *out) {
    if (in == 0 || media_wrapper_begin(out) < 0) return -1;
    out->wave_close_calls = 1;
    out->wave_handle = in->wave_handle_61b238;
    return 1;
}

int32_t gpm2_dword4_difference(const uint8_t *a, const uint8_t *b, gpm2_media_wrapper_out_t *out) {
    if (a == 0 || b == 0 || media_wrapper_begin(out) < 0) return -1;
    return (int32_t)(network_read_u32(a + 4) - network_read_u32(b + 4));
}

int32_t gpm2_helper40b0a0_forward_4d7160(gpm2_media_wrapper_out_t *out) {
    if (media_wrapper_begin(out) < 0) return -1;
    out->helper40b0a0_calls = 1;
    return 1;
}

static int32_t network_mode_misc_begin(const gpm2_network_mode_misc_in_t *in,
                                       gpm2_network_mode_misc_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_network_dialog_misc_proc(const gpm2_network_mode_misc_in_t *in,
                                      gpm2_network_mode_misc_out_t *out) {
    int32_t i;
    if (network_mode_misc_begin(in, out) < 0) return -1;
    if (in->args[1] == 0x0f) out->pre_text_calls = 2;
    out->forward_calls = 1;
    for (i = 0; i < 4; i++) out->forward_args[i] = in->args[i];
    return 1;
}

int32_t gpm2_network_mode_byte_update(const gpm2_network_mode_misc_in_t *in,
                                      gpm2_network_mode_misc_out_t *out) {
    if (network_mode_misc_begin(in, out) < 0) return -1;
    if (in->mode_57b2ee != 0 && in->own_player_57b2e6 == 0 &&
        (int32_t)in->current_67db2b != (int32_t)in->argument && (in->word_66e508 & 8) == 0) {
        out->network_send_calls = 1;
        out->network_type = 0x88;
        out->network_size = 4;
    }
    out->stored_67db2b = (uint8_t)in->argument;
    return 1;
}

int32_t gpm2_network_mode12_enter(const gpm2_network_mode_misc_in_t *in,
                                  gpm2_network_mode_misc_out_t *out) {
    if (network_mode_misc_begin(in, out) < 0) return -1;
    out->word_645d02 = 0;
    out->state_69c994 = 12;
    out->word_66d40a = 1;
    out->word_61b262 = 4;
    out->helper5191d0 = 1;
    return 1;
}

int32_t gpm2_network_mode_two_calls(const gpm2_network_mode_misc_in_t *in,
                                    gpm2_network_mode_misc_out_t *out) {
    if (network_mode_misc_begin(in, out) < 0) return -1;
    out->helper480420 = 1;
    out->helper4875a0 = 1;
    return 1;
}

int32_t gpm2_network_mode_state_calculate(const gpm2_network_mode_misc_in_t *in,
                                          gpm2_network_mode_misc_out_t *out) {
    if (network_mode_misc_begin(in, out) < 0) return -1;
    out->helper50bb50_args[0] = in->argument;
    out->helper50bb50_args[1] = 2;
    out->result_69c998 = in->helper50bb50_result;
    out->word_67db2c = (uint16_t)in->helper50bb50_result;
    out->state_69c994 = in->argument;
    out->word_638cf0 = (uint16_t)in->argument;
    out->helper4a1f20_args[0] = in->helper50bb50_result;
    out->helper4a1f20_args[1] = in->argument;
    out->word_645d00 = (uint16_t)in->helper4a1f20_result;
    return 1;
}

int32_t gpm2_network_mode_counter_step(const gpm2_network_mode_misc_in_t *in,
                                       gpm2_network_mode_misc_out_t *out) {
    uint8_t old;
    if (network_mode_misc_begin(in, out) < 0) return -1;
    out->helper4f4b30 = 1;
    old = in->byte_66dc37;
    out->byte_66dc37 = (uint8_t)(old + 1);
    if (old >= 5) out->register50bf00 = 1;
    else out->reset50add0 = 1;
    return 1;
}

int32_t gpm2_network_mode_register_callback(const gpm2_network_mode_misc_in_t *in,
                                            gpm2_network_mode_misc_out_t *out) {
    if (network_mode_misc_begin(in, out) < 0) return -1;
    out->register_args[0] = 0x50bf20;
    out->register_args[1] = 0;
    return 1;
}

int32_t gpm2_network_mode_candidate_scan(const gpm2_network_mode_rotation_in_t *in,
                                         gpm2_network_mode_rotation_out_t *out) {
    int32_t i;
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    for (i = 0; i < 3; i++) {
        int32_t candidate = i + in->start;
        int32_t value;
        if (candidate > 2) candidate -= 3;
        if (candidate < 0 || candidate > 2) return -1;
        value = in->helper4a1f20_results[candidate];
        out->helper4a1f20_calls++;
        if (out->helper4a1f20_calls == 1) {
            out->candidate_args[0] = (uint32_t)candidate;
            out->candidate_args[1] = in->argument;
        }
        if (-1 != value && in->table_byte < 8) {
            out->word_645d00 = in->initial_word_645d00;
            return candidate;
        }
    }
    out->word_645d00 = in->initial_word_645d00;
    return in->start;
}

int32_t gpm2_network_mode_rotation_scan(const gpm2_network_mode_rotation_in_t *in,
                                        gpm2_network_mode_rotation_out_t *out) {
    int32_t original;
    int32_t current;
    int32_t i;
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    original = in->start;
    current = in->start;
    for (i = 0; i < 3; i++) {
        int32_t result;
        if (current == 2) current = 0;
        else current++;
        result = in->scan_results[i];
        out->scan_calls++;
        if (out->scan_calls == 1) {
            out->scan_args[0] = in->argument;
            out->scan_args[1] = (uint32_t)current;
        }
        current = result;
        if (result != original) break;
    }
    return current;
}

static int32_t network_mode_orchestrator_begin(const gpm2_network_mode_orchestrator_in_t *in,
                                               gpm2_network_mode_orchestrator_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_network_mode_periodic_tick(const gpm2_network_mode_orchestrator_in_t *in,
                                        gpm2_network_mode_orchestrator_out_t *out) {
    if (network_mode_orchestrator_begin(in, out) < 0) return -1;
    if (in->dword_717610 == 0) return 1;
    if (in->byte_66dc37 == 5) {
        out->helper4b3530 = 1;
        out->helper450010_calls = 2;
        out->helper407920 = 1;
        out->register_callback = 0x50b920;
    } else {
        out->helper50bca0 = 1;
        out->wait1500 = 1;
        if (in->mode_57b2ee == 2) out->helper523150 = 1;
    }
    return 1;
}

int32_t gpm2_network_mode_recalculate_all(const gpm2_network_mode_orchestrator_in_t *in,
                                          gpm2_network_mode_orchestrator_out_t *out) {
    if (network_mode_orchestrator_begin(in, out) < 0) return -1;
    if (in->mode_57b2ee != 0 && in->own_player_57b2e6 == 0) {
        uint32_t i;
        if (in->count_57b2ea > 0 && (in->result_bytes_646057 == 0 || in->result_bytes_capacity < 0)) return -1;
        for (i = 0; i < in->count_57b2ea; i++) {
            out->calculate_calls++;
            out->last_calculate_arg = (int32_t)i;
            if (i < 8 && (uint32_t)in->result_bytes_capacity > i) in->result_bytes_646057[i] = in->calculate_results[i];
        }
        out->word_638cf0 = (uint16_t)in->own_player_57b2e6;
        out->calculate_calls++;
        out->last_calculate_arg = (int16_t)out->word_638cf0;
    } else {
        out->word_638cf0 = in->word_6dc7e0;
        out->calculate_calls = 1;
        out->last_calculate_arg = (int16_t)in->word_6dc7e0;
    }
    return 1;
}

int32_t gpm2_network_mode_screen_enter(const gpm2_network_mode_orchestrator_in_t *in,
                                       gpm2_network_mode_orchestrator_out_t *out) {
    if (network_mode_orchestrator_begin(in, out) < 0) return -1;
    out->region411d80 = 1;
    out->helper42bf40 = 1;
    if ((in->word_66e508 & 8) != 0) out->helper50bfa0 = 1;
    else out->helper50cd80 = 1;
    out->byte_715080 = 0xff;
    if ((in->word_66e508 & 8) == 0) out->helper4a77e0 = 1;
    else {
        out->getdc_calls = 1;
        out->helper51fc00 = 1;
    }
    return 1;
}

int32_t gpm2_network_mode_animation_tick(const gpm2_network_mode_anim_in_t *in,
                                         gpm2_network_mode_anim_out_t *out) {
    static const int32_t positions[6] = {0,0x1b4,0x170,0x130,0xf0,0xb0};
    uint32_t counter;
    (void)positions;
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    counter = in->counter_6610fc + 1;
    out->counter = counter;
    if (counter <= 5) {
        out->blit_calls = 1;
        out->blit_x = (int32_t)(5 - counter);
        out->rect_calls = 1;
        return 1;
    }
    out->helper450060 = 1;
    if (in->helper450060_result == 0) {
        out->helper407920 = 1;
        return 1;
    }
    if (in->mode_57b2ee == 0 || in->own_player_57b2e6 == 0) {
        out->helper407920 = 1;
        out->blit_calls = 5;
        out->rect_calls = 1;
    }
    if (in->mode_57b2ee == 0 || in->own_player_57b2e6 == 0) out->register_mode12 = 0x50bcc0;
    return 1;
}

int32_t gpm2_network_mode_random_development_tick(const gpm2_network_mode_anim_in_t *in,
                                                  gpm2_network_mode_anim_out_t *out) {
    int32_t doubled;
    int32_t quotient;
    int32_t idx;
    int32_t i;
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    doubled = (int32_t)((uint32_t)in->random_raw * 2u);
    quotient = doubled / 0x7fff;
    if (quotient != 0) return 1;
    idx = in->lookup441650_result;
    if (idx >= 0 && idx < 8 && in->values441650[idx] < 4) out->increment441650 = 1;
    idx = in->lookup441710_result;
    if (idx >= 0 && idx < 8 && in->values441710[idx] < 4) out->increment441710 = 1;
    idx = in->lookup4416b0_result;
    if (idx >= 0 && idx < 8 && in->values4416b0[idx] < 4) out->increment4416b0 = 1;
    for (i = 0; i < 3; i++) {
        idx = in->lookup4417d0_results[i] - 1;
        if (idx >= 0 && idx < 8 && in->byte_table[idx] < 4) out->byte_increments[i] = 1;
    }
    return 1;
}

static int32_t race_small_begin(const gpm2_race_small_helpers_in_t *in,
                                gpm2_race_small_helpers_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_race_command_filter_forward(const gpm2_race_small_helpers_in_t *in,
                                         gpm2_race_small_helpers_out_t *out) {
    uint32_t command;
    if (race_small_begin(in, out) < 0) return -1;
    command = in->args[2];
    if (command == 9 || command == 8 || command == 10 || command == 16) return 0;
    out->forward4ce400 = 1;
    return in->forward_result;
}

int32_t gpm2_race_dword_compare(const gpm2_race_small_helpers_in_t *in,
                                gpm2_race_small_helpers_out_t *out) {
    uint32_t a,b;
    if (race_small_begin(in, out) < 0 || in->left == 0 || in->right == 0) return -1;
    a = *in->left;
    b = *in->right;
    if (a > b) return 1;
    if (a < b) return -1;
    return 0;
}

static int32_t race_cleanup_chain(const gpm2_race_small_helpers_in_t *in,
                                  gpm2_race_small_helpers_out_t *out,
                                  int32_t extra) {
    if (race_small_begin(in, out) < 0) return -1;
    out->ui406e20 = 1;
    out->helper5270a0 = 1;
    out->helper4875a0 = 1;
    out->helper523390 = 1;
    out->helper50abc0 = extra;
    return 1;
}

int32_t gpm2_race_cleanup_chain_extra(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out) { return race_cleanup_chain(in, out, 1); }

int32_t gpm2_race_cleanup_chain_a(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out) { return race_cleanup_chain(in, out, 0); }

int32_t gpm2_race_cleanup_chain_b(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out) { return race_cleanup_chain(in, out, 0); }

int32_t gpm2_race_odd_lane_call(const gpm2_race_small_helpers_in_t *in,
                                gpm2_race_small_helpers_out_t *out) {
    int32_t value;
    if (race_small_begin(in, out) < 0) return -1;
    value = (int32_t)in->args[0] * 2 + 1;
    if (in->args[1] == 0) value++;
    out->odd_value = value;
    if ((in->word_66e508 & 0x100) != 0) out->helper511b00_arg = value;
    return 1;
}

int32_t gpm2_race_record64_find(const gpm2_race_small_helpers_in_t *in,
                                gpm2_race_small_helpers_out_t *out) {
    uint32_t i;
    if (race_small_begin(in, out) < 0 || in->records_692f9c == 0 || in->records_capacity < 0) return -1;
    for (i = 0; i < in->count_71760c; i++) {
        if ((uint64_t)i * 64 + 4 > (uint32_t)in->records_capacity) return -1;
        if (network_read_u32(in->records_692f9c + i * 64) == in->argument) return (int32_t)i;
    }
    return (int32_t)in->count_71760c;
}

int32_t gpm2_race_forward_then_helper(const gpm2_race_small_helpers_in_t *in,
                                      gpm2_race_small_helpers_out_t *out) {
    int32_t i;
    if (race_small_begin(in, out) < 0) return -1;
    out->forward513600 = 1;
    for (i = 0; i < 3; i++) out->forward_args[i] = in->args[i];
    out->helper513690 = 1;
    return 1;
}

int32_t gpm2_race_timeout_state_check(const gpm2_race_small_helpers_in_t *in,
                                      gpm2_race_small_helpers_out_t *out) {
    if (race_small_begin(in, out) < 0) return -1;
    if (in->dword_715078 == 0x20 && in->helper450060_result == 0) {
        out->state_717610 = 2;
        out->helper514fd0 = 1;
        out->dword_715078 = 0;
    }
    return 1;
}

int32_t gpm2_race_random_table_write(const gpm2_race_small_helpers_in_t *in,
                                     gpm2_race_small_helpers_out_t *out) {
    int32_t quotient;
    if (race_small_begin(in, out) < 0) return -1;
    out->table_offset = in->argument * 1542 + (uint32_t)in->selector_byte * 3 + 0x517;
    out->value1 = 3;
    quotient = (int32_t)((uint32_t)in->random_raw * 10u) / 0x7fff;
    out->value2 = (uint8_t)(quotient + 0x23);
    return 1;
}

static int32_t race_screen_begin(const gpm2_race_screen_helpers_in_t *in,
                                 gpm2_race_screen_helpers_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_race_grid_rows_draw(const gpm2_race_screen_helpers_in_t *in,
                                 gpm2_race_screen_helpers_out_t *out) {
    int32_t i;
    int32_t y = 0x10;
    if (race_screen_begin(in, out) < 0) return -1;
    for (i = 0; i < 10; i++) {
        y += 0x10;
        out->row_y[i] = y;
    }
    out->row_calls = 10;
    out->row_stride = 151;
    return 1;
}

int32_t gpm2_race_special_status_draw(const gpm2_race_screen_helpers_in_t *in,
                                      gpm2_race_screen_helpers_out_t *out) {
    if (race_screen_begin(in, out) < 0) return -1;
    if (in->dword_695f00 == 0x481250 && in->byte_6e8ef0 == 0x0b) {
        out->fill_calls = 1;
        if (in->byte_66dc37 == 2) out->helper482840 = 1;
        out->text_render_calls = 1;
        out->text_arg = in->argument;
        out->rect_calls = 1;
    }
    return 1;
}

int32_t gpm2_race_string_records_shift(const gpm2_race_screen_helpers_in_t *in,
                                       gpm2_race_screen_helpers_out_t *out) {
    int32_t i;
    if (race_screen_begin(in, out) < 0 || in->records_646080 == 0 || in->records_capacity < 0x5a0 ||
        in->text == 0) return -1;
    for (i = 0; i < 9; i++) {
        memmove(in->records_646080 + i * 151, in->records_646080 + (i + 1) * 151, 151);
        out->copy_calls++;
    }
    memcpy(in->records_646080 + 0x54f, in->text, strlen(in->text) + 1);
    out->copy_calls++;
    out->word_67dbd4 = 9;
    out->helper512530_args[0] = 0;
    out->helper512530_args[1] = 9;
    return 1;
}

int32_t gpm2_race_indexed_status_update(const gpm2_race_screen_helpers_in_t *in,
                                        gpm2_race_screen_helpers_out_t *out) {
    if (race_screen_begin(in, out) < 0) return -1;
    if (in->byte_a != in->byte_b) {
        out->helper512530_calls = 1;
        out->helper512530_args[0] = 1;
        out->helper512530_args[1] = 1000 + in->table_byte;
    }
    return 1;
}

static int32_t race_control_begin(const gpm2_race_control_helpers_in_t *in,
                                  gpm2_race_control_helpers_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_race_slot_values_assign(const gpm2_race_control_helpers_in_t *in,
                                     gpm2_race_control_helpers_out_t *out) {
    int32_t i;
    if (race_control_begin(in, out) < 0) return -1;
    out->helper511670 = 1;
    for (i = 0; i < 13; i++) {
        out->write_offsets[i] = (uint32_t)in->slot_values[i] * 87u;
        out->write_values[i] = (uint8_t)i;
        out->writes++;
    }
    return 1;
}

int32_t gpm2_race_control_state_set(const gpm2_race_control_helpers_in_t *in,
                                    gpm2_race_control_helpers_out_t *out) {
    uint32_t result;
    if (race_control_begin(in, out) < 0 || in->records_638ba8 == 0) return -1;
    out->dword_69c994 = in->arg0;
    out->call50bbd0_args[0] = in->arg0;
    out->call50bbd0_args[1] = in->arg1;
    out->result50bbd0 = in->result50bbd0;
    out->call4a1f20_args[0] = in->arg1;
    out->call4a1f20_args[1] = in->arg0;
    result = in->result4a1f20;
    out->result4a1f20 = result;
    out->helper489940 = 1;
    out->dword_54dfcc = in->arg0;
    out->dword_54dfc4 = in->arg1;
    out->dword_54dfc0 = in->arg2;
    out->dword_54dfa4 = in->records_638ba8[result * 1542u + 0x511u];
    return 1;
}

int32_t gpm2_race_numeric_status_draw(const gpm2_race_control_helpers_in_t *in,
                                      gpm2_race_control_helpers_out_t *out) {
    if (race_control_begin(in, out) < 0) return -1;
    if (in->arg0 != 0) out->fill_calls = 1;
    out->helper514530_arg = in->dword_69c99c;
    sprintf_s(out->formatted, sizeof(out->formatted), "%u", in->helper514530_result);
    out->text_render_calls = 1;
    if (in->arg0 != 0) out->rect_calls = 1;
    return 1;
}

int32_t gpm2_race_control_id_lookup(const gpm2_race_control_helpers_in_t *in,
                                    gpm2_race_control_helpers_out_t *out) {
    static const int32_t table[12] = {5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4};
    if (race_control_begin(in, out) < 0) return -1;
    return table[in->arg0] + 0x1dc4;
}

static int32_t race_orchestration_begin(const gpm2_race_screen_orchestration_in_t *in,
                                        gpm2_race_screen_orchestration_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

static int32_t race_screen_open_common(const gpm2_race_screen_orchestration_in_t *in,
                                       gpm2_race_screen_orchestration_out_t *out,
                                       uint32_t resource, uint32_t width, uint32_t height,
                                       uint32_t proc_a, uint32_t proc_b) {
    if (race_orchestration_begin(in, out) < 0) return -1;
    out->prep_calls = 3;
    out->resource_ids[0] = resource;
    out->registrations = 1;
    out->register_args[0] = width;
    out->register_args[1] = height;
    out->register_args[2] = 0;
    out->register_args[3] = 0;
    out->register_args[4] = proc_a;
    out->register_args[5] = proc_b;
    out->helper405c90 = 1;
    out->helper406770 = 1;
    out->final_args[0] = 0;
    out->final_args[1] = in->dword_6e932c;
    return 1;
}

int32_t gpm2_race_screen_open_a(const gpm2_race_screen_orchestration_in_t *in,
                                gpm2_race_screen_orchestration_out_t *out) {
    return race_screen_open_common(in, out, 0x23a7, 0x140, 0x100, 0x5121a0, 0x512230);
}

int32_t gpm2_race_screen_open_b(const gpm2_race_screen_orchestration_in_t *in,
                                gpm2_race_screen_orchestration_out_t *out) {
    return race_screen_open_common(in, out, 0x2425, 0x1e2, 0x170, 0x5122f0, 0x512500);
}

int32_t gpm2_race_object_status_draw(const gpm2_race_screen_orchestration_in_t *in,
                                     gpm2_race_screen_orchestration_out_t *out) {
    if (race_orchestration_begin(in, out) < 0) return -1;
    out->resource_ids[0] = in->arg0 + 0x44c;
    out->mode_byte = 0x0b;
    if (in->byte_66dc37 == 2) {
        out->helper482840 = 1;
        out->text_variant = 2;
    } else {
        out->text_variant = 1;
    }
    out->rect_calls = 1;
    return 1;
}

int32_t gpm2_race_control_transition(const gpm2_race_screen_orchestration_in_t *in,
                                     gpm2_race_screen_orchestration_out_t *out) {
    if (race_orchestration_begin(in, out) < 0) return -1;
    if (in->word_66d40a == 0 && in->word_67d9d6 == 0) return 1;
    out->resets = 3;
    if ((in->table_word & 1) != 0) {
        out->helper516460 = 1;
        return 1;
    }
    out->control_calls = 1;
    out->control_args[0] = in->arg0;
    out->control_args[1] = in->arg1;
    out->control_args[2] = in->arg2;
    if (in->result4112e0 != 0) out->callback513690 = 1;
    else out->helper513690_direct = 1;
    return 1;
}

int32_t gpm2_race_control_dispatch(const gpm2_race_screen_orchestration_in_t *in,
                                   gpm2_race_screen_orchestration_out_t *out) {
    uint32_t i;
    if (race_orchestration_begin(in, out) < 0) return -1;
    if (in->dword_57b2ee != 0) {
        if (in->dword_57b2e6 == 0) {
            out->lock_sets = 1;
            for (i = 0; i < in->dword_57b2ea && i < 16; i++) {
                out->item_helper_args[out->item_helper_calls++] = i;
                out->item_ids[out->item_calls++] = i;
            }
            out->lock_sets++;
        }
    } else {
        out->transition_calls = 1;
        out->transition_args[0] = 0;
        out->transition_args[1] = 0;
        out->transition_args[2] = 1;
    }
    return 1;
}

static int32_t race_table_begin(const gpm2_race_table_helpers_in_t *in,
                                gpm2_race_table_helpers_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_race_tables_reset(const gpm2_race_table_helpers_in_t *in,
                               gpm2_race_table_helpers_out_t *out) {
    if (race_table_begin(in, out) < 0) return -1;
    out->clears = 39 * 6 + 1510;
    out->word_67dbd4 = 9;
    return 1;
}

int32_t gpm2_race_table_value_previous(const gpm2_race_table_helpers_in_t *in,
                                       gpm2_race_table_helpers_out_t *out) {
    uint32_t current;
    if (race_table_begin(in, out) < 0) return -1;
    out->word_67dbd4 = (uint16_t)in->word_67dbd4;
    current = in->current;
    if (in->word_67dbd4 > 0) {
        out->word_67dbd4 = (uint16_t)(in->word_67dbd4 - 1);
        out->helper512530_args[0] = 0;
        out->helper512530_args[1] = out->word_67dbd4;
    }
    if (in->byte_a == in->byte_b || current + 1 == in->byte_b ||
        (current == 9 && in->byte_b == 0)) {
        out->current = current;
        return 1;
    }
    current++;
    if (current == 10) current = 0;
    out->current = current;
    out->helper512530_args2[0] = 1;
    out->helper512530_args2[1] = 1000 + in->table_byte;
    return 1;
}

int32_t gpm2_race_table_value_next(const gpm2_race_table_helpers_in_t *in,
                                   gpm2_race_table_helpers_out_t *out) {
    uint32_t old;
    uint32_t current;
    if (race_table_begin(in, out) < 0) return -1;
    out->word_67dbd4 = (uint16_t)in->word_67dbd4;
    current = in->current;
    if (in->word_67dbd4 < 9) {
        out->word_67dbd4 = (uint16_t)(in->word_67dbd4 + 1);
        out->helper512530_args[0] = 0;
        out->helper512530_args[1] = out->word_67dbd4;
    }
    if (in->byte_a == in->byte_b || current == in->byte_a) {
        out->current = current;
        return 1;
    }
    old = current;
    current--;
    if (old == 0) current = 9;
    out->current = current;
    out->helper512530_args2[0] = 1;
    out->helper512530_args2[1] = 1000 + in->table_byte;
    return 1;
}

int32_t gpm2_race_screen_open_c(const gpm2_race_table_helpers_in_t *in,
                                gpm2_race_table_helpers_out_t *out) {
    if (race_table_begin(in, out) < 0) return -1;
    out->close_calls = 1;
    out->prep_calls = 3;
    out->resource_ids[0] = 0x23a7;
    out->register_args[0] = 0x140;
    out->register_args[1] = 0x100;
    out->register_args[4] = 0x511ec0;
    out->register_args[5] = 0x5120e0;
    out->or_flag = 0x20;
    out->placement_calls = 1;
    out->final_args[0] = 0;
    out->final_args[1] = in->dword_6e932c;
    return 1;
}

static int32_t race_small_state_begin(const gpm2_race_small_state_in_t *in,
                                gpm2_race_small_state_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_race_auxiliary_reset(const gpm2_race_small_state_in_t *in,
                                  gpm2_race_small_state_out_t *out) {
    if (race_small_state_begin(in, out) < 0) return -1;
    if (in->dword_66d1a8 != 0) out->helper4823f0 = 1;
    out->clears = 2;
    return 1;
}

int32_t gpm2_race_shutdown_chain(const gpm2_race_small_state_in_t *in,
                                 gpm2_race_small_state_out_t *out) {
    if (race_small_state_begin(in, out) < 0) return -1;
    out->calls = 8;
    return 1;
}

int32_t gpm2_race_data_tables_load(const gpm2_race_small_state_in_t *in,
                                   gpm2_race_small_state_out_t *out) {
    if (race_small_state_begin(in, out) < 0) return -1;
    out->loads = 3;
    out->load_sizes[0] = 0xd000;
    out->load_sizes[1] = 0x36b0;
    out->load_sizes[2] = 0xf578;
    return 1;
}

int32_t gpm2_race_data_block_load(const gpm2_race_small_state_in_t *in,
                                  gpm2_race_small_state_out_t *out) {
    if (race_small_state_begin(in, out) < 0) return -1;
    out->loads = 1;
    out->load_sizes[0] = 0xae;
    out->load_addrs[0] = in->dword_713cf0 + 0x61a8;
    return 1;
}

int32_t gpm2_race_ui_element_create(const gpm2_race_small_state_in_t *in,
                                    gpm2_race_small_state_out_t *out) {
    if (race_small_state_begin(in, out) < 0) return -1;
    out->ui_args[0] = 0;
    out->ui_args[1] = 6;
    out->ui_args[2] = 0x37;
    out->ui_args[3] = 0x40;
    out->ui_args[4] = 0x20;
    out->ui_args[5] = 0x66d410;
    return 1;
}

int32_t gpm2_race_helper40bd30_55(const gpm2_race_small_state_in_t *in,
                                  gpm2_race_small_state_out_t *out) {
    if (race_small_state_begin(in, out) < 0) return -1;
    out->helper40bd30_args[0] = 0x55;
    return 1;
}

int32_t gpm2_race_tick_gate(const gpm2_race_small_state_in_t *in,
                            gpm2_race_small_state_out_t *out) {
    if (race_small_state_begin(in, out) < 0) return -1;
    if (in->dword_57b2ee != 0) out->byte_715080 = 0xff;
    out->helper480420 = 1;
    if (!(in->byte_66dc37 == 5 && in->byte_67db2b == 0)) out->helper4875a0 = 1;
    return 1;
}

int32_t gpm2_race_low_control_slot_scan(const gpm2_race_small_state_in_t *in,
                                        gpm2_race_small_state_out_t *out) {
    int32_t i;
    if (race_small_state_begin(in, out) < 0 || in->records_638ba8 == 0) return -1;
    for (i = 0; i < 3; i++) {
        uint32_t index = in->arg0 * 3u + (uint32_t)i;
        if (in->records_638ba8[index * 1542u + 0x514u] < 8) return i;
    }
    return 0;
}

int32_t gpm2_race_state_initialize51df(const gpm2_race_small_state_in_t *in,
                                   gpm2_race_small_state_out_t *out) {
    if (race_small_state_begin(in, out) < 0) return -1;
    out->dword_6dc704 = in->dword_6e8ed0;
    out->byte_67db2a = 0;
    out->loads = 1;
    out->helper525ac0 = 1;
    return 1;
}

int32_t gpm2_race_control_bytes_reset(const gpm2_race_small_state_in_t *in,
                                      gpm2_race_small_state_out_t *out) {
    if (race_small_state_begin(in, out) < 0) return -1;
    out->clears = 40;
    return 1;
}

static int32_t race_utility_begin(const gpm2_race_utility_in_t *in,
                                  gpm2_race_utility_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_race_mode_cleanup_gate(const gpm2_race_utility_in_t *in,
                                    gpm2_race_utility_out_t *out) {
    if (race_utility_begin(in, out) < 0) return -1;
    if (in->dword_717610 != 0) out->cleanup_calls = 3;
    return 1;
}

int32_t gpm2_race_text_position_after_space(const gpm2_race_utility_in_t *in,
                                            gpm2_race_utility_out_t *out) {
    uint32_t result;
    if (race_utility_begin(in, out) < 0) return -1;
    result = in->result539c30 + 1;
    if (result == 1) result = in->arg0;
    return (int32_t)result;
}

int32_t gpm2_race_dword66e50c_clear(const gpm2_race_utility_in_t *in,
                                    gpm2_race_utility_out_t *out) {
    if (race_utility_begin(in, out) < 0) return -1;
    out->clears = 1;
    return 1;
}

int32_t gpm2_race_mode_helper_gate(const gpm2_race_utility_in_t *in,
                                   gpm2_race_utility_out_t *out) {
    if (race_utility_begin(in, out) < 0) return -1;
    if (in->dword_717610 != 0) out->helper4e8650 = 1;
    return 1;
}

int32_t gpm2_race_record_word30c_reset(const gpm2_race_utility_in_t *in,
                                       gpm2_race_utility_out_t *out) {
    if (race_utility_begin(in, out) < 0 || in->record == 0) return -1;
    in->record[0x30c] = 0;
    in->record[0x30d] = 0;
    return 1;
}

int32_t gpm2_race_window_show_one(const gpm2_race_utility_in_t *in,
                                  gpm2_race_utility_out_t *out) {
    if (race_utility_begin(in, out) < 0) return -1;
    out->window_args[0] = in->dword_6e932c;
    out->window_args[1] = 1;
    return 1;
}

int32_t gpm2_race_zero_helper524cf0(const gpm2_race_utility_in_t *in,
                                    gpm2_race_utility_out_t *out) {
    if (race_utility_begin(in, out) < 0) return -1;
    out->helper_args[0] = 0;
    return 1;
}

int32_t gpm2_race_one_helper524f00(const gpm2_race_utility_in_t *in,
                                   gpm2_race_utility_out_t *out) {
    if (race_utility_begin(in, out) < 0) return -1;
    out->helper_args[0] = 1;
    return 1;
}

int32_t gpm2_race_wrapped_helper5250f0(const gpm2_race_utility_in_t *in,
                                       gpm2_race_utility_out_t *out) {
    if (race_utility_begin(in, out) < 0) return -1;
    out->helper4f86d0_args[0] = 1;
    out->helper5250f0_args[0] = in->arg0;
    out->helper4f8830 = 1;
    return 1;
}

int32_t gpm2_race_state10_enter(const gpm2_race_utility_in_t *in,
                                gpm2_race_utility_out_t *out) {
    if (race_utility_begin(in, out) < 0) return -1;
    out->dword_69c994 = 10;
    out->helper532820 = 1;
    return 1;
}

int32_t gpm2_race_session_close_gate(const gpm2_race_utility_in_t *in,
                                     gpm2_race_utility_out_t *out) {
    if (race_utility_begin(in, out) < 0) return -1;
    if (in->byte_66dc37 != 0) {
        out->fixed_calls = 3;
        if (in->dword_57b2ee != 0 && in->word_645d02 != 5) {
            out->helper533ba0_args[0] = in->dword_57b2e6;
        }
    }
    return 1;
}

int32_t gpm2_race_session_open_gate(const gpm2_race_utility_in_t *in,
                                    gpm2_race_utility_out_t *out) {
    if (race_utility_begin(in, out) < 0) return -1;
    if (in->byte_66dc37 != 0) {
        out->fixed_calls = 2;
        if (in->dword_57b2ee != 0 && in->word_645d02 != 5) out->helper533b50 = 1;
    }
    return 1;
}

static int32_t race_forwarding_begin(const gpm2_race_forwarding_in_t *in,
                                     gpm2_race_forwarding_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_race_dword66d3a8_clear(const gpm2_race_forwarding_in_t *in,
                                    gpm2_race_forwarding_out_t *out) {
    if (race_forwarding_begin(in, out) < 0) return -1;
    out->clears = 1;
    return 1;
}

int32_t gpm2_race_doubled_byte_plus51(const gpm2_race_forwarding_in_t *in,
                                      gpm2_race_forwarding_out_t *out) {
    if (race_forwarding_begin(in, out) < 0) return -1;
    return in->byte_66d3b6 * 2 + 0x33;
}

int32_t gpm2_race_mode_tick_forward(const gpm2_race_forwarding_in_t *in,
                                    gpm2_race_forwarding_out_t *out) {
    if (race_forwarding_begin(in, out) < 0) return -1;
    if (in->dword_717610 == 1) {
        out->helper533b50 = 1;
        if (in->word_67d9d6 != 0) out->helper52bcb0 = 1;
        else out->helper519760 = 1;
    }
    return 1;
}

int32_t gpm2_race_signed_div300_plus150(const gpm2_race_forwarding_in_t *in,
                                        gpm2_race_forwarding_out_t *out) {
    if (race_forwarding_begin(in, out) < 0) return -1;
    return in->arg0 / 300 + 150;
}

int32_t gpm2_race_network_setup_chain(const gpm2_race_forwarding_in_t *in,
                                      gpm2_race_forwarding_out_t *out) {
    if (race_forwarding_begin(in, out) < 0) return -1;
    out->resource_ids[0] = 0x3b21;
    out->session_args[0] = 0;
    out->session_args[1] = 1;
    out->tail_calls = 2;
    return 1;
}

int32_t gpm2_race_record_type30_send(const gpm2_race_forwarding_in_t *in,
                                     gpm2_race_forwarding_out_t *out) {
    if (race_forwarding_begin(in, out) < 0) return -1;
    out->record_index = in->arg1;
    out->send_args[0] = 30;
    out->send_args[1] = 0;
    out->send_args[2] = in->arg0;
    out->send_args[3] = 0;
    out->send_args[4] = 1;
    out->send_args[5] = 0x17;
    return 1;
}

int32_t gpm2_race_draw_and_forward(const gpm2_race_forwarding_in_t *in,
                                   gpm2_race_forwarding_out_t *out) {
    int32_t i;
    if (race_forwarding_begin(in, out) < 0) return -1;
    out->forward_type = 0xfe;
    for (i = 0; i < 4; i++) out->draw_args[i] = in->args[i];
    return 1;
}

int32_t gpm2_race_forward6_zero(const gpm2_race_forwarding_in_t *in,
                                gpm2_race_forwarding_out_t *out) {
    int32_t i;
    if (race_forwarding_begin(in, out) < 0) return -1;
    out->forward6_args[0] = 0;
    out->forward6_args[1] = 0xfe;
    for (i = 0; i < 4; i++) out->forward6_args[i + 2] = in->args[i];
    return 1;
}

int32_t gpm2_race_timer_start(const gpm2_race_forwarding_in_t *in,
                              gpm2_race_forwarding_out_t *out) {
    if (race_forwarding_begin(in, out) < 0) return -1;
    out->dword_54dfa8 = in->arg0;
    out->kill_timer = 1;
    out->timer_args[0] = 0;
    out->timer_args[1] = 0;
    out->timer_args[2] = 10000;
    out->timer_args[3] = 0x532930;
    out->dword_54e128 = in->timer_result;
    return 1;
}

int32_t gpm2_race_timer_stop(const gpm2_race_forwarding_in_t *in,
                             gpm2_race_forwarding_out_t *out) {
    if (race_forwarding_begin(in, out) < 0) return -1;
    out->kill_args[0] = 0;
    out->kill_args[1] = in->dword_54e128;
    return 1;
}

int32_t gpm2_race_timer_callback(const gpm2_race_forwarding_in_t *in,
                                 gpm2_race_forwarding_out_t *out) {
    if (race_forwarding_begin(in, out) < 0) return -1;
    out->kill_timer = 1;
    out->dword_589fa4 = in->dword_57b2e6;
    out->dword_717610 = 1;
    out->helper519670 = 1;
    return 1;
}

int32_t gpm2_race_network_type29_send(const gpm2_race_forwarding_in_t *in,
                                      gpm2_race_forwarding_out_t *out) {
    if (race_forwarding_begin(in, out) < 0) return -1;
    if (in->dword_57b2ee != 0) {
        out->payload[0] = 6;
        out->payload[1] = 0;
        out->send_args[0] = 0x1d;
        out->send_args[5] = 8;
    }
    return 1;
}

static int32_t media_utility_begin(const gpm2_media_utility_in_t *in,
                                   gpm2_media_utility_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_network_type29_arg_send(const gpm2_media_utility_in_t *in,
                                     gpm2_media_utility_out_t *out) {
    if (media_utility_begin(in, out) < 0) return -1;
    if (in->dword_57b2ee != 0) {
        out->payload[0] = 10;
        out->payload[1] = in->arg0;
        out->send_args[0] = 0x1d;
        out->send_args[2] = 0xfb;
        out->send_args[5] = 8;
    }
    return 1;
}

int32_t gpm2_network_type29_nine_send(const gpm2_media_utility_in_t *in,
                                      gpm2_media_utility_out_t *out) {
    if (media_utility_begin(in, out) < 0) return -1;
    if (in->dword_57b2ee != 0) {
        out->payload[0] = 9;
        out->send_args[0] = 0x1d;
        out->send_args[2] = 0xfe;
        out->send_args[5] = 8;
    }
    return 1;
}

int32_t gpm2_media_stream_close(const gpm2_media_utility_in_t *in,
                                gpm2_media_utility_out_t *out) {
    if (media_utility_begin(in, out) < 0) return -1;
    out->helper5352d0_args[0] = in->dword_5424ec;
    out->helper5352d0_args[1] = 0x465;
    if (in->dword_54b97c != 0) out->close_calls = 1;
    return 1;
}

int32_t gpm2_media_stream_callback_install(const gpm2_media_utility_in_t *in,
                                           gpm2_media_utility_out_t *out) {
    if (media_utility_begin(in, out) < 0) return -1;
    out->dword_54cc2c = 0x5361a0;
    out->install_args[1] = 0x66;
    return in->byte_54cc30;
}

int32_t gpm2_media_allocate_cell(const gpm2_media_utility_in_t *in,
                                 gpm2_media_utility_out_t *out) {
    if (media_utility_begin(in, out) < 0 || in->out_cell == 0) return -1;
    if (in->result539c00 == 0) return 8;
    *in->out_cell = in->result539c00;
    out->count_delta = 1;
    return 0;
}

int32_t gpm2_media_free_cell(const gpm2_media_utility_in_t *in,
                             gpm2_media_utility_out_t *out) {
    if (media_utility_begin(in, out) < 0 || in->out_cell == 0) return -1;
    out->free_arg = *in->out_cell;
    *in->out_cell = 0;
    out->count_delta = -1;
    return 1;
}

int32_t gpm2_media_stream_write_gate(const gpm2_media_utility_in_t *in,
                                     gpm2_media_utility_out_t *out) {
    if (media_utility_begin(in, out) < 0) return -1;
    if (in->arg1 != 0 && in->arg2 != 0 && in->dword_54cca4 != 0) {
        out->write_args[0] = in->arg1;
        out->write_args[1] = in->arg2;
        out->write_args[2] = in->dword_71c8e4;
        out->write_args[3] = in->dword_54cca4;
        out->write_args[4] = 1;
        out->write_args[5] = 0x4090;
        out->write_args[6] = 0xffffffffu;
        out->dword_71c7f8 = 1;
    }
    return 1;
}

int32_t gpm2_media_stream_event_callback(const gpm2_media_utility_in_t *in,
                                         gpm2_media_utility_out_t *out) {
    if (media_utility_begin(in, out) < 0) return -1;
    out->format_arg = in->dword_54cb58;
    out->byte_71c800 = 1;
    return 1;
}

int32_t gpm2_media_timer_cleanup(const gpm2_media_utility_in_t *in,
                                 gpm2_media_utility_out_t *out) {
    if (media_utility_begin(in, out) < 0) return -1;
    out->dword_71c804 = 0;
    out->dword_71c808 = in->dword_71c808;
    if (in->dword_71c808 != 0) {
        out->kill_args[0] = 0;
        out->kill_args[1] = in->dword_71c808;
        if (in->kill_result != 0) out->dword_71c808 = 0;
    }
    return 1;
}

static int32_t stream_scan_begin(const gpm2_stream_scan_in_t *in,
                                 gpm2_stream_scan_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_stream_write_forward(const gpm2_stream_scan_in_t *in,
                                  gpm2_stream_scan_out_t *out) {
    if (stream_scan_begin(in, out) < 0) return -1;
    out->forward_args[0] = in->args[0];
    out->forward_args[1] = in->args[1];
    out->forward_args[2] = in->args[2];
    if (in->byte_71c800 != 0) {
        out->tail_args[0] = in->dword_71c8dc;
        out->tail_args[1] = in->dword_5498e4;
        out->tail_args[2] = in->dword_54cca4;
    }
    return 1;
}

int32_t gpm2_stream_free_slot_scan(const gpm2_stream_scan_in_t *in,
                                   gpm2_stream_scan_out_t *out) {
    int32_t i;
    if (stream_scan_begin(in, out) < 0) return -1;
    for (i = 0; i < 4 && in->statuses[i] != 0; i++) {}
    return i;
}

int32_t gpm2_stream_value_slot_scan(const gpm2_stream_scan_in_t *in,
                                    gpm2_stream_scan_out_t *out) {
    int32_t i;
    if (stream_scan_begin(in, out) < 0) return -1;
    for (i = 0; i < 3 && in->values[i] != in->arg0; i++) {}
    return i;
}

int32_t gpm2_stream_name_slot_scan(const gpm2_stream_scan_in_t *in,
                                   gpm2_stream_scan_out_t *out) {
    int32_t i;
    if (stream_scan_begin(in, out) < 0) return -1;
    for (i = 0; i < 4 && in->compare_results[i] != 0; i++) {}
    return i;
}

int32_t gpm2_stream_value_slot_forward(const gpm2_stream_scan_in_t *in,
                                       gpm2_stream_scan_out_t *out) {
    return gpm2_stream_value_slot_scan(in, out);
}

int32_t gpm2_stream_flag_callback(const gpm2_stream_scan_in_t *in,
                                  gpm2_stream_scan_out_t *out) {
    if (stream_scan_begin(in, out) < 0) return -1;
    out->dword_5498b8 = 1;
    return 1;
}

static int32_t dplay_begin(const gpm2_directplay_wrapper_in_t *in,
                           gpm2_directplay_wrapper_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

static int32_t dplay_method(const gpm2_directplay_wrapper_in_t *in,
                            gpm2_directplay_wrapper_out_t *out, uint32_t offset) {
    if (dplay_begin(in, out) < 0) return -1;
    if (in->object == 0) return (int32_t)0x80004005;
    out->method_calls = 1;
    out->method_offsets[0] = offset;
    return in->method_result;
}

int32_t gpm2_dplay_method10(const gpm2_directplay_wrapper_in_t *in,
                            gpm2_directplay_wrapper_out_t *out) {
    return dplay_method(in, out, 0x10);
}

int32_t gpm2_dplay_method24(const gpm2_directplay_wrapper_in_t *in,
                            gpm2_directplay_wrapper_out_t *out) {
    int32_t r = dplay_method(in, out, 0x24);
    if (r >= 0 && out != 0) out->method_args[0] = in->args[0];
    return r;
}

int32_t gpm2_dplay_method30(const gpm2_directplay_wrapper_in_t *in,
                            gpm2_directplay_wrapper_out_t *out) {
    return dplay_method(in, out, 0x30);
}

int32_t gpm2_dplay_method50(const gpm2_directplay_wrapper_in_t *in,
                            gpm2_directplay_wrapper_out_t *out) {
    return dplay_method(in, out, 0x50);
}

int32_t gpm2_dplay_caps_field8(const gpm2_directplay_wrapper_in_t *in,
                               gpm2_directplay_wrapper_out_t *out) {
    if (dplay_begin(in, out) < 0) return -1;
    out->method_calls = 1;
    out->method_offsets[0] = 0x38;
    out->method_args[0] = in->object;
    out->method_args[1] = 1;
    return (int32_t)in->caps_field8;
}

int32_t gpm2_dplay_available(const gpm2_directplay_wrapper_in_t *in,
                             gpm2_directplay_wrapper_out_t *out) {
    if (dplay_begin(in, out) < 0) return -1;
    return in->object != 0;
}

int32_t gpm2_dplay_method64(const gpm2_directplay_wrapper_in_t *in,
                            gpm2_directplay_wrapper_out_t *out) {
    return dplay_method(in, out, 0x64);
}

int32_t gpm2_dplay_method74(const gpm2_directplay_wrapper_in_t *in,
                            gpm2_directplay_wrapper_out_t *out) {
    return dplay_method(in, out, 0x74);
}

int32_t gpm2_dplay_close_and_probe(const gpm2_directplay_wrapper_in_t *in,
                                   gpm2_directplay_wrapper_out_t *out) {
    if (dplay_begin(in, out) < 0) return -1;
    out->method_calls = 1;
    out->method_offsets[0] = 0x24;
    out->helper538a00 = 1;
    return in->method_result >= 0;
}

int32_t gpm2_dplay_timer_reset(const gpm2_directplay_wrapper_in_t *in,
                               gpm2_directplay_wrapper_out_t *out) {
    if (dplay_begin(in, out) < 0) return -1;
    out->helper538a00 = 1;
    out->timer_args[0] = in->dword_57b2c0;
    out->timer_args[1] = 0x11;
    out->timer_args[2] = in->arg0 == 1 ? 60 : 1000;
    out->timer_args[3] = 0;
    out->diagnostic_calls = 1;
    return 1;
}

static int32_t network_small2_begin(const gpm2_network_small2_in_t *in,
                                    gpm2_network_small2_out_t *out) {
    if (in == 0 || out == 0) return -1;
    memset(out, 0, sizeof(*out));
    return 1;
}

int32_t gpm2_network_idle_loop(const gpm2_network_small2_in_t *in,
                               gpm2_network_small2_out_t *out) {
    if (network_small2_begin(in, out) < 0) return -1;
    out->idle_calls = 1;
    out->infinite_loop = 1;
    return 1;
}

int32_t gpm2_network_timer_object_close(const gpm2_network_small2_in_t *in,
                                        gpm2_network_small2_out_t *out) {
    if (network_small2_begin(in, out) < 0) return -1;
    out->kill_args[0] = in->dword_57b2c0;
    out->kill_args[1] = 0x11;
    out->diagnostics = 1;
    if (in->dword_71eaa8 != 0) {
        out->object_close = 1;
        out->diagnostics++;
    }
    return 1;
}

int32_t gpm2_network_callback_install(const gpm2_network_small2_in_t *in,
                                      gpm2_network_small2_out_t *out) {
    if (network_small2_begin(in, out) < 0) return -1;
    out->install_args[0] = in->dword_6be6fc;
    out->install_args[1] = 0x8c;
    out->install_args[2] = in->dword_57b2c0;
    out->install_args[3] = 0x538a90;
    return (int32_t)in->timer_result;
}

int32_t gpm2_network_player_count_read(const gpm2_network_small2_in_t *in,
                                       gpm2_network_small2_out_t *out) {
    if (network_small2_begin(in, out) < 0) return -1;
    return in->byte_57b2ea;
}

uint32_t gpm2_import_thunk_target(uint32_t va) {
    uint32_t i;
    for (i = 0; i < sizeof(gpm2_import_thunks) / sizeof(gpm2_import_thunks[0]); i++)
        if (gpm2_import_thunks[i].va == va) return gpm2_import_thunks[i].target;
    return 0;
}

int32_t gpm2_import_thunk_count(void) {
    return (int32_t)(sizeof(gpm2_import_thunks) / sizeof(gpm2_import_thunks[0]));
}

static int32_t runtime_small_begin(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out){if(in==0||out==0)return -1;memset(out,0,sizeof(*out));return 1;}

int32_t gpm2_runtime_heap_constants(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out){if(runtime_small_begin(in,out)<0)return -1;out->call_args[0]=0x10000;out->call_args[1]=0x30000;return 1;}

int32_t gpm2_runtime_naked_ret(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out){return runtime_small_begin(in,out);}

int32_t gpm2_runtime_ecx_store(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out){if(runtime_small_begin(in,out)<0)return -1;out->dword_71ed88=in->ecx;return 1;}

int32_t gpm2_runtime_jump53daf0(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out){return runtime_small_begin(in,out);}

int32_t gpm2_runtime_method68_mask(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out){if(runtime_small_begin(in,out)<0)return -1;return in->result>0?(in->result&0x80):in->result;}

int32_t gpm2_runtime_alloc_forward(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out){if(runtime_small_begin(in,out)<0)return -1;out->call_args[0]=in->ecx;out->call_args[1]=1;return in->result;}

int32_t gpm2_runtime_free_forward(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out){if(runtime_small_begin(in,out)<0)return -1;out->call_args[0]=in->ecx;return in->result;}

int32_t gpm2_runtime_method50_normalize(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out){if(runtime_small_begin(in,out)<0)return -1;if(in->result<0)return in->result;return in->result==0;}

uint32_t gpm2_runtime_crc32c_step(uint32_t ecx,uint32_t edx,const uint32_t *table){return table[(edx^ecx)&0xff]^(ecx>>8);}

uint32_t gpm2_runtime_forward53da50(uint32_t edx,uint32_t arg,uint32_t *out0,uint32_t *out1){*out0=edx;*out1=arg;return 0x539c1e;}

int32_t gpm2_empty_jump40f750(void){return 1;}

int32_t gpm2_empty_jump428040(void){return 1;}

int32_t gpm2_empty_helper_wave245(void){return 1;}

int32_t gpm2_zero_return447e90(void){return 0;}

int32_t gpm2_helper40bd30_arg(int32_t x){return x;}

int32_t gpm2_zero_helper406e20(void){return 0;}

int32_t gpm2_word5b7960_read(int16_t x){return x;}

int32_t gpm2_forward4f51e0(int32_t x){return x;}

int32_t gpm2_flag717608_set(void){return 1;}

int32_t gpm2_zero537ac0(void){return 0;}

static int32_t gpm2_ui_render_number_impl(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out,int32_t variant){out->convert_args[0]=(int32_t)in->args[0];out->convert_args[2]=10;out->convert_variant=variant;out->render_args[0]=(int32_t)in->args[0];out->render_args[1]=(int32_t)in->args[1];out->render_args[2]=(int32_t)in->args[2];out->render_args[3]=(int32_t)in->args[3];return 1;}

int32_t gpm2_ui_data_dir_commit(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out){int32_t r=0;if(in->dword_6dc714!=0){out->clear_count++;out->helper4ac150_args[0]=8;out->helper4ac150_args[1]=0x6dc718;r=in->result4ac150==0?1:0;}return r;}

int32_t gpm2_ui_constant_one4015f0(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out){(void)in;(void)out;return 1;}

int32_t gpm2_ui_message_box_format(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out){out->format_calls++;out->message_args[0]=in->window;out->message_args[1]=0;out->message_args[2]=0x715030;out->message_args[3]=0x2030;return 0;}

int32_t gpm2_ui_path_load_join(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out){out->copy_calls++;out->cat_arg=(int32_t)in->args[0];out->load_args[1]=(int32_t)in->args[1];out->load_args[2]=(int32_t)in->args[2];return 9;}

int32_t gpm2_ui_render_signed_number(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out){return gpm2_ui_render_number_impl(in,out,0);}

int32_t gpm2_ui_render_unsigned_number(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out){return gpm2_ui_render_number_impl(in,out,1);}

int32_t gpm2_ui_render_vertical_text(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out){const unsigned char *p=(const unsigned char*)in->text;int32_t y=(int32_t)in->args[1];while(*p){if(out->render_calls<64)out->y_values[out->render_calls]=y;out->text_chars++;out->render_calls++;y+=10;p++;}return 1;}

int32_t gpm2_ui_fill_47b80(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out){int32_t ptr=in->dword_6dd4f4;int32_t i;for(i=0;i<0x47b80;i++){ptr++;}out->fill_count=0x47b80;out->fill_byte=(int32_t)(in->args[0]&255);out->final_ptr=ptr;return 1;}

int32_t gpm2_ui_mode11_scoped_call(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out){out->old_mode=in->byte_6e8ef0;out->active_mode=0xb;out->helper_arg=(int32_t)in->args[0];out->restored_mode=in->byte_6e8ef0;return 1;}

int32_t gpm2_ui_forward_and_store(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out){int32_t i;for(i=0;i<5;i++)out->forward_args[i]=(int32_t)in->args[i];out->forward_count=5;out->stored_value=(int32_t)in->args[5];out->store_slot=in->dword_715088-1;return 1;}

static void gpm2_ui_forward5(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out){int32_t i;for(i=0;i<5;i++)out->forward_args[i]=(int32_t)in->args[i];}

int32_t gpm2_ui_copy_slot_and_update(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out){out->copy_slot=(int32_t)in->args[0];out->copy_source=(int32_t)in->args[1];out->update_args[0]=(int32_t)in->args[0];out->update_args[1]=0;return 1;}

int32_t gpm2_ui_render_offset_text(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out){out->stored_byte=(int32_t)(in->args[4]&255);out->render_args[0]=(int32_t)in->args[0];out->render_args[1]=in->dword_6e8eec+(int32_t)in->args[1];out->render_args[2]=in->dword_6be744+(int32_t)in->args[2];out->render_args[3]=(int32_t)in->args[3];return 1;}

int32_t gpm2_ui_update_finish(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out){if(in->dword_715078!=0&&in->dword_715090!=0x270f){out->update_count++;out->update_args[0]=in->dword_715090;out->update_args[1]=0;out->indirect_calls++;out->final_715090=0x270f;}out->final_715078=0;return 1;}

int32_t gpm2_ui_forward_type9(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out){gpm2_ui_forward5(in,out);out->table_slot=in->dword_715088-1;out->table_value=9;return 1;}

int32_t gpm2_ui_forward_type10(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out){gpm2_ui_forward5(in,out);out->table_slot=in->dword_715088-1;out->table_value=10;out->flags_or|=0x10;return 1;}

int32_t gpm2_ui_draw_frame407470(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out){out->frame_args[0]=in->dword_6e8eec;out->frame_args[1]=in->dword_6be744;out->frame_args[2]=in->dword_6e8eec+in->dword_6f734c;out->frame_args[3]=in->dword_6be744+in->dword_6e9330;return 1;}

int32_t gpm2_ui_key_match(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out){if((in->args[0]&0x4000)!=0)return (int32_t)((in->args[0]&0xffffbfffu)==in->args[1]);out->key_import_calls++;return in->imported_key==(int32_t)in->args[1];}

int32_t gpm2_ui_counter50_tick(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out){int32_t v=in->word_6adb1c+1;if(v==50){v=0;out->reset_count++;}out->final_word=v;return v;}

int32_t gpm2_ui_message_and_store(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out){out->message_args[0]=in->dword_6e932c;out->message_args[1]=3;out->message_args[2]=(int32_t)in->args[1];out->message_args[3]=0;out->stored_value=(int32_t)in->args[0];out->store_index=(int32_t)in->args[3];return 1;}

int32_t gpm2_ui_timer_close_mode(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out){out->kill_timer_args[0]=in->dword_6e932c;out->kill_timer_args[1]=3;if(in->byte_6e8ef0==2)out->helpera840_calls++;if(in->byte_6e8ef0==10){out->helper980_calls++;out->indirect_e4_calls++;}else{out->helper920_calls++;out->indirect_e0_calls++;}return 1;}

int32_t gpm2_ui_timer_install(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out){out->stored_a=(int32_t)in->args[0];out->index=(int32_t)in->args[2];out->quotient=(int32_t)in->args[1]?1000/(int32_t)in->args[1]:0;out->stored_b=out->quotient;out->update_args[out->update_count++]=out->index;return 1;}

int32_t gpm2_ui_timer_install_fixed(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out){out->global_a=(int32_t)in->args[0];out->global_b=(int32_t)in->args[1];out->update_args[out->update_count++]=1;return 1;}

int32_t gpm2_ui_timer_update(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out,int32_t index){out->message_args[0]=in->dword_6e932c;out->message_args[1]=1;out->message_args[2]=in->table715068[index];out->message_args[3]=0;if(in->import_result!=0)out->final_status=1;else{out->final_status=0;out->cleared_index=index;}return 1;}

int32_t gpm2_ui_timer_stop80(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out){out->final_status=0x80;out->kill_timer_args[0]=in->dword_6e932c;out->kill_timer_args[1]=1;return 1;}

int32_t gpm2_ui_timer_refresh(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out){if(in->dword_71506c!=0)out->update_args[out->update_count++]=1;else if(in->table715068[0]!=0)out->update_args[out->update_count++]=0;else out->final_status=0;return 1;}

int32_t gpm2_ui_timer_close0(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out){out->table_index=0;out->table_value=0;out->kill_timer_args[0]=in->dword_6e932c;out->kill_timer_args[1]=1;if(in->dword_71b1cc!=0){out->helper_calls++;out->helper_arg=1;}if(in->dword_71506c!=0)out->update_args[out->update_count++]=1;else out->final_status=0;return 1;}

int32_t gpm2_ui_timer_close1(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out){out->table_index=1;out->table_value=0;out->kill_timer_args[0]=in->dword_6e932c;out->kill_timer_args[1]=1;if(in->table715068[0]!=0)out->update_args[out->update_count++]=0;else out->final_status=0;return 1;}

int32_t gpm2_ui_table_helper407c70(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out){out->table_index=(int32_t)in->args[0]*926;out->table_value=77;out->helper5_args[0]=0x7152d8;out->helper5_args[1]=out->table_value;out->helper5_args[2]=500;out->helper5_args[3]=4;out->helper5_args[4]=7;return 1;}

int32_t gpm2_ui_close_handles14(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out){int32_t i;for(i=0;i<14;i++)if(in->handles[i]){out->closed[out->close_count++]=(int32_t)in->handles[i];}return 1;}

int32_t gpm2_ui_region_forward408280(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out){out->forward5_args[0]=0;out->forward5_args[1]=0;out->forward5_args[2]=0x280;out->forward5_args[3]=0x1cc;out->forward5_args[4]=(int32_t)in->args[0];return 1;}

int32_t gpm2_ui_store3_and_mode_helper(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out){out->globals[0]=(int32_t)in->args[0];out->globals[1]=(int32_t)in->args[1];out->globals[2]=(int32_t)in->args[2];out->helper_args[0]=in->byte_6dd4f8;out->helper_args[1]=(int32_t)(in->args[3]&255);out->helper_calls++;return 1;}

int32_t gpm2_ui_system_parameters40a750(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out){out->message_args[0]=in->dword_6e932c;out->message_args[1]=0x715048;out->message_args[2]=3;out->message_args[3]=0;return 1;}

int32_t gpm2_ui_region_store40ada0(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out){out->region_args[0]=(int32_t)in->args[0];out->region_args[1]=(int32_t)in->args[1];out->region_args[2]=(int32_t)in->args[2]-(int32_t)in->args[0];out->region_args[3]=(int32_t)in->args[3]-(int32_t)in->args[1];out->region_args[4]=1;for(int i=0;i<4;i++)out->rect[i]=(int16_t)in->args[i];return 1;}

int32_t gpm2_ui_region_redraw40adf0(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out){if(in->rect[0]>=0){out->region_args[0]=in->rect[0];out->region_args[1]=in->rect[1];out->region_args[2]=in->rect[2]-in->rect[0];out->region_args[3]=in->rect[3]-in->rect[1];out->region_args[4]=2;out->redraw_count++;}return 1;}

int32_t gpm2_ui_helper1_40b2f0(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out){(void)in;out->helper_args[0]=1;out->helper_calls++;return 1;}

int32_t gpm2_ui_pending_clear40bd00(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out){out->helper_args[0]=in->dword_715078;out->helper_calls++;out->globals[0]=0;return 1;}

int32_t gpm2_ui_display_refresh40d630(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out){if(in->byte_7153fc!=0){out->fixed_args[0]=500;out->fixed_args[1]=0;out->fixed_args[2]=0x8b;out->fixed_args[3]=20;out->helper_args[0]=in->word_6dc7e0;out->helper_args[1]=(int32_t)in->args[0]!=0?0:4;out->helper_calls+=2;}return 1;}

int32_t gpm2_ui_current_text40d760(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out){out->table_index=in->word_6dc7e0*926;out->fixed_args[0]=0x715938;out->fixed_args[1]=0x6daf00;out->fixed_args[2]=0x400;out->fixed_args[3]=0;out->helper_calls++;return 1;}

int32_t gpm2_ui_reset_records40d7b0(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out){(void)in;out->globals[0]=0;out->helper_calls++;out->clear_count=14;return 1;}

int32_t gpm2_ui_mode11_loop40ee70(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out){(void)in;out->mode_start=0xb;out->loop_calls=42;out->first_loop_arg=0;out->last_loop_arg=41;out->mode_end=0xa;return 1;}


static int32_t wave357_begin(const gpm2_wave357_in_t *in,gpm2_wave343_out_t *out){if(in==0)return -1;return wave345_begin(out);}
static int32_t wave357_range(uint32_t capacity,uint32_t offset,uint32_t size){return offset<=capacity&&size<=capacity-offset?1:-1;}

int32_t gpm2_checksum_verify53d050(const gpm2_wave357_in_t *in,gpm2_wave343_out_t *out){
 int32_t first,second,hash_input,hash;
 uint32_t data,length;
 if(wave357_begin(in,out)<0)return -1;
 if(in->table==0||wave357_range(in->table_capacity,0x38,4)<0)return -1;
 wave345_event(out,0x53cae0,(uint32_t)in->arg[0],0,0,0,0,0);
 first=in->helper_result[0];
 out->final_values[0]=(uint32_t)first;
 if(first<0)return first;
 wave345_event(out,0x53cae0,(uint32_t)in->arg[0],0,0,0,0,0);
 second=in->helper_result[1];
 data=race_record_read_u32(in->table,0x20);
 length=race_record_read_u32(in->table,0x38);
 wave345_event(out,0x53a1d0,data,length,0,0,0,0);
 hash_input=in->helper_result[2];
 wave345_event(out,0x53a220,(uint32_t)in->arg[1],(uint32_t)hash_input,0,0,0,0);
 hash=in->helper_result[3];
 out->final_values[1]=(uint32_t)second;
 out->final_values[2]=(uint32_t)hash_input;
 out->final_values[3]=(uint32_t)hash;
 return (((uint32_t)hash>>8)&0xff)==(uint32_t)first&&((uint32_t)hash&0xff)==(uint32_t)second?0:-1;
}

int32_t gpm2_button_state44fe20(const gpm2_wave357_in_t *in,gpm2_wave343_out_t *out){
 uint32_t index,offset,value;
 if(wave357_begin(in,out)<0)return -1;
 index=(uint32_t)in->arg[0];
 if(in->arg[0]>=0&&index<in->count_71760c){
  offset=index*0x40u;
  if(in->table==0||wave357_range(in->table_capacity,offset,4)<0)return -1;
  wave345_event(out,0x450010,index,0,0,0,0,0);
  value=race_record_read_u32(in->table,(int32_t)offset);
  race_record_write_u32(in->table,(int32_t)offset,value|2u);
  out->final_values[0]=value|2u;
  wave345_event(out,0x44eb90,index,in->arg[1]==0?4u:0u,0,0,0,0);
 }
 return 1;
}

int32_t gpm2_savegame_notice411b80(const gpm2_wave357_in_t *in,gpm2_wave343_out_t *out){
 uint32_t path;
 if(wave357_begin(in,out)<0)return -1;
 if(in->string_out==0||in->string==0||in->string_out_capacity==0)return -1;
 snprintf(in->string_out,in->string_out_capacity,"%s\\SaveGame.GPS",in->string);
 path=(uint32_t)in->arg[2];
 out->final_values[0]=(uint32_t)in->arg[0]&0xffu;
 wave345_event(out,0x539bc4,path,0x715c24,(uint32_t)in->arg[3],0,0,0);
 wave345_event(out,0x4ac150,1,path,0,0,0,0);
 wave345_event(out,0x507f90,2000,0,0,0,0,0);
 wave345_event(out,0x5068a0,0xfe,path,(uint32_t)in->arg[0],0,0,0);
 return 1;
}

int32_t gpm2_currency_format474e00(const gpm2_wave357_in_t *in,gpm2_wave343_out_t *out){
 int32_t symbol='$';
 if(wave357_begin(in,out)<0)return -1;
 if(in->string_out==0||in->string_out_capacity==0)return -1;
 if(in->word_716250==1)symbol=0xa3;
 if(in->word_716250==2)symbol='Y';
 snprintf(in->string_out,in->string_out_capacity,"%c %ld",symbol,(long)in->arg[0]);
 out->final_values[0]=(uint32_t)symbol&0xffu;
 wave345_event(out,0x539bc4,(uint32_t)in->arg[1],0x717dc8,(uint32_t)symbol,(uint32_t)in->arg[0],0,0);
 wave345_event(out,0x539b8e,(uint32_t)in->arg[1],0,0,0,0,0);
 return 1;
}

int32_t gpm2_finance_difference4d0090(const gpm2_wave357_in_t *in,gpm2_wave343_out_t *out){
 int32_t i;
 uint32_t sum=0;
 if(wave357_begin(in,out)<0)return -1;
 for(i=0;i<in->arg[1];i++){
  int32_t variable,fixed,slot=(i*2)&15;
  wave345_event(out,0x4cff40,(uint32_t)(int32_t)in->word_6dc7e0,(uint32_t)i,0,0,0,0);
  variable=in->helper_result[slot];
  wave345_event(out,0x4cff40,(uint32_t)(int32_t)in->word_6dc7e0,10,0,0,0,0);
  fixed=in->helper_result[slot+1];
  sum+=(uint32_t)variable-(uint32_t)fixed;
 }
 return (int32_t)sum;
}

int32_t gpm2_grid_rows526b00(const gpm2_wave357_in_t *in,gpm2_wave343_out_t *out){
 int32_t i;
 if(wave357_begin(in,out)<0)return -1;
 wave345_event(out,0x44af20,(uint32_t)(in->value_6e8eec+0x12),(uint32_t)(in->value_6be744+0x22),(uint32_t)(in->value_6f734c-0x24),0xeb,1,0);
 for(i=0;i<in->count_646046;i++)wave345_event(out,0x526b70,(uint32_t)i,0,0,0,0,0);
 return 1;
}

int32_t gpm2_netdde_start5351e0(const gpm2_wave357_in_t *in,gpm2_wave343_out_t *out){
 uint32_t window,exec_result;
 if(wave357_begin(in,out)<0)return -1;
 wave345_event(out,0x720828,0x71caa0,0,0,0,0,0);
 window=(uint32_t)in->helper_result[0];
 if(window==0){
  wave345_event(out,0x7205a0,0x71cab0,8,0,0,0,0);
  exec_result=(uint32_t)in->helper_result[1];
  out->final_values[1]=exec_result;
  if(exec_result<=0x1f)return 0;
  wave345_event(out,0x720828,0x71cabc,0,0,0,0,0);
  window=(uint32_t)in->helper_result[2];
 }
 out->final_values[0]=window;
 return 1;
}

int32_t gpm2_dplay_release5384a0(const gpm2_wave357_in_t *in,gpm2_wave343_out_t *out){
 uint32_t result=0x80004005u;
 if(wave357_begin(in,out)<0)return -1;
 if(in->object_71eaa4!=0){
  if(in->allocation_5487d8!=0){
   wave345_event(out,0x539b94,in->allocation_5487d8,0,0,0,0,0);
   out->final_values[1]=0;
  }else out->final_values[1]=0;
  wave345_event(out,(uint32_t)in->arg[2],in->object_71eaa4,0,0,0,0,0);
  result=(uint32_t)in->helper_result[0];
  out->final_values[0]=0;
  return (int32_t)result;
 }
 out->final_values[0]=in->object_71eaa4;
 out->final_values[1]=in->allocation_5487d8;
 return (int32_t)result;
}

int32_t gpm2_realloc_tracked534dd0(const gpm2_wave357_in_t *in,gpm2_wave343_out_t *out){
 uint32_t old_ptr,new_ptr,size,counter;
 if(wave357_begin(in,out)<0)return -1;
 if(in->table==0||wave357_range(in->table_capacity,0,4)<0)return -1;
 old_ptr=race_record_read_u32(in->table,0);
 size=(uint32_t)in->arg[1];
 wave345_event(out,0x539d02,old_ptr,size,0,0,0,0);
 new_ptr=(uint32_t)in->helper_result[0];
 if(new_ptr==0)return 8;
 counter=in->counter_71c7fc;
 if(size==0)counter--;
 else if(old_ptr==0)counter++;
 race_record_write_u32(in->table,0,new_ptr);
 out->final_values[0]=counter;
 out->final_values[1]=new_ptr;
 return 0;
}

int32_t gpm2_ai_fuel_update520980(const gpm2_wave357_in_t *in,gpm2_wave343_out_t *out){
 uint32_t car_offset,team_offset;
 int32_t team;
 if(wave357_begin(in,out)<0)return -1;
 if(in->arg[0]<0)return -1;
 car_offset=(uint32_t)in->arg[0]*0x606u;
 if(in->table==0||in->table2==0)return -1;
 if(wave357_range(in->table_capacity,car_offset+0x24,2)<0)return -1;
 team=(int32_t)race_record_read_s16(in->table,(int32_t)(car_offset+0x24));
 if(team<0)return -1;
 team_offset=(uint32_t)team*0xe78u;
 if(wave357_range(in->table2_capacity,team_offset+0xb,1)<0)return -1;
 out->final_values[0]=car_offset;
 out->final_values[1]=(uint32_t)team;
 out->final_values[2]=in->table2[team_offset+0xb];
 if(in->table2[team_offset+0xb]==0){
  if(wave357_range(in->table_capacity,car_offset+0x7e,1)<0)return -1;
  wave345_event(out,0x514530,(uint32_t)in->arg[0],0,0,0,0,0);
  in->table[car_offset+0x7e]=(uint8_t)in->helper_result[0];
  out->final_values[3]=(uint32_t)in->helper_result[0]&0xffu;
 }
 return 1;
}
