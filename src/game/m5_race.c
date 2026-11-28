#include "m5_race.h"

#include <math.h>
#include <string.h>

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

void gpm2_lap_wear_and_failure_step(gpm2_race_car_wear_t *car, uint8_t session_mode, uint8_t wet_level, uint8_t is_player_team, int32_t base_tyre_wear, gpm2_rng_t *rng, gpm2_lap_wear_events_t *events) {
    int32_t wear = base_tyre_wear;
    int32_t c;
    int32_t comp;
    memset(events, 0, sizeof(*events));
    c = (int32_t)car->stability_input - 0x17;
    if (c < 1) {
        if (c < 0) {
            c = 0x17 - (int32_t)car->stability_input;
            if ((gpm2_msvc_rand(rng) * 0x17) / 0x7fff < c) {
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
        if ((gpm2_msvc_rand(rng) * 0x17) / 0x7fff < c) {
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
            car->tyre_life = 0;
            events->puncture = 1;
        } else {
            car->tyre_life = (int8_t)(car->tyre_life - (int8_t)wear);
        }
        car->tyre_age = (int8_t)(car->tyre_age + 1);
        if (car->fuel > 0) {
            int32_t mix;
            car->fuel = (int8_t)(car->fuel - 1);
            mix = (int32_t)car->fuel_mix - 0x17;
            if (mix >= 1) {
                if ((gpm2_msvc_rand(rng) * 0x3c) / 0x7fff < mix) {
                    car->fuel = (int8_t)(car->fuel - 1);
                }
            } else if (mix < 0 &&
                       (gpm2_msvc_rand(rng) * 0x3c) / 0x7fff < (int32_t)(0x17 - car->fuel_mix)) {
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
            if ((gpm2_msvc_rand(rng) * 5) / 0x7fff == 0) {
                amount = 1;
                if ((gpm2_msvc_rand(rng) * 0xe6) / 0x7fff < (int32_t)car->comp_quality * -6 + 100) {
                    amount = 2;
                }
            }
        } else if (comp > 10 && (gpm2_msvc_rand(rng) * 0xd) / 0x7fff == 0) {
            amount = 1;
        }
        if (car->condition[comp] == amount || car->condition[comp] - amount < 0) {
            if (is_player_team != 0u) {
                car->condition[comp] = 0;
                events->component_failures = (uint8_t)(events->component_failures + 1u);
            } else {
                car->condition[comp] =
                    (int16_t)((gpm2_msvc_rand(rng) * 0x32) / 0x7fff + 0x14);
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
    int32_t cls = class_of[heading & 0xf];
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
    default:
        y += 3;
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
