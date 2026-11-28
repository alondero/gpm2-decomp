#ifndef M5_RACE_H
#define M5_RACE_H

#include <stdint.h>
#include "m5_sim.h"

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
typedef struct {
    int16_t x;
    int16_t y;
    int16_t unused[5];
} gpm2_track_geometry_row_t;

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

#endif
