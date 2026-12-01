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
    uint32_t substitution_name_driver_offset;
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

/* FUN_004087b0 controlled driver-name lookup projection. driver_records must
   expose the oracle's 79 readable 174-byte records (indices 0 through 78,
   including the scratch record). entry_va is the exact wrapped virtual-address
   lane projected from the fixed normal-name base 0x006b1620 or special-name
   base 0x006b3940; it is evidence, not a dereferenceable host pointer. */
typedef struct {
    uint32_t driver_offset;
    int8_t encoded;
    int32_t table;
    int32_t name_index;
    int32_t stride;
    uint32_t entry_va;
} gpm2_race_driver_name_lookup_out_t;
int32_t gpm2_race_driver_name_lookup(int32_t driver_index,
                                      const uint8_t *driver_records,
                                      gpm2_race_driver_name_lookup_out_t *out);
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

typedef struct {
    uint32_t callback_5b047c;
    uint32_t field_5b04b4;
    uint32_t field_5b03ec;
    uint32_t flags_copy_5b04bc;
    uint16_t pos_x_5b0478;
    uint16_t pos_y_5b047a;
    uint32_t width_5b04b8;
    uint32_t height_5b04c4;
    uint32_t field_5b04b0;
    uint32_t field_5b08d4;
    uint32_t copy_5b03d8;
    uint32_t header_width_5b08d0;
    uint32_t header_height_5b0a84;
    uint32_t header_pointer_71b1cc;
    uint32_t frame_count_5b08dc;
    uint32_t active_5b04ac;
    uint16_t tick_5b03dc;
} gpm2_media_state_t;

/* FUN_004ed300 controlled FLI/media open helper. Decoder, palette, frame
   preparation and start helpers remain counted controlled boundaries; the
   reconstruction preserves their ordering and all observable media-state
   writes. Divisor zero is rejected because the oracle integer division is
   memory-unsafe. */
typedef struct {
    const char *path;
    int32_t type_arg;
    int32_t divisor;
    int32_t width;
    int32_t height;
    int32_t flags;
    uint32_t callback;
    gpm2_media_state_t *state;
    uint32_t backbuffer_6dacd0;
    int32_t open_result;
    int32_t decoder_result;
    int32_t palette_result;
    int32_t start_result;
    uint32_t source_5b0480;
    uint16_t header_width;
    uint16_t header_height;
    uint16_t header_frame_count;
} gpm2_media_play_open_in_t;
typedef struct {
    int32_t reset_calls;
    int32_t reset_args[2];
    int32_t open_calls;
    int32_t decoder_calls;
    int32_t palette_calls;
    int32_t wing_color_table_calls;
    uint32_t wing_color_table_args[4];
    int32_t prepare_calls;
    int32_t start_calls;
    int32_t start_result;
    int32_t special_6b_path;
} gpm2_media_play_open_out_t;
int32_t gpm2_media_play_open(const gpm2_media_play_open_in_t *in,
                              gpm2_media_play_open_out_t *out);

typedef struct {
    int32_t sleep_calls;
    int32_t sleep_milliseconds;
} gpm2_race_speech_pause_out_t;

int32_t gpm2_race_speech_pause(int32_t unused, gpm2_race_speech_pause_out_t *out);

/* FUN_004b3f80 speech path builder. In the normal lane the oracle copies the
   configured base path into a 100-byte local and then truncates it at byte
   three before appending gpm2\spchexc\; controlled backing validates memory
   instead of reproducing overwrite behaviour. */
int32_t gpm2_race_speech_path_build(int32_t alternate, const char *base_path,
                                    const char *fragment, char *path, int32_t capacity);

/* FUN_004b3280 wave fragment append. The oracle ignores param_1 and param_3;
   only the path argument is consumed. File bytes and the sound buffer are
   controlled backing for the fixed global wave memory. */
typedef struct {
    int32_t offset;
    int32_t open_result;
    const uint8_t *file_data;
    int32_t file_size;
    uint8_t *sound_buffer;
    int32_t sound_buffer_capacity;
    uint8_t fallback_size_source;
} gpm2_race_speech_wave_append_in_t;

typedef struct {
    int32_t open_calls;
    int32_t close_calls;
    int32_t header_reads;
    int32_t data_reads;
    int32_t header_bytes_read;
    int32_t data_bytes_read;
    int32_t secondary_header_offset;
    int32_t chunk_size;
    int32_t new_offset;
} gpm2_race_speech_wave_append_out_t;

int32_t gpm2_race_speech_wave_append(int32_t unused_first, const char *path,
                                    int32_t unused_third,
                                    const gpm2_race_speech_wave_append_in_t *in,
                                    gpm2_race_speech_wave_append_out_t *out);

typedef struct {
    const char *path;
    int32_t open_result;
    const uint8_t *data;
    int32_t size;
} gpm2_race_speech_file_t;

typedef struct {
    int32_t alternate;
    const char *base_path;
    const char *speech;
    const gpm2_race_speech_file_t *files;
    int32_t file_count;
    uint8_t *sound_buffer;
    int32_t sound_buffer_capacity;
    uint8_t *mix_buffer;
    int32_t mix_buffer_capacity;
} gpm2_race_speech_wave_build_in_t;

typedef struct {
    int32_t path_build_calls;
    int32_t initial_open_calls;
    int32_t initial_close_calls;
    int32_t append_calls;
    int32_t token_count;
    int32_t initial_chunk_size;
    int32_t accumulated_size;
    int32_t mix_iterations;
    int32_t fade_append_result;
    int32_t fallback_size_source;
    uint32_t duration;
    char first_path[160];
    char last_path[160];
} gpm2_race_speech_wave_build_out_t;

int32_t gpm2_race_speech_wave_build(int32_t first_arg, int32_t third_arg,
                                    const gpm2_race_speech_wave_build_in_t *in,
                                    gpm2_race_speech_wave_build_out_t *out);

/* FUN_004b2e70 restart speech sound. Windows timer, media close and
   sndPlaySoundA are exposed as controlled events rather than executed. */
typedef struct {
    uint32_t speech_flags;
    int32_t current_restart_sound;
    int32_t last_music_index;
    uint32_t window;
    int32_t sound_level;
    const gpm2_race_speech_wave_build_in_t *wave_build;
    const gpm2_media_close_in_t *media_close;
} gpm2_race_restart_speech_sound_in_t;

typedef struct {
    int32_t early_return;
    int32_t wave_build_calls;
    int32_t wave_build_result;
    gpm2_race_speech_wave_build_out_t wave_build;
    int32_t copied_speech;
    int32_t speech_state_zero_writes;
    int32_t network_active;
    int32_t timer_calls;
    uint32_t timer_window;
    uint32_t timer_id;
    uint32_t timer_milliseconds;
    int32_t media_close_calls;
    gpm2_media_close_out_t media_close;
    int32_t sound_level;
    int32_t sndplay_calls;
    uint32_t sndplay_flags;
    int32_t restart_sound_write;
    int32_t restart_sound;
    int32_t last_music_index;
    gpm2_race_speech_pause_out_t pause;
} gpm2_race_restart_speech_sound_out_t;

int32_t gpm2_race_restart_speech_sound(int32_t first_arg, int32_t second_arg,
                                       const gpm2_race_restart_speech_sound_in_t *in,
                                       gpm2_race_restart_speech_sound_out_t *out);

typedef struct {
    int32_t network_active;
    int32_t speech_trigger;
    int32_t network_mode;
    uint8_t speech_mode;
    int32_t send_enabled;
    int32_t send_busy;
    uint32_t speech_flags;
    int32_t cycles[9];
    int32_t random_count;
    int32_t random_values[8];
    char speech[1024];
    const gpm2_race_restart_speech_sound_in_t *restart_sound;
    const void *network_send;
} gpm2_race_commentary_dispatch_in_t;

typedef struct {
    int32_t entered;
    int32_t dispatch_completed;
    int32_t tail_entered;
    int32_t cycles[9];
    int32_t random_calls;
    uint8_t truncation_flag;
    char speech[1024];
    int32_t network_send_calls;
    int32_t network_first_arg;
    int32_t network_second_arg;
    int32_t network_message_id;
    int32_t network_fourth_arg;
    int32_t network_payload_size;
    int32_t network_payload[7];
    int32_t network_reconstructed;
    int32_t network_result;
    int32_t network_remote_send_calls;
    int32_t network_remote_packet_size;
    int32_t restart_sound_zero_writes;
    int32_t restart_sound_calls;
    int32_t restart_sound_first_arg;
    int32_t restart_sound_second_arg;
    int32_t restart_reconstructed;
    int32_t restart_result;
    gpm2_race_restart_speech_sound_out_t restart;
    gpm2_race_speech_pause_out_t pause;
} gpm2_race_commentary_dispatch_out_t;

int32_t gpm2_race_commentary_dispatch(int32_t type, uint32_t flags, int32_t arg3,
                                      int32_t arg4, int32_t arg5, int32_t arg6,
                                      int32_t arg7,
                                      const gpm2_race_commentary_dispatch_in_t *in,
                                      gpm2_race_commentary_dispatch_out_t *);


typedef struct {
    int32_t restart_sound;
    int32_t last_music_index;
    int32_t window;
} gpm2_race_speech_status_in_t;

typedef struct {
    int32_t window;
    char text[200];
} gpm2_race_speech_status_out_t;

int32_t gpm2_race_speech_status_window_text(const gpm2_race_speech_status_in_t *in, gpm2_race_speech_status_out_t *out);

/* Speech number fragment helpers used by commentary dispatch. append is
   oracle-significant only in its low byte: zero replaces the speech buffer,
   nonzero appends. The controlled functions return 1 for valid memory and -1
   for invalid or insufficient controlled backing. */
int32_t gpm2_race_speech_fragment_d(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_and(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_t(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_plain(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_ftwoc(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_ftens(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_fcheq(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_false(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_stall(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_pass(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_weat(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_form(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_intro(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_ord(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_th(int32_t value, int32_t append, char *speech, int32_t capacity, uint8_t *over_sixteen_flag);
int32_t gpm2_race_speech_fragment_pos(int32_t value, int32_t append, char *speech, int32_t capacity, uint8_t *over_sixteen_flag);
int32_t gpm2_race_speech_fragment_g(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_ceuro(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_lap(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_fpits(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_pit(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_ftyre(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_reti(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_early(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_midd(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_endd(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_send(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_rend(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_qual(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_seas(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_race(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_fover(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_time(int32_t value, int32_t append, int32_t part, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_fspin(int32_t value, int32_t append, char *speech, int32_t capacity);
int32_t gpm2_race_speech_fragment_fblow(int32_t value, int32_t append, char *speech, int32_t capacity);

/* FUN_00517340 controlled race command processor. The command queue, team,
   car, driver and media memories are controlled because the oracle freely
   indexes fixed global memory. Commands outside 1..10 leave the oracle FLI
   path uninitialized and are rejected here as undefined controlled input. */
typedef struct {
    const int32_t *queue_count;
    const uint8_t *command_queue;
    int32_t command_queue_capacity;
    uint32_t *index_647488;
    uint8_t *command_6510d0;
    const uint8_t *cars;
    int32_t car_count;
    const uint8_t *team_records;
    int32_t team_count;
    const uint8_t *driver_records;
    const uint8_t *normal_names;
    const uint8_t *special_names;
    char *current_media;
    int32_t current_media_capacity;
    const gpm2_media_play_open_in_t *media_open;
    const char *message_formats[7];
    uint32_t resource_instance_6f7348;
    uint8_t *color_6dd4f8;
    const gpm2_ui_palette_rect_fill_in_t *palette_fill;
    const gpm2_ui_centered_text_draw_in_t *centered_text;
    uint32_t backbuffer_6dacd0;
    uint32_t wing_target_6f7380;
    const gpm2_race_commentary_dispatch_in_t *commentary_dispatch;
} gpm2_race_command_processor_in_t;
typedef struct {
    int32_t count_calls;
    int32_t scan_iterations;
    int32_t duplicate_skips;
    uint8_t command;
    int32_t param1;
    int32_t param2;
    int32_t team1;
    int32_t team2;
    char fli_path[200];
    int32_t fli_letters[2];
    int32_t media_duplicate;
    int32_t media_open_result;
    gpm2_media_play_open_out_t media_open;
    int32_t loadstring_calls;
    int32_t resource_id;
    int32_t driver_lookup_calls;
    int32_t driver_ids[2];
    int32_t driver_name_indexes[2];
    int32_t driver_tables[2];
    char message[300];
    int32_t color_write;
    int32_t palette_result;
    gpm2_ui_palette_rect_fill_out_t palette_fill;
    int32_t text_result;
    gpm2_ui_centered_text_draw_out_t centered_text;
    int32_t blit_calls;
    uint32_t blit_args[8];
    int32_t commentary_calls;
    int32_t commentary_args[7];
    int32_t commentary_reconstructed;
    int32_t commentary_result;
    gpm2_race_commentary_dispatch_out_t commentary;
    int32_t queue_increment;
} gpm2_race_command_processor_out_t;
int32_t gpm2_race_command_processor(const gpm2_race_command_processor_in_t *in,
                                     gpm2_race_command_processor_out_t *out);

typedef struct{uint8_t *busy_71be94;uint32_t *gate_57b2ee;uint8_t *command_6510d0;uint32_t *dword_5caf60;}gpm2_race_command_cleanup_in_t;
typedef struct{int32_t entered;int32_t delay_calls;int32_t prep_calls[5];int32_t command14_calls[2];int32_t command_range_calls[8];int32_t tail_calls[3];int32_t dword_writes;}gpm2_race_command_cleanup_out_t;
int32_t gpm2_race_command_cleanup(const gpm2_race_command_cleanup_in_t *in,gpm2_race_command_cleanup_out_t *out);


/* FUN_005181a0 controlled media-completion callback. In network mode it only
   enters when record-base dword +0x20 (0x0058abe0) equals the race-screen
   callback VA 0x00481250 and dword 0x0071be78 is zero. The oracle is void;
   the reconstruction returns 1 for valid controlled input and -1 for invalid
   controlled input. */
typedef struct {
    uint32_t network_57b2ee;
    uint32_t callback_58abe0;
    uint32_t field_71be78;
    uint8_t *command_6510d0;
    int32_t command_processor_result;
    const gpm2_race_command_processor_in_t *command_processor;
    const gpm2_race_command_cleanup_in_t *command_cleanup;
} gpm2_race_command_media_callback_in_t;
typedef struct {
    int32_t entered;
    int32_t command_processor_calls;
    int32_t command_processor_result;
    int32_t command_processor_reconstructed;
    gpm2_race_command_processor_out_t command_processor;
    int32_t command_write;
    gpm2_race_command_cleanup_out_t cleanup;
} gpm2_race_command_media_callback_out_t;
int32_t gpm2_race_command_media_callback(const gpm2_race_command_media_callback_in_t *in,
                                          gpm2_race_command_media_callback_out_t *out);


/* FUN_00517fd0 controlled weather-status panel draw. It counts the leading
   FUN_004f50e0(0) focus boundary even when command byte 0x006510d0 is not
   0x14. The draw body reconstructs the 5-by-5 current/target weather
   transition table and uses resource base 0x26b6. */
typedef struct {
    uint8_t command_6510d0;
    int8_t current_weather_645fca;
    int8_t target_weather_66d3b6;
    uint8_t *color_6dd4f8;
    const gpm2_ui_window_region_update_in_t *region_update;
    const gpm2_ui_line_draw_in_t *line_draw;
    const gpm2_ui_text_render_in_t *text_render;
    uint32_t resource_instance_6f7348;
    const char *weather_labels[4];
} gpm2_race_weather_status_draw_in_t;
typedef struct {
    int32_t entered;
    int32_t focus_helper_calls;
    int32_t focus_helper_arg;
    char weather_file[32];
    int32_t sprintf_arg;
    int32_t region_update_result;
    gpm2_ui_window_region_update_out_t region_update;
    int32_t strip_result;
    gpm2_ui_line_strip_out_t strip;
    int32_t border_result;
    gpm2_ui_border_draw_out_t border;
    int32_t color_writes;
    int32_t weather_table_value;
    int32_t resource_id;
    int32_t loadstring_calls;
    uint32_t loadstring_instance;
    char weather_label[256];
    int32_t text_result;
    gpm2_ui_text_render_out_t text_render;
} gpm2_race_weather_status_draw_out_t;
int32_t gpm2_race_weather_status_draw(const gpm2_race_weather_status_draw_in_t *in,
                                       gpm2_race_weather_status_draw_out_t *out);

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
    const gpm2_race_command_processor_in_t *command_processor;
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
    int32_t command_processor_reconstructed;
    gpm2_race_command_processor_out_t command_processor;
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

typedef struct{const uint8_t *enabled_71b320;uint32_t value_71b324;const uint8_t *ui_records;int32_t ui_record_count;int8_t mode_6e8ef0;uint32_t field_695f00;}gpm2_race_mode_refresh_in_t;
typedef struct{int32_t loop_calls;int32_t loop_args[6];int32_t show_results[6];uint32_t show_handles[6];int32_t final_calls;uint32_t final_arg;}gpm2_race_mode_refresh_out_t;
int32_t gpm2_race_mode_refresh(const gpm2_race_mode_refresh_in_t *in,gpm2_race_mode_refresh_out_t *out);


/* FUN_005080d0 network player-slot reset. The oracle writes fixed slots
   0x0055dbe4 through 0x0055dbfc to -1; the controlled reconstruction writes
   the supplied seven-slot mirror instead. The oracle is void; this wrapper
   returns 1 for valid controlled input and -1 for invalid controlled input. */
typedef struct{uint32_t *slots_55dbe4;int32_t slot_count;}gpm2_network_player_slots_reset_in_t;
typedef struct{int32_t writes;}gpm2_network_player_slots_reset_out_t;
int32_t gpm2_network_player_slots_reset(const gpm2_network_player_slots_reset_in_t *in,gpm2_network_player_slots_reset_out_t *out);


/* Wave-132 network callback/diagnostic helpers. FUN_00506700 installs the
   three callback-related dwords in oracle order: callback slot 0x0057b2f6,
   first slot 0x0057b2f2, then third slot 0x0057b2fa. FUN_00506730,
   FUN_00506750 and FUN_00506770 update those slots individually.
   FUN_00509b10 is the oracle's compiled-out diagnostic logging boundary: its
   body intentionally performs no work. Oracle bodies are void; controlled
   wrappers return 1 for valid backing and -1 for invalid backing. */
typedef struct{uint32_t *first_57b2f2;uint32_t *callback_57b2f6;uint32_t *third_57b2fa;}gpm2_network_callback_state_in_t;
typedef struct{int32_t write_order[3];}gpm2_network_callback_table_install_out_t;
typedef struct{int32_t write_lane;}gpm2_network_callback_set_out_t;
typedef struct{const char *message;}gpm2_network_diagnostic_log_in_t;
typedef struct{int32_t calls;}gpm2_network_diagnostic_log_out_t;
int32_t gpm2_network_callback_table_install(uint32_t first,uint32_t callback,uint32_t third,const gpm2_network_callback_state_in_t *in,gpm2_network_callback_table_install_out_t *out);
int32_t gpm2_network_callback_first_set(uint32_t value,const gpm2_network_callback_state_in_t *in,gpm2_network_callback_set_out_t *out);
int32_t gpm2_network_callback_set(uint32_t value,const gpm2_network_callback_state_in_t *in,gpm2_network_callback_set_out_t *out);
int32_t gpm2_network_callback_third_set(uint32_t value,const gpm2_network_callback_state_in_t *in,gpm2_network_callback_set_out_t *out);
int32_t gpm2_network_diagnostic_log(const gpm2_network_diagnostic_log_in_t *in,gpm2_network_diagnostic_log_out_t *out);


/* FUN_00538510 controlled DirectPlay send retry boundary. The oracle starts
   with HRESULT 0x80004005, increments it once when payload byte zero is 3,
   and attempts the interface vtable +0x68 call at most ten times while the
   result is negative. Each failed attempt invokes compiled-out diagnostic
   FUN_00509b10 and then Sleep(200). Controlled backing supplies the object
   token and scripted HRESULTs instead of entering DirectPlay or sleeping. */
typedef struct{uint32_t dplay_71eaa4;int32_t send_results[10];int32_t send_result_count;}gpm2_network_directplay_send_in_t;
typedef struct{int32_t status_initial;int32_t send_calls;uint32_t send_args[10][6];int32_t sleep_calls;int32_t sleep_milliseconds[10];int32_t diagnostic_calls;int32_t attempts_remaining;}gpm2_network_directplay_send_out_t;
int32_t gpm2_network_directplay_send(uint32_t arg1,uint32_t arg2,uint32_t arg3,const uint8_t *payload,uint32_t arg5,const gpm2_network_directplay_send_in_t *in,gpm2_network_directplay_send_out_t *out);


/* FUN_00508460 network dialog-end boundary. If dword 0x0056c6a0 is nonzero
   the oracle invokes EndDialog(dialog,0); otherwise it does nothing. */
typedef struct{uint32_t *dialog_56c6a0;}gpm2_network_dialog_end_in_t;
typedef struct{int32_t enddialog_calls;uint32_t dialog;int32_t result_arg;}gpm2_network_dialog_end_out_t;
int32_t gpm2_network_dialog_end(const gpm2_network_dialog_end_in_t *in,gpm2_network_dialog_end_out_t *out);


/* FUN_00504bb0 network slot global-memory release. Slot records use the
   oracle stride of 50 bytes from 0x0055d430. When the active dword is
   nonzero, the oracle calls GlobalFree on the handle at slot offset +0x1c,
   clears the active dword and returns one; inactive slots return zero. */
typedef struct{uint8_t *table_55d430;int32_t table_capacity;}gpm2_network_slot_global_free_in_t;
typedef struct{int32_t globalfree_calls;uint32_t globalfree_handle;}gpm2_network_slot_global_free_out_t;
int32_t gpm2_network_slot_global_free(int32_t slot,const gpm2_network_slot_global_free_in_t *in,gpm2_network_slot_global_free_out_t *out);


/* FUN_00503930 network window-position helper. The oracle obtains client
   rectangles for both windows, adjusts the child right/bottom values with
   system metrics 8, 4 and 7, replaces the first rectangle with the desktop
   client rectangle, then invokes SetWindowPos(window,0,width_delta/2,
   height_delta/3,0,0,1). The first window rectangle result is overwritten
   and therefore dead apart from the oracle ordering of the calls. */
typedef struct{int32_t left;int32_t top;int32_t right;int32_t bottom;}gpm2_rect32_t;
typedef struct{gpm2_rect32_t parent_rect;gpm2_rect32_t child_rect;int32_t metric8;int32_t metric4;int32_t metric7;gpm2_rect32_t desktop_rect;}gpm2_network_window_position_in_t;
typedef struct{int32_t getclientrect_calls;uint32_t getclientrect_windows[2];int32_t metric_calls[3];int32_t desktop_calls;int32_t setwindowpos_calls;uint32_t setwindowpos_window;int32_t x;int32_t y;int32_t cx;int32_t cy;int32_t flags;}gpm2_network_window_position_out_t;
int32_t gpm2_network_window_position(uint32_t window,uint32_t parent,const gpm2_network_window_position_in_t *in,gpm2_network_window_position_out_t *out);


/* FUN_005072d0 controlled network self-message path. The type is the
   unaligned dword at header +2 and the sender is the unaligned dword at
   header +0xa. Controlled backing records window, callback and recursive
   network-send boundaries instead of performing operating-system or network
   side effects. */
typedef struct{
 uint32_t window_57b2d6;uint32_t dialog_window_57b2d2;uint32_t own_player_57b2e6;
 uint32_t beep_enabled_71b958;uint32_t top_enabled_71b95c;uint32_t position_enabled_71b960;uint32_t main_window_6e932c;
 uint32_t sendmessage_result;uint32_t callback_local[6];uint32_t callback_first_57b2f2;uint32_t callback_57b2f6;uint32_t callback_third_57b2fa;uint32_t custom_55dbb0;
 uint8_t *slots_55d430;int32_t slot_capacity;uint32_t *dialog_56c6a0;
 uint32_t *value_55d540;uint32_t *limit_55d548;uint32_t *count_55d54c;uint32_t queue_callback_55d5b0;uint8_t *queue_55d530;int32_t queue_capacity;
 gpm2_network_window_position_in_t position;
}gpm2_network_self_message_in_t;
typedef struct{
 int32_t case_type;int32_t sendmessage_calls;uint32_t sendmessage_messages[2];uint32_t sendmessage_wparams[2];
 int32_t messagebeep_calls;int32_t bringwindowtop_calls;int32_t position_calls;gpm2_network_window_position_out_t position;
 int32_t callback_events;int32_t callback_slots[4];int32_t networksend_calls;int32_t networksend_types[4];uint32_t networksend_targets[4];uint32_t networksend_var1[4];uint32_t networksend_var2[4];int32_t networksend_var1_is_local[4];
 int32_t slot_free_calls;gpm2_network_slot_global_free_out_t slot_free;int32_t dialog_end_calls;gpm2_network_dialog_end_out_t dialog_end;
 int32_t queue_copy_calls;int32_t queue_callback_calls;
}gpm2_network_self_message_out_t;
int32_t gpm2_network_self_message(const uint8_t *header,uint8_t *payload,const gpm2_network_self_message_in_t *in,gpm2_network_self_message_out_t *out);


/* FUN_00506c40 controlled variadic network send. The oracle header contains
   one intentionally unspecified byte and four intentionally unspecified tail
   bytes; controlled backing supplies those bytes explicitly. Type 9 also
   leaves payload pointer/size unspecified in the oracle, so controlled backing
   supplies a bounded type-nine payload lane. Recursive self delivery invokes
   reconstructed FUN_005072d0 and remote delivery invokes reconstructed
   FUN_00538510. */
typedef struct{
 uint32_t suppress_71b944;uint32_t mode_57b2ee;uint32_t interface_57b2ca;uint32_t interface_child_present;uint32_t flood_count_57b294;
 uint32_t player_count_57b2ea;uint32_t own_player_57b2e6;uint32_t *reentry_71b9e0;uint32_t *send_state_55dc00;
 uint8_t header_byte1;uint8_t header_tail[4];uint8_t *payload;int32_t payload_capacity;uint32_t var1;uint32_t var2;uint32_t type9_payload_size;
 int32_t payload_is_queue_55d530;uint32_t *limit_55d548;uint8_t *queue_55d530;int32_t queue_capacity;uint8_t *type3copy_56c6b0;int32_t type3copy_capacity;
 uint32_t player_ids[16];int32_t player_id_count;gpm2_network_directplay_send_in_t directplay;const gpm2_network_self_message_in_t *self;
 uint32_t callback_57b2f6;uint32_t unlock_handle;
}gpm2_network_send_in_t;
typedef struct{
 gpm2_network_player_slots_reset_out_t slot_reset;int32_t interface_flush_calls;int32_t recipient_start;int32_t recipient_end;
 uint8_t header[18];int32_t payload_size;int32_t self_calls;gpm2_network_self_message_out_t self;
 int32_t remote_send_calls;int32_t remote_recipients[16];int32_t remote_packet_sizes[16];int32_t direct_statuses[16];gpm2_network_directplay_send_out_t directplay;
 int32_t success_callback_events;int32_t failure_diagnostic_calls;int32_t unlock_calls;uint32_t unlock_handle;
}gpm2_network_send_out_t;
int32_t gpm2_network_send(uint32_t type,uint32_t priority,int32_t target,uint32_t flags,const gpm2_network_send_in_t *in,gpm2_network_send_out_t *out);


/* FUN_00508130 network interface status read. The oracle performs the
   custom child-interface vtable +0x5c boundary with argument two in EDX and
   argument three pushed, ignores that call's EAX result, reads child dword
   +0x18, and negates it when child dword +0x0c is negative. */
typedef struct{uint32_t interface_57b2ca;int32_t child_method_result;int32_t child_status;}gpm2_network_interface_status_read_in_t;
typedef struct{int32_t method_calls;uint32_t method_arg2;uint32_t method_arg3;int32_t method_vtable_offset;}gpm2_network_interface_status_read_out_t;
int32_t gpm2_network_interface_status_read(uint32_t arg2,uint32_t arg3,const gpm2_network_interface_status_read_in_t *in,gpm2_network_interface_status_read_out_t *out);


/* FUN_00507f10 network status forward. The oracle stores callback argument
   four at 0x0055dbb0, copies six dwords from argument three after it,
   moves flag bit zero into the network-send priority lane, force-sets flag
   bit two, and invokes FUN_00506c40 type 5 with the 28-byte storage block. */
typedef struct{uint8_t *storage_55dbb0;int32_t storage_capacity;const gpm2_network_send_in_t *network_send;}gpm2_network_status_forward_in_t;
typedef struct{int32_t network_send_calls;int32_t network_reconstructed;int32_t priority;uint32_t target;uint32_t flags;gpm2_network_send_out_t network;}gpm2_network_status_forward_out_t;
int32_t gpm2_network_status_forward(uint32_t target,uint32_t flags,const uint8_t *source,uint32_t callback,const gpm2_network_status_forward_in_t *in,gpm2_network_status_forward_out_t *out);


/* FUN_00508030 network session reset. The player-table probe uses the
   oracle's stride-34 lane at player index times 34 from 0x00589f00. */
typedef struct{uint32_t own_player_57b2e6;const uint8_t *players_589f00;int32_t players_capacity;}gpm2_network_session_reset_in_t;
typedef struct{uint32_t value_57b3c8;uint32_t value_55dbcc;uint32_t value_57b3cc;uint32_t value_57b294;uint8_t byte_55dbd0;uint8_t byte_71b940;uint8_t byte_54e7fa;}gpm2_network_session_reset_out_t;
int32_t gpm2_network_session_reset(const gpm2_network_session_reset_in_t *in,gpm2_network_session_reset_out_t *out);


/* FUN_00507e90 network session close. Unknown neighboring helpers are
   exposed as controlled ordered boundary events while the oracle's exact
   gating, callback argument conversion, and window-close ordering are
   reconstructed. */
typedef struct{uint32_t dialog_55d5c4;uint32_t close_state_55d5c8;uint32_t callback_55d69c;uint32_t extra_state_55d5d0;}gpm2_network_session_close_in_t;
typedef struct{int32_t destroy_window_calls;uint32_t destroyed_dialog;uint32_t dialog_after;int32_t helper_50a6f0_calls;int32_t helper_509e50_calls;uint32_t helper_509e50_arg;int32_t callback_calls;uint32_t callback_arg;int32_t helper_50ab30_calls;}gpm2_network_session_close_out_t;
int32_t gpm2_network_session_close(const gpm2_network_session_close_in_t *in,gpm2_network_session_close_out_t *out);


/* FUN_0050a6f0 network worker close. The leading comparison is a compiled
   no-op; the worker function pointer is then cleared unconditionally. */
typedef struct{uint32_t worker_fn_71b948;uint32_t thread_71b94c;int32_t close_result;}gpm2_network_worker_close_in_t;
typedef struct{uint32_t worker_after;int32_t close_calls;uint32_t close_first_arg;uint32_t close_second_arg;uint32_t thread_after;}gpm2_network_worker_close_out_t;
int32_t gpm2_network_worker_close(const gpm2_network_worker_close_in_t *in,gpm2_network_worker_close_out_t *out);


/* FUN_00509e50 cursor override helper. All operating-system boundaries are
   controlled; the oracle truncates the loaded cursor result to its low 16
   bits for the class and cursor lanes. */
typedef struct{uint32_t window_6e932c;uint32_t window_long_result;uint32_t load_cursor_result;uint32_t set_cursor_result;}gpm2_ui_cursor_override_in_t;
typedef struct{int32_t initial_calls;uint32_t initial_arg;int32_t window_long_calls;uint32_t window_long_window;int32_t window_long_index;int32_t pre_cursor_calls;uint32_t pre_cursor_value;int32_t load_cursor_calls;uint32_t load_cursor_instance;uint32_t load_cursor_id;int32_t set_class_calls;uint32_t set_class_window;int32_t set_class_index;uint32_t set_class_value;int32_t set_cursor_calls;uint32_t set_cursor_value;int32_t final_calls;uint32_t final_arg;}gpm2_ui_cursor_override_out_t;
uint32_t gpm2_ui_cursor_override(uint32_t cursor_id,const gpm2_ui_cursor_override_in_t *in,gpm2_ui_cursor_override_out_t *out);


/* FUN_0050a740 Windows version support probe. */
typedef struct{uint32_t version_result;}gpm2_windows_version_supported_in_t;
typedef struct{int32_t get_version_calls;}gpm2_windows_version_supported_out_t;
int32_t gpm2_windows_version_supported(const gpm2_windows_version_supported_in_t *in,gpm2_windows_version_supported_out_t *out);


/* FUN_0050a790 hidden network window creation. The version-dependent
   geometry/style/string constants are exposed exactly as oracle constants;
   the actual window creation is a controlled boundary. */
typedef struct{uint32_t parent;uint32_t instance_result;uint32_t version_result;}gpm2_network_hidden_window_create_in_t;
typedef struct{int32_t version_calls;int32_t window_long_calls;uint32_t window_long_window;int32_t window_long_index;int32_t create_calls;uint32_t ex_style;uint32_t class_value;uint32_t name_value;uint32_t style;uint32_t x;uint32_t y;uint32_t width;uint32_t height;uint32_t parent;uint32_t menu;uint32_t instance;uint32_t param;}gpm2_network_hidden_window_create_out_t;
int32_t gpm2_network_hidden_window_create(uint32_t parent,const gpm2_network_hidden_window_create_in_t *in,gpm2_network_hidden_window_create_out_t *out);


/* Wave 148 compiled-out network table helpers. FUN_0050a850,
   FUN_0050a8c0, FUN_0050a960 and FUN_0050aac0 jump directly to their
   epilogues; FUN_0050a9b0 performs only the fixed result-one lane. The
   substantial table-machine instructions after those jumps are unreachable
   compiled-out remnants and are intentionally not reconstructed as live
   behavior. */
typedef struct{int32_t calls;int32_t memory_writes;}gpm2_compiled_out_noop_out_t;
int32_t gpm2_network_table_reset_compiled_out(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_network_table_add_compiled_out(uint32_t value,uint32_t player,gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_network_table_check_compiled_out(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_network_table_test_compiled_out(int32_t player,gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_network_table_pop_compiled_out(gpm2_compiled_out_noop_out_t *out);


/* Wave 149 small network state flag helpers. */
typedef struct{uint32_t flag_55dc0c;}gpm2_network_state_flag_in_t;
typedef struct{uint32_t value_54e6b8;uint32_t value_55dc0c;}gpm2_network_state_flag_out_t;
int32_t gpm2_network_table_counter_clear(gpm2_network_state_flag_out_t *out);
int32_t gpm2_network_state_flag_set(gpm2_network_state_flag_out_t *out);
int32_t gpm2_network_state_flag_clear(gpm2_network_state_flag_out_t *out);
int32_t gpm2_network_state_flag_is_clear(const gpm2_network_state_flag_in_t *in,gpm2_network_state_flag_out_t *out);
uint32_t gpm2_network_state_flag_get(const gpm2_network_state_flag_in_t *in,gpm2_network_state_flag_out_t *out);


/* FUN_0050ac70 network message worker close. Unknown neighboring helpers
   are controlled events; the cursor restore lane uses the oracle cursor id
   0x7f00 and the state-flag helper is invoked only when FUN_00507c30
   returns zero. */
typedef struct{uint32_t worker_fn_71b9f0;uint32_t thread_71b9f4;int32_t close_result;uint32_t network_mode_57b2ee;uint32_t pending_71b9f8;int32_t helper_507c30_result;}gpm2_network_message_worker_close_in_t;
typedef struct{uint32_t worker_after;uint32_t thread_after;int32_t close_calls;int32_t helper_533c90_calls;int32_t cursor_restore_calls;uint32_t cursor_restore_arg;int32_t helper_507c30_calls;int32_t flag_clear_calls;uint32_t pending_after;}gpm2_network_message_worker_close_out_t;
int32_t gpm2_network_message_worker_close(const gpm2_network_message_worker_close_in_t *in,gpm2_network_message_worker_close_out_t *out);


/* FUN_0050ad70/FUN_0050ada0 network system message sends. */
typedef struct{const uint8_t *message_6dc7e0;const gpm2_network_send_in_t *network_send;}gpm2_network_system_message_in_t;
typedef struct{int32_t network_send_calls;uint32_t type;uint32_t priority;uint32_t target;uint32_t flags;uint32_t payload_size;int32_t network_reconstructed;gpm2_network_send_out_t network;}gpm2_network_system_message_out_t;
int32_t gpm2_network_system_message_fa(const gpm2_network_system_message_in_t *in,gpm2_network_system_message_out_t *out);
int32_t gpm2_network_system_message_fb(const gpm2_network_system_message_in_t *in,gpm2_network_system_message_out_t *out);


/* FUN_0050aba0 network message worker shutdown. It invokes reconstructed
   FUN_0050ac70 and then repeats the oracle's explicit pending-state clear. */
typedef struct{gpm2_network_message_worker_close_in_t close;}gpm2_network_message_worker_shutdown_in_t;
typedef struct{int32_t close_calls;int32_t close_reconstructed;uint32_t pending_after;gpm2_network_message_worker_close_out_t close;}gpm2_network_message_worker_shutdown_out_t;
int32_t gpm2_network_message_worker_shutdown(const gpm2_network_message_worker_shutdown_in_t *in,gpm2_network_message_worker_shutdown_out_t *out);


/* FUN_0050ac20 network message worker start. */
typedef struct{uint32_t network_mode_57b2ee;uint32_t thread_create_result;gpm2_network_message_worker_close_in_t close;}gpm2_network_message_worker_start_in_t;
typedef struct{int32_t close_calls;uint32_t worker_after;int32_t thread_create_calls;uint32_t thread_args[4];uint32_t thread_after;uint32_t pending_after;gpm2_network_message_worker_close_out_t close;}gpm2_network_message_worker_start_out_t;
int32_t gpm2_network_message_worker_start(const gpm2_network_message_worker_start_in_t *in,gpm2_network_message_worker_start_out_t *out);

int32_t gpm2_network_constant_one(void);

typedef struct{uint8_t byte_57b2c8;int32_t close_calls;uint32_t closed_window;}gpm2_network_modal_out_t;
int32_t gpm2_network_modal_enable(gpm2_network_modal_out_t *out);
int32_t gpm2_network_modal_disable(gpm2_network_modal_out_t *out);
int32_t gpm2_network_modal_window_close(uint32_t window,gpm2_network_modal_out_t *out);

typedef struct{uint8_t *players_589f00;int32_t players_capacity;int32_t player_count_57b2ea;int32_t own_player_57b2e6;}gpm2_network_player_table_in_t;
typedef struct{int32_t own_after;uint8_t first_byte_after;}gpm2_network_player_table_out_t;
int32_t gpm2_network_player_add(const uint8_t *record,const gpm2_network_player_table_in_t *in,gpm2_network_player_table_out_t *out);
int32_t gpm2_network_player_remove(int32_t index,const gpm2_network_player_table_in_t *in,gpm2_network_player_table_out_t *out);

typedef struct{uint8_t *block_55d530;int32_t block_capacity;const gpm2_network_send_in_t *network_send;}gpm2_network_queue_message_in_t;
typedef struct{int32_t network_send_calls;uint32_t type;uint32_t priority;uint32_t target;uint32_t flags;uint32_t payload_size;uint32_t callback_after;int32_t network_reconstructed;gpm2_network_send_out_t network;}gpm2_network_queue_message_out_t;
int32_t gpm2_network_queue_message_send(uint32_t target,uint32_t flags,const uint8_t *source,uint32_t callback,const gpm2_network_queue_message_in_t *in,gpm2_network_queue_message_out_t *out);
int32_t gpm2_network_queue_message_send0(uint32_t target,uint32_t flags,const uint8_t *source,const gpm2_network_queue_message_in_t *in,gpm2_network_queue_message_out_t *out);

typedef struct{int8_t mode_byte_6e8ef0;uint32_t window_6f7348;gpm2_network_message_worker_close_in_t close;}gpm2_network_session_ui_close_in_t;
typedef struct{int8_t mode_during;int8_t mode_after;int32_t string_load_calls;uint32_t string_load_window;int32_t dialog_helper_calls;uint32_t dialog_helper_args[3];int32_t worker_close_calls;gpm2_network_message_worker_close_out_t worker_close;}gpm2_network_session_ui_close_out_t;
int32_t gpm2_network_session_dialog_active(uint32_t dialog);
int32_t gpm2_network_session_ui_close(const gpm2_network_session_ui_close_in_t *in,gpm2_network_session_ui_close_out_t *out);

typedef struct{uint32_t busy_71b974;uint32_t parent_57b2c0;uint32_t instance_result;uint32_t dialog_create_result;uint8_t *session_block_55d5c0;int32_t session_block_capacity;uint32_t thread_create_result;uint32_t flag_55dc0c;uint32_t own_player_57b2e6;uint8_t graphics_mode_66dc37;gpm2_network_session_close_in_t close;}gpm2_network_session_create_in_t;
typedef struct{int32_t close_calls;int32_t dialog_create_calls;uint32_t dialog_args[5];uint32_t value_55d5cc;uint32_t value_55d69c;uint32_t value_55d5c8;uint32_t value_55d5d0;int32_t flag_get_calls;int32_t flag_set_calls;int32_t cursor_calls;uint32_t cursor_arg;uint32_t worker_after;int32_t thread_create_calls;uint32_t thread_args[4];uint32_t thread_after;}gpm2_network_session_create_out_t;
int32_t gpm2_network_session_create(const char *name,uint32_t arg2,uint32_t arg3,const gpm2_network_session_create_in_t *in,gpm2_network_session_create_out_t *out);

typedef struct{int8_t mode_byte_6e8ef0;uint8_t graphics_mode_66dc37;uint32_t resolution_695f00;uint32_t resolution_58abe0;int32_t create_result;gpm2_network_session_close_in_t close;const gpm2_network_session_create_in_t *create;}gpm2_network_session_open_gate_in_t;
typedef struct{int32_t close_calls;int32_t close_reconstructed;gpm2_network_session_close_out_t close;int32_t create_calls;uint32_t create_args[3];int32_t create_reconstructed;gpm2_network_session_create_out_t create;}gpm2_network_session_open_gate_out_t;
int32_t gpm2_network_session_open_gate(const char *name,uint32_t arg2,uint32_t arg3,const gpm2_network_session_open_gate_in_t *in,gpm2_network_session_open_gate_out_t *out);


typedef struct{uint32_t network_mode_57b2ee;uint32_t first_cursor_result;}gpm2_network_mode99_wait_window_in_t;
typedef struct{int32_t first_cursor_calls;uint32_t first_cursor_arg;uint32_t busy_during;int32_t helper_537790_calls;uint32_t helper_arg;uint32_t busy_after;int32_t second_cursor_calls;uint32_t second_cursor_arg;}gpm2_network_mode99_wait_window_out_t;
int32_t gpm2_network_mode99_wait_window(uint32_t arg,const gpm2_network_mode99_wait_window_in_t *in,gpm2_network_mode99_wait_window_out_t *out);

typedef struct{uint32_t timer_55d424;uint32_t timer_create_result;gpm2_network_status_forward_in_t status;gpm2_network_session_close_in_t session_close;}gpm2_network_timer_chain_in_t;
typedef struct{int32_t kill_timer_calls;uint32_t kill_args[2];int32_t status_forward_calls;uint32_t status_target;uint32_t status_flags;uint32_t status_callback;int32_t timer_create_calls;uint32_t timer_args[4];uint32_t timer_after;int32_t close_callback_calls;int32_t session_close_calls;gpm2_network_status_forward_out_t status;gpm2_network_session_close_out_t session_close;}gpm2_network_timer_chain_out_t;
int32_t gpm2_network_timer_callback(const gpm2_network_timer_chain_in_t *in,gpm2_network_timer_chain_out_t *out);
int32_t gpm2_network_timer_event_callback(const uint8_t *event,const gpm2_network_timer_chain_in_t *in,gpm2_network_timer_chain_out_t *out);
int32_t gpm2_network_timer_close_callback(const gpm2_network_timer_chain_in_t *in,gpm2_network_timer_chain_out_t *out);

typedef struct{uint32_t instance_57b2c4;uint32_t parent_57b2c0;}gpm2_network_dialog_open_in_t;
typedef struct{uint32_t value_56c6a8;int32_t dialog_calls;uint32_t dialog_args[5];}gpm2_network_dialog_open_out_t;
int32_t gpm2_network_dialog_open(uint32_t arg,const gpm2_network_dialog_open_in_t *in,gpm2_network_dialog_open_out_t *out);

typedef struct{uint32_t main_window_6e932c;uint32_t window_long_57b2ce;uint32_t timer_create_result;uint32_t timer_56c6a4;uint32_t value_56c6a8;gpm2_network_window_position_in_t position;const gpm2_network_send_in_t *network_send;}gpm2_network_dialog_proc_in_t;
typedef struct{uint32_t dialog_after;int32_t position_calls;gpm2_network_window_position_out_t position;int32_t window_long_calls;int32_t show_calls;uint32_t show_mode;int32_t timer_create_calls;uint32_t timer_args[4];uint32_t timer_after;int32_t network_send_calls;uint32_t network_type;uint32_t network_var1;int32_t network_reconstructed;gpm2_network_send_out_t network;int32_t paint_begin_calls;int32_t paint_end_calls;int32_t end_dialog_calls;uint32_t end_dialog_args[2];int32_t kill_timer_calls;uint32_t kill_args[2];}gpm2_network_dialog_proc_out_t;
int32_t gpm2_network_dialog_proc(uint32_t window,uint32_t message,uint32_t wparam,uint32_t lparam,const gpm2_network_dialog_proc_in_t *in,gpm2_network_dialog_proc_out_t *out);

typedef struct{uint8_t state_byte_541eac;uint8_t counter_71b940;gpm2_network_mode99_wait_window_in_t wait;}gpm2_network_timeout_tick_in_t;
typedef struct{uint8_t counter_after;int32_t wait_calls;uint32_t wait_arg;gpm2_network_mode99_wait_window_out_t wait;uint32_t busy_after;uint32_t flood_after;int32_t helper_509b20_calls;}gpm2_network_timeout_tick_out_t;
int32_t gpm2_network_timeout_tick(const gpm2_network_timeout_tick_in_t *in,gpm2_network_timeout_tick_out_t *out);

typedef struct{uint32_t value_71b9ec;gpm2_network_session_close_in_t close;}gpm2_network_reset_cleanup_in_t;
typedef struct{int32_t session_close_calls;int32_t session_close_reconstructed;gpm2_network_session_close_out_t session_close;int32_t cursor_restore_calls;uint32_t cursor_restore_arg;}gpm2_network_reset_cleanup_out_t;
int32_t gpm2_network_reset_cleanup(const gpm2_network_reset_cleanup_in_t *in,gpm2_network_reset_cleanup_out_t *out);

typedef struct{uint32_t parent_57b2c0;uint32_t interface_57b2ca;uint32_t interface_child;uint32_t value_71b9a4;uint32_t dialog_create_result;uint32_t enumerate_result;uint32_t value_55dc3c;uint32_t value_55dc38;uint32_t callback_57b2f6;const gpm2_network_reset_cleanup_in_t *cleanup;}gpm2_network_reset_in_t;
typedef struct{uint8_t byte_71b990;uint8_t byte_71b98c_after;uint32_t value_71b978_after;uint8_t byte_55dbd0;uint32_t value_55dbe0;uint32_t value_55d5cc;uint32_t value_55d69c;int32_t helper_53a4e0_calls;uint32_t helper_53a4e0_arg;int32_t dialog_create_calls;uint32_t dialog_args[5];int32_t enumerate_calls;uint32_t enumerate_args[5];uint32_t enumerate_result;int32_t dialog_destroy_calls;uint32_t destroyed_dialog;int32_t helper_509f70_calls;uint8_t byte_55d414;uint32_t busy_after;int32_t callback_calls;int32_t helper_450a70_calls;uint32_t value_690a00;uint32_t value_6973c0;int32_t cleanup_reconstructed;gpm2_network_reset_cleanup_out_t cleanup;}gpm2_network_reset_out_t;
int32_t gpm2_network_reset(const gpm2_network_reset_in_t *in,gpm2_network_reset_out_t *out);


typedef struct{uint32_t network_mode_57b2ee;uint32_t own_player_57b2e6;uint32_t screenptr_695f00;gpm2_network_message_worker_start_in_t start;gpm2_network_message_worker_close_in_t close;}gpm2_network_message_worker_refresh_in_t;
typedef struct{int32_t start_calls;int32_t close_calls;int32_t start_reconstructed;int32_t close_reconstructed;gpm2_network_message_worker_start_out_t start;gpm2_network_message_worker_close_out_t close;}gpm2_network_message_worker_refresh_out_t;
int32_t gpm2_network_message_worker_refresh(const gpm2_network_message_worker_refresh_in_t *in,gpm2_network_message_worker_refresh_out_t *out);
typedef struct{int8_t mode_byte_6e8ef0;uint32_t value_6be6f0;gpm2_network_message_worker_close_in_t close;}gpm2_network_message_worker_callback_in_t;
typedef struct{int32_t close_reconstructed;gpm2_network_message_worker_close_out_t close;uint32_t pending_after;int32_t helper_533c90_calls;uint32_t helper_533c90_arg;int32_t cursor_override_calls;uint32_t cursor_override_arg;int32_t state_flag_set_calls;}gpm2_network_message_worker_callback_out_t;
int32_t gpm2_network_message_worker_callback(uint32_t arg1,uint32_t arg2,uint32_t arg3,uint32_t arg4,const gpm2_network_message_worker_callback_in_t *in,gpm2_network_message_worker_callback_out_t *out);

int32_t gpm2_network_compiled_out_noop_a(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_network_constant_byte_one(void);
int32_t gpm2_network_compiled_out_noop_b(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_network_compiled_out_noop_c(gpm2_compiled_out_noop_out_t *out);
typedef struct{uint8_t value;uint32_t write_ptr_55dba8;uint8_t *write_byte;uint8_t count_57b2fe;}gpm2_network_queue_byte_append_in_t;
typedef struct{uint32_t write_ptr_after;uint8_t count_after;}gpm2_network_queue_byte_append_out_t;
int32_t gpm2_network_queue_byte_append(uint8_t value,const gpm2_network_queue_byte_append_in_t *in,gpm2_network_queue_byte_append_out_t *out);
typedef struct{int unused;}gpm2_network_tenths_state_in_t;
typedef struct{int32_t first_after;int32_t second_after;}gpm2_network_tenths_state_out_t;
int32_t gpm2_network_tenths_state(int32_t first,int32_t second,const gpm2_network_tenths_state_in_t *in,gpm2_network_tenths_state_out_t *out);
int32_t gpm2_network_busy_gate_zero(uint32_t value_55dc00);

typedef struct{uint32_t network_mode_57b2ee;const gpm2_network_send_in_t *network_send;}gpm2_network_triple_dword_send_in_t;
typedef struct{int32_t network_send_calls;uint32_t type;uint32_t priority;uint32_t target;uint32_t flags;uint32_t payload_size;uint32_t values[3];int32_t network_reconstructed;gpm2_network_send_out_t network;}gpm2_network_triple_dword_send_out_t;
int32_t gpm2_network_triple_dword_send(uint32_t target,uint32_t first,uint32_t second,uint32_t third,const gpm2_network_triple_dword_send_in_t *in,gpm2_network_triple_dword_send_out_t *out);

typedef struct{uint32_t network_mode_57b2ee;uint8_t graphics_mode_66dc37;uint8_t source_prefix[16];uint8_t source_tail[4];gpm2_network_queue_message_in_t queue;gpm2_network_session_close_in_t close;}gpm2_network_session_worker_callback_in_t;
typedef struct{int32_t queue_send_calls;uint32_t target;uint32_t flags;uint32_t callback;int32_t queue_reconstructed;gpm2_network_queue_message_out_t queue;int32_t session_close_calls;int32_t session_close_reconstructed;gpm2_network_session_close_out_t session_close;int32_t helper_5025b0_calls;}gpm2_network_session_worker_callback_out_t;
int32_t gpm2_network_session_worker_callback(uint32_t arg1,uint32_t arg2,uint32_t arg3,uint32_t arg4,const gpm2_network_session_worker_callback_in_t *in,gpm2_network_session_worker_callback_out_t *out);

typedef struct{uint32_t desktop_window_result;uint32_t instance_6f7348;char *string_buffer;int32_t string_buffer_capacity;uint32_t cursor_result;gpm2_network_session_open_gate_in_t open;}gpm2_network_session_connect_start_in_t;
typedef struct{int32_t get_desktop_calls;uint32_t get_client_window;int32_t get_client_calls;int32_t load_string_calls;uint32_t load_instance;uint32_t load_id;uint32_t load_capacity;int32_t open_reconstructed;gpm2_network_session_open_gate_out_t open;int32_t value_71b9ec;int32_t cursor_calls;uint32_t cursor_arg;uint32_t value_55dc10;}gpm2_network_session_connect_start_out_t;
int32_t gpm2_network_session_connect_start(const gpm2_network_session_connect_start_in_t *in,gpm2_network_session_connect_start_out_t *out);
typedef struct{uint32_t network_mode_57b2ee;uint32_t desktop_window_result;uint32_t instance_6f7348;char *string_buffer;int32_t string_buffer_capacity;uint32_t cursor_result;gpm2_network_session_open_gate_in_t open;}gpm2_network_session_connect_start_gate_in_t;
typedef struct{int32_t connect_calls;gpm2_network_session_connect_start_out_t connect;int32_t get_desktop_calls;uint32_t get_client_window;int32_t load_string_calls;uint32_t load_instance;uint32_t load_id;uint32_t load_capacity;int32_t open_reconstructed;gpm2_network_session_open_gate_out_t open;int32_t value_71b9ec;int32_t cursor_calls;uint32_t cursor_arg;uint32_t value_55dc10;}gpm2_network_session_connect_start_gate_out_t;
int32_t gpm2_network_session_connect_start_gate(const gpm2_network_session_connect_start_gate_in_t *in,gpm2_network_session_connect_start_gate_out_t *out);

typedef struct{uint32_t modal_window_57b2d2;uint32_t instance_6f7348;uint32_t main_window_6e932c;gpm2_network_session_close_in_t close;}gpm2_network_shutdown_message_in_t;
typedef struct{int32_t modal_close_calls;uint32_t closed_window;uint32_t flood_after;int32_t helper_504cf0_calls;int32_t session_close_reconstructed;gpm2_network_session_close_out_t session_close;int32_t load_string_calls;uint32_t load_instance;uint32_t string_id;uint32_t load_capacity;int32_t helper_44d760_calls;uint32_t helper_window;uint32_t helper_args[4];int32_t helper_43b8a0_calls;}gpm2_network_shutdown_message_out_t;
int32_t gpm2_network_shutdown_message(int8_t reason,const gpm2_network_shutdown_message_in_t *in,gpm2_network_shutdown_message_out_t *out);

typedef struct{uint32_t network_mode_57b2ee;int32_t flood_count_57b294;uint8_t *queue_53ecd0;int32_t queue_capacity;uint32_t helper_535870_result;}gpm2_network_flood_queue_prune_in_t;
typedef struct{int32_t helper_535a00_calls;int32_t format_before_calls;int32_t before_count;int32_t diagnostic_before_calls;int32_t loop_iterations;int32_t memmove_calls;int32_t remove_calls;int32_t helper_535870_calls;int32_t flood_after;int32_t format_after_calls;int32_t after_count;int32_t diagnostic_after_calls;}gpm2_network_flood_queue_prune_out_t;
int32_t gpm2_network_flood_queue_prune(const gpm2_network_flood_queue_prune_in_t *in,gpm2_network_flood_queue_prune_out_t *out);

typedef struct{uint32_t network_mode_57b2ee;gpm2_network_flood_queue_prune_in_t prune;}gpm2_network_flood_queue_refresh_in_t;
typedef struct{int32_t helper_535a00_calls;int32_t prune_calls;int32_t prune_reconstructed;gpm2_network_flood_queue_prune_out_t prune;}gpm2_network_flood_queue_refresh_out_t;
int32_t gpm2_network_flood_queue_refresh(const gpm2_network_flood_queue_refresh_in_t *in,gpm2_network_flood_queue_refresh_out_t *out);

typedef struct{uint32_t window_57b2d6;uint32_t first_send_result;}gpm2_network_diagnostic_message_in_t;
typedef struct{int32_t send_calls;uint32_t window;uint32_t first_message;uint32_t first_wparam;uint32_t first_lparam;uint32_t second_message;uint32_t second_wparam;uint32_t second_lparam;}gpm2_network_diagnostic_message_out_t;
int32_t gpm2_network_diagnostic_message(uint32_t text,const gpm2_network_diagnostic_message_in_t *in,gpm2_network_diagnostic_message_out_t *out);
int32_t gpm2_network_diagnostic_message_mirror(uint32_t text,const gpm2_network_diagnostic_message_in_t *in,gpm2_network_diagnostic_message_out_t *out);

typedef struct{gpm2_network_queue_byte_append_in_t append;}gpm2_network_queue_bytes_append_in_t;
typedef struct{uint32_t append_calls;uint32_t write_ptr_after;uint8_t count_after;}gpm2_network_queue_bytes_append_out_t;
int32_t gpm2_network_queue_bytes_append(uint32_t count,const uint8_t *data,const gpm2_network_queue_bytes_append_in_t *in,gpm2_network_queue_bytes_append_out_t *out);

typedef struct{uint8_t helper_508490_result;gpm2_network_diagnostic_message_in_t diagnostic;}gpm2_network_baton_result_in_t;
typedef struct{int32_t helper_calls;uint8_t helper_arg;int32_t diagnostic_calls;uint32_t diagnostic_text;gpm2_network_diagnostic_message_out_t diagnostic;uint8_t byte_54e7fa_after;uint8_t byte_66d254_after;uint32_t value_57b3cc_after;}gpm2_network_baton_result_out_t;
int32_t gpm2_network_baton_result(int8_t type,const gpm2_network_baton_result_in_t *in,gpm2_network_baton_result_out_t *out);

typedef struct{int32_t value_55dbcc;int32_t value_71b998;int32_t value_71b99c;uint32_t own_player_57b2e6;int8_t mode_byte_54e7fa;int32_t value_57b3c8;int32_t value_57b3cc;gpm2_network_shutdown_message_in_t shutdown;}gpm2_network_timeout_monitor_in_t;
typedef struct{int32_t primary_after;int32_t secondary_after;int32_t shutdown_calls;int8_t shutdown_reason;int32_t shutdown_reconstructed;gpm2_network_shutdown_message_out_t shutdown;int32_t counter_57b3cc_after;int32_t keepalive_calls;uint32_t keepalive_args[2];}gpm2_network_timeout_monitor_out_t;
int32_t gpm2_network_timeout_monitor(const gpm2_network_timeout_monitor_in_t *in,gpm2_network_timeout_monitor_out_t *out);

typedef struct{gpm2_network_session_close_in_t close;}gpm2_network_zero_shutdown_in_t;
typedef struct{int32_t session_close_calls;int32_t session_close_reconstructed;gpm2_network_session_close_out_t session_close;int32_t helper_504ca0_calls;int32_t helper_43b8a0_calls;}gpm2_network_zero_shutdown_out_t;
int32_t gpm2_network_zero_shutdown(uint32_t value,const gpm2_network_zero_shutdown_in_t *in,gpm2_network_zero_shutdown_out_t *out);
typedef struct{int32_t helper_538940_calls;int32_t helper_538730_calls;uint32_t order[2];}gpm2_network_cleanup_pair_out_t;
int32_t gpm2_network_cleanup_pair(gpm2_network_cleanup_pair_out_t *out);

typedef struct{uint32_t network_mode_57b2ee;uint8_t *buffer_57b4a0;int32_t buffer_capacity;const gpm2_network_send_in_t *network_send;}gpm2_network_message_route_in_t;
typedef struct{int32_t forward_calls;uint32_t forward_args[2];int32_t network_send_calls;uint32_t type;uint32_t priority;uint32_t target;uint32_t flags;uint32_t payload_size;int32_t network_reconstructed;gpm2_network_send_out_t network;}gpm2_network_message_route_out_t;
int32_t gpm2_network_message_route(uint32_t type,const uint8_t *payload,uint32_t size,uint32_t alternate,const gpm2_network_message_route_in_t *in,gpm2_network_message_route_out_t *out);

int32_t gpm2_network_type_range_check(int32_t type);

typedef struct{uint32_t parent_57b2c0;uint32_t interface_child;uint32_t value_71b9a4;uint32_t value_71b9a0;uint32_t dialog_create_result;uint32_t enumerate_result;uint32_t value_55dc38;uint32_t callback_57b2f6;gpm2_network_player_slots_reset_in_t slot_reset;}gpm2_network_join_reset_in_t;
typedef struct{uint8_t byte_71b98c_during;uint32_t value_71b978_during;int32_t slot_reset_reconstructed;gpm2_network_player_slots_reset_out_t slot_reset;uint32_t value_55d5cc;uint32_t value_55d69c;int32_t helper_53a4e0_calls;uint32_t helper_53a4e0_arg;int32_t dialog_create_calls;uint32_t dialog_args[5];int32_t enumerate_calls;uint32_t enumerate_args[4];uint32_t enumerate_result;int32_t dialog_destroy_calls;uint32_t destroyed_dialog;uint8_t byte_71b98c_after;uint8_t byte_55d414_after;uint32_t value_71b978_after;int32_t callback_calls;uint32_t callback_payload;int32_t helper_450a70_calls;uint32_t value_690a00;uint32_t value_6973c0;}gpm2_network_join_reset_out_t;
int32_t gpm2_network_join_reset(const gpm2_network_join_reset_in_t *in,gpm2_network_join_reset_out_t *out);

typedef struct{uint32_t network_mode_57b2ee;uint8_t *alloc_block;int32_t alloc_capacity;const gpm2_network_send_in_t *network_send;}gpm2_network_packet_forward_in_t;
typedef struct{int32_t format_calls;int32_t file_create_calls;int32_t file_write_calls;uint32_t first_write_size;uint32_t second_write_size;int32_t file_close_calls;int32_t helper_5068a0_calls;int32_t alloc_calls;uint32_t alloc_size;uint32_t header_after;int32_t network_send_calls;uint32_t type;uint32_t target;uint32_t payload_size;int32_t network_reconstructed;gpm2_network_send_out_t network;int32_t free_calls;}gpm2_network_packet_forward_out_t;
int32_t gpm2_network_packet_forward(uint32_t target,uint32_t type,uint32_t header,const uint8_t *payload,uint32_t size,const gpm2_network_packet_forward_in_t *in,gpm2_network_packet_forward_out_t *out);

typedef struct{int32_t stricmp_result;uint32_t count_55dbd0;}gpm2_network_timeout_text_callback_in_t;
typedef struct{int32_t compare_calls;uint32_t count_after;int32_t forward_calls;uint32_t forward_args[2];}gpm2_network_timeout_text_callback_out_t;
int32_t gpm2_network_timeout_text_callback(const char *text,const gpm2_network_timeout_text_callback_in_t *in,gpm2_network_timeout_text_callback_out_t *out);

typedef struct{uint8_t reentry_71b988;uint8_t flag_55d414;int8_t mode_byte_54e7fa;uint32_t flood_count_57b294;uint8_t accept_result;gpm2_network_diagnostic_message_in_t diagnostic;}gpm2_network_inbound_gate_in_t;
typedef struct{int32_t diagnostic_calls;gpm2_network_diagnostic_message_out_t diagnostic;int32_t reject_calls;uint8_t reentry_after;uint8_t flag_55d414_after;int32_t accept_calls;uint8_t accept_arg;}gpm2_network_inbound_gate_out_t;
int32_t gpm2_network_inbound_gate(int8_t type,const gpm2_network_inbound_gate_in_t *in,gpm2_network_inbound_gate_out_t *out);

typedef struct{char *first_54e8d0;int32_t first_capacity;char *second_57b300;int32_t second_capacity;uint32_t value_56c744;uint32_t instance_57b2c4;uint32_t main_window_6e932c;}gpm2_network_dialog_open_once_in_t;
typedef struct{uint32_t callback_after;int32_t dialog_calls;uint32_t dialog_args[5];uint32_t value_56c744_after;}gpm2_network_dialog_open_once_out_t;
int32_t gpm2_network_dialog_open_once(const char *first,const char *second,const gpm2_network_dialog_open_once_in_t *in,gpm2_network_dialog_open_once_out_t *out);

typedef struct{int32_t helper_44c2b0_calls;}gpm2_network_helper44c2b0_forward_out_t;
int32_t gpm2_network_helper44c2b0_forward(gpm2_network_helper44c2b0_forward_out_t *out);

typedef struct{uint32_t network_mode_57b2ee;uint32_t interface_child;uint8_t *queue_541ea8;int32_t queue_capacity;uint8_t *payload_71b984;int32_t payload_capacity;uint8_t *state_57b2a0;int32_t state_capacity;uint32_t state_length_57b2a6;uint8_t *state_payload_54e8c8;int32_t state_payload_capacity;uint8_t *table_54e9b0;int32_t table_capacity;uint8_t *block_55dc20;int32_t block_capacity;uint8_t *buffer_57b4a0;int32_t buffer_capacity;uint32_t checksum_result;gpm2_network_baton_result_in_t baton;}gpm2_network_queue_command_send_in_t;
typedef struct{int32_t flush_calls;int32_t diagnostic_calls;int32_t connect_start_calls;uint8_t payload_length;uint32_t append_calls;uint32_t array_append_calls;uint8_t queue_count;int32_t checksum_calls;uint16_t checksum;int32_t baton_calls;uint8_t baton_arg;gpm2_network_baton_result_out_t baton;}gpm2_network_queue_command_send_out_t;
int32_t gpm2_network_queue_command_send(int8_t type,uint32_t param,const gpm2_network_queue_command_send_in_t *in,gpm2_network_queue_command_send_out_t *out);

typedef struct{const uint8_t *record;int32_t record_capacity;uint32_t window_71b9a8;uint32_t dc_result;int32_t client_left;int32_t client_right;int32_t text_height;uint32_t instance_6f7348;const char *format_string;int32_t previous_55dbec;}gpm2_network_progress_bar_update_in_t;
typedef struct{int32_t get_dc_calls;int32_t client_rect_calls;int32_t text_metrics_calls;int32_t rect_left;int32_t rect_width;int32_t rect_top;int32_t rect_bottom;int32_t fill_calls;int32_t stock_ids[2];int32_t progress_right;int32_t load_string_calls;uint32_t string_id;int32_t textout_calls;int32_t textout_x;int32_t textout_y;int32_t text_len;char text[200];int32_t release_dc_calls;int32_t state[7];}gpm2_network_progress_bar_update_out_t;
int32_t gpm2_network_progress_bar_update(const gpm2_network_progress_bar_update_in_t *in,gpm2_network_progress_bar_update_out_t *out);

typedef struct{const uint8_t *player_base_589f00;int32_t player_capacity;uint32_t own_player_57b2e6;const char *format_71ba68;uint32_t edit_window_57b2da;int32_t edit_line_result;const char *edit_line_text;uint32_t player_count_57b2ea;uint8_t active_mask_71b970;uint32_t cursor_flag_71b968;uint32_t restore_flag_71b964;}gpm2_network_player_status_broadcast_in_t;
typedef struct{int32_t sprintf_calls;int32_t send_message_calls;uint32_t send_message_args[4];char text[256];int32_t text_len;int32_t send_calls;int32_t send_targets[16];uint32_t send_types[16];uint32_t send_priorities[16];uint32_t send_flags[16];int32_t show_cursor_calls;int32_t cursor_restore_calls;}gpm2_network_player_status_broadcast_out_t;
int32_t gpm2_network_player_status_broadcast(const gpm2_network_player_status_broadcast_in_t *in,gpm2_network_player_status_broadcast_out_t *out);

typedef struct{const uint8_t *interface_child;int32_t child_capacity;uint8_t *packet_542310;int32_t packet_capacity;int8_t reentrancy_71b988;uint8_t poll_71b9e8;uint32_t mode_57b2ee;int8_t control_byte_71b98c;uint32_t receive_result;gpm2_network_timeout_monitor_in_t timeout;}gpm2_network_receive_poll_in_t;
typedef struct{int32_t method_calls;uint32_t method_result;uint32_t method_arg;uint32_t packet_length;int32_t helper_508950_calls;int32_t timeout_reconstructed;gpm2_network_timeout_monitor_out_t timeout;uint8_t poll_byte_after;}gpm2_network_receive_poll_out_t;
int32_t gpm2_network_receive_poll(const gpm2_network_receive_poll_in_t *in,gpm2_network_receive_poll_out_t *out);

typedef struct{const uint8_t *source;uint32_t source_len;uint8_t *allocation;int32_t allocation_capacity;uint8_t *destination;int32_t destination_capacity;int32_t source_open_result;int32_t dest_open_results[2];int32_t errno_value;int32_t errno_after_dest_open;int32_t fail_first_malloc;int32_t fail_fallback_malloc;int32_t read_error;int32_t write_error;}gpm2_network_file_copy_in_t;
typedef struct{int32_t open_calls;int32_t open_flags[4];int32_t filelength_calls;uint32_t chunk_size;int32_t malloc_calls;uint32_t malloc_sizes[2];int32_t eof_calls;int32_t read_calls;int32_t write_calls;uint32_t write_sizes[16];int32_t close_calls;int32_t free_calls;}gpm2_network_file_copy_out_t;
int32_t gpm2_network_file_copy(const char *source_path,const char *dest_path,const gpm2_network_file_copy_in_t *in,gpm2_network_file_copy_out_t *out);

typedef struct{uint32_t main_window_6e932c;int32_t *rect_541e70;int32_t client_right;int32_t client_bottom;const char *text_54e8d0;uint32_t begin_paint_result;gpm2_network_receive_poll_in_t poll;}gpm2_network_text_dialog_proc_in_t;
typedef struct{int32_t position_calls;int32_t set_window_text_calls;int32_t show_window_calls;int32_t show_command;int32_t end_dialog_calls;int32_t begin_paint_calls;int32_t client_rect_calls;int32_t draw_focus_calls;int32_t draw_text_calls;int32_t draw_text_len;uint32_t draw_text_flags;int32_t end_paint_calls;int32_t receive_poll_reconstructed;gpm2_network_receive_poll_out_t poll;}gpm2_network_text_dialog_proc_out_t;
int32_t gpm2_network_text_dialog_proc(uint32_t window,uint32_t message,uint32_t wparam,uint32_t lparam,const gpm2_network_text_dialog_proc_in_t *in,gpm2_network_text_dialog_proc_out_t *out);

typedef struct{const uint8_t *records_53ecd0;int32_t record_capacity;uint8_t *queue_541ea8;int32_t queue_capacity;int32_t flood_count_57b294;uint8_t transmit_results[16];int8_t mode_byte_54e7fa;}gpm2_network_flood_queue_resend_in_t;
typedef struct{int32_t diagnostic_calls;int32_t transmit_calls;uint8_t transmit_types[16];int32_t memmove_calls;int32_t flood_count_after;int32_t keepalive_calls;}gpm2_network_flood_queue_resend_out_t;
int32_t gpm2_network_flood_queue_resend(const gpm2_network_flood_queue_resend_in_t *in,gpm2_network_flood_queue_resend_out_t *out);

typedef struct{uint8_t *queue_541ea8;int32_t queue_capacity;uint8_t *records_53ecd0;int32_t record_capacity;uint8_t queue_count_57b2fe;int32_t flood_count_57b294;uint8_t game_state_66dc37;}gpm2_network_flood_queue_store_in_t;
typedef struct{int32_t diagnostic_calls;int32_t scan_records;int32_t copy_to_record;int32_t memcmp_calls;int32_t flood_count_after;int32_t overflow_helper_calls;int32_t ui_helper_calls;}gpm2_network_flood_queue_store_out_t;
int32_t gpm2_network_flood_queue_store(const gpm2_network_flood_queue_store_in_t *in,gpm2_network_flood_queue_store_out_t *out);

typedef struct{const uint8_t *interface_child;int32_t child_capacity;uint8_t *incoming_542310;int32_t incoming_capacity;uint8_t *queue_541eac;int32_t queue_capacity;uint8_t queue_count_57b2fe;uint8_t initial_reply;uint8_t ack_reply;uint8_t ack_type;uint8_t reentrancy_71b9e4;uint32_t callback_57b2f6;int32_t prompt_result;}gpm2_network_link_transmit_retry_in_t;
typedef struct{int32_t send_calls;int32_t ack_calls;uint8_t ack_size;int32_t sleep_calls;uint8_t sleep_pairs[8];int32_t retry_count;int32_t incorrect_reply_diagnostics;int32_t callback_calls;int32_t flood_store_calls;int32_t prompt_calls;uint8_t reentrancy_after;}gpm2_network_link_transmit_retry_out_t;
int32_t gpm2_network_link_transmit_retry(int8_t type,const gpm2_network_link_transmit_retry_in_t *in,gpm2_network_link_transmit_retry_out_t *out);

typedef struct{uint32_t main_window_6e932c;uint32_t instance_6f7348;uint32_t wait_window_55d5c4;int32_t file_open_result;uint32_t flag_55d5cc;gpm2_network_receive_poll_in_t poll;}gpm2_network_wait_dialog_proc_in_t;
typedef struct{int32_t position_calls;int32_t lparam_stored;uint32_t load_string_ids[4];int32_t load_string_calls;int32_t window_text_calls;int32_t get_dlg_item_calls;int32_t hide_item_calls;int32_t file_open_calls;int32_t file_close_calls;int32_t show_window_calls;int32_t close_reconstructed;uint32_t state_55dc00;uint32_t state_55d5c8;int32_t begin_paint_calls;int32_t draw_text_calls;uint32_t draw_text_flags;int32_t end_paint_calls;int32_t receive_poll_reconstructed;gpm2_network_receive_poll_out_t poll;}gpm2_network_wait_dialog_proc_out_t;
int32_t gpm2_network_wait_dialog_proc(uint32_t window,uint32_t message,uint32_t wparam,int32_t lparam,const gpm2_network_wait_dialog_proc_in_t *in,gpm2_network_wait_dialog_proc_out_t *out);

typedef struct{uint8_t state_66dc37;uint32_t state_copy_66d188;uint8_t *records_638ba8;int32_t record_capacity;int16_t record_count_66d26a;uint8_t flags_6b4756;uint8_t flag_67d9c6;uint32_t network_mode_57b2ee;}gpm2_network_game_state_reset_in_t;
typedef struct{int32_t worker_close_calls;int32_t helper_50b040_calls;uint16_t mode_value;int32_t ui_flag_661137;int32_t network_helper_calls;int32_t helper_51f7a0_calls;int32_t helper_487f10_calls;int32_t record_clear_calls;int32_t state1_reset;int32_t final_helper_calls;int32_t special_transition;uint8_t state_after;uint8_t flag_67d9c6;int32_t helper_5191d0_calls;}gpm2_network_game_state_reset_out_t;
int32_t gpm2_network_game_state_reset(int32_t arg,const gpm2_network_game_state_reset_in_t *in,gpm2_network_game_state_reset_out_t *out);

typedef struct{int32_t helper_calls;uint8_t flag_after;}gpm2_small_state_forwarders_out_t;
int32_t gpm2_ui_helper40b0a0_forward_a(gpm2_small_state_forwarders_out_t *out);
int32_t gpm2_ui_helper40b0a0_forward_b(gpm2_small_state_forwarders_out_t *out);
int32_t gpm2_state_flag_715084_clear(gpm2_small_state_forwarders_out_t *out);

int32_t gpm2_noop_407550(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_409c40(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_410f40(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4127a0(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4148b0(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_430ce0(gpm2_compiled_out_noop_out_t *out);

int32_t gpm2_noop_431870(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_43bc70(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4a1430(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4a1440(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4a1840(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4b3600(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4b3610(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4b3640(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4b3650(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4b3660(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4b3ba0(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4ccce0(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4ee6c0(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4f8620(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_4fbcb0(gpm2_compiled_out_noop_out_t *out);

int32_t gpm2_noop_536cd0(gpm2_compiled_out_noop_out_t *out);
int32_t gpm2_noop_537950(gpm2_compiled_out_noop_out_t *out);

int32_t gpm2_forward_4757b0(gpm2_small_state_forwarders_out_t *out);
int32_t gpm2_forward_4d71a0(gpm2_small_state_forwarders_out_t *out);
int32_t gpm2_forward_4e8400(gpm2_small_state_forwarders_out_t *out);
int32_t gpm2_forward_4eea60(gpm2_small_state_forwarders_out_t *out);

int32_t gpm2_forward_4ef280(gpm2_small_state_forwarders_out_t *out);
int32_t gpm2_forward_4ef350(gpm2_small_state_forwarders_out_t *out);
int32_t gpm2_forward_50c5f0(gpm2_small_state_forwarders_out_t *out);
int32_t gpm2_forward_514a40(gpm2_small_state_forwarders_out_t *out);

typedef struct{int32_t itoa_calls;int32_t itoa_value;int32_t itoa_radix;uint32_t itoa_buffer;int32_t show_calls;uint32_t show_args[2];int32_t helper407700_calls;uint32_t helper407700_args[3];int32_t helper4077d0_calls;uint32_t helper4077d0_args[3];}gpm2_ui_small_wrappers_out_t;
int32_t gpm2_ui_itoa_decimal(int32_t value,gpm2_ui_small_wrappers_out_t *out);
int32_t gpm2_ui_main_window_show3(uint32_t window,gpm2_ui_small_wrappers_out_t *out);
int32_t gpm2_ui_helper407700_one(uint32_t a,uint32_t b,gpm2_ui_small_wrappers_out_t *out);
int32_t gpm2_ui_helper407700_zero(uint32_t a,uint32_t b,gpm2_ui_small_wrappers_out_t *out);
int32_t gpm2_ui_helper4077d0_zero(uint32_t a,uint32_t b,gpm2_ui_small_wrappers_out_t *out);
int32_t gpm2_ui_helper4077d0_one(uint32_t a,uint32_t b,gpm2_ui_small_wrappers_out_t *out);

typedef struct{const uint8_t *table;int32_t table_capacity;uint32_t counter_715ca4;}gpm2_lookup_wrapper_in_t;
typedef struct{int32_t helper40fae0_calls;uint32_t helper40fae0_args[2];int32_t lookup_index;int32_t helper42a090_calls;uint32_t counter_after;int32_t helper443f50_calls;uint32_t helper443f50_arg;}gpm2_lookup_wrapper_out_t;
int32_t gpm2_ui_helper40fae0_table(uint32_t arg,gpm2_lookup_wrapper_out_t *out);
int32_t gpm2_lookup_word_71615a(uint32_t index,const gpm2_lookup_wrapper_in_t *in,gpm2_lookup_wrapper_out_t *out);
int32_t gpm2_lookup_word_7161fa(uint32_t index,const gpm2_lookup_wrapper_in_t *in,gpm2_lookup_wrapper_out_t *out);
int32_t gpm2_helper42a090_counter_increment(const gpm2_lookup_wrapper_in_t *in,gpm2_lookup_wrapper_out_t *out);
int32_t gpm2_helper443f50_one(gpm2_lookup_wrapper_out_t *out);
int32_t gpm2_helper443f50_zero(gpm2_lookup_wrapper_out_t *out);

typedef struct{int32_t calls;uint32_t show_args[2];int32_t local_value;uint32_t helper44eaf0_arg;uint32_t helper4508f0_args[2];uint32_t flags_after;uint32_t helper406e20_arg;}gpm2_more_small_wrappers_out_t;
int32_t gpm2_ui_main_window_show6(uint32_t window,gpm2_more_small_wrappers_out_t *out);
int32_t gpm2_local_constant5(gpm2_more_small_wrappers_out_t *out);
int32_t gpm2_large_stack_noop(gpm2_more_small_wrappers_out_t *out);
int32_t gpm2_helper44eaf0_forward(uint32_t arg,gpm2_more_small_wrappers_out_t *out);
int32_t gpm2_helper4508f0_type21_enable(gpm2_more_small_wrappers_out_t *out);
int32_t gpm2_helper4508f0_type21_disable(gpm2_more_small_wrappers_out_t *out);
int32_t gpm2_helper4508f0_zero_or_flag(gpm2_more_small_wrappers_out_t *out);
int32_t gpm2_helper406e20_zero(gpm2_more_small_wrappers_out_t *out);

typedef struct{uint32_t flag_638cf4;}gpm2_stateful_small_wrappers_in_t;
typedef struct{uint16_t word645d02;int32_t helper40b0a0_calls;uint8_t byte6909da;int32_t helper462e80_calls;int32_t helper475730_calls;int32_t helper476b50_calls;uint32_t helper481270_arg;int32_t helper4875c0_calls;uint32_t state69c994;int32_t helper4a3e80_calls;int32_t network_close_calls;int32_t helper4a3e30_calls;}gpm2_stateful_small_wrappers_out_t;
int32_t gpm2_word645d02_clear_helper40b0a0(gpm2_stateful_small_wrappers_out_t *out);
int32_t gpm2_byte6909da_set_helper462e80(uint8_t value,gpm2_stateful_small_wrappers_out_t *out);
int32_t gpm2_helper40b0a0_forward_475710(gpm2_stateful_small_wrappers_out_t *out);
int32_t gpm2_cleanup475730_476b50(gpm2_stateful_small_wrappers_out_t *out);
int32_t gpm2_helper481270_one(gpm2_stateful_small_wrappers_out_t *out);
int32_t gpm2_helper4875c0_if_flag(const gpm2_stateful_small_wrappers_in_t *in,gpm2_stateful_small_wrappers_out_t *out);
int32_t gpm2_state69c994_one_helper4a3e80(gpm2_stateful_small_wrappers_out_t *out);
int32_t gpm2_network_close_helper4a3e30(gpm2_stateful_small_wrappers_out_t *out);

typedef struct{uint32_t wave_handle_61b238;}gpm2_media_wrapper_in_t;
typedef struct{int32_t chdir_calls;uint32_t chdir_path;uint32_t sound_args[2];int32_t wave_close_calls;uint32_t wave_handle;int32_t helper40b0a0_calls;}gpm2_media_wrapper_out_t;
int32_t gpm2_chdir_game_data(gpm2_media_wrapper_out_t *out);
int32_t gpm2_sound_play_flags3(uint32_t sound,gpm2_media_wrapper_out_t *out);
int32_t gpm2_sound_stop_flags3(gpm2_media_wrapper_out_t *out);
int32_t gpm2_waveout_close(const gpm2_media_wrapper_in_t *in,gpm2_media_wrapper_out_t *out);
int32_t gpm2_dword4_difference(const uint8_t *a,const uint8_t *b,gpm2_media_wrapper_out_t *out);
int32_t gpm2_helper40b0a0_forward_4d7160(gpm2_media_wrapper_out_t *out);

typedef struct{const uint8_t *interface_child;int32_t child_capacity;uint8_t *packet_542310;int32_t packet_capacity;uint8_t *validation_53e890;int32_t validation_capacity;uint16_t checksum_result;int32_t serial_read_result;uint32_t own_player_57b2e6;uint32_t callback_57b2f6;}gpm2_network_packet_receive_in_t;
typedef struct{int32_t hello_calls;int32_t header_read_calls;int32_t payload_read_calls;int32_t payload_length;int32_t ack_calls;uint8_t ack_bytes[2];int32_t checksum_mismatch;int32_t short_packet;int32_t dispatch_type;int32_t callback_calls;int32_t callback_len;int32_t self_message_calls;int32_t block_copy_calls;int32_t table_copy_calls;int32_t host_keepalive_calls;int32_t secondary_timeout_flag;int32_t join_reset_calls;}gpm2_network_packet_receive_out_t;
int32_t gpm2_network_packet_receive(const gpm2_network_packet_receive_in_t *in,gpm2_network_packet_receive_out_t *out);

typedef struct{uint32_t mode_57b2ee;uint8_t channel;const uint8_t *payload;uint32_t size;int32_t reliable;uint8_t *copy_buffer_57b4a0;int32_t copy_buffer_capacity;}gpm2_network_data_send_in_t;
typedef struct{int32_t copy_size;int32_t queue_calls;int32_t queue_type;int32_t queue_size;int32_t network_send_calls;int32_t network_type;int32_t network_message_type;int32_t network_size;}gpm2_network_data_send_out_t;
int32_t gpm2_network_data_send(const gpm2_network_data_send_in_t *in,gpm2_network_data_send_out_t *out);

typedef struct{int32_t first;int32_t second;}gpm2_network_divide10_in_t;
typedef struct{int32_t value_57b3c8;int32_t value_55dbcc;}gpm2_network_divide10_out_t;
int32_t gpm2_network_divide10(const gpm2_network_divide10_in_t *in,gpm2_network_divide10_out_t *out);
typedef struct{uint32_t parent_57b2c0;uint32_t interface_ptr_57b2ca;uint32_t serial_context_71b9a4;uint32_t join_arg_71b9a0;}gpm2_network_join_complete_in_t;
typedef struct{int32_t slots_reset_calls;int32_t dialog_create_calls;int32_t dialog_template;uint32_t dialog_parent;int32_t dialog_proc;int32_t join_calls;uint32_t join_args[4];int32_t window_destroy_calls;int32_t callback_calls;int32_t helper450a70_calls;uint32_t state_690a00;uint32_t state_6973c0;uint8_t busy_byte_initial;uint8_t busy_byte_final;uint32_t stage_dword_initial;uint32_t stage_dword_final;}gpm2_network_join_complete_out_t;
int32_t gpm2_network_join_complete(const gpm2_network_join_complete_in_t *in,gpm2_network_join_complete_out_t *out);

typedef struct{uint32_t target;const char *path;const uint8_t *file_bytes;int32_t file_capacity;uint32_t file_size_54e7f6;uint32_t mode_54e7f2;uint32_t read_chunk_limit;int32_t allocation_failure;uint8_t *packet_542310;int32_t packet_capacity;}gpm2_network_file_send_in_t;
typedef struct{int32_t create_calls;int32_t handshake_type;int32_t wait_2000_calls;int32_t packet_send_calls;int32_t packet_type;int32_t packet_sizes[8];uint8_t final_marker;int32_t sleep20_calls;int32_t close_calls;int32_t free_calls;}gpm2_network_file_send_out_t;
int32_t gpm2_network_file_send(const gpm2_network_file_send_in_t *in,gpm2_network_file_send_out_t *out);

typedef struct{uint32_t first;uint32_t second;const uint8_t *table;uint32_t mode;uint8_t *copy_55d530;int32_t copy_capacity;uint8_t *zero_slots_55d564;int32_t zero_slots_capacity;}gpm2_network_table_send_in_t;
typedef struct{int32_t send_calls;int32_t send_type;uint32_t send_first;uint32_t send_second;uint32_t send_flags;int32_t send_size;uint32_t mode_55d5b0;}gpm2_network_table_send_out_t;
int32_t gpm2_network_table_send(const gpm2_network_table_send_in_t *in,gpm2_network_table_send_out_t *out);
int32_t gpm2_network_table_send_wrapper(const gpm2_network_table_send_in_t *in,gpm2_network_table_send_out_t *out);

typedef struct{uint32_t mode_57b2ee;uint32_t delay;uint32_t cursor_result;}gpm2_network_wait_cursor_in_t;
typedef struct{int32_t cursor_calls;uint32_t cursor_values[2];int32_t delay_calls;uint32_t delay;int32_t flag_set;int32_t flag_clear;}gpm2_network_wait_cursor_out_t;
int32_t gpm2_network_wait_cursor(const gpm2_network_wait_cursor_in_t *in,gpm2_network_wait_cursor_out_t *out);
typedef struct{uint32_t argument;}gpm2_network_shutdown_if_zero_in_t;
typedef struct{int32_t network_close_calls;int32_t helper504ca0_calls;int32_t helper43b8a0_calls;}gpm2_network_shutdown_if_zero_out_t;
int32_t gpm2_network_shutdown_if_zero(const gpm2_network_shutdown_if_zero_in_t *in,gpm2_network_shutdown_if_zero_out_t *out);

typedef struct{uint32_t mode_57b2ee;uint32_t own_player_57b2e6;uint16_t word_6dc7e0;const uint8_t *scan_slots;int32_t scan_capacity;uint32_t window_57b2c0;uint32_t window_6e932c;uint32_t interface_57b2ca;uint32_t value_57b2c4;uint32_t dword_57b2d2;uint32_t argument;uint8_t status_bytes[4];}gpm2_network_small_in_t;
typedef struct{uint32_t state_589fd0;uint32_t arg_589fc0;int32_t table_send_calls;uint32_t table_type;uint32_t table_flags;int32_t callback_calls;int32_t call504130;int32_t big504160_calls;int32_t big_args[3];uint32_t flag_6b3d28;int32_t network_send_calls;uint32_t network_type;int32_t network_size;int32_t helper5066c0;uint32_t state_71b944;uint32_t window_messages[3];uint32_t mode_final;int32_t helper503f90;int32_t session_leave_calls;int32_t helper505000;uint32_t free_value;uint32_t close_args[2];}gpm2_network_small_out_t;
int32_t gpm2_network_host_start(const gpm2_network_small_in_t *in,gpm2_network_small_out_t *out);
int32_t gpm2_network_host_tick(const gpm2_network_small_in_t *in,gpm2_network_small_out_t *out);
int32_t gpm2_network_host_command(const gpm2_network_small_in_t *in,gpm2_network_small_out_t *out);
int32_t gpm2_network_status_send(const gpm2_network_small_in_t *in,gpm2_network_small_out_t *out);
int32_t gpm2_network_slot_scan(const gpm2_network_small_in_t *in,gpm2_network_small_out_t *out);
int32_t gpm2_network_slot_scan_wrapper(const gpm2_network_small_in_t *in,gpm2_network_small_out_t *out);
int32_t gpm2_network_session_leave(const gpm2_network_small_in_t *in,gpm2_network_small_out_t *out);
int32_t gpm2_network_session_shutdown(const gpm2_network_small_in_t *in,gpm2_network_small_out_t *out);
int32_t gpm2_network_session_close_full(const gpm2_network_small_in_t *in,gpm2_network_small_out_t *out);
int32_t gpm2_network_worker_close_call(const gpm2_network_small_in_t *in,gpm2_network_small_out_t *out);
int32_t gpm2_network_dword57b2d2_nonzero(const gpm2_network_small_in_t *in,gpm2_network_small_out_t *out);
int32_t gpm2_network_own_player_local(const gpm2_network_small_in_t *in,gpm2_network_small_out_t *out);

typedef struct{const uint8_t *record_a;const uint8_t *record_b;const char *text;uint32_t existing_57b3d0;uint32_t parent_57b2c4;uint32_t class_57b2ce;uint32_t instance_57b2da;}gpm2_network_window_in_t;
typedef struct{uint32_t local_a10;uint32_t local_a6;uint32_t local_b0;uint32_t local_b16;int32_t copy_calls;uint32_t created_handle;int32_t create_window_calls;int32_t create_x;int32_t create_y;int32_t create_width;int32_t create_height;int32_t reposition_calls;int32_t set_text_calls;int32_t show_calls;int32_t show_command;int32_t update_calls;int32_t setpos_calls;uint32_t setpos_insert_after;int32_t getdc_calls;int32_t control_create_calls;int32_t load_string_calls;uint32_t helper539b7c_args[2];}gpm2_network_window_out_t;
int32_t gpm2_network_position_locals(const gpm2_network_window_in_t *in,gpm2_network_window_out_t *out);
int32_t gpm2_network_status_window_open(const gpm2_network_window_in_t *in,gpm2_network_window_out_t *out);
int32_t gpm2_network_main_window_create(const gpm2_network_window_in_t *in,gpm2_network_window_out_t *out);

typedef struct{uint32_t args[4];uint32_t mode_57b2ee;uint32_t own_player_57b2e6;int8_t current_67db2b;uint16_t word_66e508;uint32_t argument;uint32_t helper50bb50_result;uint32_t helper4a1f20_result;uint8_t byte_66dc37;}gpm2_network_mode_misc_in_t;
typedef struct{int32_t pre_text_calls;int32_t forward_calls;uint32_t forward_args[4];int32_t network_send_calls;uint32_t network_type;int32_t network_size;uint8_t stored_67db2b;uint16_t word_645d02;uint32_t state_69c994;uint16_t word_66d40a;uint16_t word_61b262;int32_t helper5191d0;int32_t helper480420;int32_t helper4875a0;uint32_t helper50bb50_args[2];uint32_t result_69c998;uint16_t word_67db2c;uint16_t word_638cf0;uint32_t helper4a1f20_args[2];uint16_t word_645d00;int32_t helper4f4b30;uint8_t byte_66dc37;int32_t reset50add0;int32_t register50bf00;uint32_t register_args[2];}gpm2_network_mode_misc_out_t;
int32_t gpm2_network_dialog_misc_proc(const gpm2_network_mode_misc_in_t *in,gpm2_network_mode_misc_out_t *out);
int32_t gpm2_network_mode_byte_update(const gpm2_network_mode_misc_in_t *in,gpm2_network_mode_misc_out_t *out);
int32_t gpm2_network_mode12_enter(const gpm2_network_mode_misc_in_t *in,gpm2_network_mode_misc_out_t *out);
int32_t gpm2_network_mode_two_calls(const gpm2_network_mode_misc_in_t *in,gpm2_network_mode_misc_out_t *out);
int32_t gpm2_network_mode_state_calculate(const gpm2_network_mode_misc_in_t *in,gpm2_network_mode_misc_out_t *out);
int32_t gpm2_network_mode_counter_step(const gpm2_network_mode_misc_in_t *in,gpm2_network_mode_misc_out_t *out);
int32_t gpm2_network_mode_register_callback(const gpm2_network_mode_misc_in_t *in,gpm2_network_mode_misc_out_t *out);

typedef struct{uint32_t argument;int32_t start;int32_t helper4a1f20_results[3];uint8_t table_byte;uint16_t initial_word_645d00;int32_t scan_results[3];}gpm2_network_mode_rotation_in_t;
typedef struct{int32_t helper4a1f20_calls;uint32_t candidate_args[2];uint16_t word_645d00;int32_t scan_calls;uint32_t scan_args[2];}gpm2_network_mode_rotation_out_t;
int32_t gpm2_network_mode_candidate_scan(const gpm2_network_mode_rotation_in_t *in,gpm2_network_mode_rotation_out_t *out);
int32_t gpm2_network_mode_rotation_scan(const gpm2_network_mode_rotation_in_t *in,gpm2_network_mode_rotation_out_t *out);

typedef struct{uint32_t dword_717610;uint8_t byte_66dc37;uint32_t mode_57b2ee;uint32_t own_player_57b2e6;uint32_t count_57b2ea;uint8_t calculate_results[8];uint8_t *result_bytes_646057;int32_t result_bytes_capacity;uint16_t word_6dc7e0;uint16_t word_66e508;}gpm2_network_mode_orchestrator_in_t;
typedef struct{int32_t helper4b3530;int32_t helper450010_calls;int32_t helper407920;uint32_t register_callback;int32_t helper50bca0;int32_t wait1500;int32_t helper523150;int32_t calculate_calls;int32_t last_calculate_arg;uint16_t word_638cf0;int32_t region411d80;int32_t helper42bf40;int32_t helper50bfa0;int32_t helper50cd80;uint8_t byte_715080;int32_t helper4a77e0;int32_t getdc_calls;int32_t helper51fc00;}gpm2_network_mode_orchestrator_out_t;
int32_t gpm2_network_mode_periodic_tick(const gpm2_network_mode_orchestrator_in_t *in,gpm2_network_mode_orchestrator_out_t *out);
int32_t gpm2_network_mode_recalculate_all(const gpm2_network_mode_orchestrator_in_t *in,gpm2_network_mode_orchestrator_out_t *out);
int32_t gpm2_network_mode_screen_enter(const gpm2_network_mode_orchestrator_in_t *in,gpm2_network_mode_orchestrator_out_t *out);

typedef struct{uint32_t counter_6610fc;int32_t helper450060_result;uint32_t mode_57b2ee;uint32_t own_player_57b2e6;int32_t random_raw;uint16_t word_6dc7e0;int32_t lookup441650_result;int32_t lookup441710_result;int32_t lookup4416b0_result;int32_t lookup4417d0_results[3];int16_t values441650[8];int16_t values441710[8];int16_t values4416b0[8];int8_t byte_table[8];}gpm2_network_mode_anim_in_t;
typedef struct{uint32_t counter;int32_t blit_calls;int32_t blit_x;int32_t rect_calls;int32_t helper450060;int32_t helper407920;uint32_t register_mode12;int32_t increment441650;int32_t increment441710;int32_t increment4416b0;int32_t byte_increments[3];}gpm2_network_mode_anim_out_t;
int32_t gpm2_network_mode_animation_tick(const gpm2_network_mode_anim_in_t *in,gpm2_network_mode_anim_out_t *out);
int32_t gpm2_network_mode_random_development_tick(const gpm2_network_mode_anim_in_t *in,gpm2_network_mode_anim_out_t *out);

typedef struct{uint32_t args[4];int32_t forward_result;const uint32_t *left;const uint32_t *right;uint16_t word_66e508;uint32_t count_71760c;const uint8_t *records_692f9c;int32_t records_capacity;uint32_t argument;uint32_t dword_715078;int32_t helper450060_result;uint8_t selector_byte;int32_t random_raw;}gpm2_race_small_helpers_in_t;
typedef struct{int32_t forward4ce400;int32_t ui406e20;int32_t helper5270a0;int32_t helper4875a0;int32_t helper523390;int32_t helper50abc0;int32_t odd_value;int32_t helper511b00_arg;int32_t forward513600;uint32_t forward_args[4];int32_t helper513690;uint32_t state_717610;int32_t helper514fd0;uint32_t dword_715078;uint32_t table_offset;uint8_t value1;uint8_t value2;}gpm2_race_small_helpers_out_t;
int32_t gpm2_race_command_filter_forward(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out);
int32_t gpm2_race_dword_compare(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out);
int32_t gpm2_race_cleanup_chain_extra(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out);
int32_t gpm2_race_cleanup_chain_a(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out);
int32_t gpm2_race_cleanup_chain_b(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out);
int32_t gpm2_race_odd_lane_call(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out);
int32_t gpm2_race_record64_find(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out);
int32_t gpm2_race_forward_then_helper(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out);
int32_t gpm2_race_timeout_state_check(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out);
int32_t gpm2_race_random_table_write(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out);

typedef struct{uint32_t dword_695f00;int8_t byte_6e8ef0;uint8_t byte_66dc37;uint32_t argument;uint8_t *records_646080;int32_t records_capacity;const char *text;int16_t word_645d00;uint8_t byte_a;uint8_t byte_b;uint8_t table_byte;}gpm2_race_screen_helpers_in_t;
typedef struct{int32_t row_calls;int32_t row_y[10];int32_t row_stride;int32_t fill_calls;int32_t helper482840;int32_t text_render_calls;uint32_t text_arg;int32_t rect_calls;int32_t copy_calls;uint16_t word_67dbd4;int32_t helper512530_args[2];int32_t helper512530_calls;}gpm2_race_screen_helpers_out_t;
int32_t gpm2_race_grid_rows_draw(const gpm2_race_screen_helpers_in_t *in,gpm2_race_screen_helpers_out_t *out);
int32_t gpm2_race_special_status_draw(const gpm2_race_screen_helpers_in_t *in,gpm2_race_screen_helpers_out_t *out);
int32_t gpm2_race_string_records_shift(const gpm2_race_screen_helpers_in_t *in,gpm2_race_screen_helpers_out_t *out);
int32_t gpm2_race_indexed_status_update(const gpm2_race_screen_helpers_in_t *in,gpm2_race_screen_helpers_out_t *out);

typedef struct{uint8_t slot_values[13];uint32_t arg0;uint32_t arg1;uint32_t arg2;uint32_t result50bbd0;uint32_t result4a1f20;uint8_t *records_638ba8;uint32_t dword_69c99c;uint32_t helper514530_result;}gpm2_race_control_helpers_in_t;
typedef struct{int32_t helper511670;int32_t writes;uint32_t write_offsets[13];uint8_t write_values[13];uint32_t dword_69c994;uint32_t result50bbd0;uint32_t call50bbd0_args[2];uint32_t result4a1f20;uint32_t call4a1f20_args[2];int32_t helper489940;uint32_t dword_54dfcc;uint32_t dword_54dfc4;uint32_t dword_54dfc0;uint32_t dword_54dfa4;int32_t fill_calls;int32_t rect_calls;uint32_t helper514530_arg;int32_t text_render_calls;char formatted[40];}gpm2_race_control_helpers_out_t;
int32_t gpm2_race_slot_values_assign(const gpm2_race_control_helpers_in_t *in,gpm2_race_control_helpers_out_t *out);
int32_t gpm2_race_control_state_set(const gpm2_race_control_helpers_in_t *in,gpm2_race_control_helpers_out_t *out);
int32_t gpm2_race_numeric_status_draw(const gpm2_race_control_helpers_in_t *in,gpm2_race_control_helpers_out_t *out);
int32_t gpm2_race_control_id_lookup(const gpm2_race_control_helpers_in_t *in,gpm2_race_control_helpers_out_t *out);

typedef struct{uint32_t dword_6e932c;uint32_t arg0;uint32_t arg1;uint32_t arg2;uint8_t byte_66dc37;int16_t word_66d40a;int16_t word_67d9d6;uint16_t table_word;uint32_t result4112e0;uint32_t dword_57b2ee;uint32_t dword_57b2e6;uint32_t dword_57b2ea;}gpm2_race_screen_orchestration_in_t;
typedef struct{int32_t prep_calls;uint32_t resource_ids[4];int32_t registrations;uint32_t register_args[6];int32_t helper405c90;int32_t helper406770;uint32_t final_args[2];uint8_t mode_byte;int32_t helper482840;int32_t text_variant;int32_t rect_calls;int32_t resets;int32_t control_calls;uint32_t control_args[3];int32_t helper516460;int32_t helper513690_direct;int32_t callback513690;int32_t lock_sets;int32_t item_calls;uint32_t item_ids[16];int32_t item_helper_calls;uint32_t item_helper_args[16];int32_t transition_calls;uint32_t transition_args[3];}gpm2_race_screen_orchestration_out_t;
int32_t gpm2_race_screen_open_a(const gpm2_race_screen_orchestration_in_t *in,gpm2_race_screen_orchestration_out_t *out);
int32_t gpm2_race_screen_open_b(const gpm2_race_screen_orchestration_in_t *in,gpm2_race_screen_orchestration_out_t *out);
int32_t gpm2_race_object_status_draw(const gpm2_race_screen_orchestration_in_t *in,gpm2_race_screen_orchestration_out_t *out);
int32_t gpm2_race_control_transition(const gpm2_race_screen_orchestration_in_t *in,gpm2_race_screen_orchestration_out_t *out);
int32_t gpm2_race_control_dispatch(const gpm2_race_screen_orchestration_in_t *in,gpm2_race_screen_orchestration_out_t *out);

typedef struct{uint32_t dword_6e932c;uint8_t byte_a;uint8_t byte_b;uint32_t current;int16_t word_67dbd4;uint8_t table_byte;}gpm2_race_table_helpers_in_t;
typedef struct{int32_t clears;uint16_t word_67dbd4;uint32_t helper512530_args[2];uint32_t helper512530_args2[2];uint32_t current;int32_t close_calls;int32_t prep_calls;uint32_t resource_ids[2];uint32_t register_args[6];uint32_t or_flag;int32_t placement_calls;uint32_t final_args[2];}gpm2_race_table_helpers_out_t;
int32_t gpm2_race_tables_reset(const gpm2_race_table_helpers_in_t *in,gpm2_race_table_helpers_out_t *out);
int32_t gpm2_race_table_value_previous(const gpm2_race_table_helpers_in_t *in,gpm2_race_table_helpers_out_t *out);
int32_t gpm2_race_table_value_next(const gpm2_race_table_helpers_in_t *in,gpm2_race_table_helpers_out_t *out);
int32_t gpm2_race_screen_open_c(const gpm2_race_table_helpers_in_t *in,gpm2_race_table_helpers_out_t *out);

typedef struct{uint32_t dword_66d1a8;uint32_t dword_713cf0;uint32_t dword_57b2ee;uint8_t byte_66dc37;int8_t byte_67db2b;uint8_t *records_638ba8;uint32_t arg0;uint32_t dword_6e8ed0;}gpm2_race_small_state_in_t;
typedef struct{int32_t helper4823f0;int32_t clears;int32_t calls;int32_t loads;uint32_t load_sizes[4];uint32_t load_addrs[4];uint32_t ui_args[6];uint32_t helper40bd30_args[1];uint8_t byte_715080;int32_t helper480420;int32_t helper4875a0;uint32_t dword_6dc704;uint8_t byte_67db2a;int32_t helper525ac0;}gpm2_race_small_state_out_t;
int32_t gpm2_race_auxiliary_reset(const gpm2_race_small_state_in_t *in,gpm2_race_small_state_out_t *out);
int32_t gpm2_race_shutdown_chain(const gpm2_race_small_state_in_t *in,gpm2_race_small_state_out_t *out);
int32_t gpm2_race_data_tables_load(const gpm2_race_small_state_in_t *in,gpm2_race_small_state_out_t *out);
int32_t gpm2_race_data_block_load(const gpm2_race_small_state_in_t *in,gpm2_race_small_state_out_t *out);
int32_t gpm2_race_ui_element_create(const gpm2_race_small_state_in_t *in,gpm2_race_small_state_out_t *out);
int32_t gpm2_race_helper40bd30_55(const gpm2_race_small_state_in_t *in,gpm2_race_small_state_out_t *out);
int32_t gpm2_race_tick_gate(const gpm2_race_small_state_in_t *in,gpm2_race_small_state_out_t *out);
int32_t gpm2_race_low_control_slot_scan(const gpm2_race_small_state_in_t *in,gpm2_race_small_state_out_t *out);
int32_t gpm2_race_state_initialize51df(const gpm2_race_small_state_in_t *in,gpm2_race_small_state_out_t *out);
int32_t gpm2_race_control_bytes_reset(const gpm2_race_small_state_in_t *in,gpm2_race_small_state_out_t *out);

typedef struct{uint32_t dword_717610;uint32_t arg0;uint32_t result539c30;uint8_t *record;uint32_t dword_6e932c;uint8_t byte_66dc37;uint32_t dword_57b2ee;int16_t word_645d02;uint32_t dword_57b2e6;}gpm2_race_utility_in_t;
typedef struct{int32_t cleanup_calls;int32_t clears;int32_t helper4e8650;uint32_t window_args[2];uint32_t helper_args[1];uint32_t helper4f86d0_args[1];uint32_t helper5250f0_args[1];int32_t helper4f8830;uint32_t dword_69c994;int32_t helper532820;int32_t fixed_calls;uint32_t helper533ba0_args[1];int32_t helper533b50;}gpm2_race_utility_out_t;
int32_t gpm2_race_mode_cleanup_gate(const gpm2_race_utility_in_t *in,gpm2_race_utility_out_t *out);
int32_t gpm2_race_text_position_after_space(const gpm2_race_utility_in_t *in,gpm2_race_utility_out_t *out);
int32_t gpm2_race_dword66e50c_clear(const gpm2_race_utility_in_t *in,gpm2_race_utility_out_t *out);
int32_t gpm2_race_mode_helper_gate(const gpm2_race_utility_in_t *in,gpm2_race_utility_out_t *out);
int32_t gpm2_race_record_word30c_reset(const gpm2_race_utility_in_t *in,gpm2_race_utility_out_t *out);
int32_t gpm2_race_window_show_one(const gpm2_race_utility_in_t *in,gpm2_race_utility_out_t *out);
int32_t gpm2_race_zero_helper524cf0(const gpm2_race_utility_in_t *in,gpm2_race_utility_out_t *out);
int32_t gpm2_race_one_helper524f00(const gpm2_race_utility_in_t *in,gpm2_race_utility_out_t *out);
int32_t gpm2_race_wrapped_helper5250f0(const gpm2_race_utility_in_t *in,gpm2_race_utility_out_t *out);
int32_t gpm2_race_state10_enter(const gpm2_race_utility_in_t *in,gpm2_race_utility_out_t *out);
int32_t gpm2_race_session_close_gate(const gpm2_race_utility_in_t *in,gpm2_race_utility_out_t *out);
int32_t gpm2_race_session_open_gate(const gpm2_race_utility_in_t *in,gpm2_race_utility_out_t *out);

typedef struct{int8_t byte_66d3b6;uint32_t dword_717610;int16_t word_67d9d6;int32_t arg0;uint32_t arg1;uint32_t args[4];uint32_t timer_result;uint32_t dword_57b2e6;uint32_t dword_54e128;uint32_t dword_57b2ee;}gpm2_race_forwarding_in_t;
typedef struct{int32_t clears;int32_t helper533b50;int32_t helper519760;int32_t helper52bcb0;uint32_t resource_ids[2];uint32_t session_args[2];int32_t tail_calls;uint32_t record_index;uint32_t send_args[6];uint32_t forward_type;uint32_t draw_args[4];uint32_t forward6_args[6];uint32_t dword_54dfa8;int32_t kill_timer;uint32_t timer_args[4];uint32_t dword_54e128;uint32_t kill_args[2];uint32_t dword_589fa4;uint32_t dword_717610;int32_t helper519670;uint32_t payload[2];}gpm2_race_forwarding_out_t;
int32_t gpm2_race_dword66d3a8_clear(const gpm2_race_forwarding_in_t *in,gpm2_race_forwarding_out_t *out);
int32_t gpm2_race_doubled_byte_plus51(const gpm2_race_forwarding_in_t *in,gpm2_race_forwarding_out_t *out);
int32_t gpm2_race_mode_tick_forward(const gpm2_race_forwarding_in_t *in,gpm2_race_forwarding_out_t *out);
int32_t gpm2_race_signed_div300_plus150(const gpm2_race_forwarding_in_t *in,gpm2_race_forwarding_out_t *out);
int32_t gpm2_race_network_setup_chain(const gpm2_race_forwarding_in_t *in,gpm2_race_forwarding_out_t *out);
int32_t gpm2_race_record_type30_send(const gpm2_race_forwarding_in_t *in,gpm2_race_forwarding_out_t *out);
int32_t gpm2_race_draw_and_forward(const gpm2_race_forwarding_in_t *in,gpm2_race_forwarding_out_t *out);
int32_t gpm2_race_forward6_zero(const gpm2_race_forwarding_in_t *in,gpm2_race_forwarding_out_t *out);
int32_t gpm2_race_timer_start(const gpm2_race_forwarding_in_t *in,gpm2_race_forwarding_out_t *out);
int32_t gpm2_race_timer_stop(const gpm2_race_forwarding_in_t *in,gpm2_race_forwarding_out_t *out);
int32_t gpm2_race_timer_callback(const gpm2_race_forwarding_in_t *in,gpm2_race_forwarding_out_t *out);
int32_t gpm2_race_network_type29_send(const gpm2_race_forwarding_in_t *in,gpm2_race_forwarding_out_t *out);

typedef struct{uint32_t dword_57b2ee;uint32_t arg0;uint32_t arg1;uint32_t arg2;uint32_t dword_5424ec;uint32_t dword_54b97c;uint8_t byte_54cc30;uint32_t result539c00;uint32_t *out_cell;uint32_t dword_54cca4;uint32_t dword_71c8e4;uint32_t dword_54cb58;uint32_t dword_71c808;uint32_t kill_result;}gpm2_media_utility_in_t;
typedef struct{uint32_t payload[2];uint32_t send_args[6];uint32_t helper5352d0_args[4];int32_t close_calls;uint32_t dword_54cc2c;uint32_t install_args[5];int32_t count_delta;uint32_t free_arg;uint32_t write_args[8];uint32_t dword_71c7f8;uint32_t format_arg;uint8_t byte_71c800;uint32_t dword_71c804;uint32_t kill_args[2];uint32_t dword_71c808;}gpm2_media_utility_out_t;
int32_t gpm2_network_type29_arg_send(const gpm2_media_utility_in_t *in,gpm2_media_utility_out_t *out);
int32_t gpm2_network_type29_nine_send(const gpm2_media_utility_in_t *in,gpm2_media_utility_out_t *out);
int32_t gpm2_media_stream_close(const gpm2_media_utility_in_t *in,gpm2_media_utility_out_t *out);
int32_t gpm2_media_stream_callback_install(const gpm2_media_utility_in_t *in,gpm2_media_utility_out_t *out);
int32_t gpm2_media_allocate_cell(const gpm2_media_utility_in_t *in,gpm2_media_utility_out_t *out);
int32_t gpm2_media_free_cell(const gpm2_media_utility_in_t *in,gpm2_media_utility_out_t *out);
int32_t gpm2_media_stream_write_gate(const gpm2_media_utility_in_t *in,gpm2_media_utility_out_t *out);
int32_t gpm2_media_stream_event_callback(const gpm2_media_utility_in_t *in,gpm2_media_utility_out_t *out);
int32_t gpm2_media_timer_cleanup(const gpm2_media_utility_in_t *in,gpm2_media_utility_out_t *out);

typedef struct{uint32_t args[4];uint8_t byte_71c800;uint32_t dword_71c8dc;uint32_t dword_5498e4;uint32_t dword_54cca4;int8_t statuses[4];uint32_t values[4];uint32_t compare_results[4];uint32_t arg0;}gpm2_stream_scan_in_t;
typedef struct{uint32_t forward_args[3];uint32_t tail_args[3];uint32_t dword_5498b8;}gpm2_stream_scan_out_t;
int32_t gpm2_stream_write_forward(const gpm2_stream_scan_in_t *in,gpm2_stream_scan_out_t *out);
int32_t gpm2_stream_free_slot_scan(const gpm2_stream_scan_in_t *in,gpm2_stream_scan_out_t *out);
int32_t gpm2_stream_value_slot_scan(const gpm2_stream_scan_in_t *in,gpm2_stream_scan_out_t *out);
int32_t gpm2_stream_name_slot_scan(const gpm2_stream_scan_in_t *in,gpm2_stream_scan_out_t *out);
int32_t gpm2_stream_value_slot_forward(const gpm2_stream_scan_in_t *in,gpm2_stream_scan_out_t *out);
int32_t gpm2_stream_flag_callback(const gpm2_stream_scan_in_t *in,gpm2_stream_scan_out_t *out);

typedef struct{uint32_t object;int32_t method_result;uint32_t args[5];uint32_t caps_field8;uint32_t arg0;uint32_t dword_57b2c0;}gpm2_directplay_wrapper_in_t;
typedef struct{int32_t method_calls;uint32_t method_offsets[2];uint32_t method_args[5];int32_t helper538a00;uint32_t timer_args[4];int32_t diagnostic_calls;}gpm2_directplay_wrapper_out_t;
int32_t gpm2_dplay_method10(const gpm2_directplay_wrapper_in_t *in,gpm2_directplay_wrapper_out_t *out);
int32_t gpm2_dplay_method24(const gpm2_directplay_wrapper_in_t *in,gpm2_directplay_wrapper_out_t *out);
int32_t gpm2_dplay_method30(const gpm2_directplay_wrapper_in_t *in,gpm2_directplay_wrapper_out_t *out);
int32_t gpm2_dplay_method50(const gpm2_directplay_wrapper_in_t *in,gpm2_directplay_wrapper_out_t *out);
int32_t gpm2_dplay_caps_field8(const gpm2_directplay_wrapper_in_t *in,gpm2_directplay_wrapper_out_t *out);
int32_t gpm2_dplay_available(const gpm2_directplay_wrapper_in_t *in,gpm2_directplay_wrapper_out_t *out);
int32_t gpm2_dplay_method64(const gpm2_directplay_wrapper_in_t *in,gpm2_directplay_wrapper_out_t *out);
int32_t gpm2_dplay_method74(const gpm2_directplay_wrapper_in_t *in,gpm2_directplay_wrapper_out_t *out);
int32_t gpm2_dplay_close_and_probe(const gpm2_directplay_wrapper_in_t *in,gpm2_directplay_wrapper_out_t *out);
int32_t gpm2_dplay_timer_reset(const gpm2_directplay_wrapper_in_t *in,gpm2_directplay_wrapper_out_t *out);

typedef struct{uint32_t dword_57b2c0;uint32_t dword_71eaa8;uint32_t dword_6be6fc;uint32_t timer_result;uint8_t byte_57b2ea;}gpm2_network_small2_in_t;
typedef struct{int32_t idle_calls;int32_t infinite_loop;uint32_t kill_args[2];int32_t object_close;int32_t diagnostics;uint32_t install_args[5];}gpm2_network_small2_out_t;
int32_t gpm2_network_idle_loop(const gpm2_network_small2_in_t *in,gpm2_network_small2_out_t *out);
int32_t gpm2_network_timer_object_close(const gpm2_network_small2_in_t *in,gpm2_network_small2_out_t *out);
int32_t gpm2_network_callback_install(const gpm2_network_small2_in_t *in,gpm2_network_small2_out_t *out);
int32_t gpm2_network_player_count_read(const gpm2_network_small2_in_t *in,gpm2_network_small2_out_t *out);

uint32_t gpm2_import_thunk_target(uint32_t va);
int32_t gpm2_import_thunk_count(void);

typedef struct{uint32_t ecx;int32_t result;}gpm2_runtime_small_in_t;typedef struct{uint32_t dword_71ed88;uint32_t call_args[2];}gpm2_runtime_small_out_t;
int32_t gpm2_runtime_heap_constants(const gpm2_runtime_small_in_t*,gpm2_runtime_small_out_t*);int32_t gpm2_runtime_naked_ret(const gpm2_runtime_small_in_t*,gpm2_runtime_small_out_t*);int32_t gpm2_runtime_ecx_store(const gpm2_runtime_small_in_t*,gpm2_runtime_small_out_t*);int32_t gpm2_runtime_jump53daf0(const gpm2_runtime_small_in_t*,gpm2_runtime_small_out_t*);int32_t gpm2_runtime_method68_mask(const gpm2_runtime_small_in_t*,gpm2_runtime_small_out_t*);int32_t gpm2_runtime_alloc_forward(const gpm2_runtime_small_in_t*,gpm2_runtime_small_out_t*);int32_t gpm2_runtime_free_forward(const gpm2_runtime_small_in_t*,gpm2_runtime_small_out_t*);int32_t gpm2_runtime_method50_normalize(const gpm2_runtime_small_in_t*,gpm2_runtime_small_out_t*);

uint32_t gpm2_runtime_crc32c_step(uint32_t ecx,uint32_t edx,const uint32_t *table);
uint32_t gpm2_runtime_forward53da50(uint32_t edx,uint32_t arg,uint32_t *out0,uint32_t *out1);
int32_t gpm2_empty_jump40f750(void);
int32_t gpm2_empty_jump428040(void);
int32_t gpm2_empty_helper_wave245(void);
int32_t gpm2_zero_return447e90(void);int32_t gpm2_helper40bd30_arg(int32_t);int32_t gpm2_zero_helper406e20(void);int32_t gpm2_word5b7960_read(int16_t);
uint32_t gpm2_kill_timer1f(uint32_t);int32_t gpm2_call_chain4ef290(void);int32_t gpm2_call4eec70_entry(void);
int32_t gpm2_forward4f51e0(int32_t);int32_t gpm2_flag717608_set(void);int32_t gpm2_zero537ac0(void);

typedef struct {
 int32_t dword_6dc714;
 int32_t dword_53e000;
 int32_t dword_6dd4f4;
 int32_t dword_715088;
 int32_t byte_6e8ef0;
 int32_t result4ac150;
 int32_t window;
 uint32_t args[8];
 const char *text;
} gpm2_ui_small_in_t;
typedef struct {
 int32_t clear_count;
 int32_t helper4ac150_args[2];
 int32_t format_calls;
 int32_t message_args[4];
 int32_t copy_calls;
 int32_t cat_arg;
 int32_t load_args[3];
 int32_t convert_args[3];
 int32_t convert_variant;
 int32_t render_args[4];
 int32_t text_chars;
 int32_t render_calls;
 int32_t y_values[64];
 int32_t fill_count;
 int32_t fill_byte;
 int32_t final_ptr;
 int32_t old_mode;
 int32_t active_mode;
 int32_t restored_mode;
 int32_t helper_arg;
 int32_t forward_count;
 int32_t forward_args[5];
 int32_t stored_value;
 int32_t store_slot;
} gpm2_ui_small_out_t;
int32_t gpm2_ui_data_dir_commit(const gpm2_ui_small_in_t *,gpm2_ui_small_out_t *);
int32_t gpm2_ui_constant_one4015f0(const gpm2_ui_small_in_t *,gpm2_ui_small_out_t *);
int32_t gpm2_ui_message_box_format(const gpm2_ui_small_in_t *,gpm2_ui_small_out_t *);
int32_t gpm2_ui_path_load_join(const gpm2_ui_small_in_t *,gpm2_ui_small_out_t *);
int32_t gpm2_ui_render_signed_number(const gpm2_ui_small_in_t *,gpm2_ui_small_out_t *);
int32_t gpm2_ui_render_unsigned_number(const gpm2_ui_small_in_t *,gpm2_ui_small_out_t *);
int32_t gpm2_ui_render_vertical_text(const gpm2_ui_small_in_t *,gpm2_ui_small_out_t *);
int32_t gpm2_ui_fill_47b80(const gpm2_ui_small_in_t *,gpm2_ui_small_out_t *);
int32_t gpm2_ui_mode11_scoped_call(const gpm2_ui_small_in_t *,gpm2_ui_small_out_t *);
int32_t gpm2_ui_forward_and_store(const gpm2_ui_small_in_t *,gpm2_ui_small_out_t *);


typedef struct {int32_t dword_6be744;int32_t dword_6e8eec;int32_t dword_6e9330;int32_t dword_6f734c;int32_t dword_715078;int32_t dword_715090;int32_t dword_715088;int32_t dword_6e932c;int32_t byte_6e8ef0;int32_t word_6adb1c;int32_t imported_key;uint32_t args[8];} gpm2_ui_control_in_t;
typedef struct {int32_t copy_slot;int32_t copy_source;int32_t update_args[2];int32_t update_count;int32_t stored_byte;int32_t render_args[4];int32_t indirect_calls;int32_t final_715090;int32_t final_715078;int32_t forward_args[5];int32_t table_value;int32_t table_slot;int32_t flags_or;int32_t frame_args[4];int32_t key_import_calls;int32_t final_word;int32_t reset_count;int32_t message_args[4];int32_t stored_value;int32_t store_index;int32_t kill_timer_args[2];int32_t helper980_calls;int32_t helpera840_calls;int32_t helper920_calls;int32_t indirect_e4_calls;int32_t indirect_e0_calls;} gpm2_ui_control_out_t;
int32_t gpm2_ui_copy_slot_and_update(const gpm2_ui_control_in_t *,gpm2_ui_control_out_t *);int32_t gpm2_ui_render_offset_text(const gpm2_ui_control_in_t *,gpm2_ui_control_out_t *);int32_t gpm2_ui_update_finish(const gpm2_ui_control_in_t *,gpm2_ui_control_out_t *);int32_t gpm2_ui_forward_type9(const gpm2_ui_control_in_t *,gpm2_ui_control_out_t *);int32_t gpm2_ui_forward_type10(const gpm2_ui_control_in_t *,gpm2_ui_control_out_t *);int32_t gpm2_ui_draw_frame407470(const gpm2_ui_control_in_t *,gpm2_ui_control_out_t *);int32_t gpm2_ui_key_match(const gpm2_ui_control_in_t *,gpm2_ui_control_out_t *);int32_t gpm2_ui_counter50_tick(const gpm2_ui_control_in_t *,gpm2_ui_control_out_t *);int32_t gpm2_ui_message_and_store(const gpm2_ui_control_in_t *,gpm2_ui_control_out_t *);int32_t gpm2_ui_timer_close_mode(const gpm2_ui_control_in_t *,gpm2_ui_control_out_t *);


typedef struct {int32_t dword_6e932c;int32_t dword_71506c;int32_t dword_71b1cc;int32_t import_result;int32_t table715068[4];uint32_t args[8];uint32_t handles[14];} gpm2_ui_timer_in_t;
typedef struct {int32_t stored_a;int32_t stored_b;int32_t quotient;int32_t index;int32_t update_args[4];int32_t update_count;int32_t global_a;int32_t global_b;int32_t message_args[4];int32_t final_status;int32_t cleared_index;int32_t kill_timer_args[2];int32_t helper_calls;int32_t helper_arg;int32_t table_index;int32_t table_value;int32_t helper5_args[5];int32_t close_count;int32_t closed[14];int32_t forward5_args[5];} gpm2_ui_timer_out_t;
int32_t gpm2_ui_timer_install(const gpm2_ui_timer_in_t *,gpm2_ui_timer_out_t *);int32_t gpm2_ui_timer_install_fixed(const gpm2_ui_timer_in_t *,gpm2_ui_timer_out_t *);int32_t gpm2_ui_timer_update(const gpm2_ui_timer_in_t *,gpm2_ui_timer_out_t *,int32_t);int32_t gpm2_ui_timer_stop80(const gpm2_ui_timer_in_t *,gpm2_ui_timer_out_t *);int32_t gpm2_ui_timer_refresh(const gpm2_ui_timer_in_t *,gpm2_ui_timer_out_t *);int32_t gpm2_ui_timer_close0(const gpm2_ui_timer_in_t *,gpm2_ui_timer_out_t *);int32_t gpm2_ui_timer_close1(const gpm2_ui_timer_in_t *,gpm2_ui_timer_out_t *);int32_t gpm2_ui_table_helper407c70(const gpm2_ui_timer_in_t *,gpm2_ui_timer_out_t *);int32_t gpm2_ui_close_handles14(const gpm2_ui_timer_in_t *,gpm2_ui_timer_out_t *);int32_t gpm2_ui_region_forward408280(const gpm2_ui_timer_in_t *,gpm2_ui_timer_out_t *);


typedef struct {int32_t dword_6e932c;int32_t byte_6dd4f8;int32_t byte_7153fc;int32_t word_6dc7e0;int32_t dword_715078;uint32_t args[8];int16_t rect[4];} gpm2_ui_misc_in_t;
typedef struct {int32_t globals[4];int32_t helper_args[8];int32_t helper_calls;int32_t message_args[4];int32_t region_args[5];int16_t rect[4];int32_t redraw_count;int32_t clear_count;int32_t loop_calls;int32_t first_loop_arg;int32_t last_loop_arg;int32_t mode_start;int32_t mode_end;int32_t fixed_args[4];int32_t table_index;} gpm2_ui_misc_out_t;
int32_t gpm2_ui_store3_and_mode_helper(const gpm2_ui_misc_in_t *,gpm2_ui_misc_out_t *);int32_t gpm2_ui_system_parameters40a750(const gpm2_ui_misc_in_t *,gpm2_ui_misc_out_t *);int32_t gpm2_ui_region_store40ada0(const gpm2_ui_misc_in_t *,gpm2_ui_misc_out_t *);int32_t gpm2_ui_region_redraw40adf0(const gpm2_ui_misc_in_t *,gpm2_ui_misc_out_t *);int32_t gpm2_ui_helper1_40b2f0(const gpm2_ui_misc_in_t *,gpm2_ui_misc_out_t *);int32_t gpm2_ui_pending_clear40bd00(const gpm2_ui_misc_in_t *,gpm2_ui_misc_out_t *);int32_t gpm2_ui_display_refresh40d630(const gpm2_ui_misc_in_t *,gpm2_ui_misc_out_t *);int32_t gpm2_ui_current_text40d760(const gpm2_ui_misc_in_t *,gpm2_ui_misc_out_t *);int32_t gpm2_ui_reset_records40d7b0(const gpm2_ui_misc_in_t *,gpm2_ui_misc_out_t *);int32_t gpm2_ui_mode11_loop40ee70(const gpm2_ui_misc_in_t *,gpm2_ui_misc_out_t *);

#endif
