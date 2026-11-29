#ifndef M5_RACE_H
#define M5_RACE_H

#include <stdint.h>
#include "m5_sim.h"
#include "m5_track.h"
#include "m5_ui.h"

#define GPM2_RACE_CAR_COUNT 0x27
#define GPM2_RACE_CAR_RECORD_SIZE 0x606

typedef struct {
    int32_t car_index;
    int32_t driver_id;
    gpm2_lap_time_t lap;
} gpm2_qual_entry_t;

typedef struct {
    int32_t order[40];
    uint8_t dnq[40];
    int32_t grid_slot[40];
    int32_t qualified_count;
    gpm2_lap_time_t cutoff;
} gpm2_qual_grid_t;

typedef struct {
    uint8_t session_mode;
    uint8_t current_lap;
    int16_t grid_pos;
    int16_t lap_ref;
    int16_t pit_phase;
    int16_t pace;
    int16_t pace_mod;
    uint8_t tc_disabled;
    uint8_t tc_tech;
    uint8_t tc_track_bit;
    int16_t corner_flag;
    int8_t quickness;
    int16_t car_state;
    int8_t overtaking;
    int8_t morale;
    int8_t push_mode;
} gpm2_car_pace_in_t;

typedef struct {
    int16_t state;
    int16_t pit_phase;
    int16_t laps_target;
    uint8_t current_lap;
    int8_t stability_input;
    uint8_t stability;
    int16_t wear_score;
    int8_t tyre_life;
    int8_t tyre_age;
    int8_t fuel;
    int8_t fuel_mix;
    uint8_t tyre_type;
    uint8_t pit_desire;
    int16_t pit_schedule_position;
    int16_t damage;
    uint8_t byte_535;
    uint8_t fuel_reserve_warned;
    int16_t condition[19];
    uint32_t wear_mask;
    uint8_t comp_quality;
    uint16_t puncture_limit;
} gpm2_race_car_wear_t;

typedef struct {
    uint8_t incident_stability;
    uint8_t spin;
    uint8_t puncture;
    uint8_t low_fuel_warning;
    uint8_t out_of_fuel;
    uint8_t component_failures;
    uint8_t wrong_tyres;
    int32_t rand_calls;
} gpm2_lap_wear_events_t;

typedef struct {
    gpm2_lap_time_t telemetry_last_lap;
    gpm2_lap_time_t car_best_lap;
    gpm2_lap_time_t active_track_fastest;
    gpm2_lap_time_t session_fastest;
    gpm2_lap_time_t track_table_fastest;
    int32_t active_driver;
    int32_t session_driver;
    int32_t track_driver;
} gpm2_fastest_lap_state_t;

typedef struct {
    uint8_t driver_present;
    int8_t quickness;
    int8_t reliability;
    int8_t wet_weather;
    int8_t stamina;
    int8_t intelligence;
    int8_t experience;
    int32_t wet_flag;
    uint8_t team_quality;
    int16_t car_build_season;
    uint8_t current_season;
    uint8_t player_controlled;
    uint32_t component_valid_mask;
    int16_t component_condition[19];
    int32_t uninitialized_min_seed;
} gpm2_driver_performance_input_t;

typedef struct {
    uint8_t team;
    int16_t season_pts;
    int16_t career_pts;
    int16_t race_pts;
    uint8_t last_pts;
    int16_t pts_finishes;
    int16_t fl_count;
    int16_t wins;
    int16_t races;
    uint8_t pay_flag;
    uint32_t salary;
    uint8_t raced;
} gpm2_result_driver_t;

typedef struct {
    gpm2_result_driver_t drivers[78];
    uint16_t team_points[14];
    gpm2_team_finance_t finances[14];
} gpm2_race_results_state_t;

#define GPM2_TIMING_TABLE_CAPACITY 30
#define GPM2_TIMING_RECORD_WORDS 13
#define GPM2_TIMING_MODE_SIMPLE_ORDERING 1
#define GPM2_TIMING_MODE_QUALIFYING 2

typedef struct {
    int16_t car_index;
    int16_t driver_id;
    int16_t team_index;
    int16_t selector;
    int16_t minute;
    int16_t second;
    int16_t millisecond;
    int16_t hour;
    int16_t active_flag;
    int16_t reserved[4];
} gpm2_timing_record_t;

typedef struct {
    gpm2_timing_record_t records[GPM2_TIMING_TABLE_CAPACITY];
    int16_t count;
    gpm2_timing_record_t sentinel;
} gpm2_timing_table_t;

uint8_t gpm2_select_tyre_compound(int8_t weather_a, int8_t weather_b);
int32_t gpm2_calc_initial_fuel_load(int16_t laps_remaining, uint8_t current_lap, const uint8_t pit_laps[4], int8_t max_fuel);
void gpm2_form_qualifying_grid(const gpm2_qual_entry_t *entries, int32_t count, gpm2_qual_grid_t *out);
void gpm2_timing_table_reset(gpm2_timing_table_t *table);
int32_t gpm2_timing_table_append(gpm2_timing_table_t *table, const gpm2_timing_record_t *record);
int32_t gpm2_timing_time_less(const gpm2_timing_record_t *first, const gpm2_timing_record_t *second);
int32_t gpm2_timing_table_insert(gpm2_timing_table_t *table, const gpm2_timing_record_t *record,
                                 int32_t mode);
int32_t gpm2_calc_car_pace(const gpm2_car_pace_in_t *in, uint8_t *damage_heat_out, gpm2_rng_t *rng);
void gpm2_lap_wear_and_failure_step(gpm2_race_car_wear_t *car, uint8_t session_mode, uint8_t wet_level, uint8_t is_player_team, int32_t base_tyre_wear, gpm2_rng_t *rng, gpm2_lap_wear_events_t *events);
typedef struct {
    uint8_t tyre_type;
    uint8_t wet_level;
    uint8_t session_mode;
    uint8_t player_controlled;
    uint8_t correct_weather_tyre;
    int16_t wear_rate;
    int32_t invalid_type_seed;
} gpm2_race_base_wear_in_t;

typedef struct {
    int32_t rand_calls;
    int32_t wrong_tyre_events;
} gpm2_race_base_wear_out_t;

/* FUN_0049d3a0 base tyre-wear selector. Tyre types 6..11 use the original
   jump-table values; type 6 also performs the wrong-tyre incident/message
   branch. Wear-rate input is the external component-table word after the
   original signed clamps; values below -90 first become 180, then negative
   values become zero. Values other than 90 consume one x3 random roll. */
int32_t gpm2_race_base_tyre_wear(uint8_t *car,
                                 const gpm2_race_base_wear_in_t *in,
                                 gpm2_rng_t *rng,
                                 gpm2_race_base_wear_out_t *out);

/* Raw-car projection for FUN_0049bba0 integration. Copies only the fields
   whose raw offsets are byte-established; component wear/world tables remain
   separate controlled inputs. */
void gpm2_race_wear_view_load(const uint8_t *raw_car, gpm2_race_car_wear_t *view);
void gpm2_race_wear_view_store(uint8_t *raw_car, const gpm2_race_car_wear_t *view);
int32_t gpm2_lap_complete_fastest_check(gpm2_fastest_lap_state_t *state, uint8_t session_mode, int16_t pit_phase, gpm2_lap_time_t current_lap, int32_t driver_id);
int32_t gpm2_performance_component_candidate(int32_t component, int32_t external_component_available);
int32_t gpm2_driver_performance_full(const gpm2_driver_performance_input_t *in);
void gpm2_process_race_results(const int16_t finish_drivers[20], const int16_t finish_teams[20], int32_t pole_driver, int32_t fl_driver, const uint16_t points_table[20], int16_t pole_pts, int16_t fl_pts, uint8_t races_in_season, gpm2_race_results_state_t *st);

/* Wave 8: FUN_0048b350 per-tick race loop reconstructed pieces. */

#define GPM2_TIMER_HALF_SECOND 1
#define GPM2_TIMER_SESSION_TIME_UP 2

typedef struct {
    int16_t lap_frac;
    int16_t accum_frac;
    int16_t accum_second;
    int16_t accum_minute;
    int16_t accum_hour;
} gpm2_race_car_timer_t;

int32_t gpm2_race_car_timer_step(gpm2_race_car_timer_t *timer, gpm2_rng_t *rng);
void gpm2_race_alt_clock_step(int16_t *w4e2, int16_t *w4e4, int16_t *w4e6);
typedef struct {
    int32_t exited;
    int32_t terminal_collision;
} gpm2_race_spin_recovery_out_t;

typedef struct {
    int16_t x;
    int16_t y;
    int16_t heading;
} gpm2_race_pitlane_row_t;

typedef struct {
    const gpm2_race_pitlane_row_t *rows;
    int32_t row_count;
    int32_t pitlane_len;
    int32_t multiplayer_enabled;
    int32_t collision_hit;
    int32_t self_index;
    int32_t blocker_index;
    int16_t blocker_position;
} gpm2_race_pitlane_movement_in_t;

typedef struct {
    int32_t service_wait;
    int32_t position_updated;
    int32_t blocked_by_collision;
} gpm2_race_pitlane_movement_out_t;

/* Pit-lane movement prefix from FUN_00495a20: while service delay +0x64 is
   zero, increment tick counter +0x57a, derive lane position +0x578 by the
   original 190 divisor and copy x/y/heading from the lane geometry with the
   -4 pixel bias. Collision blocking and service completion remain separate
   controlled slices. */
int32_t gpm2_race_pitlane_movement_tick(uint8_t *car,
                                        const gpm2_race_pitlane_movement_in_t *in,
                                        gpm2_race_pitlane_movement_out_t *out);

typedef struct {
    const gpm2_race_pitlane_row_t *rows;
    int32_t row_count;
    uint8_t session_mode;
    int8_t driver_byte_d;
    uint8_t *team_busy;
    uint8_t *incident_byte;
} gpm2_race_pit_service_in_t;

typedef struct {
    int32_t released;
    int32_t retired;
    int32_t rand_calls;
    int32_t damage_events;
    int32_t service_events;
} gpm2_race_pit_service_out_t;

/* State-0x85 pit-service countdown from FUN_00495a20: decrement +0x64; on
   zero consume the exact x100 delay roll, release or extend to 0x32, clear
   service state, restore lane x/y and apply the empty-fuel retirement tail. */
int32_t gpm2_race_pit_service_countdown(uint8_t *car,
                                        const gpm2_race_pit_service_in_t *in,
                                        gpm2_rng_t *rng,
                                        gpm2_race_pit_service_out_t *out);

typedef struct {
    uint8_t session_mode;
    int16_t pitbox_position;
    uint8_t *team_busy;
    uint8_t *incident_byte;
    int32_t lateral_delta;
    uint8_t player_controlled;
    const struct gpm2_race_ai_service_in_t *ai_service;
    const struct gpm2_race_player_arrival_in_t *player_arrival;
} gpm2_race_pit_arrival_in_t;

typedef struct {
    int32_t lap_events;
    int32_t accepted_service;
    int32_t positioned;
    int32_t ai_service_applied;
    int32_t player_branch_applied;
    int32_t occupied_wait;
    int32_t retired;
    int32_t rand_calls;
    int32_t commentary_events;
} gpm2_race_pit_arrival_out_t;

/* State-0x84 pitbox arrival/team-queue branch of FUN_00495a20. Returns 1
   when service is accepted, 2 when the car waits behind an occupied pit, 3
   for the damage-2 retirement branch, 4 for non-race state-0x8d release, 0
   before the pitbox and -1 for controlled-input failure. */
int32_t gpm2_race_pit_arrival_check(uint8_t *car,
                                    const gpm2_race_pit_arrival_in_t *in,
                                    gpm2_rng_t *rng,
                                    gpm2_race_pit_arrival_out_t *out);

typedef struct {
    const gpm2_race_pitlane_row_t *rows;
    int32_t row_count;
    int32_t pitlane_len;
    const gpm2_track_t *track;
    uint8_t session_mode;
    int8_t driver_byte_d;
    uint8_t *incident_byte;
    int32_t track_scalar;
} gpm2_race_pit_exit_in_t;

typedef struct {
    int32_t exited;
    int32_t retired;
    int32_t damage_roll_event;
    int32_t rand_calls;
    int32_t commentary_events;
    int32_t inverse_x;
    int32_t inverse_y;
} gpm2_race_pit_exit_out_t;

/* Pit-exit tail of FUN_00495a20 when lane position reaches the lane scalar.
   Reconstructs state/position/timer/pace restoration, empty-fuel retirement,
   incident/desire cleanup, the damage roll and final commentary random
   consumption; message and world-ordering calls remain counted events. */
int32_t gpm2_race_pit_exit_tail(uint8_t *car,
                                const gpm2_race_pit_exit_in_t *in,
                                gpm2_rng_t *rng,
                                gpm2_race_pit_exit_out_t *out);

typedef struct {
    int16_t x;
    int16_t y;
} gpm2_race_pit_position_out_t;

/* Post-arrival lateral positioning common to the FUN_00495a20 service
   branches: one FUN_004a1b80 movement step is stored at +0x508/+0x50a and
   copied to x/y. The delta is the original DAT_0066d1a0 controlled input. */
int32_t gpm2_race_pit_service_positioning(uint8_t *car,
                                          int32_t lateral_delta,
                                          gpm2_race_pit_position_out_t *out);

typedef struct gpm2_race_ai_service_in_t {
    uint8_t session_mode;
    uint8_t weather_tyre;
    int8_t race_fuel;
    int16_t stop_duration;
    int16_t converted_counter;
} gpm2_race_ai_service_in_t;

typedef struct {
    int32_t service_events;
    int32_t initial_counter;
    int32_t rand_calls;
} gpm2_race_ai_service_out_t;

/* AI pit-service setup tail. Reproduces active-tyre restoration, default or
   race-service counter selection, fuel writeback, stop-duration record and
   weather tyre selection. External pit crew/fuel calculations are controlled
   inputs and counted service events. */
int32_t gpm2_race_ai_pit_service_setup(uint8_t *car,
                                       const gpm2_race_ai_service_in_t *in,
                                       gpm2_race_ai_service_out_t *out);

typedef struct gpm2_race_player_arrival_in_t {
    uint8_t network_enabled;
    uint8_t network_secondary;
    int32_t interactive_available;
    uint8_t *team_control;
    const gpm2_race_pitlane_row_t *rows;
    int32_t row_count;
    int32_t pitlane_len;
} gpm2_race_player_arrival_in_t;

typedef struct {
    int32_t damage_skipped;
    int32_t interactive_wait;
    int32_t noninteractive_service;
} gpm2_race_player_arrival_out_t;

/* Player-team branch after pitbox arrival. If network interaction is
   available the car backs up one pit-lane tick, copies the current lane row
   into +0x508/+0x50a and x/y, clears team control, returns to state 0x84
   and clears +0x64. Otherwise the original service helper side effect is a
   controlled counted event and +0x64 becomes 150. Damage 3 skips service. */
int32_t gpm2_race_player_pit_arrival_branch(uint8_t *car,
                                            const gpm2_race_player_arrival_in_t *in,
                                            gpm2_race_player_arrival_out_t *out);

typedef struct {
    uint8_t car_prevent_byte;
    uint8_t *message_c8;
    uint8_t *message_c6;
    uint8_t *message_c7;
    int32_t message_busy;
    const uint8_t *tilemap;
} gpm2_race_mode4_predispatch_in_t;

typedef struct {
    int32_t state85_exit;
    int32_t notification_rolls;
    int32_t notification_roll;
    int32_t notification_events;
    int32_t maneuver_rolls;
    int32_t maneuver_roll;
    int32_t maneuver;
    int32_t maneuver_delta;
    int32_t commentary8_rolls;
    int32_t commentary8_roll;
    int32_t commentary8_events;
    int32_t commentary10_rolls;
    int32_t commentary10_roll;
    int32_t commentary10_events;
} gpm2_race_mode4_predispatch_out_t;

int32_t gpm2_race_mode4_predispatch(uint8_t *car,
                                    const gpm2_race_mode4_predispatch_in_t *in,
                                    gpm2_rng_t *rng,
                                    gpm2_race_mode4_predispatch_out_t *out);

typedef struct {
    uint8_t *incident_byte;
    uint8_t *team_records;
    uint8_t *driver_records;
    int32_t driver_byte_0x12;
    int32_t car_check_result;
    uint8_t session_mode;
    uint8_t player_team;
    uint16_t network_flags;
    uint8_t *replacement_table;
    const uint8_t *driver_value_lookup;
    uint8_t driver_value_adjustment;
    uint8_t substitution_team_flag;
    uint32_t *substitution_ui_queue;
    uint8_t *substitution_ui_count;
    uint32_t *substitution_event_queue;
    int32_t *substitution_event_count;
    int16_t *replacement_counter_word;
    const uint8_t *cars_flat;
} gpm2_race_state8c_in_t;

typedef struct {
    int32_t counter_before;
    int32_t counter_after;
    int32_t timeout;
    int32_t incident_events;
    int32_t team_record_writes;
    int32_t severity_random_rolls;
    int32_t severe;
    int32_t severity_a;
    int32_t severity_b;
    int32_t catastrophic;
    int32_t driver_injury_writes;
    int32_t participation_retirements;
    int32_t replacement_random_rolls;
    int32_t replacement_roll;
    int32_t replacement_triggered;
    int32_t replacement_write_offset;
    int32_t replacement_table_writes;
    int32_t replacement_scan_runs;
    int32_t replacement_selected_seat;
    int32_t replacement_counter_writes;
    int32_t replacement_missing_retirements;
    int32_t substitution_copy_events;
    int32_t substitution_table_writes;
    int32_t substitution_fuel_writes;
    int32_t substitution_format_events;
    int32_t substitution_name_table;
    int32_t substitution_name_index;
    int32_t substitution_name_stride;
    int32_t substitution_ordering_events;
    int32_t substitution_queue18_events;
    int32_t substitution_tail_events;
    int32_t unrecovered_tail;
} gpm2_race_state8c_out_t;

typedef struct {
    int32_t selected_seat;
    int32_t scanned_seats;
} gpm2_race_replacement_scan_out_t;

int32_t gpm2_race_replacement_seat_scan(const uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                        int32_t team_index,
                                        const uint8_t *replacement_table,
                                        gpm2_race_replacement_scan_out_t *out);

uint8_t gpm2_race_driver_value_adjustment(const int16_t *selector_table, int16_t selector, const uint8_t *adjustment_table);
int32_t gpm2_race_driver_name_table_select(int8_t encoded, int32_t *index_out, int32_t *stride_out);
int32_t gpm2_race_scaled_skill_value(uint8_t lookup_value, uint8_t adjustment_byte);
int32_t gpm2_race_replacement_car_reset(uint8_t *car, int32_t helper_result);

int32_t gpm2_race_state8c_timeout_step(uint8_t *car,
                                       const gpm2_race_state8c_in_t *in,
                                       gpm2_rng_t *rng,
                                       gpm2_race_state8c_out_t *out);

typedef struct {
    uint8_t player_team;
    uint8_t *incident_byte;
} gpm2_race_pit_swerve_in_t;

typedef struct {
    int32_t ordering_events;
    int32_t player_team_events;
    int32_t service_events;
    int32_t service_reason;
} gpm2_race_pit_swerve_out_t;

/* Pit-entry swerve trigger from FUN_0048b350: a locked pit decision at or
   before its scheduled unsigned track position moves a non-crashing car into
   state 0x80, copies heading +0x0a to +0x62, clears +0x6a and emits the
   controlled ordering/service events in oracle order. */
int32_t gpm2_race_pit_swerve_check(uint8_t *car,
                                   const gpm2_race_pit_swerve_in_t *in,
                                   gpm2_race_pit_swerve_out_t *out);

#define GPM2_RACE_STATE_TICK_NORMAL 1
#define GPM2_RACE_STATE_TICK_SPIN 2
#define GPM2_RACE_STATE_TICK_OFFLINE 3
#define GPM2_RACE_STATE_TICK_PIT 4
#define GPM2_RACE_STATE_TICK_LAP_CLOCK_RETIRED 5
#define GPM2_RACE_STATE_TICK_CRASH_STATE 6

typedef struct { int32_t moved; int32_t exited; } gpm2_race_state80_out_t;
/* State-0x80 movement: saved heading increments modulo 16, +0x62 drives one
   lateral movement step, x/y are written, +0x6a increments, then the original
   bounds/probe/tick exit can write terminal state 0x8c. */
int32_t gpm2_race_state80_tick(uint8_t *car,const uint8_t *tilemap,gpm2_race_state80_out_t *out);

/* State-0x83 spin recovery slice. Increments and wraps the heading word,
   increments recovery byte +0x6a and, once it is above eleven, restores state
   8, clears collision heading +0x62 and resets +0x6a. Returns 1 for a valid
   state-0x83 car and 0 otherwise. */
int32_t gpm2_race_spin_recovery_tick(uint8_t *car,
                                     const gpm2_track_t *track,
                                     int32_t collision_hit,
                                     gpm2_race_spin_recovery_out_t *out);
void gpm2_race_recovery_counters(int16_t *phase, uint8_t *ticks);
int32_t gpm2_race_slow_lap_retirement(int16_t minutes);
uint8_t gpm2_race_retirement_severity_add(uint8_t severity);
uint8_t gpm2_race_weather_step(uint8_t weather, gpm2_rng_t *rng, int32_t *changed_out);
int32_t gpm2_race_retirement_severity(int32_t driver_byte_0x12, int32_t car_check_result,
                                      uint8_t session_mode, uint8_t player_team,
                                      gpm2_rng_t *rng, int32_t *severity_a_out,
                                      int32_t *severity_b_out, int32_t *catastrophic_out);

/* Wave 11: race movement integration arithmetic from FUN_0048b350,
   FUN_0049b730, FUN_00495a20 and the FUN_004972e0 pit-decision scan.
   Track-table rows are DATA INPUTS to these helpers: the indexing and
   advancement arithmetic is the recovered system behaviour, the table
   contents are per-track inputs loaded at runtime. */

/* Per-tick speed delta added to the car+0xe distance accumulator:
   (pace * 0x6e0) / 36000 with signed 32-bit division (VA 0x0048ebc2..
   0x0048ebd8). The same product divided by 3600000 (VA 0x0048eb7d..
   0x0048eb99) is computed by the original but never used afterwards;
   gpm2_race_movement_dead_scale reproduces it for exactness. */
int32_t gpm2_race_movement_speed_delta(int32_t pace);
int32_t gpm2_race_movement_dead_scale(int32_t pace);

/* Accumulate the delta into the 16-bit car+0xe accumulator and clamp a
   negative result to zero (VA 0x0048ebda..0x0048ec3a). */
int16_t gpm2_race_movement_accumulate(int32_t pace, int16_t accum);

/* Track-table byte-offset arithmetic: byte offset into the geometry rows
   is (pos & 0xfffffffe) * 7, emitted by the original as AND + SHL 3 - SUB
   (VA 0x0048ed43..0x0048ed50). Rows are 7 words (14 bytes) per position
   step of 2 units; fields used by the loop: +0 x (base 0x006811a2),
   +2 y (0x006811a4), +4 heading (0x006811a6), +8 speed class (0x006811aa),
   all measured from the row start at 0x006811a2 + offset. */
uint32_t gpm2_race_track_row_offset(int32_t pos);

/* One movement step, taken when the accumulator reaches the per-track
   threshold word DAT_00661208 (VA 0x0048ec53..0x0048f3a7). Track-table
   words are inputs. */
typedef struct {
    int16_t pos;
    int16_t accum;
    int16_t threshold;
    int16_t track_len;
    int16_t sector1;
    int16_t sector2;
    int16_t speed_old;
    int16_t speed_new;
    int32_t lap_phase;
    int32_t driver_byte_0xc;
} gpm2_race_movement_step_in_t;

typedef struct {
    int16_t pos;
    int16_t accum;
    int32_t sector_crossed;
    int32_t lap_crossed;
    int16_t speed_class;
    int16_t braking;
    int32_t aggression_byte_valid;
    uint8_t aggression_byte;
} gpm2_race_movement_step_out_t;

void gpm2_race_movement_step(const gpm2_race_movement_step_in_t *in,
                             gpm2_race_movement_step_out_t *out);

/* Blocked-behind-slower-car accumulator cap (VA 0x004903b9..0x00490439):
   when the accumulator exceeds twice the threshold it is reset to
   threshold - 0x1e and clamped at zero. */
int16_t gpm2_race_blocked_speed_clamp(int16_t accum, int16_t threshold);

/* Full interaction probe scan used by FUN_0049b730. The supplied x/y values
   are adjusted by the self-car heading before clamping. Writes the first
   matching candidate to last_collision_index. Returns 1 on contact. */
int32_t gpm2_race_collision_scan_probe(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                       int32_t car_count,
                                       int32_t self_index,
                                       int32_t x,
                                       int32_t y,
                                       int16_t *last_collision_index);

/* FUN_0049b730 collision-probe arithmetic. The probe point is offset by
   +-3 along both axes through a 16-entry heading translation table
   (.text bytes at VA 0x0049b857) and a nine-way jump table
   (VA 0x0049b82f); class 5 reproduces the same net (-3,-3) adjustment as
   class 3 in the original, so the (+3,-3) diagonal probe never occurs --
   preserved original behaviour, do not "fix". Results are clamped to
   x in [0, 0x27e] and y in [0, 0x1b7] (VA 0x0049b867..0x0049b8b0). */
void gpm2_race_collision_probe(int32_t heading, int32_t x, int32_t y,
                               int32_t *out_x, int32_t *out_y);

/* States skipped by the FUN_0049b730 per-car collision scan, in original
   check order after the participation byte: 0x0f, 0x87, 0x82, 0x8d, 0x85,
   0x13, 0x8e (VA 0x0049b919..0x0049ba1c). Returns 1 when the other car
   must be skipped. */
int32_t gpm2_race_collision_skip_state(int16_t state);

/* Overtaking resolution crash arithmetic for manoeuvre states car+0x6c
   0x71/0x72 (VA 0x0048fbcb..0x0048fdde for 0x71). Consumes rand values in
   exact original order. Returns 1 when the manoeuvre ends in a crash
   (state 0x80 path); incident bytes are the rand()*3/0x7fff + 10 values.
   The crash roll scale is 0xfa (250), emitted as three LEA x5 chains
   plus a final ADD EAX,EAX doubling (VA 0x0048fc0a..0x0048fc15). */
typedef struct {
    int32_t crash;
    int32_t incident_self;
    int32_t both_crash;
    int32_t incident_other;
    int32_t incident_self_second;
} gpm2_race_overtake_crash_t;

void gpm2_race_overtake_crash_resolution(int32_t driver_byte, gpm2_rng_t *rng,
                                         gpm2_race_overtake_crash_t *out);

/* Pit-decision scan from FUN_004972e0 (VA 0x0049a532..0x0049a61a).
   Consumes the first rand unconditionally; the second only when the first
   roll passes and the desire byte is below 100; the third only when the
   decision locks in. Returns 1 when the decision locked in. */
int32_t gpm2_race_pit_decide(uint8_t *desire, int16_t *entry_pos,
                             int32_t driver_byte_0xd, int16_t track_len,
                             gpm2_rng_t *rng);

/* Pit-decision desire clamp from FUN_004972e0 (VA 0x0049a4ac..0x0049a50d):
   past half distance the desire byte is raised to 4 - driver byte. */
uint8_t gpm2_race_pit_desire_clamp(uint8_t desire, int32_t driver_byte_0xf);

/* Pit-lane progress arithmetic from FUN_00495a20 (VA 0x00495aab..
   0x00495ad7): the +0x57a tick counter is multiplied by the pit-lane
   length scalar DAT_0068ec62 with a truncated 32-bit product, then
   UNSIGNED-divided by 0xbe (190) to give the +0x578 lane position. */
uint16_t gpm2_race_pitlane_progress(int16_t counter, int32_t pitlane_len);

/* Pit-service completion delay roll from FUN_00495a20: when the stop
   counter reaches zero, (rand()*100)/0x7fff strictly below
   4 - driver byte (+0xd lane) sets a 0x32-tick delay instead of releasing
   the car. Returns 1 when the delay applies. Consumes one rand. */
int32_t gpm2_race_pitstop_delay_roll(int32_t driver_byte_0xd, gpm2_rng_t *rng);

/* Pit-exit scaling (FUN_00495a20 tail): car+0x80 is set to
   (car+4 * 0xdc) / track_scalar where the divisor is the dword at
   0x006811a0 immediately preceding the geometry rows. */
int16_t gpm2_race_pit_exit_scale(int16_t pos, int32_t track_scalar);

/* Track-tile off-line test shared by the state 0x80 exit checks and the
   evade-manoeuvre probes: a tile byte outside the 0x60..0x75 inclusive
   band marks off-line surface. */
int32_t gpm2_race_tile_offline(uint8_t tile);

/* State 0x80 terminal exit condition (VA 0x0048d520..0x0048d620 area):
   exits to state 0x8c when the position leaves the map band or a probe
   tile is off-line or the tick byte exceeds 0x13. Tile bytes are inputs
   read by the caller at (lane*5 + 0xf) * 0x80 + pos + 3 and
   (lane*5 - 0xf) * 0x80 + pos - 3 in the DAT_0067d820 map. */
int32_t gpm2_race_state80_exit(int32_t pos, int32_t lane, uint8_t tile_plus,
                               uint8_t tile_minus, uint8_t ticks);

/* Wave 12: final movement/collision callee arithmetic. */

/* FUN_00403710. Signed absolute x/y deltas are compared independently
   against radius, so this is an inclusive Chebyshev-square proximity test,
   not Euclidean distance. max_delta reproduces the DAT_006be6e4 side
   effect: the larger absolute delta is written even when the test fails. */
int32_t gpm2_race_proximity_test(int32_t x1, int32_t y1, int32_t x2, int32_t y2,
                                 int32_t radius, int32_t *max_delta);

/* FUN_004a1b80 with x/y/heading supplied directly rather than through a car
   record. Headings map in pairs through classes 0..7; class 8 (the indirect
   table's final entry) and any unsigned heading value above 15 leave x/y
   unchanged. The result is packed exactly like the original EAX: low word x,
   high word y. */
uint32_t gpm2_race_lateral_move(int32_t x, int32_t y, int32_t heading, int32_t delta);

/* FUN_00524aa0 inverse pixel-to-row search. Rows model the 7-word track
   geometry rows; only x and y participate. The search is exact first, then
   offsets [-1,1], [-4,5], [-14,15], each with rows outermost, dx next and dy
   innermost. Returns the row index (the caller multiplies by 2 for car+4),
   or -1. */
int32_t gpm2_track_position_from_pixel(const gpm2_track_geometry_row_t *rows,
                                       int32_t count, int32_t x, int32_t y);

/* Pure per-candidate core of the movement-step collision scan
   FUN_0049aa90. The full oracle function scans global car state and has
   commentary/message side effects; this helper reproduces the candidate
   gates, radius-9 proximity hit, gap test, mode guard, ordering test and
   first rand-consuming avoidance roll for one candidate. */
typedef struct {
    int32_t self_index;
    int32_t other_index;
    int32_t target_x;
    int32_t target_y;
    int32_t other_x;
    int32_t other_y;
    int16_t self_pos;
    int16_t other_pos;
    int16_t self_order;
    int16_t other_order;
    uint8_t other_participation;
    int16_t other_state;
    uint8_t other_byte_0x18;
    uint8_t other_lap_byte;
    uint8_t other_byte_0x16;
    int32_t other_driver_byte_0x34;
    uint8_t session_mode;
    int32_t interaction_flag;
} gpm2_race_collision_candidate_in_t;

typedef struct {
    int32_t eligible;
    int32_t proximity_hit;
    int32_t max_delta;
    int32_t gap;
    int32_t gap_relevant;
    int32_t scan_abort;
    int32_t collision;
    int32_t collision_reason;
    int32_t avoidance_roll_valid;
    int32_t avoidance_roll;
} gpm2_race_collision_candidate_out_t;

#define GPM2_COLLISION_REASON_ORDER 1
#define GPM2_COLLISION_REASON_AVOIDANCE 2
#define GPM2_COLLISION_REASON_NO_EVASION 3
#define GPM2_COLLISION_REASON_INCIDENT 4

typedef void (*gpm2_race_lap_completion_hook)(int32_t car_index, void *user);

typedef struct {
    uint8_t session_mode;
    int32_t interaction_flag;
    int32_t car_count;
    int32_t driver_count;
    const int8_t *driver_collision_bytes;
    const uint8_t *zero_flags;
    const gpm2_track_t *track;
    const uint8_t *tilemap;
    int16_t track_length;
    int16_t wrap_scalar;
    int16_t *last_collision_index;
    gpm2_race_lap_completion_hook lap_completion_hook;
    void *lap_completion_user;
} gpm2_race_collision_scan_in_t;

typedef struct {
    int32_t scanned;
    int32_t proximity_hits;
    int32_t contact_evaluations;
    int32_t avoidance_rolls;
    int32_t contact_commentary_rolls;
    int32_t contact_commentary_events;
    int32_t repositioned;
    int32_t lap_completion_events;
    int32_t evasions;
    int32_t incident_rolls;
    int32_t damage_events;
    int32_t post_evasion_rolls;
    int32_t post_evasion_events;
    int32_t scan_abort;
    int32_t scan_abort_index;
    int32_t collision_index;
    int32_t collision_reason;
} gpm2_race_collision_scan_out_t;

void gpm2_race_collision_test_candidate(const gpm2_race_collision_candidate_in_t *in,
                                        gpm2_rng_t *rng,
                                        gpm2_race_collision_candidate_out_t *out);

/* Special reposition arithmetic from FUN_0049aa90: other car+4 becomes
   self car+4 + 0x12 as a 16-bit word; if that new position is below 200 and
   track_len - 500 is below the OLD other position, a lap completion is due;
   independently, positions at twice wrap_scalar subtract the doubled scalar
   and add 2. */
int16_t gpm2_race_collision_reposition_pos(int16_t self_pos, int16_t other_old_pos,
                                           int16_t track_len, int16_t wrap_scalar,
                                           int32_t *lap_complete);

/* Tile-map indexes used twice for each lateral evasion candidate. */
void gpm2_race_evade_tile_offsets(int32_t x, int32_t y,
                                  int32_t *forward_index, int32_t *rear_index);

/* Candidate-scan integration for FUN_0049aa90. The scan preserves candidate
   order, collision outcomes, state writes and observable rand consumption.
   Commentary/message work is represented as counted events, and the artificial
   lap-completion call is an explicit hook boundary rather than a hidden partial
   reconstruction. Returns 1 for collision, 0 for no collision and -1 for a
   controlled-input error. */
int32_t gpm2_race_collision_scan_positions(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                           int32_t self_index,
                                           int32_t target_x,
                                           int32_t target_y,
                                           const gpm2_race_collision_scan_in_t *scan,
                                           gpm2_rng_t *rng,
                                           gpm2_race_collision_scan_out_t *out);

/* Lateral evade selection: try delta +7 first, then -7. A candidate is
   usable only when both probed tile bytes are in the inclusive 0x60..0x75
   band. Tile bytes are inputs because the map is world state. Returns 1 when
   a side was selected; packed_xy receives the lateral mover's packed result. */
int32_t gpm2_race_collision_evade_choice(int32_t x, int32_t y, int32_t heading,
                                         uint8_t plus_forward, uint8_t plus_rear,
                                         uint8_t minus_forward, uint8_t minus_rear,
                                         uint32_t *packed_xy, int32_t *chosen_delta);

/* Integrated lap-clock prefix before the common jitter/session cascade.
   The return reason values reproduce the incident byte written by the oracle
   where applicable: 0 means continue, 0x0e is the state-0x8f retirement,
   0x47 is the mode-5 first-lap retirement, and 1 is the slow-lap retirement. */
#define GPM2_LAP_CLOCK_CONTINUE 0
#define GPM2_LAP_CLOCK_RETIRE_STATE8F 0x0e
#define GPM2_LAP_CLOCK_RETIRE_MODE5_FIRST_LAP 0x47
#define GPM2_LAP_CLOCK_RETIRE_SLOW 1

typedef struct {
    int32_t fraction_rolled;
    int32_t half_second;
    int32_t second_rolled;
    int32_t minute_rolled;
    int32_t retire_reason;
} gpm2_race_lap_clock_out_t;

void gpm2_race_lap_clock_step(int16_t *hour, int16_t *minute, int16_t *second,
                              int16_t *fraction, int16_t *state,
                              uint8_t *lap_counter, uint8_t session_mode,
                              gpm2_race_lap_clock_out_t *out);

typedef struct {
    int32_t jitter;
    int32_t half_second;
    int32_t accum_fraction_rolled;
    int32_t accum_second_rolled;
    int32_t accum_minute_rolled;
    int32_t session_time_up;
} gpm2_race_session_timer_out_t;

void gpm2_race_session_timer_jitter_step(int16_t *lap_fraction,
                                         int16_t *accum_hour,
                                         int16_t *accum_minute,
                                         int16_t *accum_second,
                                         int16_t *accum_fraction,
                                         gpm2_rng_t *rng,
                                         gpm2_race_session_timer_out_t *out);

#define GPM2_RACE_CAR_COUNT 0x27
#define GPM2_RACE_CAR_RECORD_SIZE 0x606
#define GPM2_RACE_GRID_SLOTS 0x1a
#define GPM2_RACE_TEAM_COUNT 0x0d
#define GPM2_RACE_TILEMAP_BYTES 0x47b80
#define GPM2_RACE_TRACK_SPEED_SAMPLE_BYTES 0x12c
#define GPM2_RACE_TRACK_PAIR_DWORDS 0x2710
#define GPM2_RACE_TRACK_GRAPHICS_TILE 0x1u
#define GPM2_RACE_TRACK_GRAPHICS_ART 0x2u
#define GPM2_RACE_TRACK_GRAPHICS_BASE 0x4u

typedef struct {
    int32_t sample_interval;
    int32_t positions_scanned;
    int32_t samples_written;
    uint8_t speed_samples[GPM2_RACE_TRACK_SPEED_SAMPLE_BYTES];
    uint32_t paired_values[GPM2_RACE_TRACK_PAIR_DWORDS];
} gpm2_race_track_init_scan_t;

typedef struct {
    uint32_t loaded_mask;
    int32_t tile_rows;
    int32_t tile_width;
    int32_t art_rows;
    int32_t art_width;
    int32_t base_rows;
    int32_t base_width;
    uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES];
    uint8_t background[GPM2_RACE_TILEMAP_BYTES];
} gpm2_race_track_graphics_t;

typedef struct {
    uint8_t session_mode;
    int32_t focus_car;
    int32_t *finish_count;
    int16_t *first_finisher;
    uint8_t *zero_flags;
    uint32_t *result_queue;
    int32_t *result_queue_count;
} gpm2_race_lap_finish_in_t;

typedef struct {
    int32_t lap_byte_decremented;
    int32_t finish_state_written;
    int32_t first_finish_cascade;
    int32_t cascaded_cars;
    int32_t result_record_events;
    int32_t focus_events;
} gpm2_race_lap_finish_out_t;

/* Finish branch of FUN_004972e0. Returns 1 when the lap reaches the session
   finish condition. Result-queue and focus/UI side effects are counted event
   boundaries; the first-finisher car cascade and incident zero-byte writes are
   reproduced. */
int32_t gpm2_race_lap_finish_check(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                   int32_t self_index,
                                   const gpm2_race_lap_finish_in_t *in,
                                   gpm2_race_lap_finish_out_t *out);

typedef void (*gpm2_race_lap_core_hook)(uint8_t *car, int32_t stage, void *user);

typedef struct {
    uint32_t availability_mask;
    const uint8_t *component_quality;
    int16_t *condition;
    uint8_t *age;
    uint8_t is_player_team;
} gpm2_race_component_wear_in_t;

typedef struct {
    int32_t rand_calls;
    int32_t components_worn;
    int32_t component_failures;
    int32_t component_refills;
    int32_t low_condition_warnings;
} gpm2_race_component_wear_out_t;

void gpm2_race_component_wear_step(const gpm2_race_component_wear_in_t *in,
                                   gpm2_rng_t *rng,
                                   gpm2_race_component_wear_out_t *out);

void gpm2_race_component_wear_step_on_table(uint8_t *raw_table,
                                            uint8_t is_player_team,
                                            gpm2_rng_t *rng,
                                            gpm2_race_component_wear_out_t *out);

typedef struct {
    int8_t weather_a;
    int8_t weather_b;
    uint8_t is_player_team;
    uint8_t player_spin_check;
} gpm2_race_wear_service_tail_in_t;

typedef struct {
    int32_t rand_calls;
    int32_t tyre_correction_events;
    int32_t damage_writes;
    int32_t low_tyre_messages;
    int32_t low_fuel_messages;
    int32_t spin_incidents;
    int32_t spin_messages;
} gpm2_race_wear_service_tail_out_t;

void gpm2_race_wear_service_tail(gpm2_race_car_wear_t *car,
                                 const gpm2_race_wear_service_tail_in_t *in,
                                 gpm2_rng_t *rng,
                                 gpm2_race_wear_service_tail_out_t *out);


typedef struct {
    uint8_t session_kind;
    int16_t track_length;
    int32_t car_index;
    uint8_t *incident_bytes;
} gpm2_race_incident_context_t;

typedef struct {
    int32_t applied;
    int32_t rand_calls;
    int32_t message_events;
} gpm2_race_incident_out_t;

void gpm2_race_incident_apply(gpm2_race_car_wear_t *car,
                              int32_t incident_code,
                              const gpm2_race_incident_context_t *context,
                              gpm2_rng_t *rng,
                              gpm2_race_incident_out_t *out);

typedef struct {
    uint8_t quality[19];
    uint8_t byte_01;
    uint8_t byte_02;
    uint8_t byte_0b;
    uint8_t byte_0c;
    uint8_t byte_11;
    int16_t word_16;
    int16_t word_18;
    int16_t word_1a;
    int16_t word_2a;
    int16_t word_2c;
    uint32_t flags_84;
    int16_t condition[19];
    uint8_t age[19];
} gpm2_race_component_table_view_t;

void gpm2_race_component_table_view_load(const uint8_t *raw_table,
                                         gpm2_race_component_table_view_t *view);
void gpm2_race_component_table_view_store(uint8_t *raw_table,
                                          const gpm2_race_component_table_view_t *view);


uint8_t gpm2_race_component_quality_access(uint8_t *raw_table,
                                           int32_t component,
                                           uint8_t write_value,
                                           int32_t mode);
int32_t gpm2_race_component_available(const uint8_t *raw_table, int32_t component);
uint32_t gpm2_race_component_availability_mask(const uint8_t *raw_table);


typedef struct {
    uint8_t session_kind;
    int16_t table_word_16;
    int16_t table_word_18;
    int16_t table_word_1a;
    int16_t table_word_2c;
    uint32_t reliability_flags;
    const gpm2_race_incident_context_t *incident_context;
} gpm2_race_reliability_assessment_in_t;

typedef struct {
    uint32_t reliability_flags;
    int32_t incident_code;
    int32_t incident_events;
    int32_t incident_applications;
    int32_t rand_calls;
} gpm2_race_reliability_assessment_out_t;

void gpm2_race_reliability_assessment(const gpm2_race_car_wear_t *car,
                                      const gpm2_race_reliability_assessment_in_t *in,
                                      gpm2_rng_t *rng,
                                      gpm2_race_reliability_assessment_out_t *out);


int32_t gpm2_race_event_queue_push(int32_t car_index,
                                   int32_t event_code,
                                   int32_t event_value,
                                   uint8_t is_player_team,
                                   uint32_t *queue,
                                   int32_t *queue_count);

/* FUN_00528050 controlled event-queue count read. The oracle returns dword
   0x0066d3a8 unchanged; the controlled input is the backing dword. Returns -1
   for invalid controlled input, which is indistinguishable from a legitimate
   negative dword bit pattern in the oracle projection. */
int32_t gpm2_race_event_queue_count(const int32_t *queue_count);

#define GPM2_RACE_EVENT_QUEUE_SYNC_PAYLOAD_LIMIT 524
#define GPM2_RACE_EVENT_QUEUE_SYNC_SEND_DETAILS 4
#define GPM2_RACE_EVENT_QUEUE_SYNC_PAYLOAD_DETAIL 64

typedef struct {
    const int32_t *event_queue_count;
    int16_t freeze_word;
    uint32_t redraw_callback_695f00;
    uint32_t network_mode;
    uint32_t network_secondary;
    int32_t network_player_count;
    const uint32_t *event_queue;
    int32_t event_queue_capacity;
    const uint8_t *cars;
    int32_t car_count;
    const char *suffix_661140;
    const uint8_t *ui_records;
    int32_t ui_record_count;
    gpm2_ui_state_t *ui_state;
    uint32_t *field_66d3ac;
} gpm2_race_event_queue_sync_in_t;

typedef struct {
    int32_t count;
    int32_t tail_entered;
    int32_t network_loop_entered;
    int32_t players_scanned;
    int32_t event_reads;
    int32_t matched_events;
    int32_t send_calls;
    int32_t send_players[GPM2_RACE_EVENT_QUEUE_SYNC_SEND_DETAILS];
    int32_t send_matches[GPM2_RACE_EVENT_QUEUE_SYNC_SEND_DETAILS];
    int32_t send_payload_sizes[GPM2_RACE_EVENT_QUEUE_SYNC_SEND_DETAILS];
    int32_t send_leads[GPM2_RACE_EVENT_QUEUE_SYNC_SEND_DETAILS];
    int32_t send_arg2s[GPM2_RACE_EVENT_QUEUE_SYNC_SEND_DETAILS];
    int32_t send_message_ids[GPM2_RACE_EVENT_QUEUE_SYNC_SEND_DETAILS];
    int32_t send_arg4s[GPM2_RACE_EVENT_QUEUE_SYNC_SEND_DETAILS];
    uint8_t send_payloads[GPM2_RACE_EVENT_QUEUE_SYNC_SEND_DETAILS]
                         [GPM2_RACE_EVENT_QUEUE_SYNC_PAYLOAD_DETAIL];
    int32_t restore_calls;
    int32_t restore_result;
    int32_t field66d3ac_writes;
    int32_t helper5274b0_calls;
} gpm2_race_event_queue_sync_out_t;

/* FUN_005272f0 controlled positive-event-count synchronization helper. It
   reconstructs the screen/freeze gates, per-player event filtering, network
   payload construction, UI record-zero restore, dword 0x0066d3ac clear and
   final FUN_005274b0 boundary ordering. FUN_00506c40 and FUN_005274b0 remain
   counted controlled boundaries. Returns 1 when the main tail executes, 0 for
   an oracle early exit and -1 for controlled-input failure. */
int32_t gpm2_race_event_queue_sync(const gpm2_race_event_queue_sync_in_t *in,
                                   gpm2_race_event_queue_sync_out_t *out);

/* FUN_00520e50 controlled command-queue count read. The oracle returns dword
   0x0066e50c unchanged; the controlled input is the backing dword. Returns -1
   for invalid controlled input, indistinguishable from a legitimate negative
   dword bit pattern. */
int32_t gpm2_race_command_queue_count(const int32_t *queue_count);

/* FUN_00518580 controlled control-strip busy enter helper. It writes busy
   dword 0x00651108 to 1 and deferred-redraw dword 0x0066d1a8 to zero. Returns
   1 for a valid controlled invocation and -1 for invalid controlled input. */
int32_t gpm2_race_control_strip_busy_enter(uint32_t *busy_651108,
                                           uint32_t *deferred_66d1a8);

#define GPM2_RACE_COMMAND_QUEUE_BROADCAST_PAYLOAD_BYTES 1000u
#define GPM2_RACE_COMMAND_QUEUE_BROADCAST_MAX_ENTRIES 83

typedef struct {
    int32_t network_mode;
    int32_t network_secondary;
    const int32_t *command_queue_count;
    const uint8_t *command_queue;
    int32_t command_queue_capacity;
} gpm2_race_command_queue_broadcast_in_t;

typedef struct {
    int32_t count;
    int32_t entries_copied;
    int32_t send_calls;
    int32_t lead;
    int32_t arg2;
    int32_t message_id;
    int32_t arg4;
    int32_t payload_size;
    uint8_t payload[GPM2_RACE_COMMAND_QUEUE_BROADCAST_PAYLOAD_BYTES];
} gpm2_race_command_queue_broadcast_out_t;

/* FUN_00520e70 controlled command-queue network broadcast. In the primary
   network lane it copies count dword 0x0066e50c and ascending 12-byte triplets
   from the 16-byte entries at 0x0066dea0, then sends shape
   (0x42,0,0xfd,0,payload,payload_size) through controlled boundary
   FUN_00506c40. Counts above 83 overflow the oracle stack payload and are
   rejected here. Returns 1 for a valid controlled invocation, including gated
   invocations, and -1 for invalid controlled input. */
int32_t gpm2_race_command_queue_broadcast(const gpm2_race_command_queue_broadcast_in_t *in,
                                          gpm2_race_command_queue_broadcast_out_t *out);


typedef struct {
    int8_t weather;
    int8_t driver_weather_byte;
    int16_t position_reference;
    uint8_t session_kind;
} gpm2_race_post_wear_score_in_t;

typedef struct {
    int32_t written;
    int32_t score;
    int32_t pressure;
    int32_t table_value;
    int32_t remaining_margin;
} gpm2_race_post_wear_score_out_t;

int32_t gpm2_race_post_wear_score_update(uint8_t *car,
                                         const gpm2_race_post_wear_score_in_t *in,
                                         gpm2_race_post_wear_score_out_t *out);

typedef struct {
    int16_t word_67d830;
    uint8_t lap_trigger_source;
    uint8_t team_control_byte;
    uint8_t table_byte_01;
    uint8_t table_byte_02;
    uint8_t table_byte_0b;
    uint8_t table_byte_0c;
    uint8_t table_byte_11;
    int16_t table_word_2a;
    int16_t threshold_word;
    uint32_t reliability_flags;
    const gpm2_race_incident_context_t *incident_context;
} gpm2_race_late_failure_in_t;

typedef struct {
    int32_t rand_calls;
    int32_t failure9_events;
    int32_t failure47_events;
    int32_t incident_messages;
    int32_t lap_message_events;
    int32_t byte535_decrements;
    int32_t incident_applications;
    uint32_t reliability_flags;
} gpm2_race_late_failure_out_t;

void gpm2_race_late_failure_rolls(gpm2_race_car_wear_t *car,
                                  const gpm2_race_late_failure_in_t *in,
                                  gpm2_rng_t *rng,
                                  gpm2_race_late_failure_out_t *out);

void gpm2_race_component_table_fill_assessment_inputs(const gpm2_race_component_table_view_t *view,
                                                      gpm2_race_late_failure_in_t *late_in,
                                                      gpm2_race_reliability_assessment_in_t *reliability_in);

int32_t gpm2_race_component_failure_allowance_test(const uint8_t *raw_table,
                                                   int32_t threshold);
int32_t gpm2_race_component_weighted_score_test(const uint8_t *raw_table,
                                                int16_t threshold_word);

int16_t gpm2_race_team_component_threshold_word(const uint8_t *team_record,
                                                const uint8_t *threshold_table);

int32_t gpm2_race_time4_greater(const int32_t first[4], const int32_t second[4]);

typedef struct {
    uint8_t session_kind;
    uint16_t network_flags;
    int32_t focus_car;
    int32_t car_index;
} gpm2_race_best_lap_sample_in_t;

typedef struct {
    int32_t compare_result;
    int32_t copied;
    int32_t network_events;
    int32_t focus_events;
} gpm2_race_best_lap_sample_out_t;

int32_t gpm2_race_best_lap_sample_update(uint8_t *car,
                                         const gpm2_race_best_lap_sample_in_t *in,
                                         gpm2_race_best_lap_sample_out_t *out);

typedef struct {
    uint8_t session_mode;
    uint8_t wet_level;
    uint8_t weather_b;
    uint8_t player_spin_check;
    uint8_t is_player_team;
    int32_t base_tyre_wear;
    const gpm2_race_base_wear_in_t *base_input;
    gpm2_race_car_wear_t supplemental;
    gpm2_race_component_wear_in_t components;
    const gpm2_race_reliability_assessment_in_t *reliability;
    const gpm2_race_late_failure_in_t *late_failures;
    const gpm2_race_incident_context_t *incident_context;
    uint8_t *component_table;
    const gpm2_race_post_wear_score_in_t *post_wear_score;
    const gpm2_race_best_lap_sample_in_t *best_lap_sample;
    uint32_t *event_queue;
    int32_t *event_queue_count;
} gpm2_race_raw_wear_in_t;

typedef struct {
    uint8_t session_mode;
    int32_t car_index;
    int16_t *current_record;
    int16_t *total_record;
    uint8_t *lap_order_bytes;
    uint8_t *lap_current_records;
    uint8_t *lap_total_records;
    int32_t defer_timer_reset;
    const gpm2_race_raw_wear_in_t *raw_wear;
    gpm2_rng_t *rng;
    gpm2_race_lap_core_hook hook;
    void *hook_user;
} gpm2_race_lap_completion_core_in_t;

typedef struct {
    int32_t accepted;
    int32_t fast_lap_rejected;
    int32_t team_hook_calls;
    int32_t wear_hook_calls;
    int32_t raw_wear_applied;
    int32_t raw_wear_rand_calls;
    int32_t post_wear_score_calls;
    int32_t best_lap_sample_calls;
    gpm2_lap_wear_events_t raw_wear_events;
    uint32_t raw_reliability_flags;
    int32_t raw_reliability_incident_code;
    int32_t raw_reliability_incident_events;
    gpm2_race_late_failure_out_t raw_late_failure_events;
    int32_t pre_service_display_events;
    int32_t pre_service_queue_events;
    int32_t ordering_hook_calls;
    int32_t pit_scan_hook_calls;
    int32_t pit_decision_hook_calls;
} gpm2_race_lap_completion_core_out_t;

/* Controlled core skeleton of FUN_004972e0. It reproduces the fast-lap guard,
   lap/pit counters, telemetry copies, accumulated race-time carry arithmetic,
   lap-order byte write and final current-timer reset. External subsystem calls
   are exposed as ordered hooks at stages 1..5; fastest-lap, finish and UI
   branches remain outside this boundary. The return value preserves the
   oracle's session-ending meaning: ordinary accepted laps return 0, while
   out->accepted distinguishes them from fast-lap rejection. */
int32_t gpm2_race_lap_completion_core(uint8_t *car,
                                      const gpm2_race_lap_completion_core_in_t *in,
                                      gpm2_race_lap_completion_core_out_t *out);

typedef struct {
    gpm2_lap_time_t session_fastest;
    int32_t session_driver;
    gpm2_lap_time_t track_fastest;
    int32_t track_driver;
} gpm2_race_fastest_state_t;

typedef void (*gpm2_race_wear_hook)(uint8_t *car, void *user);

typedef struct {
    uint8_t session_mode;
    int32_t car_index;
    int32_t time_acceleration_allowed;
    uint16_t network_flags;
    uint8_t accelerated_wear_count;
    gpm2_race_fastest_state_t *state;
    gpm2_race_wear_hook wear_hook;
    void *wear_hook_user;
    const gpm2_race_raw_wear_in_t *raw_wear;
} gpm2_race_fastest_in_t;

typedef struct {
    int32_t outer_started;
    int32_t time_acceleration_event;
    int32_t accelerated_wear_calls;
    int32_t raw_wear_rand_calls;
    int32_t personal_best_updated;
    int32_t qualifying_insert_events;
    int32_t session_fastest_updated;
    int32_t track_fastest_updated;
    int32_t rand_calls;
    int32_t best_commentary_events;
    uint32_t raw_reliability_flags;
    int32_t raw_reliability_incident_code;
    int32_t raw_reliability_incident_events;
    gpm2_race_late_failure_out_t raw_late_failure_events;
    int32_t pre_service_display_events;
    int32_t pre_service_queue_events;
} gpm2_race_fastest_out_t;

/* Deterministic best/session-fastest lap slice inside FUN_004972e0, before the
   current-lap timer reset. Wear acceleration, timing-table insertion, sounds,
   strings and commentary remain counted event boundaries; rand consumption for
   the lap-number jitter and commentary gates is reproduced. */
void gpm2_race_fastest_lap_update(uint8_t *car,
                                  const gpm2_race_fastest_in_t *in,
                                  gpm2_rng_t *rng,
                                  gpm2_race_fastest_out_t *out);

typedef struct {
    uint8_t session_mode;
    int32_t focus_car;
    int16_t race_laps_scalar;
    uint8_t team_flags;
    int8_t driver_byte_2f;
    int8_t driver_byte_2d;
    int16_t track_length;
    int16_t safety_global;
    uint8_t team_quality_byte;
    uint16_t network_flags;
} gpm2_race_post_lap_tail_in_t;

typedef struct {
    int32_t focus_events;
    int32_t desire_raised;
    int32_t pit_schedule_events;
    int32_t safety_events;
    int32_t safety_period;
    int32_t ordering_events;
    int32_t ui_events;
    int32_t end_hook_events;
    int32_t rand_calls;
} gpm2_race_post_lap_tail_out_t;

/* Ordinary non-finishing tail of FUN_004972e0. Reproduces pit-desire
   adjustment, exact rand consumption/order for pit scheduling and safety-car
   rolls, scheduled position write and pit-state desire reset. Focus, ordering,
   safety, UI and end hooks are counted event boundaries. The return value is
   the oracle's network/session-ending tail result. */
int32_t gpm2_race_post_lap_ordinary_tail(uint8_t *car,
                                         int32_t self_index,
                                         const gpm2_race_post_lap_tail_in_t *in,
                                         gpm2_rng_t *rng,
                                         gpm2_race_post_lap_tail_out_t *out);

typedef void (*gpm2_race_lap_tail_hook)(uint8_t *car, void *user);

typedef struct {
    const gpm2_race_lap_completion_core_in_t *core;
    const gpm2_race_fastest_in_t *fastest;
    const gpm2_race_lap_finish_in_t *finish;
    gpm2_rng_t *rng;
    const gpm2_race_post_lap_tail_in_t *post_lap_tail;
    gpm2_race_lap_tail_hook ordinary_tail_hook;
    void *ordinary_tail_user;
} gpm2_race_lap_completion_compose_in_t;

typedef struct {
    gpm2_race_lap_completion_core_out_t core;
    gpm2_race_fastest_out_t fastest_detail;
    gpm2_race_lap_finish_out_t finish;
    gpm2_race_post_lap_tail_out_t post_tail;
    int32_t finish_called;
    int32_t finish_result;
    int32_t ordinary_tail_calls;
} gpm2_race_lap_completion_compose_out_t;

/* Ordered composition of the reconstructed FUN_004972e0 slices: core timing,
   best/session-fastest update, current-timer reset, finish branch, then the
   ordinary post-finish lap tail. The ordinary tail is a controlled hook because
   pit decisions and remaining commentary/result-queue details are separate
   boundaries. */
int32_t gpm2_race_lap_completion_compose(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                         int32_t self_index,
                                         const gpm2_race_lap_completion_compose_in_t *in,
                                         gpm2_race_lap_completion_compose_out_t *out);


typedef struct {
    uint8_t session_mode;
    int8_t driver_aggression_byte;
    int32_t suppress_pit_commentary;
    uint8_t notification_flags;
} gpm2_race_surface_tail_in_t;

typedef struct {
    uint8_t tile;
    int32_t surface_counter_incremented;
    int32_t speed_zone;
    int32_t aggression_written;
    int32_t pit_entry;
    int32_t pit_slot;
    int32_t pit_notification_events;
    int32_t pit_commentary_events;
    int32_t lane_marker_written;
    int32_t state8_written;
} gpm2_race_surface_tail_out_t;

/* Centreline surface-tile tail after x/y integration. Implements the speed
   zones, lane markers and pit-entry state writes; notification and commentary
   calls are counted controlled events. Returns 1 on success, 0 when the track
   pixel is unavailable and -1 for controlled-input failure. */
int32_t gpm2_race_surface_tile_tail(uint8_t *car,
                                    const gpm2_track_t *track,
                                    const uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES],
                                    const gpm2_race_surface_tail_in_t *in,
                                    gpm2_race_surface_tail_out_t *out);

typedef struct {
    int32_t shrink_applied;
    int32_t negative_coordinate_fallback;
    int32_t on_tile_surface;
    int32_t positive_probe_index;
    int32_t negative_probe_index;
    int16_t x;
    int16_t y;
} gpm2_race_movement_xy_out_t;

typedef struct {
    int32_t three_stop_branch;
    int32_t rand_calls;
    int32_t fuel_load;
} gpm2_race_pit_seed_out_t;

typedef struct {
    int32_t matched_cars;
    int32_t consumed_groups;
    uint8_t team_car_counts[GPM2_RACE_TEAM_COUNT];
} gpm2_race_grid_seed_result_t;

int32_t gpm2_race_initialize_grid_car_tail(uint8_t *car,
                                            uint8_t team_control,
                                            uint8_t initialized_flag,
                                            uint8_t special_flag,
                                            int8_t weather_a,
                                            int8_t weather_b,
                                            int16_t laps_remaining,
                                            gpm2_rng_t *rng,
                                            gpm2_race_pit_seed_out_t *out);
void gpm2_race_initialize_first_tyre_set(uint8_t *car,
                                          int8_t weather_a,
                                          int8_t weather_b);
int32_t gpm2_race_seed_pit_schedule_and_fuel(uint8_t *car,
                                             uint8_t session_laps,
                                             uint8_t initialized_flag,
                                             uint8_t special_flag,
                                             int16_t laps_remaining,
                                             gpm2_rng_t *rng,
                                             gpm2_race_pit_seed_out_t *out);
int32_t gpm2_race_seed_grid_and_initialize_cars(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                                 const int16_t ttd_words[GPM2_TRACK_TTD_WORDS],
                                                 int16_t session_laps,
                                                 const uint8_t team_controls[GPM2_RACE_TEAM_COUNT],
                                                 uint8_t initialized_flag,
                                                 uint8_t special_flag,
                                                 int8_t weather_a,
                                                 int8_t weather_b,
                                                 gpm2_rng_t *rng,
                                                 gpm2_race_grid_seed_result_t *result);
void gpm2_race_seed_grid_positions(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                   const int16_t ttd_words[GPM2_TRACK_TTD_WORDS],
                                   int16_t session_laps,
                                   gpm2_race_grid_seed_result_t *result);
int32_t gpm2_race_movement_position_step_on_track(uint8_t *car,
                                                  const gpm2_track_t *track,
                                                  int16_t threshold,
                                                  int32_t driver_byte_0xc,
                                                  gpm2_race_movement_step_out_t *out);
int32_t gpm2_race_build_track_init_scan(const gpm2_track_t *track,
                                        const uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES],
                                        gpm2_race_track_init_scan_t *out);
int32_t gpm2_race_load_track_graphics(const char *directory,
                                      int32_t track_number,
                                      gpm2_race_track_graphics_t *out);
void gpm2_race_tilemap_copy_from_frame(uint8_t *tilemap, const uint8_t *frame);
#define GPM2_POST_COLLISION_NONE 0
#define GPM2_POST_COLLISION_SWAP 1
#define GPM2_POST_COLLISION_MANEUVER 2
#define GPM2_POST_COLLISION_BLOCKED 3

typedef void (*gpm2_race_incident_hook)(int32_t first_car, int32_t second_car, void *user);

typedef struct {
    uint8_t session_mode;
    int16_t threshold;
    int32_t self_pace;
    int32_t other_pace;
    int8_t right_driver_byte;
    int8_t left_driver_byte;
    uint8_t *overtake_in_progress;
    uint8_t *zero_flags;
    gpm2_race_incident_hook incident_hook;
    void *incident_hook_user;
} gpm2_race_post_collision_in_t;

typedef struct {
    int32_t action;
    int32_t order_contact_rolls;
    int32_t order_contact_events;
    int32_t overtake_commentary_rolls;
    int32_t overtake_commentary_events;
    int32_t blame_rolls;
    int32_t blame_events;
    int32_t maneuver;
    gpm2_race_overtake_crash_t crash_resolution;
} gpm2_race_post_collision_out_t;

/* Post-scan collision resolution after the caller has restored car+4 and
   incremented car+0x68. Pace values, driver byte lanes and incident/blame
   record effects are explicit controlled inputs or hooks; UI messages are
   counted events. Returns 1 on success and -1 for controlled-input failure. */
int32_t gpm2_race_post_collision_resolution(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                            int32_t self_index,
                                            int32_t other_index,
                                            int16_t pre_step_position,
                                            const gpm2_race_post_collision_in_t *in,
                                            gpm2_rng_t *rng,
                                            gpm2_race_post_collision_out_t *out);

typedef int32_t (*gpm2_race_lap_completion_step_hook)(int32_t car_index, void *user);

typedef struct {
    const gpm2_race_collision_scan_in_t *collision_scan;
    const gpm2_race_pitlane_movement_in_t *pitlane_movement;
    const gpm2_race_pit_service_in_t *pit_service;
    const gpm2_race_pit_arrival_in_t *pit_arrival;
    const gpm2_race_pit_exit_in_t *pit_exit;
    const gpm2_race_post_collision_in_t *post_collision;
    const gpm2_race_pit_swerve_in_t *pit_swerve;
    const gpm2_race_mode4_predispatch_in_t *mode4_predispatch;
    const gpm2_race_state8c_in_t *state8c;
    int32_t movement_pace_valid;
    int32_t movement_pace;
    int32_t interaction_flag;
    int32_t interaction_car_count;
    int32_t lap_clock_enabled;
    uint8_t lap_clock_session_mode;
    int32_t lap_clock_network_active;
    int16_t lap_clock_action_freeze_word;
    uint16_t lap_clock_action_network_flags;
    uint8_t *lap_clock_incident_bytes;
    int16_t *session_time_up_hour_word;
    int32_t *stuck_car;
    int32_t *stuck_ticks;
    const gpm2_race_lap_completion_core_in_t *lap_completion_core;
    const gpm2_race_lap_completion_compose_in_t *lap_completion_compose;
    int8_t driver_aggression_byte;
    int32_t suppress_pit_commentary;
    uint8_t notification_flags;
    int32_t first_lap_helper_result;
    gpm2_race_lap_completion_step_hook lap_completion_hook;
    void *lap_completion_user;
} gpm2_race_normal_tick_in_t;

typedef struct {
    int32_t movement_pace_applied;
    int32_t movement_dead_scale;
    int16_t movement_accum_before;
    int16_t movement_accum_after;
    gpm2_race_movement_step_out_t position_step;
    gpm2_race_collision_scan_out_t collision_scan;
    gpm2_race_post_collision_out_t post_collision;
    gpm2_race_movement_xy_out_t xy;
    int32_t collision_detected;
    int32_t interaction_hit;
    int32_t interaction_spun;
    gpm2_race_surface_tail_out_t surface_tail;
    int32_t xy_applied;
    int32_t lap_completion_calls;
    int32_t lap_completion_result;
    gpm2_race_lap_completion_core_out_t lap_core;
    gpm2_race_lap_completion_compose_out_t lap_compose;
} gpm2_race_normal_tick_out_t;

/* Normal-driving position-tick integration prefix. Returns 0 when the
   accumulator does not reach the movement threshold, 1 after the no-collision
   x/y integration, 2 after the collision rollback/counter write and any
   supplied post-collision resolution hook slice, 3 after an interaction-probe
   rollback/spin exit, and -1 for controlled-input failure. */
int32_t gpm2_race_normal_driving_position_tick(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                               int32_t self_index,
                                               const gpm2_track_t *track,
                                               const uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES],
                                               int16_t threshold,
                                               int32_t driver_byte_0xc,
                                               const gpm2_race_normal_tick_in_t *in,
                                               gpm2_rng_t *rng,
                                               gpm2_race_normal_tick_out_t *out);


typedef struct {
    const uint8_t *car_records;
    int32_t car_count;
    const uint8_t *action107_table;
    int32_t action107_entry_count;
    uint32_t network_value;
} gpm2_race_action_message_in_t;

typedef struct {
    int32_t first_arg;
    int32_t second_arg;
    int32_t message_id;
    int32_t fourth_arg;
    int32_t payload_pointer_passed;
    int32_t payload_size;
} gpm2_race_action_message_send_t;

typedef struct {
    int32_t send_calls;
    gpm2_race_action_message_send_t sends[2];
    int32_t payload_size;
    int32_t payload[6];
} gpm2_race_action_message_out_t;

typedef struct {
    uint32_t network_mode;
    int16_t freeze_word;
    uint8_t session_kind;
    uint16_t network_flags;
    const uint8_t *car_records;
    int32_t car_count;
    const uint8_t *action107_table;
    int32_t action107_entry_count;
    uint32_t network_value;
} gpm2_race_action_forward_in_t;

typedef struct {
    int32_t inner_calls;
    int32_t args[5];
    gpm2_race_action_message_out_t message;
} gpm2_race_action_forward_out_t;

typedef struct {
    int32_t action;
    int32_t lap_clock_applied;
    int32_t lap_clock_message_events;
    int32_t lap_clock_network_events;
    gpm2_race_action_forward_out_t lap_clock_action;
    gpm2_race_lap_clock_out_t lap_clock;
    int32_t session_timer_applied;
    gpm2_race_session_timer_out_t session_timer;
    gpm2_race_pit_swerve_out_t pit_swerve;
    int32_t pit_swerve_entered;
    gpm2_race_state8c_out_t state8c;
    gpm2_race_mode4_predispatch_out_t mode4;
    int32_t mode4_applied;
    gpm2_race_spin_recovery_out_t spin;
    gpm2_race_state80_out_t offline;
    gpm2_race_pitlane_movement_out_t pitlane_movement;
    gpm2_race_pit_service_out_t pit_service;
    gpm2_race_pit_arrival_out_t pit_arrival;
    gpm2_race_pit_exit_out_t pit_exit;
    gpm2_race_normal_tick_out_t normal;
} gpm2_race_state_tick_out_t;

/* Minimal state dispatch composition: state 8 delegates to the supplied
   normal-driving tick path, state 0x83 runs spin recovery, and other states
   return 0 as unsupported controlled boundaries. */
typedef struct {
    int32_t pre_scan_stale_car_index;
    int32_t active_car_count;
    int32_t message_busy;
    uint8_t *safety_stage_byte;
    uint32_t *safety_clear_dword;
    const int16_t *order_words;
    uint8_t *visited_bytes;
    const gpm2_track_t *track;
    const uint8_t *tilemap;
    int16_t threshold;
    int32_t driver_byte_0xc;
    const gpm2_race_normal_tick_in_t *normal_in;
} gpm2_race_frame_tick_in_t;

typedef struct {
    int32_t pre_scan_index_writes;
    int32_t safety_random_rolls;
    int32_t safety_stage_writes;
    int32_t safety_helper_calls;
    int32_t scanned_slots;
    int32_t selected_cars;
    int32_t skipped_cars;
    int32_t action_counts[8];
    int32_t select_zero_random_rolls;
    int32_t driver_helper_calls;
} gpm2_race_frame_tick_out_t;

int32_t gpm2_race_frame_tick(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                             int32_t car_count,
                             uint8_t session_kind,
                             const gpm2_race_frame_tick_in_t *in,
                             gpm2_rng_t *rng,
                             gpm2_race_frame_tick_out_t *out);

typedef struct {
    int32_t selected;
    int32_t car_index;
    int32_t visited_writes;
    int32_t zero_random_rolls;
    int32_t zero_random_events;
    int32_t driver_helper_calls;
} gpm2_race_frame_select_out_t;

int32_t gpm2_race_frame_select_car(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                   const int16_t *order_words,
                                   uint8_t *visited_bytes,
                                   int32_t scan_index,
                                   int32_t scan_count,
                                   gpm2_rng_t *rng,
                                   gpm2_race_frame_select_out_t *out);

int32_t gpm2_race_seed_frame_car_order(uint16_t network_flags,
                                       uint8_t session_kind,
                                       int32_t car_count,
                                       int16_t *order_words);

typedef struct {
    int32_t active_count;
    int32_t overtake_markers;
    int32_t scanned_cars;
} gpm2_race_active_count_out_t;

void gpm2_race_count_active_cars(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                 int32_t car_count,
                                 uint16_t *active_word,
                                 uint16_t *copied_word,
                                 uint8_t *marker_byte,
                                 gpm2_race_active_count_out_t *out);

int32_t gpm2_race_car_state_tick(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                 int32_t self_index,
                                 const gpm2_track_t *track,
                                 const uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES],
                                 int16_t threshold,
                                 int32_t driver_byte_0xc,
                                 const gpm2_race_normal_tick_in_t *normal_in,
                                 gpm2_rng_t *rng,
                                 gpm2_race_state_tick_out_t *out);

int32_t gpm2_race_movement_xy_step(uint8_t *car,
                                   const gpm2_track_t *track,
                                   int16_t old_position,
                                   uint8_t session_mode,
                                   int32_t first_lap_helper_result,
                                   uint8_t positive_probe_tile,
                                   uint8_t negative_probe_tile,
                                   gpm2_race_movement_xy_out_t *out);

typedef struct {
    int32_t valid;
    int32_t x;
    int32_t y;
    int16_t color;
} gpm2_race_focus_marker_state_t;

typedef struct {
    const gpm2_track_geometry_row_t *track_rows;
    int16_t track_row_count;
    const gpm2_track_geometry_row_t *pit_rows;
    int16_t pit_row_count;
} gpm2_race_focus_marker_in_t;

typedef struct {
    int32_t erase_calls;
    int32_t erase_x;
    int32_t erase_y;
    int32_t erase_width;
    int32_t erase_height;
    int32_t line_calls;
    int32_t lines[4][5];
    int32_t screen_x;
    int32_t screen_y;
    int32_t source_x;
    int32_t source_y;
    int32_t used_pit_row;
    int32_t used_track_row;
    int32_t fallback_row;
} gpm2_race_focus_marker_out_t;

/* FUN_004f7070 focus-car marker helper. Active pit states use the 14-byte
   pit geometry row indexed by car+0x578; other active states use track rows
   with the original row-zero fallback near the ends. A nonzero erase_only
   argument performs only the old-marker erase boundary. The line/erase
   callee side effects remain controlled boundaries, exposed here in exact
   argument order. Returns 1 when the marker position was evaluated, 0 for a
   skipped car state and -1 for controlled-input failure. */
int32_t gpm2_race_focus_marker_update(const uint8_t *car,
                                      int32_t erase_only,
                                      gpm2_race_focus_marker_state_t *marker,
                                      const gpm2_race_focus_marker_in_t *in,
                                      gpm2_race_focus_marker_out_t *out);

typedef struct {
    int32_t window_index;
    const uint8_t *ui_records;
    int32_t ui_record_count;
    int32_t ui_record_index;
    uint32_t network_mode;
    uint32_t network_secondary;
    int16_t freeze_word;
    uint8_t session_kind;
    const gpm2_race_focus_marker_in_t *marker_in;
} gpm2_race_focus_marker_window_in_t;

typedef struct {
    int32_t window_lookup_calls;
    int32_t window_activate_calls;
    uint32_t record_offset;
    int32_t marker_calls;
    gpm2_race_focus_marker_out_t marker;
    int32_t post_draw_helper_calls;
    int32_t window_close_calls;
    int32_t network_tail_gate_open;
    int32_t network_message_calls;
} gpm2_race_focus_marker_window_out_t;

/* FUN_004f6bb0 controlled composition for window record 7. Window manager and
   post-draw helper bodies remain counted boundaries; the marker helper itself
   is reconstructed. The oracle's network-message tail is unreachable because
   its counter is a stack local reset to four on every entry. Returns 1 when
   the marker position is evaluated, 0 when the helper is not invoked or skips
   the car state, and -1 for controlled-input failure. */
int32_t gpm2_race_focus_marker_window_update(const uint8_t *car,
                                             int32_t erase_only,
                                             gpm2_race_focus_marker_state_t *marker,
                                             const gpm2_race_focus_marker_window_in_t *in,
                                             gpm2_race_focus_marker_window_out_t *out);

typedef struct {
    uint16_t *tick_counter;
    uint16_t *de62_word;
    uint16_t *minute_counter;
    uint8_t session_kind;
    uint32_t network_mode;
    uint32_t network_secondary;
    uint16_t network_flags;
    uint8_t *d1cc;
    uint8_t *current_weather;
    uint8_t *target_weather;
    uint8_t *weather_minute_counter;
    uint8_t weather_volatility;
    uint32_t *weather_mirror;
} gpm2_race_session_minute_weather_tail_in_t;

typedef struct {
    int32_t periodic_helper_calls;
    int32_t minute_rollovers;
    int32_t backup_calls;
    int32_t d1cc_clears;
    int32_t weather_drift_steps;
    int32_t refresh_helper_calls;
    int32_t action066_calls;
    gpm2_race_action_message_out_t action066[2];
    int32_t weather_minute_steps;
    int32_t weather_change_attempts;
    int32_t weather_changes;
    int32_t weather_mirror_writes;
    int32_t region_helper_calls;
    int32_t message47_count;
    int32_t message47_codes[2];
} gpm2_race_session_minute_weather_tail_out_t;

/* Post-scan session-minute and weather tail of FUN_0048b350. The input tick
   counter is the value already incremented near frame entry. Helper and
   commentary side effects are counted in oracle order; direct action-0x66
   network messages execute the reconstructed composer. Returns 1 for a valid
   controlled invocation and -1 for controlled-input failure. */
int32_t gpm2_race_session_minute_weather_tail(const gpm2_race_session_minute_weather_tail_in_t *in,
                                              gpm2_rng_t *rng,
                                              gpm2_race_session_minute_weather_tail_out_t *out);

typedef struct {
    uint16_t flags_66e508;
    gpm2_ui_state_t *ui_state;
} gpm2_race_screen_update_in_t;

typedef struct {
    int32_t helper_4877e0_calls;
    gpm2_ui_screen_refresh_events_t screen_refresh;
} gpm2_race_screen_update_out_t;

/* FUN_00494020 controlled screen-update gate. When low-byte bit 3 of word
   0x0066e508 is clear, the oracle calls FUN_004877e0 and then
   FUN_0044ead0(0). FUN_004877e0 remains a counted controlled boundary; the
   screen refresh forwarding path is reconstructed. Returns 1 when the gate
   opens, 0 when suppressed and -1 for controlled-input failure. */
int32_t gpm2_race_screen_update(const gpm2_race_screen_update_in_t *in,
                                gpm2_race_screen_update_out_t *out);

/* FUN_004816a0 controlled car-index queue count clear. */
int32_t gpm2_race_car_index_queue_clear(uint8_t *count_byte);

/* FUN_004816c0 controlled car-index queue append. The oracle performs no
   bounds validation; queue_capacity is controlled-input validation only.
   Returns 1 after append and -1 for invalid controlled input. */
int32_t gpm2_race_car_index_queue_append(uint8_t car_index,
                                         uint8_t *queue,
                                         int32_t queue_capacity,
                                         uint8_t *count_byte);

/* FUN_00481710 controlled car-index queue removal/compaction. Returns 1 when
   the oracle decrements the count, 0 when the already-empty queue path is
   taken and -1 for invalid controlled input. */
int32_t gpm2_race_car_index_queue_remove(int32_t remove_index,
                                         uint8_t *queue,
                                         int32_t queue_capacity,
                                         uint8_t *count_byte);

#define GPM2_RACE_CONTROL_STRIP_COUNT 6
#define GPM2_RACE_CONTROL_RECORD_STRIDE 64

typedef struct {
    int16_t freeze_word;
    uint32_t busy_dword;
    uint32_t network_mode;
    uint32_t network_secondary;
    uint16_t network_flags;
    int32_t lookup_results[GPM2_RACE_CONTROL_STRIP_COUNT];
    int32_t activation_results[4];
    const uint8_t *control_records;
    int32_t control_record_count;
} gpm2_race_control_strip_redraw_in_t;

typedef struct {
    int32_t control_id;
    int32_t record_index;
    int32_t cell_index;
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
    uint32_t sprite_base;
    int32_t repaint;
} gpm2_race_control_strip_draw_t;

typedef struct {
    int32_t deferred_writes;
    int32_t lookup_calls;
    int32_t lookup_ids[GPM2_RACE_CONTROL_STRIP_COUNT];
    int32_t activation_calls;
    int32_t activation_ids[4];
    int32_t draw_calls;
    gpm2_race_control_strip_draw_t draws[GPM2_RACE_CONTROL_STRIP_COUNT];
    int32_t repaint_calls;
    int32_t final_network_suppressed;
} gpm2_race_control_strip_redraw_out_t;

/* FUN_004823f0 controlled race-control strip redraw. Lookup, window-state,
   sprite-compositor and repaint helpers remain counted boundaries. The first
   argument is present for call-shape compatibility but is not read by the
   oracle. Returns 1 when the freeze/busy gate opens, 0 when the function is
   suppressed before redrawing, and -1 for controlled-input failure. */
int32_t gpm2_race_control_strip_redraw(int32_t ignored,
                                       int32_t repaint,
                                       uint32_t *deferred_flag,
                                       const gpm2_race_control_strip_redraw_in_t *in,
                                       gpm2_race_control_strip_redraw_out_t *out);


typedef struct {
    uint32_t network_mode;
} gpm2_race_player_message_notice_in_t;

typedef struct {
    int32_t send_calls;
    int32_t lead;
    int32_t arg2;
    int32_t message_id;
    int32_t arg4;
    int32_t payload_size;
    int32_t payload[2];
} gpm2_race_player_message_notice_out_t;

/* FUN_00533bf0 controlled network player-message notice. When network mode
   is nonzero it emits payload [5,arg] through FUN_00506c40 with exact call
   shape (0x1d,0,0xfb,0,payload,8). The send helper remains a counted
   controlled boundary. Returns 1 when emitted, 0 when suppressed and -1 for
   invalid controlled input. */
int32_t gpm2_race_player_message_notice(int32_t value,
                                        const gpm2_race_player_message_notice_in_t *in,
                                        gpm2_race_player_message_notice_out_t *out);

typedef struct {
    uint16_t *device_id_7191f4;
    uint32_t *field_61b23c;
} gpm2_media_stop_in_t;

typedef struct {
    int32_t mci_calls;
    uint32_t mci_args[4];
    int32_t field61b23c_writes;
} gpm2_media_stop_out_t;

/* FUN_004b38f0 controlled media stop helper. When zero-extended device word
   0x007191f4 is nonzero it counts mciSendCommandA(device,0x808,2,0); dword
   0x0061b23c is then cleared unconditionally. The Windows API remains a
   controlled boundary. */
int32_t gpm2_media_playback_stop(const gpm2_media_stop_in_t *in,
                                 gpm2_media_stop_out_t *out);

typedef struct {
    uint16_t *device_id_7191f4;
    uint32_t *field_61b23c;
} gpm2_media_close_in_t;

typedef struct {
    int32_t stop_calls;
    gpm2_media_stop_out_t stop;
    int32_t close_mci_calls;
    uint32_t close_mci_args[4];
    int32_t device_id_writes;
} gpm2_media_close_out_t;

/* FUN_004b38b0 controlled media close helper. It executes FUN_004b38f0, then
   for a nonzero device word counts mciSendCommandA(device,0x804,2,0) and
   clears the device word. */
int32_t gpm2_media_device_close(const gpm2_media_close_in_t *in,
                                gpm2_media_close_out_t *out);

typedef struct{uint8_t *busy_71be94;uint32_t *gate_57b2ee;uint8_t *command_6510d0;uint32_t *dword_5caf60;}gpm2_race_command_cleanup_in_t;
typedef struct{int32_t entered;int32_t delay_calls;int32_t prep_calls[5];int32_t command14_calls[2];int32_t command_range_calls[8];int32_t tail_calls[3];int32_t dword_writes;}gpm2_race_command_cleanup_out_t;
int32_t gpm2_race_command_cleanup(const gpm2_race_command_cleanup_in_t *in,gpm2_race_command_cleanup_out_t *out);

typedef struct {
    uint16_t *flags_66e508;
    uint32_t *field_66d3b8;
    uint32_t *field_638cf4;
    uint32_t redraw_callback_695f00;
    const gpm2_race_control_strip_redraw_in_t *strip_in;
    uint32_t *strip_deferred_flag;
} gpm2_race_frame_timer_stop_in_t;

typedef struct {
    int32_t field66d3b8_writes;
    int32_t field638cf4_write;
    int32_t timer_stop_calls;
    int32_t control_strip_calls;
    int32_t control_strip_first_arg;
    int32_t control_strip_repaint_arg;
    int32_t control_strip_result;
    gpm2_race_control_strip_redraw_out_t control_strip;
} gpm2_race_frame_timer_stop_out_t;

/* FUN_00487760 controlled frame-timer stop helper. The oracle clears dword
   0x0066d3b8, conditionally latches prior bit 0x100 state into dword
   0x00638cf4, clears bit 0x100 from word 0x0066e508, calls FUN_00407920,
   and redraws the race-control strip as FUN_004823f0(0,1) when callback
   dword 0x00695f00 equals race-screen callback 0x00481250. FUN_00407920
   remains a counted boundary; the control-strip redraw is reconstructed.
   Returns 1 for a valid controlled invocation and -1 for invalid input. */
int32_t gpm2_race_frame_timer_stop(const gpm2_race_frame_timer_stop_in_t *in,
                                   gpm2_race_frame_timer_stop_out_t *out);

typedef struct {
    uint16_t *flags_66e508;
    const int32_t *command_queue_count;
    const gpm2_race_command_queue_broadcast_in_t *command_queue_broadcast;
    const gpm2_media_close_in_t *media_close;
    const gpm2_ui_window_region_update_in_t *window_region_update;
    const gpm2_ui_control_redraw_update_in_t *control_redraw_update;
    const gpm2_ui_control_create_wrapper_in_t *control_create_first;
    const gpm2_ui_control_create_wrapper_in_t *control_create_second;
    int16_t freeze_word_66d40a;
    uint32_t *busy_651108;
    uint32_t *deferred_66d1a8;
    const gpm2_race_frame_timer_stop_in_t *timer_stop;
    uint8_t *field_54df40;
    uint8_t *ui_records;
    int32_t ui_record_count;
    gpm2_ui_state_t *ui_state;
    const uint8_t *command_queue;
    int32_t command_queue_capacity;
    uint8_t *command_code_6510d0;
    uint32_t *field_647488;
    uint32_t *field_71508c;
    uint32_t control_count_after_first_create;
    uint32_t capture_value_6e932c;
    uint32_t *field_61b250;
    uint32_t *field_61b258;
    int32_t helper517340_result;
    const gpm2_race_command_cleanup_in_t *command_cleanup;
} gpm2_race_zero_event_queue_handler_in_t;

typedef struct {
    int32_t command_count_calls;
    int32_t command_count;
    int32_t main_entered;
    int32_t busy_enter_calls;
    int32_t busy_enter_result;
    int32_t helper520e70_calls;
    int32_t command_queue_broadcast_result;
    gpm2_race_command_queue_broadcast_out_t command_queue_broadcast;
    int32_t timer_stop_calls;
    int32_t timer_stop_result;
    gpm2_race_frame_timer_stop_out_t timer_stop;
    int32_t field54df40_writes;
    int32_t group_update_calls;
    int32_t group_update_result;
    uint32_t group_hidden_window_handles[6];
    int32_t command_code;
    int32_t command_code_writes;
    int32_t field647488_writes;
    int32_t helper405b30_calls;
    int32_t helper405b30_args[6];
    int32_t field71508c_or_writes;
    int32_t helper406630_calls;
    int32_t helper406630_args[2][5];
    int32_t control_create_results[2];
    gpm2_ui_control_create_wrapper_out_t control_create[2];
    int32_t control_type_write_indexes[2];
    uint32_t control_type_write_values[2];
    int32_t capture_calls;
    int32_t capture_result;
    int32_t helper406770_calls;
    int32_t helper406770_arg;
    int32_t control_redraw_update_result;
    gpm2_ui_control_redraw_update_out_t control_redraw_update;
    int32_t command_body_entered;
    int32_t helper4b38b0_calls;
    int32_t media_close_result;
    gpm2_media_close_out_t media_close;
    int32_t field61b250_writes;
    int32_t field61b258_writes;
    int32_t helper40faa0_calls;
    int32_t helper40faa0_arg;
    int32_t ui_715a28_update_result;
    gpm2_ui_715a28_update_out_t ui_715a28_update;
    int32_t helper411d80_calls;
    int32_t helper411d80_args[2];
    int32_t window_region_update_result;
    gpm2_ui_window_region_update_out_t window_region_update;
    int32_t helper517340_calls;
    int32_t helper517340_result;
    int32_t helper518200_calls;
    int32_t command_cleanup_result;
    gpm2_race_command_cleanup_out_t command_cleanup;
} gpm2_race_zero_event_queue_handler_out_t;

/* FUN_00517190 controlled zero-event-count command handler. The oracle's loop
   scaffolding has no reachable repeat edge: at most one command body executes,
   then both paths reach the epilogue. UI creation and command-processing
   helpers remain counted controlled boundaries; their exact arguments are
   exposed in the output. Returns 1 when the main sequence is entered, 0 when
   an oracle gate exits first and -1 for invalid controlled input. */
int32_t gpm2_race_zero_event_queue_handler(const gpm2_race_zero_event_queue_handler_in_t *in,
                                           gpm2_race_zero_event_queue_handler_out_t *out);

typedef struct {
    uint8_t *queue;
    int32_t queue_capacity;
    uint8_t *count_byte;
    const uint8_t *cars;
    int32_t car_count;
} gpm2_race_queue_first_process_in_t;

typedef struct {
    int32_t count_result;
    int32_t processed_car_index;
    int32_t helper_5131c0_calls;
    int32_t helper_5131c0_args[3];
    int32_t remove_calls;
    int32_t remove_result;
    int32_t helper_5166c0_calls;
} gpm2_race_queue_first_process_out_t;

/* FUN_00481790 controlled queue-first processing step. The nonempty branch
   reads queue byte zero, passes car (+0x24 signed word, +0x26 byte, 1) to the
   still-controlled FUN_005131c0 boundary, then removes queue index zero using
   the wave-45 reconstruction. The empty branch counts FUN_005166c0. Returns 1
   for a valid controlled invocation and -1 for controlled-input failure. */
int32_t gpm2_race_car_index_queue_process_first(const gpm2_race_queue_first_process_in_t *in,
                                                gpm2_race_queue_first_process_out_t *out);

/* FUN_004816f0 controlled car-index queue count read. The exact purpose of the
   queue is still inferred from its frame-time append/remove use; this helper
   preserves only the zero-extended byte read. Returns -1 for invalid
   controlled input. */
int32_t gpm2_race_car_index_queue_count(const uint8_t *count_byte);

typedef struct {
    gpm2_ui_state_t *state;
    uint32_t window_visible;
    const gpm2_ui_client_update_input_t *client_input;
} gpm2_race_frame_ui_cycle_in_t;

typedef struct {
    int32_t focus_car_index;
    gpm2_race_focus_marker_state_t *marker;
    const gpm2_race_focus_marker_window_in_t *window_in;
    int32_t helper_4816f0_result;
    const uint8_t *car_index_queue_count_byte;
    int32_t helper_528050_result;
    const int32_t *event_queue_count;
    const gpm2_race_event_queue_sync_in_t *event_queue_sync;
    const gpm2_race_zero_event_queue_handler_in_t *zero_event_handler;
    int16_t field_67d9d6;
    const gpm2_race_session_minute_weather_tail_in_t *session_tail;
    const gpm2_race_frame_ui_cycle_in_t *ui_cycle;
    const gpm2_race_screen_update_in_t *screen_update;
    const void *positive_branch;
    void *positive_branch_out;
} gpm2_race_frame_focus_in_t;

typedef struct {
    int32_t erase_calls;
    int32_t erase_result;
    gpm2_race_focus_marker_window_out_t erase;
    int32_t frame_result;
    gpm2_race_frame_tick_out_t frame;
    int32_t session_tail_calls;
    gpm2_race_session_minute_weather_tail_out_t session_tail;
    int32_t helper_4816f0_calls;
    int32_t helper_4816f0_result;
    int32_t helper_528050_calls;
    int32_t helper_528050_result;
    int32_t helper_517190_calls;
    int32_t helper_517190_result;
    gpm2_race_zero_event_queue_handler_out_t zero_event_handler;
    int32_t helper_5272f0_calls;
    int32_t helper_5272f0_result;
    gpm2_race_event_queue_sync_out_t event_queue_sync;
    int32_t helper_494020_calls;
    int32_t helper_494020_result;
    gpm2_race_screen_update_out_t helper_494020;
    int32_t record_lookup_calls;
    int32_t record_lookup_result;
    int32_t record_group_calls;
    int32_t record_group_index;
    int32_t record_group_result;
    int32_t record_group_activation_result;
    int32_t record_group_draw_calls;
    int32_t record_group_close_calls;
    gpm2_ui_client_update_events_t record_group_client_events;
    int32_t redraw_calls;
    int32_t redraw_result;
    gpm2_race_focus_marker_window_out_t redraw;
    int32_t positive_branch_calls;
    int32_t positive_branch_result;
} gpm2_race_frame_focus_out_t;

/* Controlled ordering slice of FUN_0048b350 around the two focus-marker
   wrapper calls. The erase call is placed before the reconstructed car scan;
   after that scan the oracle helper chain is counted in order and the redraw
   call is reached only on the negative FUN_004816f0 path when the freeze word
   is nonzero. When car_index_queue_count_byte is supplied, FUN_004816f0 executes
   as the reconstructed count read; otherwise the legacy injected result is
   used. When event_queue_count is supplied, FUN_00528050 executes as the
   reconstructed count read; otherwise the legacy injected result is used.
   When event_queue_sync is supplied, positive counts execute reconstructed
   FUN_005272f0 instead of only counting that boundary. When screen_update is
   supplied, FUN_00494020 similarly executes in
   the freeze-zero branch. The freeze-active record lookup executes the
   reconstructed
   identity helper. When the optional controlled user-interface environment is
   supplied, the wave-42 FUN_004f54e0 forwarder executes before redraw;
   otherwise only its argument is exposed as a counted boundary. The positive
   FUN_004816f0 branch and the intervening race-loop
   body remain outside this slice unless positive_branch is supplied. Returns 1 for a valid controlled invocation
   and -1 for controlled-input failure. */
int32_t gpm2_race_frame_focus_ordered_tick(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                           int32_t car_count,
                                           uint8_t session_kind,
                                           const gpm2_race_frame_tick_in_t *frame_in,
                                           const gpm2_race_frame_focus_in_t *focus_in,
                                           gpm2_rng_t *rng,
                                           gpm2_race_frame_focus_out_t *out);

/* FUN_00532960 gated five-argument forwarder. The callee body at
   FUN_005329d0 remains a controlled boundary; this reconstruction preserves
   the oracle gate and exposes the exact forwarded argument order. Returns 1
   when forwarding occurs, 0 when suppressed and -1 for controlled-input
   failure. */
int32_t gpm2_race_action_forward(int32_t arg1,
                                 int32_t arg2,
                                 int32_t arg3,
                                 int32_t arg4,
                                 int32_t arg5,
                                 const gpm2_race_action_forward_in_t *in,
                                 gpm2_race_action_forward_out_t *out);


/* FUN_005329d0 controlled race action message composer. The network send
   helper FUN_00506c40 remains a counted boundary; payload construction and
   message-id ordering are reconstructed. Returns 1 for a valid controlled
   invocation and -1 for invalid controlled input. */
int32_t gpm2_race_action_message(int32_t arg1,
                                 int32_t arg2,
                                 int32_t arg3,
                                 int32_t arg4,
                                 int32_t arg5,
                                 const gpm2_race_action_message_in_t *in,
                                 gpm2_race_action_message_out_t *out);

typedef struct {
    int32_t window_state_result;
} gpm2_race_key_one_icon_cycle_in_t;

typedef struct {
    int32_t window_lookup_calls;
    int32_t icon_calls;
    int32_t icon_code;
    int32_t icon_second_arg;
    uint8_t next_cycle_index;
} gpm2_race_key_one_icon_cycle_out_t;

/* FUN_004810e0 controlled key-one icon cycle. The window-state query and
   icon-write helper remain counted boundaries; the oracle's global control
   write, code selection, byte increment and wrap are reconstructed. Returns
   1 when the icon boundary is emitted and -1 for controlled-input failure. */
int32_t gpm2_race_key_one_icon_cycle(uint8_t *cycle_index,
                                     uint32_t *control_flag,
                                     const gpm2_race_key_one_icon_cycle_in_t *in,
                                     gpm2_race_key_one_icon_cycle_out_t *out);

typedef struct {
    uint32_t network_mode;
    uint32_t network_secondary;
    const uint8_t *network_slot_bytes;
    int32_t network_slot_byte_count;
    int8_t field_67db2b;
    uint8_t session_kind;
    int32_t helper_50bb50_result;
    const uint8_t *cars;
    int32_t car_count;
} gpm2_race_player_slot_flag_in_t;

typedef struct {
    int32_t dead_index;
    int32_t helper_50bb50_calls;
    int32_t helper_50bb50_args[2];
    int32_t network_byte_result;
    int32_t checked_car_index;
    int32_t checked_car_state;
} gpm2_race_player_slot_flag_out_t;

/* FUN_005134f0 controlled player-slot status flag. FUN_0050bb50 remains an
   injected counted boundary. The oracle's network-byte, session and car-state
   lanes are reconstructed; car input is required only on the lane that reads
   state word +0x06. Returns the oracle byte/flag result or -1 for invalid
   controlled input. */
int32_t gpm2_race_player_slot_flag(int32_t player_index,
                                   int32_t slot_index,
                                   const gpm2_race_player_slot_flag_in_t *in,
                                   gpm2_race_player_slot_flag_out_t *out);

typedef struct {
    uint32_t network_mode;
    uint32_t network_secondary;
    const uint8_t *network_slot_bytes;
    int32_t network_slot_byte_count;
    int8_t field_67db2b;
    uint8_t session_kind;
    uint16_t flags_66e508;
    uint32_t field_718758_initial;
    uint32_t field_718758_before_send;
    uint32_t field_71be78;
    int32_t helper_50bb50_results[3];
    const uint8_t *cars;
    int32_t car_count;
} gpm2_race_player_message_in_t;

typedef struct {
    int32_t helper_531520_calls;
    int32_t helper_531520_arg;
    int32_t slot_flag_calls;
    int32_t slot_flag_slots[3];
    int32_t slot_flag_results[3];
    int32_t helper50bb50_calls;
    int32_t car_states[3];
    int32_t car_bytes[3];
    int32_t send_calls;
    int32_t lead;
    int32_t arg2;
    int32_t message_id;
    int32_t arg4;
    int32_t payload_size;
    int32_t payload[16];
    int32_t helper5131c0_calls;
} gpm2_race_player_message_out_t;

/* FUN_00513300 controlled player-message composer/sender. It integrates the
   wave-49 slot flag helper, preserves the 16-dword payload and network-send
   gate, and keeps FUN_00531520/FUN_00506c40 as counted boundaries. The
   byte-present FUN_005131c0 block at the end of the oracle is unreachable and
   therefore is not executed. Returns 1 for a valid controlled invocation and
   -1 for invalid controlled input. */
int32_t gpm2_race_player_message(int32_t player_index,
                                 int32_t arg2,
                                 int32_t arg3,
                                 const gpm2_race_player_message_in_t *in,
                                 gpm2_race_player_message_out_t *out);

typedef struct {
    uint8_t *queue;
    int32_t queue_capacity;
    uint8_t *count_byte;
    const uint8_t *cars;
    int32_t car_count;
    int16_t freeze_word;
    int16_t field_67d9d6;
    uint32_t network_mode;
    const gpm2_race_frame_timer_stop_in_t *timer_stop;
    const gpm2_race_player_message_notice_in_t *notice;
    const gpm2_race_player_message_in_t *message;
} gpm2_race_positive_queue_branch_in_t;

typedef struct {
    int32_t initial_count;
    int32_t branch_entered;
    int32_t timer_stop_calls;
    int32_t timer_stop_result;
    gpm2_race_frame_timer_stop_out_t timer_stop;
    int32_t network_branch;
    int32_t second_count;
    int32_t queued_car_index;
    int32_t player_index;
    int32_t duplicate_seen;
    int32_t notice_calls;
    int32_t notice_result;
    gpm2_race_player_message_notice_out_t notice;
    int32_t message_calls;
    int32_t message_result;
    gpm2_race_player_message_out_t message;
    int32_t seen_write_index;
    int32_t queue_process_calls;
    int32_t queue_process_result;
    gpm2_race_queue_first_process_out_t queue_process;
} gpm2_race_positive_queue_branch_out_t;

/* Positive-count tail branch of FUN_0048b350. The reconstruction composes
   FUN_00487760, FUN_00533bf0, FUN_00513300 and FUN_00481790 in oracle order.
   The oracle's network loop has no reachable increment edge and therefore can
   process only queue index zero. The four-byte seen array is memory-unsafe for
   out-of-range player or queue indexes in the original; the controlled
   reconstruction rejects those inputs instead. Returns 1 for a valid
   controlled invocation and -1 for invalid controlled input. */
int32_t gpm2_race_positive_queue_branch(const gpm2_race_positive_queue_branch_in_t *in,
                                        gpm2_race_positive_queue_branch_out_t *out);


typedef struct{int32_t placeholder;}gpm2_race_mode1_forward_in_t;
typedef struct{int32_t helper52c510_calls;int32_t helper52c510_args[2];}gpm2_race_mode1_forward_out_t;
int32_t gpm2_race_mode1_forward(int32_t value,const gpm2_race_mode1_forward_in_t *in,gpm2_race_mode1_forward_out_t *out);

typedef struct{const uint8_t *enabled_71b320;uint32_t value_71b324;}gpm2_race_mode_refresh_in_t;
typedef struct{int32_t loop_calls;int32_t loop_args[6];int32_t final_calls;uint32_t final_arg;}gpm2_race_mode_refresh_out_t;
int32_t gpm2_race_mode_refresh(const gpm2_race_mode_refresh_in_t *in,gpm2_race_mode_refresh_out_t *out);

#endif
