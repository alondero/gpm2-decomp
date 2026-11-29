#include "m5_race.h"
#include "m5_pcx.h"
#include "m5_ui.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int16_t race_record_read_s16(const uint8_t *record, int32_t offset);
static void race_record_write_s16(uint8_t *record, int32_t offset, int16_t value);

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
        allocation = (int16_t)((uint16_t)replacement_table[table_offset] |
                               ((uint16_t)replacement_table[table_offset + 1] << 8));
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
                int32_t offset = control_byte * 144 + (int32_t)team_index * 432;
                out->replacement_triggered = 1;
                out->replacement_write_offset = offset;
                if (in->replacement_table != 0 && offset >= 0) {
                    in->replacement_table[offset] = 0xff;
                    in->replacement_table[offset + 1] = 0xff;
                    out->replacement_table_writes++;
                }
                if (in->replacement_counter_word != 0 &&
                    *in->replacement_counter_word == 3 &&
                    in->replacement_table != 0 && in->cars_flat != 0) {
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
                        race_record_write_s16(car, 0x06, 0x82);
                        car[0x514] = (uint8_t)(car[0x514] + 0x14u);
                        if (in->session_mode != 5u) {
                            race_record_write_s16(car, 0x06, 0x8e);
                        }
                        out->replacement_missing_retirements++;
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
                        if (in->driver_records != 0) {
                            int16_t driver_index = race_record_read_s16(car, 0x22);
                            if (driver_index >= 0) {
                                int32_t name_index = 0;
                                int32_t name_stride = 0;
                                int32_t table = gpm2_race_driver_name_table_select(
                                    (int8_t)in->driver_records[(int32_t)driver_index * 174],
                                    &name_index, &name_stride);
                                out->substitution_name_table = table;
                                out->substitution_name_index = name_index;
                                out->substitution_name_stride = name_stride;
                            }
                        }
                        out->substitution_format_events++;
                        out->substitution_ordering_events++;
                        if (in->substitution_team_flag == 1u &&
                            in->session_mode != 5u &&
                            (in->network_flags & 8u) == 0u) {
                            out->substitution_queue18_events++;
                            if (in->substitution_event_queue != 0 && in->substitution_event_count != 0) {
                                (void)gpm2_race_event_queue_push(
                                    race_record_read_s16(car, 0x22), 0x18, 0,
                                    in->player_team,
                                    in->substitution_event_queue,
                                    in->substitution_event_count);
                            }
                        }
                        if (in->substitution_ui_queue != 0 && in->substitution_ui_count != 0) {
                            gpm2_race_ui_queue_push(in->substitution_ui_queue,
                                                    in->substitution_ui_count,
                                                    2, team_index, 0, 0);
                        }
                        out->substitution_tail_events++;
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
            car[0x514] = (uint8_t)(car[0x514] + 0x14u);
            out->participation_retirements++;
            race_record_write_s16(car, 0x06, 0x82);
            if (in->session_mode != 5u) {
                race_record_write_s16(car, 0x06, 0x8e);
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

int32_t gpm2_race_frame_select_car(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                   const int16_t *order_words,
                                   uint8_t *visited_bytes,
                                   int32_t scan_index,
                                   int32_t scan_count,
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
            out->zero_random_events++;
        }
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
    memset(in->visited_bytes, 0, GPM2_RACE_CAR_COUNT);
    scan_count = session_kind == 5u ? GPM2_RACE_GRID_SLOTS : car_count;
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
            out->safety_helper_calls++;
            (void)stale;
        }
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
                                                   rng, &select_out);
        if (select_result < 0) {
            return -1;
        }
        out->select_zero_random_rolls += select_out.zero_random_rolls;
        out->driver_helper_calls += select_out.driver_helper_calls;
        if (!select_out.selected) {
            out->skipped_cars++;
            continue;
        }
        out->selected_cars++;
        tick_result = gpm2_race_car_state_tick(cars, select_out.car_index,
                                               in->track, in->tilemap,
                                               in->threshold, in->driver_byte_0xc,
                                               in->normal_in, rng, &state_out);
        if (tick_result < 0) {
            return -1;
        }
        if (state_out.action >= 0 && state_out.action < 8) {
            out->action_counts[state_out.action]++;
        }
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

uint8_t gpm2_race_weather_step(uint8_t weather, gpm2_rng_t *rng, int32_t *changed_out) {
    int32_t roll;
    *changed_out = 0;
    if ((int8_t)weather <= 0) {
        return weather;
    }
    roll = (gpm2_msvc_rand(rng) * 3) / 0x7fff;
    if (roll == 1) {
        weather = (uint8_t)(weather + 1u);
        if (weather > 4u) {
            weather = 1u;
        }
        *changed_out = 1;
    } else {
        roll = (gpm2_msvc_rand(rng) * 3) / 0x7fff;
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

static void race_record_write_s16(uint8_t *record, int32_t offset, int16_t value) {
    record[offset] = (uint8_t)((uint16_t)value & 0xffu);
    record[offset + 1] = (uint8_t)(((uint16_t)value >> 8) & 0xffu);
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

int32_t gpm2_race_mode_refresh(const gpm2_race_mode_refresh_in_t *in,gpm2_race_mode_refresh_out_t *out){
 int32_t i;if(!in||!out||!in->enabled_71b320)return -1;memset(out,0,sizeof(*out));if(*in->enabled_71b320){for(i=1;i<7;i++){if(out->loop_calls<6)out->loop_args[out->loop_calls]=i;out->loop_calls++;}}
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
