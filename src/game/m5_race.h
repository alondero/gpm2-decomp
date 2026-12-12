#ifndef M5_RACE_H
#define M5_RACE_H

#include <stdint.h>
#include "m5_sim.h"
#include "m5_track.h"
#include "m5_ui.h"

/* Resource-string callback standing at the same boundary as the oracle's
   Win32 LoadStringA call in FUN_0052e910. The destination capacity is the
   oracle's 255-byte request; implementations return the copied length. */
typedef int32_t (*gpm2_resource_string_hook52e910)(uint32_t resource_id,
                                                   char *destination,
                                                   uint32_t capacity,
                                                   void *user);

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
    const int8_t *notification_bytes;
    int32_t player_gap_active;
    int16_t player_grid_pos;
    int16_t track_length;
} gpm2_race_mode4_pace_in_t;

typedef struct {
    int16_t initial_pace;
    int16_t final_pace;
    int16_t lookahead;
    int16_t ahead_index;
    int32_t blocked;
} gpm2_race_mode4_pace_out_t;

/* FUN_00494890 mode-four head: computes the formation-lap pace from grid
   order, then zeros it when the applicable car ahead is close. The oracle
   writes the final value to car+0x530 before returning it. */
int32_t gpm2_race_car_pace_mode4_head494890(
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
    int32_t car_index,
    const gpm2_race_mode4_pace_in_t *in,
    gpm2_race_mode4_pace_out_t *out);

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
    int16_t hour;
    int16_t minute;
    int16_t second;
    int16_t millisecond;
    int16_t lap;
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
void gpm2_timing_record_build(gpm2_timing_record_t *record, const uint8_t *car,
                              int32_t car_index, int32_t hour, int32_t minute,
                              int32_t second, int32_t millisecond, int32_t lap);
int32_t gpm2_timing_table_append(gpm2_timing_table_t *table, const gpm2_timing_record_t *record);
int32_t gpm2_timing_time_less(const gpm2_timing_record_t *first, const gpm2_timing_record_t *second);
int32_t gpm2_timing_table_insert(gpm2_timing_table_t *table, const gpm2_timing_record_t *record,
                                 int32_t mode);

typedef struct {
    int16_t initial_count;
    int16_t final_count;
    int32_t over_limit_count;
    int32_t elimination_count;
    int32_t eliminated_rows[3];
    int32_t eliminated_cars[3];
} gpm2_qualifying_cutoff_out_t;

/* FUN_004aae80: apply the 107 percent qualifying cutoff. The oracle keeps
   the rows in place, clears the active flag on the selected trailing rows,
   decrements the visible row count once per elimination and adds 0x14 to
   each eliminated car's participation byte at stride-0x606 offset 0x514. */
void gpm2_qualifying_cutoff_process4aae80(gpm2_timing_table_t *table,
                                          uint8_t *cars,
                                          uint32_t cars_capacity,
                                          gpm2_qualifying_cutoff_out_t *out);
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
    const int16_t *pitbox_positions;
    uint8_t *team_busy;
    uint8_t *team_busy_bytes;
    const uint8_t *team_control_bytes;
    uint8_t *incident_byte;
    int32_t lateral_delta;
    uint8_t player_controlled;
    int32_t car_index;
    const struct gpm2_race_ai_service_in_t *ai_service;
    const struct gpm2_race_player_arrival_in_t *player_arrival;
} gpm2_race_pit_arrival_in_t;

typedef struct {
    int32_t lap_events;
    int32_t accepted_service;
    int32_t positioned;
    int32_t ai_service_applied;
    int32_t player_branch_applied;
    int32_t player_queue_appends;
    int32_t player_queued_car_index;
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
    uint8_t *team_control;
    const gpm2_race_pitlane_row_t *rows;
    int32_t row_count;
    int32_t pitlane_len;
    int32_t car_index;
    uint8_t *queue_count_byte;
    uint8_t *queue;
    int32_t queue_capacity;
} gpm2_race_player_arrival_in_t;

typedef struct {
    int32_t damage_skipped;
    int32_t interactive_wait;
    int32_t noninteractive_service;
    int32_t queue_count_reads;
    int32_t queue_append_calls;
    int32_t queue_append_result;
    int32_t queued_car_index;
} gpm2_race_player_arrival_out_t;

/* Player-team branch after pitbox arrival. Damage 3 skips service. When
   network primary is active, network secondary is inactive and the car-index
   queue is nonempty, the car backs up one pit-lane tick, copies the current
   lane row into +0x508/+0x50a and x/y, clears the crew-busy byte, returns to
   state 0x84 and clears +0x64. Otherwise FUN_004816c0 appends the car index
   to the queue and +0x64 becomes 150. */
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
    const uint8_t *car_prevent_bytes;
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
    uint8_t *incident_bytes;
    uint8_t *team_records;
    uint8_t *driver_records;
    int32_t driver_record_count;
    const uint8_t *player_team_control_bytes;
    int32_t driver_byte_0x12;
    int32_t car_check_result;
    int32_t car_index;
    uint8_t session_mode;
    uint8_t player_team;
    uint16_t network_flags;
    int32_t crash_effect_gate;
    uint8_t *replacement_table;
    const uint8_t *component_stock_table;
    const uint8_t *driver_value_lookup;
    uint8_t driver_value_adjustment;
    const int16_t *driver_value_selector_table;
    int16_t driver_value_selector;
    const uint8_t *driver_value_adjustment_table;
    uint8_t substitution_team_flag;
    uint32_t *substitution_ui_queue;
    uint8_t *substitution_ui_count;
    uint32_t *substitution_event_queue;
    int32_t *substitution_event_count;
    int16_t *replacement_counter_word;
    uint8_t *replacement_counter_table;
    const uint8_t *cars_flat;
    const uint8_t *normal_driver_names;
    const uint8_t *special_driver_names;
    const char *format_resource_2305;
    const char *format_resource_2306;
    const char *format_resource_2307;
    const char *format_resource_240c;
    const uint8_t *team_car_numbers;
    uint8_t *radio_reason_codes;
    uint8_t *radio_prefix_sent;
    int16_t radio_fia_word;
    const char *format_resource_242d;
    const char *format_resource_230e;
    const char *format_resource_2318;
    uint8_t *radio_log;
    int16_t *radio_position_word;
    const char *radio_reason_text;
    gpm2_resource_string_hook52e910 radio_resource_string_hook;
    void *radio_resource_string_user;
    uint32_t radio_fia_display_context;
    const char *radio_fia_resource_2404;
    int32_t radio_fia_network_state_57b2ee;
    int32_t radio_fia_network_state_57b2e6;
    uint16_t radio_fia_network_flags;
    uint32_t network_primary_state_57b2ee;
    uint8_t *radio_fia_packet;
    uint32_t radio_fia_packet_capacity;
    uint8_t *radio_fia_display_payload;
    uint32_t radio_fia_display_payload_capacity;
    uint32_t *radio_fia_popup_handle_715000;
    const uint32_t *radio_fia_popup_window_proc_6973d4;
    uint8_t *radio_fia_draw_state_67db2a;
    uint8_t radio_fia_draw_state_67db2b;
    char *driver_message_buffer;
    uint32_t driver_message_buffer_size;
} gpm2_race_state8c_in_t;

typedef struct {
    int32_t counter_before;
    int32_t counter_after;
    int32_t timeout;
    int32_t incident_events;
    int32_t team_record_writes;
    int32_t crash_effect_copy_events;
    int32_t crash_effect_copy_x;
    int32_t crash_effect_copy_y;
    int32_t crash_effect_copy_width;
    int32_t crash_effect_copy_height;
    int32_t crash_effect_rect_events;
    int32_t crash_effect_rect_x;
    int32_t crash_effect_rect_y;
    int32_t crash_effect_rect_width;
    int32_t crash_effect_rect_height;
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
    int32_t message_resource_id;
    int32_t message_format_events;
    int32_t message_bytes;
    int32_t message_name_table;
    int32_t message_name_index;
    int32_t message_name_stride;
    int32_t message_name_offset;
    int32_t ordering_message_kind;
    int32_t radio_dispatch_events;
    int32_t radio_car_number;
    int32_t radio_prefix_events;
    int32_t radio_reason_resource_id;
    int32_t radio_fia_popup_events;
    int32_t radio_fia_network_send_events;
    int32_t radio_fia_local_display_events;
    int32_t radio_fia_existing_popup_close_events;
    int32_t radio_fia_packet_length;
    int32_t radio_message_format_events;
    int32_t radio_message_bytes;
    int32_t radio_log_append_events;
    int32_t radio_redraw_row;
    int32_t severe_ui_queue_events;
    int32_t severe_ordering_events;
    int32_t severe_queue17_events;
    int32_t replacement_missing_ordering_events;
    int32_t replacement_missing_queue19_events;
    int32_t replacement_no_spare_format_events;
    int32_t replacement_no_spare_ordering_events;
    int32_t replacement_no_spare_queue10_events;
    int32_t replacement_no_spare_retirements;
    int32_t component_damage_random_rolls;
    int32_t component_damage_count;
    int32_t component_damage_first_component;
    int32_t component_damage_fetch_events;
    int32_t component_damage_cost;
    int32_t component_damage_stock_before;
    int32_t component_damage_stock_after;
    int32_t component_damage_repair_events;
    int32_t component_damage_insufficient_events;
    int32_t component_damage_zeroed_conditions;
    int32_t component_damage_format_events;
    int32_t component_damage_ordering_events;
    int32_t component_damage_queue1a_events;
    int32_t component_damage_participation_writes;
    int32_t component_damage_network_update_events;
    int32_t component_damage_network_message_send_events;
    int32_t unrecovered_tail;
} gpm2_race_state8c_out_t;

typedef struct {
    int32_t selected_seat;
    int32_t scanned_seats;
} gpm2_race_replacement_scan_out_t;

typedef struct {
    int32_t table;
    int32_t index;
    int32_t stride;
    int32_t offset;
    int32_t driver_record_offset;
    const uint8_t *name;
} gpm2_race_driver_name_t;

#define GPM2_RACE_RADIO_LOG_SLOT_SIZE 151
#define GPM2_RACE_RADIO_LOG_SLOTS 11

#define GPM2_RACE_ORDERING_PARAM_NONE 0
#define GPM2_RACE_ORDERING_PARAM_NUMBER 1
#define GPM2_RACE_ORDERING_PARAM_SURNAME 2
#define GPM2_RACE_ORDERING_PARAM_NUMBER_AND_TEXT 3

typedef struct {
    int32_t initial_gate_passed;
    int32_t prefix_candidate;
    int32_t in_message_switch;
    int32_t resource_id;
    int32_t parameter_form;
    int32_t appends_log;
} gpm2_race_ordering_message_info_t;

typedef struct {
    uint8_t session_mode;
    uint8_t team_flag;
    int16_t fia_word;
} gpm2_race_radio_prefix_in_t;

typedef struct {
    int32_t entered;
    int32_t format_events;
    int32_t reason_append_events;
    int32_t reason_resource_id;
    int32_t fia_popup_events;
    int32_t reason_code_writes;
    int32_t prefix_sent_writes;
} gpm2_race_radio_prefix_out_t;

typedef struct {
    int32_t shifted_rows;
    int32_t appended;
    int32_t redraw_events;
    int32_t redraw_row;
    int32_t redraw_step_invocations;
    int32_t redraw_network_send_events;
    int32_t redraw_network_packet_length;
    int32_t redraw_clear_events;
    int32_t redraw_mode2_display_events;
} gpm2_race_radio_log_out_t;

typedef struct {
    int32_t state_57b2ee;
    int32_t state_57b2e6;
    uint16_t network_flags;
} gpm2_race_fia_network_in_t;

typedef struct {
    int32_t gate_passed;
    int32_t send_events;
    int32_t type_code;
    int32_t message_code;
    int32_t packet_length;
} gpm2_race_fia_network_out_t;

typedef struct {
    gpm2_race_fia_network_in_t network;
    uint8_t *packet;
    uint32_t packet_capacity;
    uint8_t *display_payload;
    uint32_t display_payload_capacity;
    uint32_t *popup_handle_715000;
    const uint32_t *popup_window_proc_6973d4;
    uint8_t *draw_state_67db2a;
    uint8_t draw_state_67db2b;
} gpm2_race_fia_message_in_t;

typedef struct {
    int32_t network_send_events;
    int32_t network_type_code;
    int32_t packet_trailing_byte;
    int32_t packet_length;
    int32_t local_display_events;
    int32_t local_display_pause_events;
    int32_t local_display_restore_writes;
    int32_t local_display_resume_events;
    int32_t local_display_popup_events;
    int32_t local_display_popup_context;
    int32_t local_display_popup_message;
    int32_t local_display_popup_length;
    int32_t local_display_direct_events;
    int32_t local_display_dialog_events;
    int32_t existing_popup_close_events;
    int32_t existing_popup_handle;
    int32_t existing_popup_proc_restore;
    int32_t existing_popup_close_message;
    int32_t existing_popup_close_wparam;
    int32_t existing_popup_handle_clears;
} gpm2_race_fia_message_out_t;

typedef struct {
    uint32_t screen_pointer;
    uint8_t draw_mode_byte;
    uint8_t session_mode;
} gpm2_race_radio_redraw_text_in_t;

typedef struct {
    int32_t gate_passed;
    int32_t clear_events;
    int32_t mode2_display_events;
    int32_t text_draw_events;
    int32_t final_draw_events;
} gpm2_race_radio_redraw_text_out_t;

typedef struct {
    int16_t enable_word;
    uint8_t *control_byte;
    int16_t number_car_index;
    const uint8_t *cars_flat;
    const uint8_t *team_car_numbers;
    const char *resource_text;
    const uint8_t *radio_log;
    gpm2_race_fia_network_in_t network;
    uint8_t *text_output;
    uint32_t text_output_capacity;
    gpm2_race_radio_redraw_text_in_t redraw;
} gpm2_race_radio_redraw_in_t;

typedef struct {
    int32_t active;
    int32_t control_byte_writes;
    int32_t resource_format_events;
    int32_t row_copy_events;
    int32_t car_number;
    int32_t text_bytes;
    int32_t network_send_events;
    int32_t network_packet_length;
    int32_t network_message_code;
    int32_t network_type_code;
    int32_t network_subtype_code;
    int32_t redraw_invocations;
    int32_t clear_events;
    int32_t mode2_display_events;
    int32_t text_draw_events;
    int32_t final_draw_events;
} gpm2_race_radio_redraw_out_t;

typedef struct {
    const uint8_t *cars_flat;
    const uint8_t *team_car_numbers;
    const uint8_t *driver_records;
    const uint8_t *normal_driver_names;
    const uint8_t *special_driver_names;
    uint8_t *reason_code;
    uint8_t *prefix_sent;
    uint8_t team_flag;
    uint8_t session_mode;
    int16_t fia_word;
    uint32_t fia_display_context;
    const char *fia_resource_2404;
    int32_t fia_network_state_57b2ee;
    int32_t fia_network_state_57b2e6;
    uint16_t fia_network_flags;
    uint8_t *fia_packet;
    uint32_t fia_packet_capacity;
    uint8_t *fia_display_payload;
    uint32_t fia_display_payload_capacity;
    uint32_t *fia_popup_handle_715000;
    const uint32_t *fia_popup_window_proc_6973d4;
    uint8_t *fia_draw_state_67db2a;
    uint8_t fia_draw_state_67db2b;
    const char *prefix_format;
    const char *reason_text;
    gpm2_resource_string_hook52e910 resource_string_hook;
    void *resource_string_user;
    const char *message_format;
    const char *component_text;
    const char *const *component_names;
    int32_t redraw_enabled;
    gpm2_race_radio_redraw_in_t redraw;
    uint8_t *radio_log;
    int16_t *radio_position_word;
} gpm2_race_ordering_message_in_t;

typedef struct {
    int32_t initial_gate_passed;
    int32_t prefix_candidate;
    int32_t in_message_switch;
    int32_t resource_id;
    int32_t parameter_form;
    int32_t appends_log;
    int32_t car_number;
    int32_t driver_index;
    int32_t driver_name_table;
    int32_t driver_name_index;
    int32_t driver_name_offset;
    int32_t prefix_entered;
    int32_t reason_resource_id;
    int32_t reason_resource_load_calls;
    int32_t reason_resource_load_result;
    int32_t fia_popup_events;
    int32_t fia_network_send_events;
    int32_t fia_local_display_events;
    int32_t fia_local_display_popup_events;
    int32_t fia_local_display_popup_length;
    int32_t fia_local_display_direct_events;
    int32_t fia_existing_popup_close_events;
    int32_t fia_local_display_pause_events;
    int32_t fia_packet_length;
    int32_t prefix_sent_writes;
    int32_t message_format_events;
    int32_t message_bytes;
    int32_t log_append_events;
    int32_t redraw_row;
    int32_t redraw_step_invocations;
    int32_t redraw_network_send_events;
    int32_t redraw_clear_events;
} gpm2_race_ordering_message_out_t;

const char *gpm2_race_driver_surname(const char *name);
int32_t gpm2_race_car_number(const uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                             int32_t car_index,
                             const uint8_t *team_car_numbers);
int32_t gpm2_race_ordering_message_info(int32_t kind,
                                        uint8_t session_mode,
                                        gpm2_race_ordering_message_info_t *out);
int32_t gpm2_race_ordering_message(int32_t car_index,
                                   int32_t kind,
                                   int32_t component_index,
                                   const gpm2_race_ordering_message_in_t *in,
                                   gpm2_race_ordering_message_out_t *out);
int32_t gpm2_race_radio_trouble_prefix_step(uint8_t *reason_code,
                                            uint8_t *prefix_sent,
                                            const gpm2_race_radio_prefix_in_t *in,
                                            gpm2_race_radio_prefix_out_t *out);
int32_t gpm2_race_radio_reason_resource(int32_t reason_code);
int32_t gpm2_race_radio_reason_append(uint8_t *destination_end,
                                      const char *resource_text);
int32_t gpm2_race_radio_log_append(uint8_t *log,
                                   const char *message,
                                   int16_t *position_word,
                                   gpm2_race_radio_log_out_t *out,
                                   const gpm2_race_radio_redraw_in_t *redraw_in);
int32_t gpm2_race_fia_network_packet(uint8_t leading_byte,
                                     int32_t type_code,
                                     const char *first_text,
                                     const char *second_text,
                                     uint8_t trailing_byte,
                                     uint8_t *packet,
                                     uint32_t packet_capacity,
                                     const gpm2_race_fia_network_in_t *in,
                                     gpm2_race_fia_network_out_t *out);
int32_t gpm2_race_fia_message_step(uint32_t display_context,
                                   const char *first_text,
                                   const char *second_text,
                                   uint32_t display_flags,
                                   const gpm2_race_fia_message_in_t *in,
                                   gpm2_race_fia_message_out_t *out);
int32_t gpm2_race_radio_redraw_text(const char *text,
                                    const gpm2_race_radio_redraw_text_in_t *in,
                                    gpm2_race_radio_redraw_text_out_t *out);
int32_t gpm2_race_radio_redraw_step(int32_t mode,
                                    int32_t row_or_resource,
                                    const gpm2_race_radio_redraw_in_t *in,
                                    gpm2_race_radio_redraw_out_t *out);

int32_t gpm2_race_replacement_seat_scan(const uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                        int32_t team_index,
                                        const uint8_t *replacement_table,
                                        gpm2_race_replacement_scan_out_t *out);

uint8_t gpm2_race_driver_value_adjustment(const int16_t *selector_table, int16_t selector, const uint8_t *adjustment_table);
int32_t gpm2_race_driver_name_table_select(int8_t encoded, int32_t *index_out, int32_t *stride_out);
int32_t gpm2_race_driver_name_resolve(const uint8_t *driver_records,
                                      int16_t driver_index,
                                      const uint8_t *normal_names,
                                      const uint8_t *special_names,
                                      gpm2_race_driver_name_t *out);
int32_t gpm2_race_format_driver_message(char *output,
                                        uint32_t output_capacity,
                                        const char *format,
                                        const uint8_t *driver_name);
int32_t gpm2_race_scaled_skill_value(uint8_t lookup_value, uint8_t adjustment_byte);
int32_t gpm2_race_replacement_car_reset(uint8_t *car, int32_t helper_result);

int32_t gpm2_race_state8c_timeout_step(uint8_t *car,
                                       const gpm2_race_state8c_in_t *in,
                                       gpm2_rng_t *rng,
                                       gpm2_race_state8c_out_t *out);

typedef struct {
    uint8_t player_team;
    uint8_t *incident_byte;
    uint8_t *incident_bytes;
    const uint8_t *player_team_control_bytes;
    int32_t car_index;
    uint32_t *event_queue;
    int32_t *event_queue_count;
    const gpm2_race_ordering_message_in_t *ordering_message;
    const uint8_t *team_records;
    uint32_t team_count;
    uint8_t *radio_reason_codes;
    uint8_t *radio_prefix_sent;
} gpm2_race_pit_swerve_in_t;

typedef struct {
    int32_t ordering_events;
    int32_t player_team_events;
    int32_t event_queue_calls;
    int32_t event_queue_pushes;
    int32_t ordering_message_calls;
    int32_t ordering_message_log_appends;
    int32_t ordering_message_car_number;
    int32_t ordering_message_bytes;
    int32_t ordering_message_fia_local_display_events;
    int32_t ordering_message_fia_popup_events;
    int32_t ordering_message_fia_popup_length;
    int32_t ordering_message_fia_direct_events;
    int32_t ordering_message_fia_existing_popup_close_events;
    int32_t ordering_message_fia_pause_events;
    int32_t service_events;
    int32_t service_reason;
} gpm2_race_pit_swerve_out_t;

/* Decision-swerve trigger from FUN_0048b350: a locked decision at or before
   its scheduled unsigned track position moves a non-crashing car into state
   0x80, copies heading +0x0a to +0x62, clears +0x6a and invokes ordering kind
   0x67. It then writes incident byte 0x0c when clear, queues that incident for
   player teams and classifies the later service command in oracle order. The
   historical pit-entry name is not proof that this branch enters the pits. */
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

/* FUN_00488930 session-setup threshold word. The oracle multiplies the
   zero-extended current-fixture scalar word by decimal 100 and unsigned-divides
   by the sign-extended first track word (the logical half-length), keeping the
   low sixteen bits at DAT_00661208. */
uint16_t gpm2_race_movement_threshold488930(uint16_t scalar_word, int16_t track_length_word);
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
typedef struct gpm2_race_commentary_dispatch_in_t gpm2_race_commentary_dispatch_in_t;
typedef struct gpm2_race_message_history52e690_in_t gpm2_race_message_history52e690_in_t;
struct gpm2_race_lap_completion_compose_in_t;

typedef struct {
    const uint8_t *normal_driver_names;
    const uint8_t *special_driver_names;
    const char *resource_230a;
    const char *resource_2308;
    uint32_t display_context;
    int16_t local_message_gate;
    uint32_t network_mode;
    uint32_t network_secondary;
    uint16_t network_flags;
    uint8_t *packet;
    uint32_t packet_capacity;
} gpm2_race_collision_incident_message_in_t;

typedef struct {
    uint8_t session_mode;
    int32_t interaction_flag;
    int32_t car_count;
    int32_t driver_count;
    int32_t driver_record_count;
    const int8_t *driver_collision_bytes;
    const uint8_t *driver_records;
    const gpm2_race_commentary_dispatch_in_t *commentary;
    const gpm2_race_message_history52e690_in_t *incident_message_history;
    const gpm2_race_collision_incident_message_in_t *incident_message;
    const uint8_t *zero_flags;
    const gpm2_track_t *track;
    const uint8_t *tilemap;
    int16_t track_length;
    int16_t wrap_scalar;
    int16_t *last_collision_index;
    const struct gpm2_race_lap_completion_compose_in_t *lap_completion_compose;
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
    int32_t contact_commentary_dispatch_events;
    int32_t contact_commentary_dispatch_rand_calls;
    int32_t repositioned;
    int32_t lap_completion_events;
    int32_t evasions;
    int32_t incident_rolls;
    int32_t incident_commentary_dispatch_events;
    int32_t damage_events;
    int32_t incident_message_history_calls;
    int32_t incident_message_history_writes;
    int32_t incident_message_history_final_helper_calls;
    int32_t incident_message_format_events;
    int32_t incident_message_resource2308_loads;
    int32_t incident_message_network_send_events;
    int32_t incident_message_packet_length;
    int32_t incident_message_local_display_events;
    char incident_message_text[128];
    int32_t post_evasion_rolls;
    int32_t post_evasion_events;
    int32_t post_evasion_commentary_dispatch_events;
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


/* Positioned PCX image-draw callback standing at the FUN_00411de0 boundary. */
typedef int32_t (*gpm2_image_draw_hook52e910)(const char *filename,
                                              int32_t x,
                                              int32_t y,
                                              int32_t width,
                                              int32_t height,
                                              uint32_t flags,
                                              void *user);

typedef int32_t (*gpm2_file_block_hook52e910)(const char *filename, uint8_t *destination, uint32_t block_size, uint32_t index, void *user);

typedef struct {
    uint32_t handle_5b03e8;
    int32_t end_frame_5b08d8;
    int32_t event_count_5b04a4;
    int32_t first_values_5b0490[5];
    char names_5b08e0[5 * 0x50];
    int32_t second_values_5b0a70[5];
    int32_t third_values_5b0a90[5];
} gpm2_media_sound_state_t;
typedef uint32_t (*gpm2_media_text_open_hook)(const char *path, void *user);
typedef int32_t (*gpm2_media_text_gets_hook)(char *destination, int32_t size, uint32_t handle, void *user);
typedef struct {
    gpm2_media_sound_state_t *state;
    gpm2_media_text_gets_hook gets_hook;
    void *user;
} gpm2_media_sound_table_in_t;
typedef struct {
    int32_t line_reads;
    int32_t entry_reads;
} gpm2_media_sound_table_out_t;
int32_t gpm2_media_sound_table4ee3d0(const gpm2_media_sound_table_in_t *in,gpm2_media_sound_table_out_t *out);
typedef struct {
    const char *path;
    const char *prefix_715008;
    gpm2_media_sound_state_t *state;
    gpm2_media_text_open_hook open_hook;
    gpm2_media_text_gets_hook gets_hook;
    void *user;
} gpm2_media_sound_open_in_t;
typedef struct {
    int32_t fallback_used;
    int32_t table_calls;
    int32_t table_result;
    char fallback_path[200];
} gpm2_media_sound_open_out_t;
int32_t gpm2_media_sound_open4ee2b0(const gpm2_media_sound_open_in_t *in,gpm2_media_sound_open_out_t *out);
typedef struct { uint32_t callback_5b047c; uint32_t field_5b04b4; uint32_t field_5b03ec; uint32_t flags_copy_5b04bc; uint16_t pos_x_5b0478; uint16_t pos_y_5b047a; uint32_t width_5b04b8; uint32_t height_5b04c4; uint32_t field_5b04b0; uint32_t field_5b08d4; uint32_t copy_5b03d8; uint32_t header_width_5b08d0; uint32_t header_height_5b0a84; uint32_t header_pointer_71b1cc; uint32_t frame_count_5b08dc; uint32_t active_5b04ac; uint16_t tick_5b03dc; } gpm2_media_state_t;
/* File hooks mirror the byte-pinned wrappers used by FUN_004edbb0:
 * open returns 0 or -4 (FUN_004ee790); read returns 0 or -6 (FUN_004ee7d0).
 * Seek is the _llseek platform seam, and close runs when the controlled
 * FUN_004edd10(1) close boundary is reached. */
typedef uint32_t (*gpm2_media_memory_alloc_hook)(uint32_t flags,uint32_t size,void *user);
typedef uint32_t (*gpm2_media_memory_lock_hook)(uint32_t handle,void *user);
typedef void (*gpm2_media_memory_unlock_hook)(uint32_t pointer,void *user);
typedef void (*gpm2_media_memory_free_hook)(uint32_t pointer,void *user);
typedef struct{gpm2_media_memory_alloc_hook alloc_hook;gpm2_media_memory_lock_hook lock_hook;gpm2_media_memory_unlock_hook unlock_hook;gpm2_media_memory_free_hook free_hook;void *user;}gpm2_media_memory_hooks_t;
typedef int32_t (*gpm2_media_file_open_hook)(const char *path, void *user);
typedef int32_t (*gpm2_media_file_read_hook)(uint8_t *destination, int32_t size, void *user);
typedef int32_t (*gpm2_media_file_seek_hook)(int32_t offset, int32_t origin, void *user);
struct gpm2_timer_cleanup_in_t;
typedef void (*gpm2_media_file_close_hook)(void *user);
typedef void (*gpm2_media_cleanup_hook)(int32_t invoke_final,void *user);
typedef void (*gpm2_media_kill_timer_hook)(uint32_t window,uint32_t timer_id,void *user);
typedef void (*gpm2_media_close_handle_hook)(uint32_t handle,void *user);
typedef void (*gpm2_media_final_callback_hook)(uint32_t callback,void *user);
typedef struct{
 const char *path;
 const char *prefix_715008;
 uint8_t *header;
 uint32_t header_capacity;
 uint32_t primary_path_token;
 uint32_t fallback_path_token;
 gpm2_media_file_open_hook open_hook;
 gpm2_media_file_read_hook read_hook;
 gpm2_media_file_seek_hook seek_hook;
 gpm2_media_file_close_hook close_hook;
 const struct gpm2_timer_cleanup_in_t *cleanup;
 void *user;
}gpm2_media_fli_open_in_t;
typedef struct{
 int32_t fallback_used;
 int32_t close_calls;
 int32_t cleanup_calls;
 int32_t cleanup_close_events;
 int32_t cleanup_final_callback_events;
 int32_t seek_calls;
 uint32_t magic;
 uint32_t scaled_rate;
 uint32_t first_frame_offset;
 char fallback_path[200];
}gpm2_media_fli_open_out_t;
int32_t gpm2_media_fli_open4edbb0(const gpm2_media_fli_open_in_t *in,gpm2_media_fli_open_out_t *out);
typedef struct {
    uint32_t size;
    int32_t width;
    int32_t height;
    uint16_t planes;
    uint16_t bit_count;
    uint32_t compression;
    uint32_t size_image;
    int32_t x_pels_per_meter;
    int32_t y_pels_per_meter;
    uint32_t colors_used;
    uint32_t colors_important;
} gpm2_wing_bitmap_info_t;
typedef struct {
    uint32_t dc_5b03e0;
    uint32_t bitmap_5b04c0;
    uint32_t bits_5b0480;
    uint32_t prior_object_717604;
} gpm2_media_bitmap_state_t;
typedef int32_t (*gpm2_wing_recommend_hook)(gpm2_wing_bitmap_info_t *format, void *user);
typedef uint32_t (*gpm2_wing_create_dc_hook)(void *user);
typedef uint32_t (*gpm2_wing_create_bitmap_hook)(uint32_t dc, const gpm2_wing_bitmap_info_t *format, uint32_t *bits_out, void *user);
typedef uint32_t (*gpm2_wing_select_object_hook)(uint32_t dc, uint32_t object, void *user);
typedef int32_t (*gpm2_wing_delete_dc_hook)(uint32_t dc, void *user);
typedef uint32_t (*gpm2_wing_get_dib_pointer_hook)(uint32_t bitmap, gpm2_wing_bitmap_info_t *format, void *user);
typedef uint32_t (*gpm2_wing_set_dib_color_table_hook)(uint32_t dc, uint32_t start, uint32_t entries, const void *colors, void *user);
typedef struct{uint32_t handle;uint32_t *handle_5b03e8;int32_t *end_frame_5b08d8;gpm2_media_close_handle_hook close_hook;void *user;}gpm2_media_sound_close_in_t;
typedef struct{int32_t close_events;uint32_t end_out;int32_t end_write_events;}gpm2_media_sound_close_out_t;
void gpm2_media_sound_close4ee530(const gpm2_media_sound_close_in_t *in,gpm2_media_sound_close_out_t *out);
typedef struct {
    const gpm2_ui_palette_rect_fill_in_t *rect_fill;
    const gpm2_ui_window_blit_in_t *rectangle_blit;
    const gpm2_ui_window_region_update_in_t *window_region_update;
    gpm2_ui_state_t *ui_state;
    const uint32_t *resume_flag638cf4;
} gpm2_media_close52f3b0_in_t;
typedef struct {
    int32_t fill_calls;
    int32_t rectangle_update_calls;
    int32_t rectangle_forward_calls;
    int32_t rectangle_window_blit_calls;
    uint32_t rectangle_window_handle;
    int32_t region_update_calls;
    int32_t screen_refresh_calls;
    int32_t resume_entry_calls;
    int32_t resume_calls;
    uint32_t order[5];
    uint32_t fill_args[5];
    uint32_t rect_args[4];
    uint32_t region_args[2];
} gpm2_media_close52f3b0_out_t;
int32_t gpm2_media_close_callback52f3b0(const gpm2_media_close52f3b0_in_t *in,gpm2_media_close52f3b0_out_t *out);
typedef struct gpm2_timer_cleanup_in_t{uint32_t flag_71b1cc;uint32_t *header_pointer_71b1cc;uint32_t window_6e932c;uint32_t value_5b03e4;gpm2_media_kill_timer_hook kill_timer_hook;gpm2_media_close_handle_hook animation_close_hook;const gpm2_media_sound_close_in_t *sound_close;uint32_t final_callback;gpm2_media_final_callback_hook final_callback_hook;const gpm2_media_close52f3b0_in_t *close52f3b0;void *user;}gpm2_timer_cleanup_in_t;
typedef struct{int32_t close_events;int32_t free_events;uint32_t flag_out;int32_t helper4ee530_events;int32_t final_callback_events;uint32_t killtimer_args[2];uint32_t animation_close_arg;int32_t close52f3b0_result;gpm2_media_close52f3b0_out_t close52f3b0;}gpm2_timer_cleanup_out_t;
void gpm2_timer_cleanup(const gpm2_timer_cleanup_in_t *in,uint32_t invoke_final,gpm2_timer_cleanup_out_t *out);
typedef struct {
    gpm2_media_bitmap_state_t *state;
    gpm2_wing_recommend_hook recommend_hook;
    gpm2_wing_create_dc_hook create_dc_hook;
    gpm2_wing_create_bitmap_hook create_bitmap_hook;
    gpm2_wing_select_object_hook select_object_hook;
    gpm2_wing_delete_dc_hook delete_dc_hook;
    void *user;
} gpm2_bitmap_create_in_t;
typedef struct {
    int32_t format_width;
    int32_t format_height;
    uint16_t format_bit_count;
    int32_t create_dc_events;
    int32_t create_bitmap_events;
    int32_t select_events;
    int32_t delete_events;
    uint32_t dc;
    uint32_t bitmap;
    uint32_t bits;
    uint32_t prior_object;
    int32_t result;
} gpm2_bitmap_create_out_t;
int32_t gpm2_bitmap_create(uint32_t width,int32_t height,const gpm2_bitmap_create_in_t *in,gpm2_bitmap_create_out_t *out);
typedef struct {
    gpm2_bitmap_create_in_t create;
    gpm2_wing_get_dib_pointer_hook get_dib_pointer_hook;
    gpm2_wing_set_dib_color_table_hook set_dib_color_table_hook;
} gpm2_bitmap_finish_in_t;
typedef struct {
    gpm2_bitmap_create_out_t create;
    int32_t select_events;
    int32_t info_events;
    int32_t memory_events;
    uint32_t memory_args[4];
    int32_t result;
} gpm2_bitmap_finish_out_t;
int32_t gpm2_bitmap_finish(const void *arg,const gpm2_bitmap_finish_in_t *in,gpm2_bitmap_finish_out_t *out);
typedef uint32_t (*gpm2_timer_probe_set_timer_fn)(uint32_t window,uint32_t timer_id,uint32_t interval,void *user);
typedef struct{uint32_t window_6e932c;uint16_t word_5b03dc;gpm2_timer_probe_set_timer_fn set_timer_hook;void *user;const gpm2_timer_cleanup_in_t *cleanup;}gpm2_timer_probe_in_t;
typedef struct{int32_t import720880_events;uint32_t import720880_args[4];int32_t gettext_events;uint32_t control;int32_t dialog_events;int32_t cleanup_events;int32_t result;gpm2_timer_cleanup_out_t cleanup_detail;}gpm2_timer_probe_out_t;
void gpm2_timer_probe_or_dialog(const gpm2_timer_probe_in_t *in,gpm2_timer_probe_out_t *out);
typedef struct{uint8_t *memory_5b03d8;uint8_t *palette_5b04d0;uint32_t xstart_5b04b0;uint32_t row_5b08d4;uint32_t width_5b08d0;uint32_t line_count_5b0a84;}gpm2_rle_dispatch_in_t;
typedef struct{uint32_t count;uint32_t types[16];uint32_t payload_offsets[16];uint16_t shift_writes[4];uint32_t shift_count;uint32_t decoder_events[16];uint32_t decoder_count;uint32_t ignored_count;}gpm2_rle_dispatch_out_t;
void gpm2_rle_dispatch(const uint8_t *header,const uint8_t *chunks,const gpm2_rle_dispatch_in_t *in,gpm2_rle_dispatch_out_t *out);
typedef struct{int32_t validate_result;uint32_t header0;uint32_t header1;int32_t memory_result;int32_t decode_result;int32_t dispatch_result;uint32_t flag_5b03e8;uint32_t frame_5b04ac;uint32_t end_5b08d8;uint32_t delay_5b04a4;uint8_t blit_flags;uint8_t *frame_header;uint8_t *chunk_data;uint32_t chunk_capacity;uint8_t *pixel_memory;uint32_t use_state_pixel_memory;uint32_t xstart_5b04b0;uint32_t row_5b08d4;uint32_t width_5b08d0;uint32_t line_count_5b0a84;uint8_t *palette_memory;uint32_t pos_x_5b04b8;uint32_t pos_y_5b04c4;uint8_t *present_target;uint32_t present_pitch;uint32_t present_height;const gpm2_media_memory_hooks_t *memory_hooks;const gpm2_media_sound_table_in_t *sound_table;gpm2_media_file_read_hook read_hook;void *user;}gpm2_frame_decode_in_t;
typedef struct{int32_t validate_events;int32_t memory_events;int32_t decode_events;int32_t dispatch_events;gpm2_rle_dispatch_out_t dispatch;int32_t free_events;int32_t blit_kind;int32_t end_events;int32_t sound_scan_events;int32_t sound_table_calls;int32_t sound_table_result;int32_t presentation_events;int32_t presentation_kind;uint32_t frame_out;int32_t result;}gpm2_frame_decode_out_t;
void gpm2_frame_decode(const gpm2_frame_decode_in_t *in,gpm2_frame_decode_out_t *out);
typedef struct { const char *path; int32_t type_arg; int32_t divisor; int32_t width; int32_t height; int32_t flags; uint32_t callback; gpm2_media_state_t *state; uint32_t backbuffer_6dacd0; int32_t open_result; int32_t decoder_result; int32_t palette_result; int32_t start_result; uint32_t source_5b0480; uint16_t header_width; uint16_t header_height; uint16_t header_frame_count; const gpm2_media_fli_open_in_t *fli_open; const char *sound_path; const gpm2_media_sound_open_in_t *sound_open; uint8_t *palette_5b04d0; const gpm2_bitmap_finish_in_t *bitmap_finish; const gpm2_frame_decode_in_t *first_frame_decode; const gpm2_timer_probe_in_t *timer_start; const gpm2_timer_cleanup_in_t *initial_cleanup; } gpm2_media_play_open_in_t;
typedef struct { int32_t reset_calls; int32_t reset_args[2]; int32_t open_calls; int32_t decoder_calls; int32_t palette_calls; int32_t wing_color_table_calls; uint32_t wing_color_table_args[4]; int32_t prepare_calls; int32_t start_calls; int32_t start_result; int32_t special_6b_path; int32_t fli_open_calls; int32_t fli_open_result; gpm2_media_fli_open_out_t fli_open; int32_t sound_open_calls; int32_t sound_open_result; gpm2_media_sound_open_out_t sound_open; int32_t bitmap_finish_calls; int32_t bitmap_finish_result; gpm2_bitmap_finish_out_t bitmap_finish; int32_t first_frame_decode_calls; gpm2_frame_decode_out_t first_frame_decode; int32_t timer_start_calls; gpm2_timer_probe_out_t timer_start; gpm2_timer_cleanup_out_t initial_cleanup; gpm2_timer_cleanup_out_t failure_cleanup; } gpm2_media_play_open_out_t;
int32_t gpm2_media_play_open(const gpm2_media_play_open_in_t *in,gpm2_media_play_open_out_t *out);

typedef struct {
    uint8_t *table;
    uint32_t table_capacity;
    int16_t tick_word;
    uint32_t network_mode;
    uint32_t network_secondary;
    uint32_t handler_695f00;
    uint32_t handler_58abe0;
    uint8_t mode_byte6e8ef0;
    char *fli_current54df40;
    int32_t media_open_result;
    const gpm2_media_play_open_in_t *media_open;
    const void *timer_stop;
    const gpm2_ui_palette_rect_fill_in_t *media_rect_fill;
    const gpm2_ui_window_region_update_in_t *media_window_region_update;
    gpm2_ui_state_t *media_ui_state;
    const uint32_t *media_resume_flag638cf4;
    const uint8_t *car_records;
    const uint8_t *team_records;
    gpm2_rng_t *rng;
    uint8_t *byte6dd4f8;
    uint32_t value713cf0;
    gpm2_resource_string_hook52e910 resource_string_hook;
    void *resource_string_user;
    gpm2_image_draw_hook52e910 image_draw_hook;
    void *image_draw_user;
    const uint8_t *driver_meta6adb20;
    const uint8_t *driver_names6b1620;
    const uint8_t *driver_fallback6b3940;
    const uint8_t *team_names69e0f0;
    const gpm2_ui_text_render_in_t *text_render;
    uint8_t *graphics_object713cf0;
    uint32_t graphics_object_capacity;
    int16_t player_team6dc7e0;
    gpm2_file_block_hook52e910 file_block_hook;
    void *file_block_user;
    const gpm2_ui_blit_in_t *sprite_blit;
    const gpm2_ui_window_blit_in_t *rectangle_blit;
} gpm2_race_message_history_append52e550_in_t;

typedef struct {
    int32_t network_send_calls;
    int32_t network_send_args[5];
    int32_t history_writes;
    int32_t count_before;
    int32_t count_after;
    int32_t final_helper_calls;
    int32_t final_helper_args[2];
    int32_t consumer_calls;
    int32_t consumer_count_after;
    int32_t consumer_count_reset_events;
    int32_t consumer_rectangle_update_calls;
    int32_t consumer_image_draw_calls;
    int32_t consumer_dispatch_entered;
    int32_t consumer_message_kind;
    int32_t consumer_resource_id;
    int32_t consumer_resource_length;
    int32_t consumer_resource_hook_calls;
    int32_t consumer_driver_name_length;
    int32_t consumer_text_glyph_writes;
    int32_t consumer_kinde_timer_stop_calls;
    const uint8_t *consumer_render_driver_name;
} gpm2_race_message_history_append52e550_out_t;

/* FUN_0052e910 message-history display consumer state. */
int32_t gpm2_driver_helmet_index414580(int32_t driver_index, const uint8_t *driver_meta6adb20, const uint8_t *team_records69eb30, int16_t player_team6dc7e0);

const uint8_t *gpm2_driver_name_lookup4087b0(int32_t driver_index,
                                                const uint8_t *driver_meta6adb20,
                                                const uint8_t *names6b1620,
                                                const uint8_t *fallback6b3940);

typedef struct {
    uint8_t *table;
    uint32_t table_capacity;
    uint8_t mode_byte6e8ef0;
    uint32_t handler_695f00;
    uint32_t handler_58abe0;
    uint16_t tick_word;
    char *fli_current54df40;
    int32_t media_open_result;
    const gpm2_media_play_open_in_t *media_open;
    const void *timer_stop;
    const gpm2_ui_palette_rect_fill_in_t *media_rect_fill;
    const gpm2_ui_window_region_update_in_t *media_window_region_update;
    gpm2_ui_state_t *media_ui_state;
    const uint32_t *media_resume_flag638cf4;
    const uint8_t *car_records;
    const uint8_t *team_records;
    gpm2_rng_t *rng;
    uint8_t *byte6dd4f8;
    uint32_t value713cf0;
    gpm2_resource_string_hook52e910 resource_string_hook;
    void *resource_string_user;
    gpm2_image_draw_hook52e910 image_draw_hook;
    void *image_draw_user;
    const uint8_t *driver_meta6adb20;
    const uint8_t *driver_names6b1620;
    const uint8_t *driver_fallback6b3940;
    const uint8_t *team_names69e0f0;
    const gpm2_ui_text_render_in_t *text_render;
    uint8_t *graphics_object713cf0;
    uint32_t graphics_object_capacity;
    int16_t player_team6dc7e0;
    gpm2_file_block_hook52e910 file_block_hook;
    void *file_block_user;
    const gpm2_ui_blit_in_t *sprite_blit;
    const gpm2_ui_window_blit_in_t *rectangle_blit;
} gpm2_race_message_display52e910_in_t;

typedef struct {
    int32_t count_before;
    int32_t count_after;
    int32_t empty_display_calls;
    int32_t record_index;
    int32_t message_kind;
    int32_t car_index;
    int32_t other_index;
    int32_t tick;
    int32_t dispatch_entered;
    uint32_t next_display_tick;
    int32_t count_reset_events;
    int32_t rectangle_update_calls;
    int32_t rectangle_forward_calls;
    int32_t rectangle_window_blit_calls;
    uint32_t rectangle_window_handle;
    int32_t kindb_helper_calls;
    int32_t kinde_redraw_calls;
    int32_t kinde_timer_stop_calls;
    int32_t kinde_timer_stop_result;
    int32_t kinde_fac0_calls;
    int32_t media_compare_calls;
    int32_t media_open_calls;
    gpm2_media_play_open_out_t media_open;
    int32_t media_copy_writes;
    int32_t media_close_calls;
    int32_t media_close_fill_calls;
    int32_t media_close_rectangle_update_calls;
    int32_t media_close_region_update_calls;
    int32_t media_close_screen_refresh_calls;
    int32_t media_close_resume_entry_calls;
    int32_t media_close_resume_calls;
    uint32_t media_close_order[5];
    uint32_t media_close_fill_args[5];
    uint32_t media_close_rect_args[4];
    uint32_t media_close_region_args[2];
    int32_t resource_load_calls;
    int32_t resource_hook_calls;
    int32_t image_draw_calls;
    int32_t image_draw_result;
    int32_t resource_string_id;
    int32_t resource_text_length;
    char resource_text[256];
    int32_t generic_rand_rolls;
    int32_t generic_rand_quotient;
    char image_filename[32];
    int32_t render_event_count;
    uint32_t render_events[9];
    int32_t render_mode_write_count;
    int16_t render_driver_id;
    const uint8_t *render_driver_name;
    const uint8_t *render_team_name;
    int32_t text_render_calls;
    int32_t text_render_results[3];
    int32_t text_render_newlines[3];
    int32_t text_render_glyph_writes[3];
    int32_t text_render_glyph_write_total;
    int32_t render_team_name_index;
    uint32_t render_team_name_offset;
    uint8_t render_team_image_byte;
    uint32_t render_team_image_arg;
    int32_t helmet_index;
    int32_t file_block_calls;
    int32_t file_block_results[2];
    int32_t portrait_blit_writes;
    int32_t team_blit_writes;
    uint32_t render_graphics_value;
} gpm2_race_message_display52e910_out_t;

/* FUN_0052e910 message-history display consumer. The genuine head owns the
   gate word, countdown decrement, screen/callback gates, ten-byte record
   selection and successful-display tail. Kind 0xb, kind-0xe media control,
   generic resource/image selection, kind-five random consumption and the
   kind-0x10 fallthrough and the ordered generic render-middle composition are
   reconstructed. Resource-text loading/copying is composed through the
   caller-supplied platform resource hook; helper implementations, file and
   drawing internals remain counted controlled boundaries. */
int32_t gpm2_race_message_display52e910(const gpm2_race_message_display52e910_in_t *in,
                                        gpm2_race_message_display52e910_out_t *out);

/* FUN_0052e550. Append-at-count message-history production used by the
   first-finisher path. Unlike FUN_0052e690 it performs no shift/cap and it
   immediately invokes the reconstructed consumer after insertion. Network
   forwarding and display helper internals are counted boundaries. */
int32_t gpm2_race_message_history_append52e550(int32_t message_kind,
                                               int32_t car_index,
                                               int32_t other_index,
                                               const gpm2_race_message_history_append52e550_in_t *in,
                                               gpm2_race_message_history_append52e550_out_t *out);

typedef struct {
    uint8_t session_mode;
    int32_t focus_car;
    int32_t *finish_count;
    int16_t *first_finisher;
    uint8_t *zero_flags;
    uint32_t *result_queue;
    int32_t *result_queue_count;
    const gpm2_race_message_history_append52e550_in_t *message_history;
} gpm2_race_lap_finish_in_t;

typedef struct {
    int32_t lap_byte_decremented;
    int32_t finish_state_written;
    int32_t first_finish_cascade;
    int32_t cascaded_cars;
    int32_t result_record_events;
    int32_t focus_events;
    gpm2_race_message_history_append52e550_out_t message_history;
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
    const gpm2_race_ordering_message_in_t *ordering_message;
    const uint8_t *team_records;
    uint32_t team_count;
} gpm2_race_incident_context_t;

typedef struct {
    int32_t applied;
    int32_t rand_calls;
    int32_t message_events;
    int32_t ordering_message_events;
    gpm2_race_ordering_message_out_t ordering_message;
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
    int16_t flagged_action_selector_word;
    const uint8_t *team_records;
    const uint8_t *threshold_table;
    uint8_t *component_tables;
} gpm2_race_raw_wear_in_t;

typedef struct {
    uint8_t session_mode;
    int32_t car_index;
    int16_t *current_record;
    int16_t *total_record;
    uint8_t *lap_order_bytes;
    uint8_t *lap_current_records;
    uint8_t *lap_total_records;
    int16_t *lap_best_words;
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
    int32_t pre_service_display_target;
    int32_t pre_service_display_first_arg;
    int32_t pre_service_display_second_arg;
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
    int16_t *qualifying_best_minute_66d16e;
    int16_t *qualifying_best_second_66d170;
    int16_t *qualifying_best_millisecond_66d172;
    uint16_t *completion_word_64604c;
    int32_t interaction_word_66d40a;
    uint32_t network_mode_57b2ee;
    uint8_t *current_race_record_6ac440;
    uint8_t *qualifying_driver_66d174;
    uint8_t *season_table_6b65f0;
    uint32_t season_table_capacity;
    const int16_t *fixture_permutation_69cf0e;
    int16_t race_index_69eb24;
    const uint8_t *driver_records;
    const uint8_t *normal_driver_names;
    const uint8_t *special_driver_names;
    gpm2_resource_string_hook52e910 resource_string_hook;
    void *resource_string_user;
    uint32_t display_context_6e932c;
    const gpm2_race_fia_message_in_t *fia_message;
    const gpm2_race_commentary_dispatch_in_t *commentary;
    gpm2_race_wear_hook wear_hook;
    void *wear_hook_user;
    const gpm2_race_raw_wear_in_t *raw_wear;
    gpm2_timing_table_t *qualifying_table;
} gpm2_race_fastest_in_t;

typedef struct {
    int32_t outer_started;
    int32_t time_acceleration_event;
    int32_t accelerated_wear_calls;
    int32_t raw_wear_rand_calls;
    int32_t personal_best_updated;
    int32_t qualifying_insert_events;
    int32_t qualifying_insert_position;
    int32_t qualifying_table_count;
    int32_t session_fastest_updated;
    int32_t track_fastest_updated;
    int32_t qualifying_completion_events;
    int32_t qualifying_completion_word_writes;
    int32_t qualifying_best_copies;
    int32_t qualifying_current_record_copies;
    int32_t qualifying_driver_copies;
    int32_t qualifying_season_record_copies;
    int32_t qualifying_history_events;
    int32_t qualifying_resource_events;
    int32_t qualifying_message_events;
    int32_t qualifying_resource_id;
    int32_t qualifying_resource_load_calls;
    int32_t qualifying_format_events;
    int32_t qualifying_icon_events;
    int32_t qualifying_commentary_events;
    int32_t qualifying_commentary_rand_calls;
    char qualifying_commentary_sound[256];
    int32_t qualifying_fia_message_events;
    int32_t qualifying_fia_direct_events;
    int32_t qualifying_network_packet_events;
    int32_t qualifying_network_packet_length;
    char qualifying_message_text[256];
    char qualifying_title_text[64];
    int32_t rand_calls;
    int32_t best_commentary_events;
    uint32_t raw_reliability_flags;
    int32_t raw_reliability_incident_code;
    int32_t raw_reliability_incident_events;
    gpm2_race_late_failure_out_t raw_late_failure_events;
    int32_t pre_service_display_events;
    int32_t pre_service_display_target;
    int32_t pre_service_display_first_arg;
    int32_t pre_service_display_second_arg;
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
    const uint8_t *cars_flat;
    const uint8_t *driver_records;
    const uint8_t *normal_driver_names;
    const uint8_t *special_driver_names;
    const char *resource_text;
    int16_t focus_car;
    uint16_t override_flag;
    int16_t override_car;
} gpm2_race_window_title_format_in_t;

typedef struct {
    int32_t effective_car;
    int32_t override_probe_events;
    int32_t override_applied;
    int32_t direct_copy;
    int32_t formatted;
    int32_t driver_index;
    int32_t driver_name_lookup_events;
} gpm2_race_window_title_format_out_t;

/* FUN_004f6370 race-window title formatter. Focus -1 copies resource 0x2521;
   otherwise the active/override car supplies driver word +0x22 and the oracle
   formats the fixed "%s - %s" title with the resource text and driver name. */
int32_t gpm2_race_window_title_format(char *output,
                                      uint32_t capacity,
                                      const gpm2_race_window_title_format_in_t *in,
                                      gpm2_race_window_title_format_out_t *out);

typedef struct {
    const uint8_t *cars_flat;
    const uint8_t *driver_records;
    const uint8_t *normal_driver_names;
    const uint8_t *special_driver_names;
    const char *resource_text;
    uint16_t override_flag;
    int16_t override_car;
    uint8_t *records;
    int32_t record_count;
    gpm2_ui_state_t *state;
    uint32_t window_visible;
    gpm2_ui_client_update_input_t client_input;
} gpm2_race_post_lap_ui_in_t;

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
    uint8_t *incident_bytes;
    const gpm2_race_ordering_message_in_t *ordering_message;
    const uint8_t *team_records;
    uint32_t team_count;
    const gpm2_race_post_lap_ui_in_t *ui_batch;
} gpm2_race_post_lap_tail_in_t;

typedef struct {
    int32_t focus_events;
    int32_t desire_raised;
    int32_t pit_schedule_events;
    int32_t safety_events;
    int32_t safety_period;
    int32_t safety_incident_events;
    int32_t message_events;
    int32_t ordering_message_events;
    int32_t ordering_events;
    int32_t ui_events;
    int32_t ui_batch_calls;
    int32_t ui_batch_result;
    gpm2_race_window_title_format_out_t window_title;
    char window_title_text[200];
    gpm2_ui_window_batch_events_t ui_batch_events;
    int32_t end_hook_events;
    int32_t rand_calls;
} gpm2_race_post_lap_tail_out_t;

/* Ordinary non-finishing tail of FUN_004972e0. Reproduces pit-desire
   adjustment, exact rand consumption/order for pit scheduling and safety-car
   rolls, scheduled position write, byte-pinned incident application and
   pit-state desire reset. When ui_batch is supplied, the post-incident
   ordering boundary executes the genuine FUN_004f6370 title formatter and
   FUN_004a1850 title/cycle/restore composition; otherwise it remains a counted
   compatibility boundary. Focus, safety and end hooks are counted event
   boundaries. The return value is the oracle's network/session-ending tail
   result. */
int32_t gpm2_race_post_lap_ordinary_tail(uint8_t *car,
                                         int32_t self_index,
                                         const gpm2_race_post_lap_tail_in_t *in,
                                         gpm2_rng_t *rng,
                                         gpm2_race_post_lap_tail_out_t *out);

typedef void (*gpm2_race_lap_tail_hook)(uint8_t *car, void *user);

typedef struct {
    const uint8_t *driver_records;
    uint32_t driver_record_count;
    const uint8_t *team_records;
    uint32_t team_count;
    int32_t focus_car;
    int16_t race_laps_scalar;
    int16_t track_length;
    int16_t safety_active_count;
    uint16_t network_flags;
    uint8_t *incident_bytes;
    const gpm2_race_ordering_message_in_t *ordering_message;
    const gpm2_race_post_lap_ui_in_t *ui_batch;
} gpm2_race_post_lap_tail_source_in_t;

typedef struct gpm2_race_lap_completion_compose_in_t {
    const gpm2_race_lap_completion_core_in_t *core;
    const gpm2_race_fastest_in_t *fastest;
    const gpm2_race_lap_finish_in_t *finish;
    gpm2_rng_t *rng;
    const gpm2_race_post_lap_tail_in_t *post_lap_tail;
    const gpm2_race_post_lap_tail_source_in_t *post_lap_tail_source;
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

typedef struct {
    int32_t cars_processed;
} gpm2_race_session_baseline_out_t;

int32_t gpm2_race_initial_grid_placement488930(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                                const gpm2_track_t *track,
                                                int16_t skip_gate,
                                                int16_t track_length);
int32_t gpm2_race_session_baseline_fields488930(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                                 const uint8_t *setup_entries_flat,
                                                 int32_t preserve_session_fields,
                                                 uint8_t fuel_adjustment_byte,
                                                 gpm2_race_session_baseline_out_t *out);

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
/* Reconstructs FUN_005235a0 (VA 0x005235a0): the per-car performance
 * initialisation run at session setup through FUN_00486160. When the
 * gate permits (session dwords zero or mode word bit 3 clear), each of
 * the 39 car records receives its stability wear score and input
 * (setup+0x7c into car+0x5a2 and car+0x5a4), its pace word (setup+0x80
 * into car+0x53a), its curve count (setup byte +0x2a minus one into
 * car+0x535), zeroed speed word/index/accumulator (car+0x530/+0x534/
 * +0x536) and the gearbox curve build: count capped to four only when
 * above six (oracle quirk - five and six pass through), per-gear speeds
 * anchors[i]*range/anchors[count]+0x1b58 written to car+i*8+0x540 with
 * pair starts curve-0x7d0 (or 0x64 below 0x7d0) at car+i*8+0x53c, and
 * the redundant final top-speed write car+count*8+0x540 = setup+0x82.
 * The setup record addressing is the genuine seat*144 + team*432 chain.
 * The signed division mirrors the oracle idiv with no zero guard. */
typedef struct {
    int32_t cars_processed;
    int32_t gears_written;
    int32_t count_caps;
    int32_t skipped;
} gpm2_race_performance_init_out_t;
int32_t gpm2_race_performance_init(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                   const uint8_t *setup_records,
                                   uint32_t session_mode_a,
                                   uint32_t session_mode_b,
                                   uint16_t mode_word,
                                   gpm2_race_performance_init_out_t *out);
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
    uint8_t (*cars)[GPM2_RACE_CAR_RECORD_SIZE];
    const gpm2_race_message_history52e690_in_t *message_history;
    const uint8_t *notify_bytes66e4e0;
    uint8_t command_screen_byte6510d1;
    uint32_t *command_queue;
    uint32_t command_queue_capacity;
    uint32_t *command_count;
    uint8_t session_mode;
    int32_t fallback_filter_class;
} gpm2_race_command_message5209f0_in_t;

typedef struct {
    int32_t filter_class;
    int32_t history_calls;
    int32_t history_writes;
    int32_t queue_appends;
    int32_t queue_operation;
    int32_t queue_first;
    int32_t queue_second;
} gpm2_race_command_message5209f0_out_t;

/* FUN_005209f0. Race command/message production. Crash operations 2 and 6
   insert message-history kind five and use notification filter class zero;
   outside session mode five only operation 0x14 proceeds. Accepted commands
   append the oracle 16-byte triplet shape operation/first/second. The oracle
   has no explicit queue bound, so capacity remains an explicit controlled-
   interface input. */
int32_t gpm2_race_command_message5209f0(int32_t first_car,
                                        int32_t second_car,
                                        int32_t operation,
                                        const gpm2_race_command_message5209f0_in_t *in,
                                        gpm2_race_command_message5209f0_out_t *out);

typedef struct {
    uint8_t session_mode;
    int16_t threshold;
    int32_t self_pace;
    int32_t other_pace;
    int8_t right_driver_byte;
    int8_t left_driver_byte;
    const uint8_t *driver_records;
    uint32_t driver_record_count;
    const gpm2_race_commentary_dispatch_in_t *commentary;
    const gpm2_race_ordering_message_in_t *ordering_message;
    const gpm2_race_command_message5209f0_in_t *command_message;
    const uint8_t *team_records;
    uint32_t team_count;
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
    int32_t overtake_commentary_dispatch_events;
    int32_t overtake_commentary_dispatch_rand_calls;
    int32_t crash_ordering_message_events;
    int32_t crash_ordering_log_appends;
    int32_t crash_command_message_calls;
    int32_t crash_command_history_writes;
    int32_t crash_command_queue_appends;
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
    uint8_t *pit_incident_bytes;
    const gpm2_race_post_collision_in_t *post_collision;
    const gpm2_race_pit_swerve_in_t *pit_swerve;
    const gpm2_race_mode4_predispatch_in_t *mode4_predispatch;
    const gpm2_race_state8c_in_t *state8c;
    int32_t movement_pace_valid;
    int32_t movement_pace;
    /* Optional per-car pace hook reproducing the genuine composition at
     * VA 0x48eb66: the oracle calls FUN_00494890(car, 1) per tick per car
     * and feeds the result to the movement accumulator. When the hook is
     * set its result replaces the constant movement_pace input. */
    int32_t (*movement_pace_hook)(uint8_t *car, int32_t car_index, void *user);
    void *movement_pace_user;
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
    int32_t movement_steps;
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
   repeated accumulator substep loop, 2 after the collision rollback/counter
   write and any supplied post-collision resolution hook slice, 3 after an
   interaction-probe rollback/spin exit, and -1 for controlled-input failure.
   The return-1 path can consume more than one position step in a tick; excess
   accumulator below the threshold carries over, while lap/pit-entry zeroing can
   end the loop early just as in the oracle. */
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

typedef struct {
    const uint8_t *setup_records;
    const uint8_t *team_records;
    const uint8_t *track_rows;
    int16_t track_length;
    uint8_t session_kind;
    uint8_t flag_6ac4d1;
} gpm2_race_driver_speed_in_t;

typedef struct {
    int32_t setup_record_offset;
    int32_t position_speed_limit;
    int32_t active_speed_limit;
    int32_t ordering_scan_calls;
    int32_t ordering_scan_result;
    int32_t ordering_boost;
    int32_t team_control;
    int32_t setup_selector;
    int32_t accumulator_initial;
    int32_t accumulator_after_pace;
    int32_t accumulator_final;
    int32_t curve_index_initial;
    int32_t curve_index_final;
    int32_t interpolation_initial;
    int32_t interpolation_final;
    int32_t speed_word_writes;
} gpm2_race_driver_speed_out_t;

int32_t gpm2_race_driver_speed_step(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                    int32_t car_index,
                                    const gpm2_race_driver_speed_in_t *in,
                                    gpm2_race_driver_speed_out_t *out);

typedef struct {
    int32_t callback_mode;
    int32_t listener_callback_events;
    int32_t session_callback_events;
} gpm2_race_network_mode_signal_out_t;

int32_t gpm2_race_network_mode_signal_step(int32_t mode_flags,
                                           uint32_t listener_active,
                                           uint32_t session_active,
                                           gpm2_race_network_mode_signal_out_t *out);

typedef struct {
    uint32_t sound_active_690a04;
    uint32_t subscreen_count_71760c;
    uint32_t callback_present_6b741c;
    uint32_t *menu_state_717608;
} gpm2_race_menu_shutdown_in_t;

typedef struct {
    int32_t screen_handler_calls;
    int32_t sound_refresh_events;
    int32_t subscreen_close_events;
    int32_t network_mode_events;
    int32_t callback_events;
    int32_t sized_menu_events;
    int32_t menu_state_clear_writes;
} gpm2_race_menu_shutdown_out_t;

int32_t gpm2_race_menu_shutdown_step(int32_t flags,
                                     const gpm2_race_menu_shutdown_in_t *in,
                                     gpm2_race_menu_shutdown_out_t *out);

typedef struct {
    uint32_t *listener_715068;
    uint32_t network_object_6e932c;
    uint32_t voice_active_71b1cc;
    uint32_t session_active_71506c;
    uint32_t *session_state_715060;
} gpm2_race_network_close_in_t;

typedef struct {
    int32_t listener_clear_writes;
    int32_t imported_close_calls;
    int32_t voice_close_events;
    int32_t session_close_events;
    int32_t session_clear_writes;
} gpm2_race_network_close_out_t;

int32_t gpm2_race_network_close_step(const gpm2_race_network_close_in_t *in,
                                     gpm2_race_network_close_out_t *out);

typedef struct {
    int32_t forwarded_calls;
    int32_t forwarded_arg;
} gpm2_race_menu_forward_out_t;

int32_t gpm2_race_menu_forward_step(int32_t arg,
                                    gpm2_race_menu_forward_out_t *out);

typedef struct {
    int32_t selected_target;
    int32_t dispatch_calls;
    int32_t first_arg;
    int32_t second_arg;
} gpm2_race_flagged_dispatch_out_t;

int32_t gpm2_race_flagged_action_dispatch(int32_t first_arg,
                                          int32_t second_arg,
                                          int16_t selector_word,
                                          gpm2_race_flagged_dispatch_out_t *out);

typedef struct {
    uint32_t *dword_66d3b8;
    uint32_t *dword_638cf4;
    uint16_t *word_66e508;
    const uint32_t *handler_695f00;
} gpm2_race_shutdown_flags_in_t;

typedef struct {
    int32_t zero_writes;
    int32_t shutdown_selector_writes;
    int32_t flag_clear_writes;
    int32_t close_events;
    int32_t rebind_events;
} gpm2_race_shutdown_flags_out_t;

int32_t gpm2_race_shutdown_flag_step(const gpm2_race_shutdown_flags_in_t *in,
                                     gpm2_race_shutdown_flags_out_t *out);

typedef struct {
    int32_t close_events;
    int32_t menu_events;
} gpm2_race_interactive_shutdown_out_t;

int32_t gpm2_race_interactive_shutdown_step(uint16_t *word_66e508,
                                            gpm2_race_interactive_shutdown_out_t *out);

typedef struct {
    int32_t position_written;
    int32_t row_offset;
    int32_t x_written;
    int32_t y_written;
    int32_t downstream_calls;
} gpm2_race_car_reposition_out_t;

int32_t gpm2_race_car_reposition(uint8_t *car,
                                 int16_t base_position,
                                 int32_t subtract_position,
                                 const uint8_t *track_rows,
                                 gpm2_race_car_reposition_out_t *out);

int32_t gpm2_race_select_display_car(int32_t group_index,
                                     int32_t selector,
                                     const uint8_t *cars_flat,
                                     int16_t current_car);

void gpm2_race_reset_byte_67dbcc(uint8_t *value);
void gpm2_race_reset_dword_66e50c(uint32_t *value);
void gpm2_race_reset_dword_66d3a8(uint32_t *value);

typedef struct {
    int32_t *counter_dword;
    int32_t display_blocker;
    int32_t *last_car_dword;
    uint8_t *stage_byte;
    const uint8_t *cars_flat;
    const uint8_t *driver_records;
    uint8_t session_kind;
} gpm2_race_safety_car_in_t;

typedef struct {
    int32_t initial_gate_passed;
    int32_t random_rolls;
    int32_t random_roll;
    int32_t ordering_scan_calls;
    int32_t ordering_scan_result;
    int32_t repeated_car;
    int32_t terminal_writes;
    int32_t commentary_events;
    int32_t personality;
    int32_t commentary_args[7];
    int32_t counter_after;
} gpm2_race_safety_car_out_t;

int32_t gpm2_race_safety_car_step(int32_t limit,
                                  const gpm2_race_safety_car_in_t *in,
                                  gpm2_rng_t *rng,
                                  gpm2_race_safety_car_out_t *out);

typedef struct {
    int32_t *counter_dword;
    int32_t display_blocker;
    const uint8_t *driver_index_words;
    const uint8_t *driver_records;
} gpm2_race_safety_tick_in_t;

typedef struct {
    int32_t initial_gate_passed;
    int32_t random_rolls;
    int32_t random_roll;
    int32_t commentary_events;
    int32_t driver_index;
    int32_t personality;
    int32_t commentary_args[7];
    int32_t counter_after;
} gpm2_race_safety_tick_out_t;

int32_t gpm2_race_safety_commentary_tick(int32_t threshold,
                                         const gpm2_race_safety_tick_in_t *in,
                                         gpm2_rng_t *rng,
                                         gpm2_race_safety_tick_out_t *out);

typedef struct {
    int32_t scanned_cars;
    int32_t active_cars;
    int32_t comparisons;
    int32_t swaps;
    int32_t order_writes;
} gpm2_race_frame_order_sort_out_t;

int32_t gpm2_race_frame_order_sort(const uint8_t *cars_flat,
                                   uint8_t session_kind,
                                   int16_t order_words[GPM2_RACE_GRID_SLOTS],
                                   gpm2_race_frame_order_sort_out_t *out);

int32_t gpm2_race_order0_active_car(const uint8_t *cars_flat,
                                    int32_t selector,
                                    uint8_t session_kind);


typedef struct {
    int16_t *tick_word;
    int16_t *minute_word;
    int16_t *minute_reset_word;
    uint8_t *weather_counter_byte;
    uint8_t weather_volatility;
    uint8_t *weather_target_byte;
    uint8_t *weather_display_byte;
    uint8_t *race_control_byte;
    uint32_t network_a;
    uint32_t network_b;
    uint16_t network_mode_word;
    int32_t *weather_mirror_dword;
    const gpm2_race_message_display52e910_in_t *message_display;
} gpm2_race_frame_clock_in_t;

typedef struct {
    int32_t tick_increments;
    int32_t periodic_helper_calls;
    int32_t minute_rollovers;
    int32_t backup_events;
    int32_t race_control_clears;
    int32_t weather_display_steps;
    int32_t weather_display_commentary_events;
    int32_t weather_display_commentary_form;
    int32_t weather_random_rolls;
    int32_t weather_changes;
    int32_t weather_network_messages;
    int32_t weather_mirror_writes;
    int32_t weather_config_events;
    int32_t weather_commentary_events;
    int32_t weather_commentary_forms[4];
    int32_t weather_refresh_events;
    int32_t message_display_calls;
    int32_t message_display_empty_helper_calls;
    int32_t message_display_count_after;
    int32_t message_display_kind;
    int32_t message_display_dispatch_events;
    int32_t message_display_resource_id;
    int32_t message_display_resource_length;
    int32_t message_display_resource_hook_calls;
    int32_t message_display_image_draw_calls;
    int32_t message_display_rectangle_update_calls;
    int32_t message_display_driver_name_length;
    int32_t message_display_text_glyph_writes;
} gpm2_race_frame_clock_out_t;

int32_t gpm2_race_frame_clock_tail(uint8_t session_kind,
                                   const gpm2_race_frame_clock_in_t *in,
                                   gpm2_rng_t *rng,
                                   gpm2_race_frame_clock_out_t *out);

typedef struct {
    int32_t downstream_events;
    int32_t first_arg;
    int32_t second_arg;
} gpm2_race_screen_redraw_out_t;

int32_t gpm2_race_screen_redraw_step(int32_t arg,
                                     gpm2_race_screen_redraw_out_t *out);

typedef struct {
    int32_t downstream_events;
    int32_t forwarded_arg;
} gpm2_race_ui_forward_out_t;

int32_t gpm2_race_inactive_screen_gate(const uint32_t *dword_66d3a8);
int32_t gpm2_race_ui_result_forward(int32_t arg,
                                    gpm2_race_ui_forward_out_t *out);

typedef struct {
    int32_t record_index;
    uint8_t *ui_records;
    uint32_t *clear_dword;
    uint32_t special_dword;
} gpm2_race_ui_record_action_in_t;

typedef struct {
    int32_t prepare_events;
    int32_t prepare_arg;
    int32_t close_events;
    int32_t close_args[2];
    int32_t window_close_arg;
    int32_t clear_events;
    int32_t lookup_events;
    int32_t lookup_key;
    int32_t gate_events;
    int32_t gate_index;
    int32_t screen_events;
    int32_t screen_args[5];
    int32_t final_close_events;
    int32_t final_close_arg;
    int32_t special_events;
    int32_t special_args[2];
} gpm2_race_ui_record_action_out_t;

int32_t gpm2_race_ui_record_action_step(const gpm2_race_ui_record_action_in_t *in,
                                        gpm2_race_ui_record_action_out_t *out);

typedef struct {
    int32_t forward_events;
    int32_t forward_arg;
    int32_t action_events;
} gpm2_race_ui_record_gate_out_t;

int32_t gpm2_race_ui_record_gate_step(int32_t record_index,
                                      const uint8_t *ui_records,
                                      const gpm2_race_ui_record_action_in_t *action,
                                      gpm2_race_ui_record_gate_out_t *out);

typedef struct {
    int32_t record_index;
    const uint8_t *ui_records;
    uint32_t *transient_handle;
    uint32_t transient_companion;
    uint32_t transient_extra;
} gpm2_race_ui_record_close_in_t;

typedef struct {
    int32_t transient_events;
    int32_t transient_args[2][4];
    int32_t close_events;
    int32_t close_args[2];
    int32_t final_events;
    int32_t final_arg;
} gpm2_race_ui_record_close_out_t;

int32_t gpm2_race_ui_record_close_step(const gpm2_race_ui_record_close_in_t *in,
                                       gpm2_race_ui_record_close_out_t *out);

typedef struct {
    uint8_t *count_byte;
    uint32_t *current_record_dword;
    uint32_t *window_dword;
    uint32_t *state1_dword;
    uint32_t *state2_dword;
    uint32_t *state3_dword;
    uint32_t *active_table;
    uint32_t *record_table;
    uint32_t *window_table;
    uint32_t *state1_table;
    uint32_t *state2_table;
    const uint8_t *ui_records;
} gpm2_race_ui_validation_in_t;

typedef struct {
    int32_t full_events;
    uint32_t full_import_arg;
    int32_t history_writes;
    int32_t final_events;
    int32_t final_arg;
} gpm2_race_ui_validation_out_t;

int32_t gpm2_race_ui_validation_step(int32_t index,
                                     const gpm2_race_ui_validation_in_t *in,
                                     gpm2_race_ui_validation_out_t *out);

typedef struct {
    uint8_t *count_byte;
    uint32_t *current_record_dword;
    uint32_t *window_dword;
    uint32_t *state1_dword;
    uint32_t *state2_dword;
    uint32_t *state3_dword;
    const uint32_t *active_table;
    const uint32_t *record_table;
    const uint32_t *window_table;
    const uint32_t *state1_table;
    const uint32_t *state2_table;
    const uint8_t *ui_records;
    int32_t probe_result;
    const gpm2_race_ui_record_close_in_t *record_close;
} gpm2_race_ui_activation_in_t;

typedef struct {
    int32_t empty_events;
    uint32_t empty_import_arg;
    int32_t inactive_events;
    uint32_t inactive_import_arg;
    int32_t probe_events;
    uint32_t probe_arg;
    int32_t invalid_events;
    int32_t invalid_arg;
    int32_t record_close_events;
    int32_t restore_events;
    int32_t final_events;
    int32_t final_arg;
} gpm2_race_ui_activation_out_t;

int32_t gpm2_race_ui_activation_step(const gpm2_race_ui_activation_in_t *in,
                                     gpm2_race_ui_activation_out_t *out);

typedef struct {
    uint32_t window_handle;
    int32_t current_record;
    int32_t rect_left;
    int32_t rect_top;
    int32_t rect_right;
    int32_t rect_bottom;
} gpm2_race_ui_repaint_in_t;

typedef struct {
    int32_t rect_queries;
    uint32_t rect_args[2];
    int32_t geometry_events;
    int32_t geometry_args[6];
} gpm2_race_ui_repaint_out_t;

int32_t gpm2_race_ui_repaint_step(const gpm2_race_ui_repaint_in_t *in,
                                  gpm2_race_ui_repaint_out_t *out);

typedef struct {
    int32_t boundary_events;
    int32_t args[2][4];
} gpm2_display_pair_out_t;

int32_t gpm2_display_pair_helper(gpm2_display_pair_out_t *out);

typedef struct {
    int16_t display_car;
    int16_t compare_car;
    const uint8_t *car_records;
    const uint8_t *split_table;
    uint32_t window_handle;
    uint8_t *mode_byte;
} gpm2_race_display_status_in_t;

typedef struct {
    int32_t rectangle_events;
    int32_t rectangle_args[2][5];
    int32_t resource_events;
    int32_t first_resource_id;
    int32_t first_numeric_count;
    int32_t first_numeric_values[3];
    int32_t second_resource_id;
    int32_t second_numeric_count;
    int32_t second_numeric_values[3];
    int32_t format_events;
    int32_t text_events;
    int32_t text_args[2][4];
} gpm2_race_display_status_out_t;

int32_t gpm2_race_display_status_step(const gpm2_race_display_status_in_t *in,
                                      gpm2_race_display_status_out_t *out);

typedef struct {
    int16_t selector_word;
    int16_t group_word;
    int16_t mode_word;
    int32_t lookup_result;
    uint8_t *mode_byte;
    const uint8_t *selector_table;
    const gpm2_race_display_status_in_t *status;
} gpm2_race_ui_zero_display_in_t;

typedef struct {
    int32_t lookup_events;
    int32_t lookup_args[2];
    int32_t bounded_result;
    int32_t rectangle_events;
    int32_t rectangle_args[2][5];
    int32_t format_events;
    int32_t format_input;
    int32_t string_format_events;
    int32_t text_events;
    int32_t text_args[2][4];
    uint32_t selector_byte;
    uint32_t selected_string_offset;
    int32_t final_events;
} gpm2_race_ui_zero_display_out_t;

int32_t gpm2_race_ui_zero_display_step(const gpm2_race_ui_zero_display_in_t *in,
                                       gpm2_race_ui_zero_display_out_t *out);

typedef struct {
    const uint8_t *ui_records;
    uint32_t *current_record_dword;
    const gpm2_race_ui_validation_in_t *validation;
    const gpm2_race_ui_activation_in_t *activation;
    const gpm2_race_ui_repaint_in_t *repaint;
    const gpm2_race_ui_zero_display_in_t *zero_display;
    uint32_t network_a;
    uint32_t network_b;
    int16_t word_66d40a;
    uint8_t mode_byte;
} gpm2_race_ui_final_in_t;

typedef struct {
    int32_t lookup_events;
    int32_t lookup_result;
    int32_t validation_events;
    int32_t activation_events;
    int32_t forward_events;
    int32_t forward_args[3];
    int32_t zero_second_helper_events;
    int32_t repaint_geometry_events;
    int32_t zero_display_events;
    int32_t network_countdowns;
    int32_t network_message_events;
    int32_t network_message_args[5];
} gpm2_race_ui_final_out_t;

int32_t gpm2_race_ui_final_step(int32_t first_arg,
                                int32_t second_arg,
                                const gpm2_race_ui_final_in_t *in,
                                gpm2_race_ui_final_out_t *out);

typedef struct {
    uint32_t window_handle;
    int32_t rect_left;
    int32_t rect_top;
    int32_t rect_right;
    int32_t rect_bottom;
    int32_t record_index;
    const uint8_t *ui_records;
    const uint32_t *callback_table;
} gpm2_race_ui_middle_in_t;

typedef struct {
    int32_t rect_queries;
    uint32_t rect_args[2];
    int32_t menu_forward_events;
    int32_t menu_forward_arg;
    int32_t callback_events;
    int32_t callback_index;
    int32_t geometry_events;
    int32_t geometry_args[6];
} gpm2_race_ui_middle_out_t;

int32_t gpm2_race_ui_middle_step(const gpm2_race_ui_middle_in_t *in,
                                 gpm2_race_ui_middle_out_t *out);

typedef struct {
    int32_t validation_events;
    int32_t middle_events;
    int32_t middle_geometry_events;
    int32_t activation_events;
    int32_t activation_result;
} gpm2_race_ui_activate_out_t;

typedef struct {
    int32_t copied_slots;
    int32_t count_writes;
} gpm2_race_screen_slot_remove_out_t;

int32_t gpm2_race_screen_slot_remove(int32_t remove_index, uint8_t *count_byte,
                                     uint8_t slot_bytes[],
                                     gpm2_race_screen_slot_remove_out_t *out);
void gpm2_empty_00410f40(void);
void gpm2_empty_00409c40(void);
void gpm2_empty_00407550(void);
void gpm2_reset_byte_715084(uint8_t *value);
int32_t gpm2_race_ui_record_lookup(int32_t key, const uint8_t *records);
int32_t gpm2_race_ui_activate_step(int32_t index, const uint8_t *records,
                                   int32_t validation_result,
                                   const gpm2_race_ui_validation_in_t *validation,
                                   const gpm2_race_ui_middle_in_t *middle,
                                   const gpm2_race_ui_activation_in_t *activation,
                                   gpm2_race_ui_activate_out_t *out);

typedef struct {
    int32_t network_events;
    int32_t packet_dwords[2];
    int32_t boundary_args[6];
} gpm2_race_player_disconnect_out_t;

int32_t gpm2_race_player_disconnect_step(int32_t player_index,
                                         uint32_t network_a,
                                         gpm2_race_player_disconnect_out_t *out);

typedef struct {
    uint32_t window_handle;
    uint8_t result_byte;
} gpm2_callback_query_in_t;

typedef struct {
    int32_t imported_calls;
    uint32_t imported_args[3];
    int32_t byte_reads;
} gpm2_callback_query_out_t;

int32_t gpm2_callback_query(const gpm2_callback_query_in_t *in,
                            gpm2_callback_query_out_t *out);

typedef struct {
    uint32_t display_value;
    int16_t *display_word;
    const uint8_t *team_records;
    int16_t *selector_word;
    int16_t *group_word;
    uint32_t window_handle;
} gpm2_race_network_alternate_in_t;

typedef struct {
    int32_t display_copy_events;
    int32_t record_reads;
    int32_t helper_events;
    int32_t pair_events;
    int32_t pair_args[2];
    int32_t imported_events;
    uint32_t imported_args[4];
    int32_t text_events;
    uint32_t text_args[3];
    int32_t redraw_events;
    int32_t display_events;
    uint32_t display_args[6];
} gpm2_race_network_alternate_out_t;

int32_t gpm2_race_network_alternate_screen_step(const gpm2_race_network_alternate_in_t *in,
                                                gpm2_race_network_alternate_out_t *out);

typedef struct {
    uint32_t *clear_dword;
    uint32_t network_a;
    uint32_t network_b;
    int16_t network_word;
    int8_t refresh_byte;
    uint32_t inactive_gate_dword;
    uint8_t *network_tail_byte;
    const gpm2_race_network_alternate_in_t *network_alternate;
    uint8_t mode_byte;
    uint16_t flags_word;
    uint32_t selector_value;
    uint32_t display_value;
    int16_t *display_word;
    uint8_t *final_byte_a;
    uint8_t *final_byte_b;
    uint32_t *selector_dword;
    int32_t translate_result;
} gpm2_race_bit_blocked_screen_in_t;

typedef struct {
    int32_t initial_clears;
    int32_t network_forward_events;
    int32_t network_forward_arg;
    int32_t network_close_events;
    int32_t network_inactive_events;
    int32_t network_alternate_events;
    int32_t presenter_events;
    int32_t translate_calls;
    int32_t display_copy_events;
    int32_t display_helper_events;
    int32_t display_zero_events;
    int32_t final_message_events;
    int32_t final_message_args[3];
} gpm2_race_bit_blocked_screen_out_t;

int32_t gpm2_race_bit_blocked_screen_step(const gpm2_race_bit_blocked_screen_in_t *in,
                                          gpm2_race_bit_blocked_screen_out_t *out);

typedef struct {
    const gpm2_callback_query_in_t *query;
} gpm2_callback_scheduler_in_t;

typedef struct {
    int32_t pre_events;
    int32_t query_events;
    int32_t query_result;
    int32_t deferred_events;
    uint32_t deferred_callback;
    int32_t direct_events;
    uint32_t direct_callback;
    int32_t post_events;
} gpm2_callback_scheduler_out_t;

int32_t gpm2_callback_scheduler_step(uint32_t callback,
                                     uint32_t post_flag,
                                     const gpm2_callback_scheduler_in_t *in,
                                     gpm2_callback_scheduler_out_t *out);

typedef struct {
    int32_t group_result;
    const uint8_t *cars_flat;
    int16_t current_car;
    const uint8_t *team_records;
    uint32_t *player_dword;
    uint32_t *group_dword;
    uint32_t *display_dword;
    uint32_t *mirror_player_dword;
    uint32_t *mirror_second_dword;
    uint32_t *mirror_third_dword;
    uint32_t *team_byte_dword;
} gpm2_race_player_message_prepare_in_t;

typedef struct {
    int32_t group_queries;
    int32_t group_query_args[2];
    int32_t display_selects;
    int32_t display_select_args[2];
    int32_t selected_display;
    int32_t activation_events;
    int32_t activation_arg;
} gpm2_race_player_message_prepare_out_t;

/* FUN_00514fd0 - the player-message/pit-command action body. Genuine oracle
 * state machine operating on the flat stride-0x606 car records: the switch
 * value is the active control index (oracle dword 0x00717610). Case 1
 * (continue) validates both display cars of the validation team for nonzero
 * lane commands, computes the FUN_0052fd50 pit timing, commits the fuel
 * delta and falls into the shared case-0x16 tail; case 0x16 (cancel)
 * restores the saved car copy first. Rendering helpers, dialogs, network
 * sends and screen navigation are reported as counted controlled events for
 * the caller to enact. */
typedef struct {
    int32_t active_control;
    uint8_t *cars;
    int32_t selected_car;
    uint32_t team;
    uint32_t seat;
    int16_t validate_team;
    uint8_t session_type;
    int8_t race_byte67db2b;
    uint32_t entry_lane;
    uint32_t network_mode;
    uint32_t network_secondary;
    uint32_t dword67d828;
    uint32_t dword54e12c;
    const char *fuel_text;
    const char *compound_text[4];
    const uint8_t *car_copy;
    int16_t display_fallback;
    const uint8_t *driver_table;
    const uint8_t *team_table;
} gpm2_player_message_action_in_t;

typedef struct {
    int32_t case_taken;
    int32_t validation_failed;
    int32_t validation_lane_car;
    int32_t participation_blocked;
    int32_t warning_dialog_resource;
    int32_t compound_blocked_resource;
    int32_t fuel_value;
    int32_t fuel_delta;
    int32_t lane_assign;
    int32_t lane_select;
    int32_t lane_helper_events;
    int32_t redraw_lane_strip;
    int32_t redraw_lane_info;
    int32_t normalize_calls;
    int32_t timing_calls;
    int32_t timing_duration;
    int32_t timing_flags;
    int32_t tail_converted;
    int32_t tail_clamped;
    int32_t invoke_516460;
    int32_t cancel_restored;
    int32_t navigate_next_seat;
    int32_t navigate_screen;
    int32_t fuel_text_rewrite;
    int32_t compound_rewrite_row;
    int32_t compound_rewrite_value;
    int32_t redraw_control;
    int32_t network_events;
    int32_t timeinfo_dialog;
    int32_t hide_control_events;
    int32_t show_control_events;
    int32_t cased_writes;
} gpm2_player_message_action_out_t;

int32_t gpm2_race_player_message_action514fd0(const gpm2_player_message_action_in_t *in,
                                              gpm2_player_message_action_out_t *out);

int32_t gpm2_race_player_message_prepare(int32_t player_index,
                                         int32_t second_arg,
                                         int32_t third_arg,
                                         const gpm2_race_player_message_prepare_in_t *in,
                                         gpm2_race_player_message_prepare_out_t *out);

typedef struct {
    int16_t screen_word;
    int16_t mode_word;
    uint32_t *control_dword_a;
    uint32_t *control_dword_b;
    uint8_t *control_byte;
    const uint8_t *flag_table;
    const gpm2_race_player_message_prepare_in_t *prepare;
    const gpm2_callback_query_in_t *callback_query;
    const gpm2_race_bit_blocked_screen_in_t *bit_blocked_screen;
    int32_t callback_query_result;
} gpm2_race_player_message_step_in_t;

typedef struct {
    int32_t inactive_skips;
    int32_t control_writes;
    int32_t flag_reads;
    int32_t bit_blocked_events;
    int32_t forward_events;
    int32_t forward_args[3];
    int32_t callback_queries;
    int32_t indirect_dispatches;
    int32_t direct_dispatches;
} gpm2_race_player_message_step_out_t;

int32_t gpm2_race_player_message_step(int32_t player_index,
                                      int32_t second_arg,
                                      int32_t third_arg,
                                      const gpm2_race_player_message_step_in_t *in,
                                      gpm2_race_player_message_step_out_t *out);

typedef struct {
    uint32_t group_value;
    uint32_t selector_value;
    const uint8_t *cars_flat;
    int16_t current_car;
    int16_t *display_car_word;
    int16_t *group_word;
    int16_t *selector_word;
    uint32_t copied_value;
    uint32_t *copied_dword;
    int16_t mode_word;
    uint8_t refresh_byte;
} gpm2_race_inactive_screen_in_t;

typedef struct {
    int32_t display_selects;
    int32_t selected_car;
    int32_t first_helper_events;
    int32_t second_helper_events;
    int32_t mode_nonzero_events;
    int32_t mode_zero_events;
    int32_t final_helper_events;
} gpm2_race_inactive_screen_out_t;

int32_t gpm2_race_inactive_screen_step(const gpm2_race_inactive_screen_in_t *in,
                                       gpm2_race_inactive_screen_out_t *out);

typedef struct gpm2_race_zero_event_queue_handler_in_s gpm2_race_zero_event_queue_handler_in_t;
typedef struct gpm2_race_zero_event_queue_handler_out_s gpm2_race_zero_event_queue_handler_out_t;

typedef struct {
    uint8_t *screen_count_byte;
    uint8_t *slot_player_bytes;
    const uint8_t *team_records;
    const gpm2_race_inactive_screen_in_t *inactive_screen;
    const gpm2_race_player_message_step_in_t *player_message;
} gpm2_race_frame_presenter_in_t;

typedef struct {
    int32_t screen_gate_reads;
    int32_t player_message_events;
    int32_t player_message_args[3];
    int32_t presenter_reset_events;
    int32_t inactive_events;
} gpm2_race_frame_presenter_out_t;

int32_t gpm2_race_frame_presenter_step(const gpm2_race_frame_presenter_in_t *in,
                                       gpm2_race_frame_presenter_out_t *out);

typedef struct {
    uint8_t *screen_count_byte;
    int16_t word_66d40a;
    int16_t word_67d9d6;
    int16_t word_645d00;
    uint32_t network_a;
    uint8_t *slot_player_bytes;
    const uint8_t *team_records;
    const gpm2_race_inactive_screen_in_t *inactive_screen;
    const gpm2_race_player_message_step_in_t *player_message;
    const gpm2_race_shutdown_flags_in_t *shutdown_flags;
    uint16_t *word_66e508;
    int32_t inactive_gate_result;
    const uint32_t *inactive_gate_dword;
    const int32_t *event_queue_count;
    const gpm2_race_event_queue_sync_in_t *event_queue_sync;
    const uint8_t *ui_records;
    const gpm2_race_ui_final_in_t *final_ui;
    const void *positive_branch;
    const gpm2_race_zero_event_queue_handler_in_t *zero_event_handler;
    gpm2_race_zero_event_queue_handler_out_t *zero_event_handler_output;
} gpm2_race_frame_tail_in_t;

typedef struct {
    int32_t screen_gate_reads;
    int32_t shutdown_flag_steps;
    int32_t shutdown_close_events;
    int32_t shutdown_rebind_events;
    int32_t network_player_scans;
    int32_t player_disconnect_events;
    int32_t player_message_events;
    int32_t checked_player_index;
    int32_t marked_slot_index;
    int32_t player_message_args[3];
    int32_t presenter_events;
    int32_t inactive_gate_reads;
    int32_t inactive_primary_events;
    int32_t inactive_fallback_events;
    int32_t event_queue_count_calls;
    int32_t event_queue_count;
    int32_t event_queue_sync_calls;
    int32_t event_queue_sync_result;
    gpm2_race_event_queue_sync_out_t event_queue_sync;
    int32_t zero_event_handler_calls;
    int32_t zero_event_handler_result;
    int32_t final_ui_events;
    int32_t final_ui_lookup_result;
    int32_t interactive_shutdown_steps;
    int32_t interactive_close_events;
    int32_t interactive_menu_events;
    int32_t positive_queue_branch_calls;
    int32_t positive_queue_branch_result;
    int32_t positive_network_branch;
    int32_t positive_notice_calls;
    int32_t positive_message_calls;
    int32_t positive_queue_process_calls;
} gpm2_race_frame_tail_out_t;

int32_t gpm2_race_frame_screen_count(const uint8_t *screen_count_byte);

int32_t gpm2_race_frame_tail_step(const gpm2_race_frame_tail_in_t *in,
                                  gpm2_race_frame_tail_out_t *out);

typedef struct {
    const uint8_t *team_control_bytes;
    uint8_t *crew_busy;
    uint8_t *session_team_records;
    int32_t multiplayer_active;
    int32_t multiplayer_team;
    int16_t focus_car;
} gpm2_race_release_helper_in_t;

typedef struct {
    int32_t resolved_car;
    int32_t fallback_used;
    int32_t release_count_increment;
    int32_t positioning_result;
    int32_t crew_busy_cleared;
    int32_t team_record_incremented;
    int32_t focus_ui_events;
    int32_t network_events;
} gpm2_race_release_positioning_out_t;

typedef struct {
    int32_t resolved_car;
    int32_t fallback_used;
    int32_t release_count_increment;
    int32_t setup_helper_calls;
    int32_t team_record_incremented;
} gpm2_race_release_prepare_out_t;

typedef struct {
    int16_t *interval;
    int16_t *countdown;
    int16_t *current_team;
    int16_t *seat_phase;
    int16_t *order_index;
    int32_t *all_released;
    uint8_t *team_order;
    int16_t team_count;
    int16_t race_started;
    int32_t active_car_count;
    uint16_t network_flags;
    const gpm2_track_t *track;
    int16_t focus_car;
    gpm2_race_release_helper_in_t helper;
} gpm2_race_release_rotation_in_t;

typedef struct {
    int32_t countdown_decremented;
    int32_t release_triggered;
    int32_t countdown_reset;
    int32_t positioning_calls;
    int32_t prepare_calls;
    int32_t positioned_cars;
    int32_t prepared_cars;
    int32_t reposition_calls;
    int32_t team_rotations;
    int32_t release_finished;
    int32_t rotation_ui_events;
    int32_t release_seat;
    int32_t release_team;
    int32_t last_positioned_car;
    int32_t last_prepared_car;
} gpm2_race_release_rotation_out_t;


typedef struct {
    uint32_t network_mode;
    uint32_t network_secondary;
    int16_t freeze_word;
    uint16_t network_flags;
    int8_t target_weather;
    int8_t current_weather;
    const uint8_t *car_records;
    uint32_t car_records_capacity;
    uint32_t network_block_71b944;
    uint32_t network_object_57b2ca;
    uint32_t network_object_handler;
    uint32_t network_queue_57b294;
    uint32_t network_players_57b2ea;
    uint32_t network_init_71b9e0;
    int32_t network_send_result;
} gpm2_network_car_packet4a9310_in_t;

typedef struct {
    int32_t scan_entered;
    int32_t state_checks;
    int32_t included_count;
    uint8_t packet_payload[GPM2_RACE_CAR_COUNT + 1];
    uint32_t packet_length;
    int32_t packet_send_events;
    uint32_t packet_send_args[6];
    int32_t root_dispatch_calls;
    int32_t root_dispatch_entered;
    int32_t root_dispatch_early;
    uint32_t root_payload_len;
    uint32_t root_recipient_first;
    uint32_t root_recipient_last;
    uint32_t root_send_mask;
    int32_t weather_gate_open;
    gpm2_race_action_message_out_t weather_message;
} gpm2_network_car_packet4a9310_out_t;

/* FUN_004a9310 network qualifying-car packet producer. In network modes 1
   or 0x63, with the secondary network state and freeze word clear, the oracle
   scans car indexes 0..38 through FUN_0051ef20, appending accepted indexes as
   bytes after a count byte and sending the resulting count-first packet through
   FUN_00506c40 as (0x61,0,0xfd,0,payload,length). Independently of the scan
   type/freeze gates, network mode with secondary state and network bit 3 clear
   invokes the reconstructed FUN_005329d0 action composer as
   (1,0,0x66,target_weather,current_weather). The send itself remains an exposed
   boundary. Returns 1 for a valid controlled invocation and -1 for invalid
   controlled input. */
int32_t gpm2_network_car_packet4a9310(const gpm2_network_car_packet4a9310_in_t *in,
                                      gpm2_network_car_packet4a9310_out_t *out);

typedef struct {
    int16_t minute;
    int16_t second;
    int16_t millisecond;
} gpm2_race_qualifying_cutoff_t;

typedef struct {
    int32_t positions_scanned;
    int32_t exact_matches;
    int32_t fallback_matches;
    int32_t cars_classified;
    int32_t status_counts[3];
    gpm2_race_qualifying_cutoff_t cutoff;
} gpm2_race_qualifying_classification_out_t;

typedef struct {
    gpm2_timing_table_t *table;
    uint32_t *seen_words67db30;
} gpm2_race_qualifying_frame_in_t;

/* FUN_004aad90: derive the 107 percent qualifying cutoff from the pole
   minute/second/millisecond triple using the oracle's exact integer scaling,
   truncating division and minute/second/millisecond decomposition. */
int32_t gpm2_race_qualifying_cutoff_time4aad90(
    const gpm2_timing_record_t *pole,
    gpm2_race_qualifying_cutoff_t *out);

/* FUN_004a9060 qualifying-frame classification. Positions 0..25 first claim
   an unclaimed car whose grid word +0x502 equals the position and whose
   participation byte +0x514 is below eight; absent an exact match they claim
   the first unclaimed active-state car under the same participation gate.
   A claimed car with best minute +0x4fc equal to 9999 writes timing-row
   status word +0x12 as zero; otherwise the row time is lexicographically
   compared with the pole-derived 107 percent cutoff and receives status one
   inside the cutoff or two outside it. The oracle performs this row write for
   every claimed position without checking the visible row count. Returns 1
   on success and -1 for invalid controlled input. */
int32_t gpm2_race_qualifying_frame_classify4a9060(
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
    gpm2_timing_table_t *table,
    uint32_t seen_words67db30[GPM2_RACE_CAR_COUNT],
    gpm2_race_qualifying_classification_out_t *out);

#define GPM2_RACE_TEAM_RECORD_STRIDE 3704
#define GPM2_RACE_DRIVER_RECORD_STRIDE 174
#define GPM2_RACE_LAP_HISTORY_STRIDE 1080

typedef struct {
    uint8_t *team_records;
    gpm2_timing_table_t *table;
    const int16_t *lap_best_words;
    const uint8_t *lap_history;
    int16_t *leader_word;
    const uint8_t *driver_records;
    char *message_buffer;
    uint32_t message_buffer_capacity;
    uint32_t *event_queue;
    int32_t *event_queue_count;
} gpm2_race_qualifying_event_in_t;

typedef struct {
    int32_t controlled_team_scans;
    int32_t seat_scans;
    int32_t valid_car_scans;
    int32_t state_snapshots;
    int32_t time_compare_calls;
    int32_t message_events;
    int32_t resource_2702_events;
    int32_t resource_2703_events;
    int32_t resource_2704_events;
    int32_t resource_2705_events;
    int32_t resource_2706_events;
    int32_t resource_2707_events;
    int32_t driver_name_calls;
    int32_t format_calls;
    int32_t leader_helper_calls;
    int32_t leader_helper_driver;
    int32_t leader_helper_driver_byte;
    int32_t opponent_flag_writes;
    int32_t message_copied;
    int32_t queue_pushes;
    int32_t queue_car;
    int32_t queue_code;
    int32_t queue_value;
    int32_t last_scanned_car;
} gpm2_race_qualifying_event_out_t;

/* FUN_00528120 qualifying-event producer. Uses oracle team-record control
   byte +0x0b and signed seat-to-car bytes +0xaf1..+0xaf3, car position/state
   memory, qualifying-row status word +0x12, the seven-word-per-car lap table
   whose minute/second/fraction live at words 4..6, and the exact lap-history
   flag index ((lap * 3 - 3) * 4 + car * 1080 + 0xb). Resource loading,
   driver-name lookup and printf formatting are represented as counted
   controlled boundaries; the produced buffer is a deterministic stand-in so
   the oracle nonempty-string queue tail remains observable. Returns 1 for a
   valid controlled invocation and -1 for invalid controlled input. */
int32_t gpm2_race_qualifying_event_producer528120(
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
    const gpm2_race_qualifying_event_in_t *in,
    gpm2_race_qualifying_event_out_t *out);

struct gpm2_race_frame_timer_stop_in_s;

typedef struct {
    uint16_t *flags_66e508;
    uint8_t *context_depth_71b344;
    const struct gpm2_race_frame_timer_stop_in_s *timer_stop;
} gpm2_race_session5_completion_in_t;

typedef struct {
    int32_t timer_stop_calls;
    int32_t timer_stop_result;
    int32_t network_end_writes;
    int32_t context_depth_decrements;
    uint8_t context_depth_after;
    int32_t weekend_launcher_events;
} gpm2_race_session5_completion_out_t;

/* Session-five completion tail of FUN_0048b350. The oracle ordering is
   FUN_00487760, word 0x0066e508 bit 0x20 set, FUN_004f8970 context-depth
   decrement at byte 0x0071b344, then the FUN_0050bf00 weekend-launcher
   registration boundary. The launcher body remains a counted controlled
   boundary. Returns 1 for a valid controlled invocation and -1 for invalid
   input or a failed timer stop. */
int32_t gpm2_race_session5_completion_step(const gpm2_race_session5_completion_in_t *in,
                                           gpm2_race_session5_completion_out_t *out);

typedef struct {
    uint8_t *context_depth_71b344;
    const uint8_t *customization_6b4756;
    const struct gpm2_race_frame_timer_stop_in_s *timer_stop;
} gpm2_race_mode4_completion_in_t;

typedef struct {
    int32_t timer_stop_calls;
    int32_t timer_stop_result;
    int32_t context_depth_decrements;
    uint8_t context_depth_after;
    int32_t session_complete_events;
    int32_t race_reprepare_events;
} gpm2_race_mode4_completion_out_t;

/* Mode-four zero-active-car completion tail of FUN_0048b350. The oracle
   ordering is FUN_00487760, FUN_004f8970 context-depth decrement at byte
   0x0071b344, FUN_004a2050(FUN_0050beb0,0), then conditional FUN_00486220
   when byte 0x006b4756 bit 0x10 is set. The driver registration and race
   preparation bodies remain counted controlled boundaries. */
int32_t gpm2_race_mode4_completion_step(const gpm2_race_mode4_completion_in_t *in,
                                        gpm2_race_mode4_completion_out_t *out);

typedef struct {
    uint8_t *context_depth_71b344;
    const struct gpm2_race_frame_timer_stop_in_s *timer_stop;
    gpm2_ui_state_t *ui_state;
    uint8_t *ui_records;
    int32_t ui_record_count;
    uint32_t capture_index_71b33c;
    uint32_t capture_value_713d40;
} gpm2_race_network_completion_in_t;

typedef struct {
    uint32_t network_mode_57b2ee;
    uint32_t network_secondary_57b2e6;
    const gpm2_timing_table_t *table;
    uint8_t byte_645fca;
    uint8_t completion_low_64604c;
    uint32_t network_block_71b944;
    uint32_t network_object_57b2ca;
    uint32_t network_object_handler;
    uint32_t network_queue_57b294;
    uint32_t network_players_57b2ea;
    uint32_t network_init_71b9e0;
    int32_t network_send_result;
} gpm2_network_results_forward4ab2b0_in_t;

typedef struct {
    int32_t entered;
    int32_t rows_copied;
    uint32_t payload_len;
    uint8_t payload[8 + GPM2_TIMING_TABLE_CAPACITY * 8];
    int32_t scaled_time;
    int32_t minute;
    int32_t second;
    int32_t millisecond;
    int32_t root_calls;
    int32_t root_entered;
    uint32_t root_type;
    uint32_t root_recipient;
    uint32_t root_len;
    uint32_t root_send_mask;
} gpm2_network_results_forward4ab2b0_out_t;

int32_t gpm2_network_results_forward4ab2b0(
    const gpm2_network_results_forward4ab2b0_in_t *in,
    gpm2_network_results_forward4ab2b0_out_t *out);

#define GPM2_RACE_TEAM_RECORD_BYTES 3704
#define GPM2_RACE_TEAM_RECORD_SLOTS 13

typedef struct {
    int32_t index;
    int32_t repaint;
    int8_t mode_byte_6e8ef0;
    uint8_t *primary_records;
    uint8_t *alternate_records;
    uint32_t record_count;
} gpm2_race_control_erase450270_in_t;

typedef struct {
    int32_t flag_writes;
    uint32_t flags_after;
    int32_t erase_helper;
    int32_t rectangle_events;
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
} gpm2_race_control_erase450270_out_t;

/* FUN_00450270 control erase. The oracle reads stride-64 control geometry at
   record offsets +4/+8/+0xc/+0x10, clears bit zero of flags at +0x3c, selects
   FUN_00406830 for display mode ten and FUN_0044eb90 otherwise, then optionally
   reaches FUN_0044d6a0 with width and height+2. Those callee bodies remain
   controlled rectangle/redraw boundaries. */
int32_t gpm2_race_control_erase450270(const gpm2_race_control_erase450270_in_t *in,
                                      gpm2_race_control_erase450270_out_t *out);

typedef struct {
    uint16_t *mode_word_61b262;
    uint32_t network_mode_57b2ee;
    uint16_t completion_word_64604c;
    uint8_t *draw_state_67db2a;
    uint8_t (*cars)[GPM2_RACE_CAR_RECORD_SIZE];
    const uint8_t *team_records;
    const gpm2_network_results_forward4ab2b0_in_t *network_forward;
    const gpm2_race_control_erase450270_in_t *control_erase;
} gpm2_race_results_output4ab0e0_in_t;

typedef struct {
    int32_t control_prepare_events;
    int32_t control_erase_helper;
    int32_t control_erase_rectangle_events;
    uint32_t control_erase_flags_after;
    int32_t display_control_events;
    int32_t menu_events;
    int32_t row_forward_events;
    int32_t network_forward_entered;
    uint32_t network_forward_payload_len;
    uint32_t network_forward_root_send_mask;
    int32_t classification_format_events;
    int32_t resource_load_events;
    int32_t fia_message_events;
    int32_t car_scans;
    int32_t result_message_events;
    int32_t result_message_first_car;
    uint32_t result_message_resource;
} gpm2_race_results_output4ab0e0_out_t;

typedef struct {
    uint8_t *records;
    int32_t record_count;
    uint32_t special_active;
} gpm2_window_close_all4f4b30_in_t;

typedef struct {
    uint32_t scanned;
    uint32_t gate_calls;
    uint32_t release_calls;
    uint32_t memory_writes;
    int32_t closed_slots[7];
} gpm2_window_close_all4f4b30_out_t;

void gpm2_window_close_all4f4b30(const gpm2_window_close_all4f4b30_in_t *in,
                                 gpm2_window_close_all4f4b30_out_t *out);

typedef void (*gpm2_race_control_registration44e0e0_hook)(uint32_t draw_callback,
                                                            uint32_t action_callback,
                                                            uint32_t fallback_callback,
                                                            void *user);
typedef int32_t (*gpm2_race_activation44ead0_hook)(int32_t arg, void *user);
typedef void (*gpm2_race_system_menu523130_hook)(void *user);

typedef int32_t (*gpm2_race_control_create44e240_hook)(int32_t id,
                                                         const char *text,
                                                         int32_t x,
                                                         int32_t y,
                                                         int32_t width_units,
                                                         int32_t key,
                                                         int32_t key_index,
                                                         int32_t image,
                                                         uint32_t flags,
                                                         void *user);

typedef struct {
    int32_t param;
    uint32_t network_mode_57b2ee;
    uint32_t network_secondary_57b2e6;
    uint32_t *seen_table_67db30;
    const uint32_t *career_source_6be738;
    uint32_t *career_destination_6dc704;
    uint16_t *results_word_651b48;
    gpm2_race_control_create44e240_hook control_create_hook;
    void *control_create_user;
    gpm2_race_control_registration44e0e0_hook control_registration_hook;
    void *control_registration_user;
    gpm2_race_activation44ead0_hook activation_hook;
    void *activation_user;
    const gpm2_window_close_all4f4b30_in_t *window_close_all;
    const gpm2_ui_window_region_update_in_t *window_region_update;
    gpm2_race_system_menu523130_hook system_menu_hook;
    void *system_menu_user;
    uint32_t capture_value_6e932c;
    uint8_t *capture_ui_records;
    int32_t capture_ui_record_count;
    const gpm2_ui_state_t *capture_ui_state;
} gpm2_race_results_screen_setup4a8f30_in_t;

typedef struct {
    int32_t window_close_events;
    uint32_t window_close_scanned;
    uint32_t window_close_release_calls;
    uint32_t window_close_memory_writes;
    int32_t window_close_slots[7];
    int32_t initial_network_menu_events;
    int32_t region_update_events;
    int32_t region_update_result;
    int32_t region_update_args[6];
    int32_t seen_clear_writes;
    int32_t career_copy_writes;
    int32_t registration_events;
    uint32_t registration_draw;
    uint32_t registration_action;
    uint32_t registration_fallback;
    int32_t control_create_events;
    int32_t control_create_result;
    int32_t control_create_args[9];
    int32_t parameter_display_events;
    int32_t activation_events;
    int32_t activation_result;
    int32_t activation_arg;
    int32_t results_word_writes;
    int32_t capture_events;
    int32_t capture_result;
    int32_t final_network_menu_events;
} gpm2_race_results_screen_setup4a8f30_out_t;

typedef struct {
    int32_t *release_counter_651474;
    int16_t freeze_word_66d40a;
    uint8_t *draw_state_67db2a;
    uint8_t *context_depth_71b344;
    const struct gpm2_race_frame_timer_stop_in_s *timer_stop;
    gpm2_ui_state_t *screen_update_ui_state;
    uint32_t network_mode_57b2ee;
    uint32_t display_context_6e932c;
    const char *title_text_2404;
    const char *body_text_2418;
    const char *body_text_2417;
    const gpm2_race_fia_message_in_t *fia_message;
    const gpm2_race_ui_record_close_in_t *record_close;
    const gpm2_race_results_screen_setup4a8f30_in_t *results_screen_setup;
    const gpm2_race_results_output4ab0e0_in_t *results_output;
    uint16_t *results_word_651b48;
} gpm2_race_release_completion_in_t;

typedef struct {
    int32_t timer_stop_calls;
    int32_t draw_state_writes;
    int32_t screen_update_calls;
    int32_t screen_update_result;
    int32_t screen_update_helper_calls;
    int32_t resource_load_events;
    int32_t fia_message_events;
    int32_t fia_network_send_events;
    int32_t fia_direct_events;
    int32_t context_depth_decrements;
    uint8_t context_depth_after;
    int32_t record_close_events;
    int32_t record_close_final_events;
    int32_t dialog_output_events;
    int32_t results_output_car_scans;
    int32_t results_output_result_messages;
    int32_t results_output_mode_word_writes;
    int32_t results_output_control_erase_helper;
    int32_t results_output_control_erase_rectangle_events;
    uint32_t results_output_control_erase_flags_after;
    int32_t results_word_writes;
} gpm2_race_mode2_completion_out_t;

typedef struct {
    int32_t timer_stop_calls;
    int32_t draw_state_writes;
    int32_t screen_update_calls;
    int32_t screen_update_result;
    int32_t resource_load_events;
    int32_t fia_message_events;
    int32_t registration_events;
    int32_t context_depth_decrements;
    uint8_t context_depth_after;
    int32_t mode2_prepare_events;
    int32_t mode2_results_seen_clears;
    int32_t mode2_results_career_copy_writes;
    uint32_t mode2_results_registration_draw;
    int32_t mode2_results_control_create_events;
    int32_t mode2_results_control_create_result;
    uint32_t mode2_results_control_create_key;
    int32_t mode2_results_capture_result;
    int32_t mode2_results_activation_result;
    uint32_t mode2_results_window_close_memory_writes;
    int32_t mode2_results_region_update_result;
    int32_t mode2_results_final_network_menu_events;
    int32_t record_close_events;
    int32_t dialog_output_events;
    int32_t results_output_car_scans;
    int32_t results_output_result_messages;
    int32_t results_output_mode_word_writes;
    int32_t results_output_control_erase_helper;
    int32_t results_output_control_erase_rectangle_events;
    uint32_t results_output_control_erase_flags_after;
    int32_t results_word_writes;
    int32_t session_complete_events;
} gpm2_race_release_timeout_out_t;

typedef void (*gpm2_race_frame_erase_hook)(int32_t x, int32_t y,
                                           int32_t width, int32_t height,
                                           void *user);

/* Minimal state dispatch composition: state 8 delegates to the supplied
   normal-driving tick path, state 0x83 runs spin recovery, and other states
   return 0 as unsupported controlled boundaries. */
typedef struct {
    int32_t frame_entry_interaction_flag;
    uint8_t *frame_entry_queue_count_67dbcc;
    uint32_t *frame_entry_event_count_66d3a8;
    uint32_t *frame_entry_command_count_66e50c;
    gpm2_race_frame_erase_hook frame_entry_erase_hook;
    void *frame_entry_erase_user;
    int32_t pre_scan_stale_car_index;
    int32_t frame_order_sort_enabled; /* order_words has GPM2_RACE_GRID_SLOTS entries */
    int32_t active_car_count;
    int16_t *first_finisher_word_64745c;
    const gpm2_race_session5_completion_in_t *session5_completion;
    const gpm2_race_network_completion_in_t *network_completion;
    const gpm2_race_release_completion_in_t *release_completion;
    const gpm2_race_mode4_completion_in_t *mode4_completion;
    uint16_t *active_count_word_67d830;
    uint16_t *active_count_copy_67d82c;
    uint8_t *active_count_marker_638a32;
    int32_t message_busy;
    int32_t display_blocker;
    int32_t *safety_counter_dword;
    int32_t *safety_last_car_dword;
    const uint8_t *safety_driver_index_words;
    uint8_t *safety_stage_byte;
    uint32_t *safety_clear_dword;
    int16_t *order_words;
    uint8_t *visited_bytes;
    const gpm2_track_t *track;
    const uint8_t *tilemap;
    int16_t threshold;
    int32_t driver_byte_0xc;
    const gpm2_race_normal_tick_in_t *normal_in;
    const uint8_t *driver_records;
    const gpm2_race_driver_speed_in_t *driver_speed_in;
    const gpm2_race_frame_clock_in_t *frame_clock;
    const gpm2_race_frame_tail_in_t *frame_tail;
    const gpm2_race_release_rotation_in_t *release_rotation;
    const gpm2_network_car_packet4a9310_in_t *network_car_packet;
    const gpm2_race_qualifying_frame_in_t *qualifying_frame;
    const gpm2_race_qualifying_event_in_t *qualifying_event;
    uint8_t *lap_clock_incident_bytes;
    int32_t lap_clock_network_active;
    int16_t *session_time_up_hour_word;
} gpm2_race_frame_tick_in_t;

typedef struct {
    int32_t frame_entry_queue_count_clears;
    int32_t frame_entry_event_count_clears;
    int32_t frame_entry_command_count_clears;
    int32_t frame_entry_erase_scan_count;
    int32_t frame_entry_erase_copy_events;
    int32_t frame_entry_erase_first_x;
    int32_t frame_entry_erase_first_y;
    int32_t frame_entry_erase_width;
    int32_t frame_entry_erase_height;
    int32_t active_count_scans;
    int32_t active_count_value;
    int32_t active_count_scanned_cars;
    int32_t active_count_marker_count;
    int32_t session5_completion_gate_reads;
    int32_t session5_completion_events;
    int32_t session5_completion_timer_stop_calls;
    int32_t network_completion_gate_reads;
    int32_t network_completion_events;
    int32_t network_completion_fc400_calls;
    int32_t network_completion_fc400_argument;
    int32_t network_completion_timer_stop_calls;
    int32_t network_completion_control_flag_clears;
    int32_t network_completion_capture_calls;
    int32_t network_completion_context_depth_before;
    int32_t network_completion_context_depth_after;
    int32_t network_completion_controlled_tail_events;
    int32_t release_completion_counter_increments;
    int32_t release_completion_counter_value;
    int32_t mode2_completion_gate_reads;
    int32_t mode2_completion_events;
    int32_t mode2_completion_timer_stop_calls;
    int32_t mode2_completion_screen_update_calls;
    int32_t mode2_completion_resource_load_events;
    int32_t mode2_completion_fia_message_events;
    int32_t mode2_completion_fia_direct_events;
    int32_t mode2_completion_record_close_events;
    int32_t mode2_completion_dialog_output_events;
    int32_t mode2_completion_results_output_car_scans;
    int32_t mode2_completion_results_output_result_messages;
    int32_t mode2_completion_results_output_mode_word_writes;
    int32_t mode2_completion_results_output_control_erase_helper;
    int32_t mode2_completion_results_output_control_erase_rectangle_events;
    uint32_t mode2_completion_results_output_control_erase_flags_after;
    int32_t mode2_completion_results_word_writes;
    uint8_t mode2_completion_context_depth_after;
    int32_t mode2_completion_early_returns;
    int32_t release_timeout_completion_events;
    int32_t release_timeout_completion_timer_stop_calls;
    int32_t release_timeout_completion_screen_update_calls;
    int32_t release_timeout_completion_resource_load_events;
    int32_t release_timeout_completion_fia_message_events;
    int32_t release_timeout_completion_registration_events;
    int32_t release_timeout_completion_mode2_prepare_events;
    int32_t release_timeout_completion_mode2_results_seen_clears;
    int32_t release_timeout_completion_mode2_results_career_copy_writes;
    uint32_t release_timeout_completion_mode2_results_registration_draw;
    int32_t release_timeout_completion_mode2_results_control_create_events;
    int32_t release_timeout_completion_mode2_results_control_create_result;
    uint32_t release_timeout_completion_mode2_results_control_create_key;
    int32_t release_timeout_completion_mode2_results_capture_result;
    int32_t release_timeout_completion_mode2_results_activation_result;
    uint32_t release_timeout_completion_mode2_results_window_close_memory_writes;
    int32_t release_timeout_completion_mode2_results_region_update_result;
    int32_t release_timeout_completion_mode2_results_final_network_menu_events;
    int32_t release_timeout_completion_record_close_events;
    int32_t release_timeout_completion_dialog_output_events;
    int32_t release_timeout_completion_results_output_car_scans;
    int32_t release_timeout_completion_results_output_result_messages;
    int32_t release_timeout_completion_results_output_mode_word_writes;
    int32_t release_timeout_completion_results_output_control_erase_helper;
    int32_t release_timeout_completion_results_output_control_erase_rectangle_events;
    uint32_t release_timeout_completion_results_output_control_erase_flags_after;
    int32_t release_timeout_completion_results_word_writes;
    int32_t release_timeout_completion_session_complete_events;
    uint8_t release_timeout_completion_context_depth_after;
    int32_t release_timeout_completion_early_returns;
    int32_t session5_completion_weekend_launcher_events;
    uint8_t session5_completion_context_depth_after;
    int32_t session5_completion_early_returns;
    int32_t mode4_completion_gate_reads;
    int32_t mode4_completion_events;
    int32_t mode4_completion_timer_stop_calls;
    int32_t mode4_completion_session_complete_events;
    int32_t mode4_completion_race_reprepare_events;
    uint8_t mode4_completion_context_depth_after;
    int32_t mode4_completion_early_returns;
    int32_t frame_order_sorts;
    int32_t frame_order_active_cars;
    int32_t frame_order_swaps;
    int32_t pre_scan_index_writes;
    int32_t release_countdowns;
    int32_t release_triggers;
    int32_t release_positioning_calls;
    int32_t release_prepare_calls;
    int32_t release_positioned_cars;
    int32_t release_prepared_cars;
    int32_t release_team_rotations;
    int32_t release_finished;
    int32_t network_car_packet_calls;
    int32_t network_car_packet_scan_events;
    int32_t network_car_packet_included_count;
    uint32_t network_car_packet_length;
    int32_t network_car_packet_root_calls;
    int32_t network_car_packet_root_entered;
    int32_t network_car_packet_root_early;
    uint32_t network_car_packet_root_payload_len;
    uint32_t network_car_packet_root_recipient_first;
    uint32_t network_car_packet_root_recipient_last;
    uint32_t network_car_packet_root_send_mask;
    int32_t network_weather_action_events;
    int32_t network_weather_action_send_calls;
    int32_t qualifying_results_calls;
    int32_t qualifying_classification_calls;
    int32_t qualifying_exact_matches;
    int32_t qualifying_fallback_matches;
    int32_t qualifying_status_counts[3];
    int32_t qualifying_event_calls;
    int32_t qualifying_event_messages;
    int32_t qualifying_event_queue_pushes;
    int32_t qualifying_event_last_resource;
    int32_t qualifying_event_last_car;
    int32_t release_seat;
    int32_t release_team;
    int32_t release_car;
    int32_t safety_random_rolls;
    int32_t safety_stage_writes;
    int32_t safety_helper_calls;
    int32_t safety_commentary_ticks;
    int32_t safety_commentary_events;
    int32_t safety_car_steps;
    int32_t safety_car_commentary_events;
    int32_t safety_car_terminal_writes;
    int32_t scanned_slots;
    int32_t selected_cars;
    int32_t skipped_cars;
    int32_t action_counts[8];
    int32_t select_zero_random_rolls;
    int32_t zero_helper_events;
    int32_t driver_speed_steps;
    int32_t driver_helper_calls;
    int32_t lap_clock_steps;
    int32_t qualifying_insert_events;
    int32_t qualifying_last_position;
    int32_t qualifying_table_count;
    int32_t qualifying_completion_events;
    int32_t qualifying_completion_word_writes;
    int32_t qualifying_best_copies;
    int32_t qualifying_current_record_copies;
    int32_t qualifying_driver_copies;
    int32_t qualifying_season_record_copies;
    int32_t qualifying_resource_id;
    int32_t qualifying_resource_load_calls;
    int32_t qualifying_format_events;
    int32_t qualifying_icon_events;
    int32_t qualifying_commentary_events;
    int32_t qualifying_commentary_rand_calls;
    char qualifying_commentary_sound[256];
    int32_t qualifying_fia_message_events;
    int32_t qualifying_fia_direct_events;
    int32_t qualifying_network_packet_events;
    int32_t qualifying_network_packet_length;
    int32_t lap_message_image_draw_calls;
    int32_t lap_message_rectangle_update_calls;
    int32_t lap_message_consumer_calls;
    int32_t lap_message_kind;
    int32_t lap_message_resource_id;
    int32_t lap_message_resource_length;
    int32_t lap_message_resource_hook_calls;
    int32_t lap_message_driver_name_length;
    int32_t lap_message_text_glyph_writes;
    int32_t lap_raw_wear_applied;
    int32_t lap_raw_wear_rand_calls;
    int32_t lap_pre_service_queue_events;
    int32_t lap_pre_service_display_events;
    int32_t lap_pre_service_display_target;
    int32_t lap_pre_service_display_first_arg;
    int32_t lap_pre_service_display_second_arg;
    int32_t lap_raw_wear_last_car;
    int32_t lap_raw_wear_last_lap;
    int32_t lap_post_tail_calls;
    int32_t lap_post_tail_rand_calls;
    int32_t lap_post_tail_desire_raises;
    int32_t lap_post_tail_pit_schedules;
    int32_t lap_post_tail_safety_events;
    int32_t lap_post_tail_end_hooks;
    int32_t lap_post_tail_ui_batch_calls;
    int32_t lap_post_tail_ui_text_updates;
    int32_t lap_post_tail_ui_cycle_draws;
    int32_t lap_post_tail_ui_restores;
    int32_t scan_lap_completion_events;
    int32_t lap_clock_half_seconds;
    int32_t lap_clock_retirements;
    int32_t lap_clock_message_events;
    int32_t lap_clock_network_events;
    int32_t session_timer_steps;
    int32_t session_time_ups;
    int32_t timer_retired_cars;
    int32_t mode4_predispatch_steps;
    int32_t mode4_state85_exits;
    int32_t mode4_notification_rolls;
    int32_t mode4_notification_events;
    int32_t mode4_maneuver_rolls;
    int32_t mode4_maneuver_events;
    int32_t mode4_commentary8_events;
    int32_t mode4_commentary10_events;
    int32_t pit_swerve_checks;
    int32_t pit_swerve_entries;
    int32_t pit_swerve_queue_calls;
    int32_t pit_swerve_queue_pushes;
    int32_t pit_swerve_queue_car;
    int32_t pit_swerve_queue_code;
    int32_t pit_swerve_radio_calls;
    int32_t pit_swerve_radio_log_appends;
    int32_t pit_swerve_radio_fia_local_display_events;
    int32_t pit_swerve_radio_fia_popup_events;
    int32_t pit_swerve_radio_fia_popup_length;
    int32_t pit_swerve_radio_fia_direct_events;
    int32_t pit_swerve_radio_fia_existing_popup_close_events;
    int32_t pit_swerve_radio_car;
    int32_t pit_swerve_radio_bytes;
    int32_t state8c_timeout_events;
    int32_t state8c_crash_effect_events;
    int32_t state8c_crash_effect_x;
    int32_t state8c_crash_effect_y;
    int32_t state8c_severe_events;
    int32_t state8c_severe_queue17_events;
    int32_t state8c_substitution_queue18_events;
    int32_t state8c_replacement_missing_queue19_events;
    int32_t state8c_replacement_no_spare_queue10_events;
    int32_t state8c_replacement_triggered_events;
    int32_t state8c_component_damage_events;
    int32_t state8c_component_damage_cost;
    int32_t state8c_component_damage_repair_events;
    int32_t state8c_component_damage_insufficient_events;
    int32_t state8c_component_damage_queue1a_events;
    int32_t state8c_radio_fia_existing_popup_close_events;
    int32_t pit_queue_append_events;
    int32_t pit_queue_last_car_index;
    int32_t clock_tick_increments;
    int32_t clock_periodic_helper_calls;
    int32_t clock_minute_rollovers;
    int32_t clock_backup_events;
    int32_t clock_race_control_clears;
    int32_t clock_weather_display_steps;
    int32_t clock_weather_display_commentary_events;
    int32_t clock_weather_display_commentary_form;
    int32_t clock_weather_random_rolls;
    int32_t clock_weather_changes;
    int32_t clock_weather_network_messages;
    int32_t clock_weather_mirror_writes;
    int32_t clock_weather_config_events;
    int32_t clock_weather_commentary_events;
    int32_t clock_weather_commentary_forms[4];
    int32_t clock_weather_refresh_events;
    int32_t clock_message_display_calls;
    int32_t clock_message_display_empty_helper_calls;
    int32_t clock_message_display_count_after;
    int32_t clock_message_display_kind;
    int32_t clock_message_display_dispatch_events;
    int32_t clock_message_display_resource_id;
    int32_t clock_message_display_resource_length;
    int32_t clock_message_display_resource_hook_calls;
    int32_t clock_message_display_image_draw_calls;
    int32_t clock_message_display_rectangle_update_calls;
    int32_t clock_message_display_driver_name_length;
    int32_t clock_message_display_text_glyph_writes;
    int32_t tail_screen_gate_reads;
    int32_t tail_shutdown_flag_steps;
    int32_t tail_shutdown_close_events;
    int32_t tail_network_player_scans;
    int32_t tail_player_disconnect_events;
    int32_t tail_player_message_events;
    int32_t tail_checked_player_index;
    int32_t tail_marked_slot_index;
    int32_t tail_player_message_args[3];
    int32_t tail_presenter_events;
    int32_t tail_inactive_gate_reads;
    int32_t tail_inactive_primary_events;
    int32_t tail_inactive_fallback_events;
    int32_t tail_final_ui_events;
    int32_t tail_final_ui_lookup_result;
    int32_t tail_interactive_shutdown_steps;
    int32_t tail_interactive_close_events;
    int32_t tail_interactive_menu_events;
} gpm2_race_frame_tick_out_t;

/* Zero-active-car network completion branch of FUN_0048b350. Oracle ordering
   is FUN_004f8970 followed by FUN_004fc400(0). The implemented FUN_004fc400
   head performs both FUN_00487760 calls, word 0x0066e508 bit 0x20,
   stride-64 control flag clears and the FUN_004f7d80 capture; its remaining
   tail is counted as a controlled boundary. */
int32_t gpm2_race_network_completion_step(const gpm2_race_network_completion_in_t *in,
                                          gpm2_race_frame_tick_out_t *out);

/* Mode-two empty-field completion branch of FUN_0048b350. The oracle ordering
   is FUN_00487760, byte 0x0067db2a clear, FUN_00494020, the conditional
   resource-0x2404/0x2418 FUN_00531b00 message, a second FUN_00487760,
   FUN_004f8970, then the small FUN_004a8f00 tail. That tail performs
   FUN_004f50e0(0), the FUN_004ab0e0 results-output control flow and
   word 0x00651b48=1 in oracle order. */
int32_t gpm2_race_mode2_empty_completion_step(const gpm2_race_release_completion_in_t *in,
                                              gpm2_race_mode2_completion_out_t *out);

/* Pre-scan DAT_00651474 timeout completion branch of FUN_0048b350. The oracle
   ordering differs from the empty-field branch: FUN_00494020 precedes the
   byte-0x0067db2a clear, resource 0x2417 is the timeout body, and the mode-two
   tail includes semantic FUN_004a8f30(0) state ownership before FUN_004a8f00. */
int32_t gpm2_race_results_output4ab0e0(
    const gpm2_race_results_output4ab0e0_in_t *in,
    gpm2_race_results_output4ab0e0_out_t *out);

int32_t gpm2_race_results_screen_setup4a8f30(
    const gpm2_race_results_screen_setup4a8f30_in_t *in,
    gpm2_race_results_screen_setup4a8f30_out_t *out);

int32_t gpm2_race_release_timeout_completion_step(uint8_t session_kind,
                                                  const gpm2_race_release_completion_in_t *in,
                                                  gpm2_race_release_timeout_out_t *out);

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
    int32_t zero_helper_events;
    int32_t zero_helper_form;
    int32_t zero_helper_value;
    int32_t driver_speed_steps;
    gpm2_race_driver_speed_out_t driver_speed;
    int32_t driver_helper_calls;
} gpm2_race_frame_select_out_t;

typedef struct {
    const uint8_t *cars_flat;
    const uint8_t *driver_records;
} gpm2_race_zero_roll_in_t;

typedef struct {
    int32_t scanned_cars;
    int32_t participants;
    int32_t retired_count;
    int32_t active_count;
    int32_t random_rolls;
    int32_t helper_events;
    int32_t helper_form;
    int32_t helper_value;
    int32_t helper_values[3];
} gpm2_race_zero_roll_out_t;

int32_t gpm2_race_zero_roll_helper(const gpm2_race_zero_roll_in_t *in,
                                   gpm2_rng_t *rng,
                                   gpm2_race_zero_roll_out_t *out);

int32_t gpm2_race_frame_select_car(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                   const int16_t *order_words,
                                   uint8_t *visited_bytes,
                                   int32_t scan_index,
                                   int32_t scan_count,
                                   const uint8_t *driver_records,
                                   const gpm2_race_driver_speed_in_t *driver_speed_in,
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

typedef struct {
    int32_t positioned;
    int32_t pitbox;
    int32_t lane_position;
    int32_t lane_counter;
} gpm2_race_pitbox_positioning_out_t;

/* FUN_004a1f20. Resolves team/seat to a car index; inactive cars substitute
   the supplied focus-car word exactly as the oracle helper does. */
int32_t gpm2_race_seat_scan50bbd0(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                     int32_t team, int32_t start);
int32_t gpm2_race_team_car_resolution(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                      int32_t seat,
                                      int32_t team,
                                      int16_t focus_car);

typedef struct {
    uint8_t *team_records;
    int16_t focus_car;
    uint32_t network_mode;
    uint32_t network_secondary;
} gpm2_race_seat_mapping526e60_in_t;

typedef struct {
    int32_t local_scan_entered;
    int32_t team_scans;
    int32_t rotation_calls;
    int32_t seat_writes;
    int32_t focus_restored;
    int32_t network_packet_bytes;
    int32_t network_send_calls;
} gpm2_race_seat_mapping526e60_out_t;

/* FUN_00526e60. Produces the signed inverse team/seat-to-car map at team
   record bytes +0xaf1..+0xaf3. The network peer-transfer bytes are counted;
   the lower transport remains a controlled boundary. */
int32_t gpm2_race_seat_mapping526e60(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                     const gpm2_race_seat_mapping526e60_in_t *in,
                                     gpm2_race_seat_mapping526e60_out_t *out);

/* FUN_0051f4e0 pit-box positioning. Uses the fixed TRD pit-lane rows,
   per-team pit-box row table and pit-lane length scalar. Returns 1 for a
   valid controlled positioning and -1 for controlled-input failure. */
int32_t gpm2_race_pitbox_positioning(uint8_t *car,
                                      const gpm2_track_t *track,
                                      int32_t team_index,
                                      gpm2_race_pitbox_positioning_out_t *out);

typedef struct {
    const uint8_t *stall_bytes;
    const int16_t *ttd_words;
    const gpm2_track_t *track;
    uint32_t active_flag;
    uint32_t active_car;
} gpm2_race_stalled_restore_in_t;

typedef struct {
    int32_t scanned_cars;
    int32_t restored_cars;
    int32_t positioning_calls;
    uint32_t active_flag;
    uint32_t active_car;
} gpm2_race_stalled_restore_out_t;

typedef struct {
    int32_t header_writes;
    int32_t tail_sentinel_writes;
    int32_t cleared_fields;
} gpm2_race_message_history_init52bc30_out_t;

/* FUN_0052bc30. Initializes the race message-history table. The oracle's
   second sentinel loop has its body outside the loop, so only index 39
   (table+0x58) is written; preserve that exact layout bug. */
int32_t gpm2_race_message_history_init52bc30(uint8_t table[0x126],
                                             gpm2_race_message_history_init52bc30_out_t *out);

typedef struct gpm2_race_message_history52e690_in_t {
    uint8_t (*cars)[GPM2_RACE_CAR_RECORD_SIZE];
    const uint8_t *team_records;
    uint8_t *table;
    uint8_t session_kind;
    uint32_t network_mode;
    uint32_t network_secondary;
    uint8_t network_active_byte;
    int16_t tick_word;
} gpm2_race_message_history52e690_in_t;

typedef struct {
    int32_t network_send_calls;
    int32_t network_send_args[5];
    int32_t close_chain_calls;
    int32_t history_copies;
    int32_t history_writes;
    int32_t final_helper_calls;
    int32_t final_helper_args[2];
} gpm2_race_message_history52e690_out_t;

/* FUN_0052e690. Race-mode message-history insertion. Network forwarding
   and the close/render helpers are counted boundaries; the table shift,
   record words, count cap and final helper ordering are genuine. */
int32_t gpm2_race_message_history52e690(int32_t message_kind,
                                        int32_t car_index,
                                        int32_t other_index,
                                        const gpm2_race_message_history52e690_in_t *in,
                                        gpm2_race_message_history52e690_out_t *out);


typedef struct {
    int32_t redraw;
    uint32_t network_mode;
    uint8_t session_kind;
    uint8_t control_bank;
    uint8_t mode_byte6e8ef0;
    uint8_t *controls;
    uint32_t control_count;
    uint32_t dword6e932c;
} gpm2_session_dynamic_controls481810_in_t;

typedef struct {
    int32_t lookup46_index;
    int32_t start_index;
    int32_t lane;
    int32_t rows;
    int32_t visible_rows;
    int32_t type4_rows;
    int32_t hidden_rows;
    int32_t row_indices[5];
    int32_t row_types[5];
    int32_t row_ids[5];
    int32_t row_images[5];
    int32_t row_draw_modes[5];
    uint32_t row_flags[5];
    int32_t initial_copy_calls;
    int32_t row_refresh_calls;
    int32_t row_redraw_calls;
    int32_t hide_calls;
    int32_t network_anchor_hide_calls;
    int32_t finalize_prepare_calls;
    int32_t finalize_lookup_calls;
    int32_t finalize_paint_calls;
    int32_t tail_calls;
} gpm2_session_dynamic_controls481810_out_t;

/* FUN_00481810. Dynamic session-control producer. The oracle locates the
   control whose id/metadata is 0x46, then rewrites the following five
   stride-64 control records from parallel three-by-five tables selected by
   network mode, session kind and bank byte 0x64604e. In the single-player
   race lane bank two row zero becomes the visible id-0x1a race-screen
   control. Render helpers are counted boundaries; record type/id/sprite
   fields and the visibility bit are genuine oracle-layout mutations. */
int32_t gpm2_session_dynamic_controls481810(const gpm2_session_dynamic_controls481810_in_t *in,
                                            gpm2_session_dynamic_controls481810_out_t *out);

typedef int32_t (*gpm2_race_screen_registration_hook52bd30)(void *user);

typedef struct {
    uint8_t *team_records;
    uint8_t *table;
    int16_t focused_team;
    int16_t *focused_copy;
    uint32_t career_source_dword;
    uint32_t *career_copy_dword;
    uint32_t *clear_dword;
    uint16_t *mode_word;
    uint16_t *freeze_word;
    uint32_t network_mode;
    uint32_t network_secondary;
    int32_t palette_black;
    const gpm2_timer_cleanup_in_t *media_cleanup;
    gpm2_race_screen_registration_hook52bd30 registration_hook;
    void *registration_user;
} gpm2_race_screen_transition52bd30_in_t;

typedef struct {
    int32_t seat_mapping_calls;
    int32_t cleanup_calls;
    int32_t palette_probe_calls;
    int32_t palette_fade_calls;
    int32_t resource_copy_calls;
    int32_t registration_boundary_calls;
    int32_t registration_hook_calls;
    int32_t control_middle_boundaries;
    int32_t tail_helper_calls;
    int32_t header_values[3];
    int32_t header_compacted;
    gpm2_timer_cleanup_out_t media_cleanup;
    uint32_t registration_callbacks[3];
} gpm2_race_screen_transition52bd30_out_t;

/* FUN_0052bd30. The genuine head seeds the three race-screen header words
   from the focused team's signed inverse seat map (with the oracle's
   second-entry compaction), clears dword 0x71be78, copies the career
   pointer, selects mode word seven and finishes by clearing word
   0x66d40a and raising message-history gate word 0x67d9d6. When supplied,
   media_cleanup executes the byte-pinned FUN_004edd10(0) close composition
   at its oracle point immediately before the career-pointer copy. The large
   control-construction middle and rendering helpers remain counted
   controlled boundaries; the control-registration point is exposed as a
   caller hook so the boot shell can run the genuine FUN_0044e0e0 state. */
int32_t gpm2_race_screen_transition52bd30(const gpm2_race_screen_transition52bd30_in_t *in,
                                          gpm2_race_screen_transition52bd30_out_t *out);

typedef struct {
    uint32_t screen_state54df34;
    uint32_t network_mode;
    uint32_t network_secondary;
    uint8_t *table;
} gpm2_menu_mode_branch52bcb0_semantic_in_t;

typedef struct {
    int32_t session_screen_calls;
    int32_t network_close_calls;
    int32_t queue_event_calls;
    int32_t transition_calls;
    int32_t network_exit;
} gpm2_menu_mode_branch52bcb0_semantic_out_t;

/* FUN_0052bcb0. Selects the ordinary session screen when dword 0x54df34
   is clear; otherwise emits the network close/message-queue boundaries and
   either enters FUN_0052bd30 or, for a network client, clears the
   message-history gate and exits. */
int32_t gpm2_menu_mode_branch52bcb0_semantic(const gpm2_menu_mode_branch52bcb0_semantic_in_t *in,
                                             gpm2_menu_mode_branch52bcb0_semantic_out_t *out);

typedef struct {
    const uint8_t *driver_records;
    int32_t driver_record_count;
    const int16_t *ttd_words;
    const gpm2_track_t *track;
    uint8_t *stall_bytes;
    uint16_t *commentary_words651250;
    uint32_t *lookahead_active;
    uint32_t *lookahead_car;
    uint8_t session_kind;
    uint32_t network_mode;
    int16_t local_message_gate;
    const gpm2_race_message_history52e690_in_t *message_history;
} gpm2_race_stall_producer_in_t;

typedef struct {
    int32_t scanned_cars;
    int32_t random_rolls;
    int32_t triggered;
    int32_t stall_car;
    int32_t mode5_branch;
    int32_t mode4_branch;
    int32_t resource_loads;
    uint16_t resource_ids[3];
    int32_t driver_name_lookups;
    int32_t sprintf_calls;
    int32_t incident_helper_calls;
    int32_t draw_calls;
    int32_t pit_positioning_calls;
    int32_t event_helper_calls;
    int32_t event_args[3];
    int32_t network_message_calls;
    int32_t local_message_calls;
    gpm2_race_message_history52e690_out_t message_history;
} gpm2_race_stall_producer_out_t;

/* FUN_0051eff0. Scans the active cars once per session-start lane and
   produces at most one driver-error/stall event. Random rolls still occur
   for every eligible car after the first successful event; only the event
   side effects are suppressed. Resource loading, driver-name formatting,
   incident presentation and network/local display are counted boundaries;
   message-history storage is genuine through FUN_0052e690. */
int32_t gpm2_race_stall_producer51eff0(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                       const gpm2_race_stall_producer_in_t *in,
                                       gpm2_rng_t *rng,
                                       gpm2_race_stall_producer_out_t *out);

/* FUN_0051f7a0. Clears the 39 stall flag bytes and lookahead-active
   dword; the lookahead car index is deliberately left untouched. */
int32_t gpm2_race_stalled_flags_clear51f7a0(uint8_t stall_bytes[GPM2_RACE_CAR_COUNT],
                                            uint32_t *active_flag);

/* FUN_0051f690. Rebuilds stalled-car pit-lane state from the 39 oracle
   stall flag bytes. The scan deliberately continues after a match, so the
   last flagged car owns the global lookahead index. */
int32_t gpm2_race_stalled_car_restore51f690(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                            const gpm2_race_stalled_restore_in_t *in,
                                            gpm2_race_stalled_restore_out_t *out);

/* FUN_00489aa0/FUN_00489dd0 non-race release pair. Network/user-interface
   message bodies remain counted controlled boundaries; the car/table writes
   are genuine. Return 1 when a car was selected, 0 for the oracle no-car exit
   and -1 for controlled-input failure. */
int32_t gpm2_race_release_positioning489aa0(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                            const gpm2_track_t *track,
                                            int32_t seat,
                                            int32_t team,
                                            uint8_t session_kind,
                                            const gpm2_race_release_helper_in_t *in,
                                            gpm2_race_release_positioning_out_t *out);
int32_t gpm2_race_release_prepare489dd0(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                        int32_t seat,
                                        int32_t team,
                                        uint8_t session_kind,
                                        uint16_t network_flags,
                                        const gpm2_race_release_helper_in_t *in,
                                        gpm2_race_release_prepare_out_t *out);

/* FUN_0048b350 non-race release-countdown/team-rotation slice. */
int32_t gpm2_race_release_rotation_tick(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                        uint8_t session_kind,
                                        const gpm2_race_release_rotation_in_t *in,
                                        gpm2_race_release_rotation_out_t *out);

typedef struct {
    int32_t cars_scanned;
    int32_t active_initialized;
    int32_t inactive_marked;
    int32_t weather_reset_cars;
    int32_t nonrace_initialized;
    int32_t setup_helper_calls;
    int32_t setup_helper_executed;
    int32_t tyre_helper_calls;
    int32_t tail_reset_cars;
    int32_t release_ai_team_count;
    int32_t release_base_interval;
    int32_t release_interval;
    int32_t release_countdown;
    int32_t release_current_team;
    int32_t release_team_count;
    int32_t release_seat_phase;
    int32_t release_order_index;
    uint8_t release_team_order[16];
    int32_t car_bound;
    int32_t network_lane;
    int32_t network_limit;
    int32_t network_tail_reset_cars;
} gpm2_race_session_race_init_out_t;

typedef struct {
    int32_t defaulted_cars;
    int32_t applied_rows;
} gpm2_race_qualifying_results_out_t;

/* FUN_004877e0: copy the ordered qualifying timing rows into car best-lap
   minute/second/fraction words and grid-order word +0x502. The oracle first
   writes every car's grid word to sentinel 0x27. Its later penalty/sorting
   block is byte-pinned but unreachable because the row-copy loop exit jumps
   directly to the function epilogue; preserve that observable behaviour by
   not performing those dead writes here. Returns 1 on success and -1 for
   invalid controlled input. */
int32_t gpm2_race_qualifying_results_apply4877e0(
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
    const gpm2_timing_table_t *table,
    gpm2_race_qualifying_results_out_t *out);

/* FUN_004fceb0 message case 0x61: apply an ordered car-index payload
   to grid word +0x502, best lap +0x4fc, flag +0x504 and participation
   byte +0x514. Returns the number of applied cars, or -1 for invalid
   controlled input. The surrounding screen/network branches remain outside
   this deterministic mutation slice. */
int32_t gpm2_race_grid_order_case61_apply(
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
    const uint8_t *payload,
    uint32_t payload_capacity);

/* FUN_00489540 participation predicate over the oracle car/career tables.
   Returns 1 when the car's team, driver, reserve-seat constraints, contract
   word and availability byte all admit participation, 0 when rejected and
   -1 for missing controlled table inputs. */
int32_t gpm2_race_participation_eligibility489540(
    const uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
    int32_t car_index,
    const uint8_t *team_records,
    const uint8_t *driver_records,
    const uint8_t *component_table);

/* FUN_004417d0: scan the seventy-eight stride-174 driver records for the
   first matching team byte +1 and seat byte +2. Returns the one-based index,
   or zero when no seat occupant exists. */
int32_t gpm2_race_driver_scan4417d0(const uint8_t *driver_records,
                                    int32_t team,
                                    int32_t seat);

typedef struct {
    uint8_t *session_team_records;
    const uint8_t *network_team_bytes66d3e0;
    uint16_t *car_bound66d26a;
    uint16_t *timing_words651250;
    int16_t focus_team6dc7e0;
    const uint8_t *team_records;
    const uint8_t *driver_records;
    const uint8_t *component_table;
} gpm2_race_network_prepare487180_in_t;

typedef struct {
    int32_t cars_scanned;
    int32_t driver_lookup_calls;
    int32_t resolved_drivers;
    int32_t network_team_matches;
    int32_t eligibility_calls;
    int32_t eligible_cars;
    int32_t inactive_cars;
    int32_t timing_rows_written;
    int32_t car_bound;
} gpm2_race_network_prepare487180_out_t;

/* FUN_00487180 network/direct-session preparation. The oracle rebuilds all
   39 car team/seat/driver assignments, admits only cars belonging to the four
   network player team bytes through the FUN_00489540 predicate, and mirrors
   driver/team plus five zero words into the seven-word-per-car table at
   0x00651250. Session backing uses the oracle 0x006515b0 record base: words
   +0x06/+0x08 are the seat limits and word +0x24 is the branch word. */
int32_t gpm2_race_network_prepare487180(
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
    const gpm2_race_network_prepare487180_in_t *in,
    gpm2_race_network_prepare487180_out_t *out);

typedef struct {
    const int16_t *ttd_words;
    const uint8_t *session_flag_bytes;
    const uint8_t *table680f90;
    const uint8_t *table6907e0;
    uint8_t *car_word_rows;
    const gpm2_track_t *track;
} gpm2_race_setup_init48a090_in_t;

typedef struct {
    int32_t position_writes;
    int32_t pitbox_positioning_calls;
    int32_t setup_word_pairs;
    int32_t timing_words_cleared;
    int32_t sample_blocks_cleared;
    int16_t ordering_write;
} gpm2_race_setup_init48a090_out_t;

/* FUN_0048a090 per-car non-race setup initialisation. The two component
   tables and the four session flag bytes remain controlled inputs. The
   positioning table is the genuine TTD word table at 0x00638bb0. */
typedef struct {
    int32_t eligible;
    int32_t rejected;
} gpm2_race_baseline_eligibility_out_t;

int32_t gpm2_race_baseline_eligibility488930(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                              uint8_t *session_table_base,
                                              const uint8_t *team_records,
                                              const uint8_t *driver_records,
                                              const uint8_t *component_table,
                                              gpm2_race_baseline_eligibility_out_t *out);

int32_t gpm2_race_setup_initialize48a090(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                         int32_t car_index,
                                         uint8_t session_kind,
                                         const gpm2_race_setup_init48a090_in_t *in,
                                         gpm2_race_setup_init48a090_out_t *out);

int32_t gpm2_race_session_race_init486220(uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE],
                                          uint8_t session_kind,
                                          uint16_t network_flags,
                                          uint8_t weather_reset_byte,
                                          int16_t track_length,
                                          const uint8_t team_control_bytes[GPM2_RACE_TEAM_COUNT],
                                          int8_t weather_a,
                                          int8_t weather_b,
                                          const gpm2_race_setup_init48a090_in_t *setup_init,
                                          gpm2_race_session_race_init_out_t *out);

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

typedef struct gpm2_race_commentary_dispatch_in_t{
 uint8_t *sound_5caf70;uint8_t *overflow_61b260;uint32_t dword_7191ec;
 uint32_t variant_719388;uint32_t variant_71938c;uint32_t variant_719390;uint32_t variant_719394;uint32_t variant_719398;uint32_t variant_71939c;uint32_t variant_7193a0;uint32_t variant_7193a4;uint32_t variant_7193a8;uint32_t *variants_719388;
 uint16_t word_67d9d6;uint16_t word_66d40a;uint8_t byte_66dc37;uint32_t network_mode_57b2ee;uint32_t network_flag_57b2e6;uint16_t sound_flags_6b4754;uint32_t playback_state_5caf60;gpm2_rng_t *rng;
}gpm2_race_commentary_dispatch_in_t;
typedef struct{
 int32_t entered;int32_t case_reached;int32_t terminal_reached;int32_t network_forward_events;uint32_t network_forward_args[6];int32_t playback_events;uint32_t playback_args[2];int32_t sleep_events;char sleep_label[32];uint32_t playback_state_5caf60;uint32_t variants[9];uint8_t overflow_61b260;uint32_t flags_after;int32_t rand_calls;int32_t effective_arg3;char sound_result[256];
}gpm2_race_commentary_dispatch_out_t;
typedef struct{uint8_t *busy_71be94;uint32_t *gate_57b2ee;uint8_t *command_6510d0;uint32_t *dword_5caf60;uint32_t *command_count_66e50c;uint8_t *framebuffer;uint8_t *background;}gpm2_race_command_cleanup_in_t;
typedef struct{int32_t entered;int32_t delay_calls;int32_t prep_calls[5];int32_t command14_calls[2];int32_t command_range_calls[8];int32_t tail_calls[3];int32_t dword_writes;int32_t command_count_writes;int32_t framebuffer_restore_result;int32_t framebuffer_restore_bytes;}gpm2_race_command_cleanup_out_t;
int32_t gpm2_race_command_cleanup(const gpm2_race_command_cleanup_in_t *in,gpm2_race_command_cleanup_out_t *out);

typedef void (*gpm2_timer_lane_register_hook)(uint32_t callback,int32_t divisor,void *user);
typedef struct gpm2_race_command_processor_in_s{uint32_t *command_index_647488;uint8_t *command_6510d0;uint8_t *color_6dd4f8;const uint8_t *command_entries;int32_t command_entry_count;int32_t command_entry_capacity;const uint8_t *car_records;const uint8_t *team_records;const uint8_t *driver_records;const uint8_t *normal_driver_names;const uint8_t *special_driver_names;int32_t strcmp_result;int32_t fli_result;uint32_t hinstance_6f7348;uint32_t wing_source_6f7380;uint32_t wing_dest_6dacd0;const gpm2_ui_palette_rect_fill_in_t *palette_fill;const gpm2_ui_centered_text_draw_in_t *centered_text;gpm2_ui_bitblt_hook bitblt_hook;void *bitblt_user;const gpm2_race_commentary_dispatch_in_t *commentary_dispatch;const gpm2_media_play_open_in_t *media_open;uint32_t *media_active_5b03ec;char *filename_54df40;gpm2_resource_string_hook52e910 resource_string_hook;void *resource_string_user;gpm2_timer_lane_register_hook timer_lane_hook;void *timer_lane_user;}gpm2_race_command_processor_in_t;
typedef struct{int32_t duplicate_scan_events;int32_t duplicate_skips;int32_t command;int32_t command_args[2];int32_t first_team;int32_t second_team;int32_t filename_events;char filename[64];int32_t strcmp_events;int32_t fli_events;uint32_t fli_args[7];int32_t media_wrapper_result;int32_t media_wrapper_timer_events;uint32_t media_active_5b03ec;gpm2_media_play_open_out_t media_open;int32_t strcpy_events;int32_t loadstring_events;uint32_t resource_id;int32_t resource_string_result;char resource_text[256];char message_text[524];int32_t message_bytes;int32_t driver_name_events;int32_t driver_name_order[2];int32_t message_format_events;int32_t color_writes;int32_t palette_fill_events;int32_t palette_fill_args[5];int32_t palette_fill_result;gpm2_ui_palette_rect_fill_out_t palette_fill_detail;int32_t centered_text_events;int32_t centered_text_args[3];int32_t centered_text_result;gpm2_ui_centered_text_draw_out_t centered_text_detail;int32_t bitblt_events;uint32_t bitblt_args[8];int32_t bitblt_result;int32_t commentary_events;int32_t commentary_args[7];int32_t commentary_dispatch_result;gpm2_race_commentary_dispatch_out_t commentary_dispatch;}gpm2_race_command_processor_out_t;

typedef void (*gpm2_race_timer_stop_hook)(void *user);

typedef struct gpm2_race_frame_timer_stop_in_s {
    uint16_t *flags_66e508;
    uint32_t *field_66d3b8;
    uint32_t *field_638cf4;
    uint32_t redraw_callback_695f00;
    const gpm2_race_control_strip_redraw_in_t *strip_in;
    uint32_t *strip_deferred_flag;
    gpm2_race_timer_stop_hook timer_stop_hook;
    void *timer_stop_user;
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

struct gpm2_race_zero_event_queue_handler_in_s {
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
    void (*panel_open_hook)(void *user);
    void *panel_open_user;
    const gpm2_race_command_processor_in_t *command_processor;
    const gpm2_race_command_cleanup_in_t *command_cleanup;
};

struct gpm2_race_zero_event_queue_handler_out_s {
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
    gpm2_race_command_processor_out_t command_processor;
    int32_t helper518200_calls;
    int32_t command_cleanup_result;
    gpm2_race_command_cleanup_out_t command_cleanup;
};

/* FUN_00517190 zero-event-count command handler. The oracle's loop scaffolding
   has no reachable repeat edge: at most one command body executes, then both
   paths reach the epilogue. The command body requires backing input and composes genuine FUN_00517340
   for non-0x14 commands; lower media, FLI, drawing, resource and
   commentary boundaries remain exposed through the nested output. Returns 1
   when the main sequence is entered, 0 when an oracle gate exits first and -1
   for invalid controlled input. */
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


typedef struct{uint32_t restart_sound_5caf60;uint32_t last_music_index_61b258;uint32_t window_6e932c;}gpm2_race_commentary_title_in_t;
typedef struct{int32_t sleep_events;uint32_t sleep_arg;int32_t sprintf_events;int32_t setwindowtext_events;uint32_t setwindowtext_args[2];char title[128];}gpm2_race_commentary_title_out_t;
int32_t gpm2_race_commentary_sleep_tick(const gpm2_race_commentary_title_in_t *in,gpm2_race_commentary_title_out_t *out);
int32_t gpm2_race_commentary_sound_on_title(const gpm2_race_commentary_title_in_t *in,gpm2_race_commentary_title_out_t *out);
int32_t gpm2_race_commentary_sound_off_title(int32_t index,const gpm2_race_commentary_title_in_t *in,gpm2_race_commentary_title_out_t *out);

int32_t gpm2_race_commentary_dispatch(uint32_t type,uint32_t flags,int32_t arg3,int32_t arg4,int32_t arg5,int32_t arg6,int32_t arg7,const gpm2_race_commentary_dispatch_in_t *in,gpm2_race_commentary_dispatch_out_t *out);

typedef struct{uint8_t *sound_5caf70;uint8_t *overflow_61b260;}gpm2_race_commentary_digit_sound_in_t;
typedef struct{int32_t strcpy_events;int32_t strcat_events;int32_t itoa_events;int32_t append_mode;char filename[64];char sound_result[128];}gpm2_race_commentary_digit_sound_out_t;
int32_t gpm2_race_commentary_digit_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_and_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_fpits_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_pit_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_fover_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_ftyre_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_fspin_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_fblow_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_ftwoc_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_ftens_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_fcheq_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_false_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_stall_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_pass_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_weat_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_form_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_intro_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_ord_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_reti_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_early_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_midd_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_endd_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_send_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_rend_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_time_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_qual_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_seas_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_race_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_th_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_pos_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_number_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_lap_sound(int32_t value,int8_t append,int32_t lane,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_g_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_cost_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);
int32_t gpm2_race_commentary_t_sound(int32_t value,int8_t append,const gpm2_race_commentary_digit_sound_in_t *in,gpm2_race_commentary_digit_sound_out_t *out);

typedef struct{uint16_t mode_word_6b4754;uint32_t *current_5caf60;uint32_t *playback_61b258;uint8_t *sound_5caf70;int32_t loader_result;uint32_t *field_61b254;uint32_t field_61b248;uint32_t *field_7191ec;uint8_t *text_7192c0;uint8_t *text_7191f8;uint32_t window_6e932c;uint32_t *field_5cb114;uint8_t *header_5cb0e0;}gpm2_race_play_speech_in_t;
typedef struct{int32_t entered;int32_t loader_events;int32_t loader_args[3];int32_t copy_events;char text_7192c0[128];char text_7191f8[128];int32_t sendmessage_events;uint32_t sendmessage_args[4];int32_t helper38b0_events;int32_t buffer_helper_events;int32_t sleep_events;int32_t current_value;uint32_t playback_value;uint32_t field5cb114_value;}gpm2_race_play_speech_out_t;
int32_t gpm2_race_play_speech(int32_t sound_index,int32_t voice_index,const gpm2_race_play_speech_in_t *in,gpm2_race_play_speech_out_t *out);

typedef struct{uint16_t *device_7191f4;uint32_t *field_61b23c;}gpm2_race_speech_device_in_t;
typedef struct{int32_t helper38f0_events;int32_t device_command_events;uint32_t device_command_args[4];uint16_t device_value;uint32_t field_value;}gpm2_race_speech_device_out_t;
int32_t gpm2_race_speech_device_reset(const gpm2_race_speech_device_in_t *in,gpm2_race_speech_device_out_t *out);
int32_t gpm2_race_speech_device_close(const gpm2_race_speech_device_in_t *in,gpm2_race_speech_device_out_t *out);

typedef struct{uint16_t *device_7191f4;uint8_t *flag_5caf64;uint32_t *playback_61b258;uint32_t *current_5caf60;uint32_t *field_61b250;uint32_t *field_61b23c;uint16_t mode_word_6b4754;uint32_t window_6e932c;uint8_t *text_7191f8;}gpm2_race_speech_control_in_t;
typedef struct{int32_t device_command_events;uint32_t device_command_args[4];int32_t helper3770_events;uint32_t helper3770_args[3];int32_t reset_events;int32_t copy_events;int32_t sleep_events;uint16_t device_value;uint8_t flag_value;uint32_t playback_value;uint32_t current_value;uint32_t field_value;char text[128];}gpm2_race_speech_control_out_t;
int32_t gpm2_race_speech_device_mode_set(const gpm2_race_speech_control_in_t *in,gpm2_race_speech_control_out_t *out);
int32_t gpm2_race_speech_device_mode_clear(const gpm2_race_speech_control_in_t *in,gpm2_race_speech_control_out_t *out);
int32_t gpm2_race_speech_restart(const gpm2_race_speech_control_in_t *in,gpm2_race_speech_control_out_t *out);
int32_t gpm2_race_speech_terminate(const gpm2_race_speech_control_in_t *in,gpm2_race_speech_control_out_t *out);

typedef struct{uint16_t *device_7191f4;uint32_t *field_61b23c;uint32_t field_61b230;int32_t open_result;uint16_t opened_device;int32_t play_result;}gpm2_race_speech_play_in_t;
typedef struct{int32_t sleep_events;int32_t close_events;int32_t open_events;uint32_t open_args[4];int32_t play_events;uint32_t play_args[4];int32_t result;uint16_t device_value;uint32_t field_value;}gpm2_race_speech_play_out_t;
int32_t gpm2_race_speech_play(int32_t flags,uint32_t window,uint32_t text,const gpm2_race_speech_play_in_t *in,gpm2_race_speech_play_out_t *out);

typedef struct{int8_t mode_7191f0;uint8_t *destination_5cafe0;}gpm2_race_speech_path_in_t;
typedef struct{int32_t copy_events;int32_t append_events;char path[128];}gpm2_race_speech_path_out_t;
int32_t gpm2_race_speech_path_compose(const char *suffix,const gpm2_race_speech_path_in_t *in,gpm2_race_speech_path_out_t *out);

typedef struct{int32_t entered;}gpm2_race_speech_empty_out_t;
int32_t gpm2_race_speech_empty(gpm2_race_speech_empty_out_t *out);

typedef struct{int32_t forward_events;char filename[32];int32_t second_arg;}gpm2_race_speech_null_out_t;
int32_t gpm2_race_speech_null_sound(gpm2_race_speech_null_out_t *out);

typedef struct{uint16_t mode_word_6b4754;int32_t direct_open_result;int32_t fallback_open_result;}gpm2_race_wal_file_in_t;
typedef struct{int32_t direct_open_events;int32_t fallback_open_events;int32_t close_events;int32_t forward_events;uint32_t forward_flags;char path[128];int32_t result;}gpm2_race_wal_file_out_t;
int32_t gpm2_race_wal_file_dispatch(const char *filename,uint32_t flags,const gpm2_race_wal_file_in_t *in,gpm2_race_wal_file_out_t *out);

typedef struct{gpm2_rng_t *rng;int16_t selector_word_69eb24;uint32_t *playback_61b258;uint32_t current_5caf60;}gpm2_race_music_select_in_t;
typedef struct{int32_t rand_calls;uint32_t playback_value;int32_t selector;int32_t forward_events;int32_t sound_id;int32_t second_arg;int32_t sleep_events;}gpm2_race_music_select_out_t;
int32_t gpm2_race_music_select(const gpm2_race_music_select_in_t *in,gpm2_race_music_select_out_t *out);

typedef struct{uint32_t field_61b23c;uint32_t field_61b250;uint32_t playback_61b258;uint32_t current_5caf60;uint32_t last_61b25c;int32_t strcmp_result;uint32_t window_6e932c;}gpm2_race_music_advance_in_t;
typedef struct{int32_t helper3690_events;int32_t play_events;int32_t sound_id;int32_t icon_events;int32_t close_events;int32_t speech_play_events;}gpm2_race_music_advance_out_t;
int32_t gpm2_race_music_advance(const gpm2_race_music_advance_in_t *in,gpm2_race_music_advance_out_t *out);

typedef struct{const uint8_t *table_69f2a6;}gpm2_race_track_music_in_t;
typedef struct{int32_t selector;int32_t forward_events;int32_t sound_id;int32_t second_arg;}gpm2_race_track_music_out_t;
int32_t gpm2_race_track_music_select(uint32_t index,const gpm2_race_track_music_in_t *in,gpm2_race_track_music_out_t *out);

typedef struct{uint32_t *total_61b234;uint8_t *buffer_5cb0e0;uint32_t buffer_size;uint8_t *flag_5cafd4;const uint8_t *file_image;uint32_t file_size;int32_t open_result;}gpm2_race_sound_concat_in_t;
typedef struct{int32_t open_events;int32_t header_read_events;int32_t payload_read_events;int32_t close_events;uint32_t initial_total;uint32_t final_total;uint32_t rate;uint32_t base_field04;uint32_t base_field28;uint32_t base_field2c;uint32_t base_field34;uint8_t payload[16];int32_t result;}gpm2_race_sound_concat_out_t;
int32_t gpm2_race_sound_concat_file(int32_t sound_index,const char *path,int32_t voice_index,const gpm2_race_sound_concat_in_t *in,gpm2_race_sound_concat_out_t *out);

typedef struct{const uint8_t *image;uint32_t size;int32_t open_result;}gpm2_race_sound_file_t;
typedef struct{int8_t mode_7191f0;uint8_t *buffer_5cb0e0;uint32_t buffer_size;uint8_t *mix_5f3190;uint32_t mix_size;gpm2_race_sound_file_t files[8];}gpm2_race_sound_loader_in_t;
typedef struct{int32_t open_events;int32_t close_events;int32_t concat_calls;int32_t concat_results[8];uint32_t concat_rates[8];uint32_t final_total;uint32_t duration_61b248;uint8_t mixed[16];int32_t result;}gpm2_race_sound_loader_out_t;
int32_t gpm2_race_sound_load(int32_t sound_index,const char *sound_text,int32_t voice_index,const gpm2_race_sound_loader_in_t *in,gpm2_race_sound_loader_out_t *out);
typedef struct{const uint8_t *compressed;uint32_t compressed_len;}gpm2_race_sound_decode_in_t;
typedef struct{uint8_t output[1024];uint32_t output_len;int32_t result;}gpm2_race_sound_codec_out_t;
typedef struct{const uint8_t *raw;}gpm2_race_sound_encode_in_t;
int32_t gpm2_race_sound_decode(const gpm2_race_sound_decode_in_t *in,gpm2_race_sound_codec_out_t *out);
int32_t gpm2_race_sound_encode(const gpm2_race_sound_encode_in_t *in,gpm2_race_sound_codec_out_t *out);
typedef struct{uint32_t window_6e932c;uint32_t arg0;uint32_t device_61b23c;uint16_t mode_6b4754;uint16_t device_7191f4;int32_t media_result;int32_t helper4b81e0_result;int32_t helper4b3690_result;}gpm2_race_sound_media_in_t;
typedef struct{int32_t media539a80_events;uint32_t media539a80_args[6];int32_t media539a86_events;uint32_t media539a86_args[2];int32_t media539a8c_events;uint32_t media539a8c_args[4];uint32_t value_61b230_unknown;uint32_t playback_61b258;int32_t helper4b81e0_events;uint32_t helper4b81e0_args[1];int32_t helper4b3690_events;uint32_t helper4b3690_args[2];uint32_t second_arg_after;int32_t result;}gpm2_race_sound_media_out_t;
int32_t gpm2_race_media_initialize(const gpm2_race_sound_media_in_t *in,gpm2_race_sound_media_out_t *out);
int32_t gpm2_race_media_command3(uint32_t arg0,const gpm2_race_sound_media_in_t *in,gpm2_race_sound_media_out_t *out);
int32_t gpm2_race_sound_start(uint32_t arg0,uint32_t arg1,const gpm2_race_sound_media_in_t *in,gpm2_race_sound_media_out_t *out);
typedef struct{uint32_t index_69c994;uint32_t index_69c998;int32_t write_result;}gpm2_save_write_in_t;
typedef struct{int32_t write_events;uint32_t write_args[3];int32_t result;}gpm2_save_write_out_t;
int32_t gpm2_save_write_current(uint32_t handle,const gpm2_save_write_in_t *in,gpm2_save_write_out_t *out);
typedef struct{uint8_t old_record[144];uint8_t new_record[144];}gpm2_save_diff_in_t;
typedef struct{int32_t score;int32_t result;}gpm2_save_diff_out_t;
int32_t gpm2_save_diff_score(const gpm2_save_diff_in_t *in,gpm2_save_diff_out_t *out);
int32_t gpm2_save_extension_gps(char *path,char *out_path,uint32_t out_size);
typedef struct{int32_t input_handle;int32_t output_handle;uint32_t read_len;int32_t write_results[8];const uint8_t *raw;}gpm2_save_compress_in_t;
typedef struct{int32_t open_events;int32_t close_events;int32_t read_events;int32_t encode_events;int32_t write_events;uint32_t write_lens[8];uint8_t write_heads[8][4];uint32_t encoded_len;int32_t delete_events;int32_t result;}gpm2_save_compress_out_t;
int32_t gpm2_save_compress_write(const gpm2_save_compress_in_t *in,gpm2_save_compress_out_t *out);
typedef struct{uint32_t index_69c994;uint32_t index_69c998;uint8_t loaded_record[144];uint8_t current_record[144];uint32_t table_values[4];int32_t helper4c1760_result;int32_t helper459eb0_result;int32_t write_result;}gpm2_save_migrate_in_t;
typedef struct{int32_t read_events;uint32_t read_args[3];int32_t backup_copy_events;uint32_t table_copy_events;int32_t diffscore_events;int32_t helper4c1760_events;int32_t helper4c17b0_events;int32_t helper459eb0_events;int32_t helper46ee00_events;int32_t dialog_events;uint32_t dialog_resource;uint8_t migrated[144];int32_t restore_copy_events;int32_t result;}gpm2_save_migrate_out_t;
int32_t gpm2_save_migrate(uint32_t handle,const gpm2_save_migrate_in_t *in,gpm2_save_migrate_out_t *out);
typedef struct{uint16_t len1;uint16_t len2;uint32_t dynamic_destination;}gpm2_save_load_in_t;
typedef struct{int32_t read_events;uint8_t types[128];uint32_t lens[128];uint32_t addrs[128];int32_t helper4a7780_events;uint32_t helper_after_index;uint8_t byte_64604e;uint16_t word_645d02;int32_t result;}gpm2_save_load_out_t;
int32_t gpm2_save_load_table(uint32_t handle,const gpm2_save_load_in_t *in,gpm2_save_load_out_t *out);
typedef struct{int16_t index_645d00;uint32_t base_638ba8;int16_t record_value;uint8_t table_byte;}gpm2_save_indexed_lookup_in_t;
typedef struct{uint32_t record_offset;uint32_t record_addr;uint32_t table_offset;uint32_t table_addr;int32_t result;}gpm2_save_indexed_lookup_out_t;
int32_t gpm2_save_indexed_lookup(const gpm2_save_indexed_lookup_in_t *in,gpm2_save_indexed_lookup_out_t *out);
typedef struct{uint32_t key1;uint32_t key2;int16_t current_index;uint32_t base_638ba8;int16_t count_66d26a;int16_t current_field24;int16_t current_field22;uint8_t current_table_byte;int16_t record_field24[8];int16_t record_field22[8];uint8_t record_table_byte[8];}gpm2_save_conditional_read_in_t;
typedef struct{int32_t read_events;uint32_t read_lens[4];uint32_t read_addrs[4];int32_t dialog_events;int32_t gettext_events;uint32_t gettext_controls[2];int32_t scan_count;int32_t match_index;uint32_t current_record_addr;uint32_t current_table_addr;uint32_t match_record_base;uint32_t match_table_addr;int32_t result;}gpm2_save_conditional_read_out_t;
int32_t gpm2_save_conditional_read(uint32_t handle,const gpm2_save_conditional_read_in_t *in,gpm2_save_conditional_read_out_t *out);
typedef struct{int32_t write_results[40];}gpm2_save_write_table_in_t;
typedef struct{int32_t write_events;uint8_t types[40];uint32_t lens[40];uint32_t addrs[40];uint16_t header_values[2];int32_t failure_index;int32_t result;}gpm2_save_write_table_out_t;
int32_t gpm2_save_write_table(uint32_t handle,const gpm2_save_write_table_in_t *in,gpm2_save_write_table_out_t *out);
typedef struct{uint16_t dynamic_len1;uint32_t dynamic_destination;int32_t write_results[128];}gpm2_save_write_load_table_in_t;
typedef struct{int32_t write_events;uint8_t types[128];uint32_t lens[128];uint32_t addrs[128];uint16_t header_values[2];uint16_t fixed_len2;int32_t helper539c78_events;uint32_t helper_after_index;int32_t failure_index;int32_t result;}gpm2_save_write_load_table_out_t;
int32_t gpm2_save_write_load_table(uint32_t handle,const gpm2_save_write_load_table_in_t *in,gpm2_save_write_load_table_out_t *out);
typedef struct{int32_t key;int8_t values[78];}gpm2_table_lookup_in_t;
typedef struct{int32_t result;int32_t scanned;int32_t match_index;uint32_t table_base;uint32_t stride;}gpm2_table_lookup_out_t;
int32_t gpm2_lookup_6b3d31(const gpm2_table_lookup_in_t *in,gpm2_table_lookup_out_t *out);
int32_t gpm2_lookup_6ac4e1(const gpm2_table_lookup_in_t *in,gpm2_table_lookup_out_t *out);
int32_t gpm2_lookup_6ad151(const gpm2_table_lookup_in_t *in,gpm2_table_lookup_out_t *out);
int32_t gpm2_lookup_69d241(const gpm2_table_lookup_in_t *in,gpm2_table_lookup_out_t *out);
typedef struct{uint32_t key1;uint32_t key2;uint8_t first[78];uint8_t second[78];}gpm2_pair_lookup_in_t;
typedef struct{int32_t result;int32_t scanned;int32_t match_index;uint32_t table_base;uint32_t stride;}gpm2_pair_lookup_out_t;
int32_t gpm2_lookup_pair_6adb21(const gpm2_pair_lookup_in_t *in,gpm2_pair_lookup_out_t *out);
typedef struct{uint8_t byte_5ca008;uint32_t dword_5ca098;uint8_t byte_5ca182;}gpm2_commentary_reset_out_t;
void gpm2_commentary_reset(gpm2_commentary_reset_out_t *out);
typedef struct{uint32_t type;uint32_t arg1;uint32_t arg2;int32_t predicate_result;}gpm2_commentary_dispatch_in_t;
typedef struct{int32_t lane;int32_t reset_writes;int32_t predicate_events;int32_t write_events;uint32_t table;uint32_t args[3];}gpm2_commentary_dispatch_out_t;
void gpm2_commentary_event_dispatch(const gpm2_commentary_dispatch_in_t *in,gpm2_commentary_dispatch_out_t *out);
typedef struct{uint8_t gate_byte;uint8_t record_index;uint8_t first;uint8_t second;uint8_t third;int32_t trailing[10];}gpm2_commentary_event_write_in_t;
typedef struct{int32_t accepted;uint32_t record_offset;uint8_t bytes[3];int32_t stored_count;int32_t trailing[10];int32_t next_index;int32_t dword_increment_events;}gpm2_commentary_event_write_out_t;
void gpm2_commentary_event_write(const gpm2_commentary_event_write_in_t *in,gpm2_commentary_event_write_out_t *out);
int32_t gpm2_commentary_word_5b7960(int16_t value);
typedef struct{int16_t count;uint8_t key;int16_t values[16];}gpm2_commentary_predicate_in_t;
typedef struct{int32_t result;int32_t scanned;int32_t match_index;uint32_t match_offset;}gpm2_commentary_predicate_out_t;
int32_t gpm2_commentary_predicate_4e7850(const gpm2_commentary_predicate_in_t *in,gpm2_commentary_predicate_out_t *out);
typedef struct{uint32_t arg;int32_t helper_result;}gpm2_commentary_mode_in_t;
typedef struct{uint32_t call_args[2];int32_t result;}gpm2_commentary_mode_out_t;
int32_t gpm2_commentary_mode_zero(const gpm2_commentary_mode_in_t *in,gpm2_commentary_mode_out_t *out);
int32_t gpm2_commentary_mode_table(const gpm2_commentary_mode_in_t *in,gpm2_commentary_mode_out_t *out);
typedef struct{uint32_t arg;uint32_t table;int16_t word_645d02;int16_t table_count;uint32_t value_6e8ed0;}gpm2_commentary_mode_entry_in_t;
typedef struct{uint32_t stored_table;uint32_t stored_arg;uint32_t copied_value;int32_t grid_events;int32_t final_grid_events;uint32_t loader_args[3];uint32_t callbacks[3];int32_t ui4240_events;uint32_t ui4240_args[3][9];int32_t ui4800_events;uint32_t ui4800_args[2][5];int32_t mode_events;uint32_t mode_args[2];int32_t close450010_events;int32_t close44ead0_events;}gpm2_commentary_mode_entry_out_t;
void gpm2_commentary_mode_entry(const gpm2_commentary_mode_entry_in_t *in,gpm2_commentary_mode_entry_out_t *out);
typedef struct{uint8_t enable_6ba644;uint32_t command_715078;}gpm2_commentary_command_in_t;
typedef struct{int32_t helper4e82b0_events;int32_t helper4e8390_events;int32_t helper4e8320_events;int32_t dispatch_events;uint32_t dispatch_args[3];}gpm2_commentary_command_out_t;
void gpm2_commentary_command_callback(const gpm2_commentary_command_in_t *in,gpm2_commentary_command_out_t *out);
typedef struct{int32_t dispatch_events;uint32_t dispatch[64][3];int32_t formatter_events;uint32_t formatter[64][4];uint8_t byte_5b7980;}gpm2_commentary_command_loop_out_t;
void gpm2_commentary_command_loop_4e82b0(gpm2_commentary_command_loop_out_t *out);
void gpm2_commentary_command_loop_4e8320(gpm2_commentary_command_loop_out_t *out);
void gpm2_commentary_command_loop_4e8390(gpm2_commentary_command_loop_out_t *out);
typedef struct{uint8_t mode_6e8ef0;uint32_t index_715090;uint32_t index_717610;uint32_t table_a;uint32_t table_b;uint8_t flag_71ac70;uint8_t value_71ac74;int16_t word_645d02;int16_t table_count;uint32_t index_69c994;}gpm2_commentary_callback_in_t;
typedef struct{uint32_t selected;uint32_t case_key;int32_t lane;int32_t copy_events;uint8_t byte_71ac70;uint8_t byte_71ac6c;int32_t helper450270_events;int32_t helper40b0a0_events;int32_t helper4c3df0_events;int32_t helper4ce7e0_events;int32_t mode20_events;uint32_t mode20_args[2];int32_t mode90_events;uint32_t mode90_args[2];int32_t close_events;uint32_t index_out;int32_t menu_events;int32_t helper4d21d0_events;int32_t helper450ad0_events;}gpm2_commentary_callback_out_t;
void gpm2_commentary_mode_callback(const gpm2_commentary_callback_in_t *in,gpm2_commentary_callback_out_t *out);
typedef struct{uint32_t index_69c994;uint32_t table_5bb144;uint8_t flags_ec;int16_t value_e8;int32_t helper414580_result;int32_t loader_result;uint8_t position_byte;uint8_t page_byte;int16_t word_645d02;uint32_t event_first;int16_t word_716120;}gpm2_commentary_paint_in_t;
typedef struct{uint32_t record_offset;uint8_t byte_6dd4f8;int32_t lane;uint32_t command;uint32_t position_args[6];int16_t value_e8_out;int32_t format_events;uint32_t format_ids[2];int32_t loader_events;uint32_t draw_args[6];int32_t position;int32_t page;int32_t finance_events;uint32_t finance_args[4];uint32_t final4037b0[4];uint32_t final4039a0[4];}gpm2_commentary_paint_out_t;
void gpm2_commentary_paint_callback(const gpm2_commentary_paint_in_t *in,gpm2_commentary_paint_out_t *out);
typedef struct{uint32_t mode;uint32_t value;uint32_t callback;uint32_t value_6dc704;}gpm2_commentary_alt_init_in_t;
typedef struct{uint32_t stored_callback;uint8_t stored_mode;uint32_t stored_value;uint16_t word_5b42f0;uint32_t formatter_args[4];uint32_t table_out;uint32_t loader_args[3];uint32_t callbacks[3];uint32_t ui_args[9];int32_t close_events;}gpm2_commentary_alt_init_out_t;
void gpm2_commentary_alt_init(const gpm2_commentary_alt_init_in_t *in,gpm2_commentary_alt_init_out_t *out);
typedef struct{uint8_t bytes_5b7980[3];uint8_t override_5bb142;uint32_t index_69c994;}gpm2_commentary_paint_preserve_in_t;
typedef struct{int32_t paint_events;uint32_t index_during;uint8_t mode_during;uint32_t index_out;uint8_t bytes_out[3];}gpm2_commentary_paint_preserve_out_t;
void gpm2_commentary_paint_preserve(const gpm2_commentary_paint_preserve_in_t *in,gpm2_commentary_paint_preserve_out_t *out);
typedef struct{uint32_t mode_717610;uint8_t byte_5bb142;uint32_t value_5bb148;int16_t word_6dc7e0;int32_t helper4a6370_result;}gpm2_commentary_confirm_in_t;
typedef struct{int32_t gettext_events;uint32_t controls[2];int32_t format_events;int32_t helper_value;int32_t dialog_events;int32_t finance_events;uint32_t finance_args[3];int32_t callback_events;}gpm2_commentary_confirm_out_t;
void gpm2_commentary_confirm_callback(const gpm2_commentary_confirm_in_t *in,gpm2_commentary_confirm_out_t *out);
typedef struct{char text[64];uint16_t width_by_len[64];uint32_t x;uint32_t y;uint8_t byte_mode;uint32_t font;uint32_t limit;}gpm2_commentary_wrap_in_t;
typedef struct{uint8_t byte_6dd4f8;int32_t measure_events;int32_t draw_events;struct{uint32_t len;uint32_t x;uint32_t y;uint32_t font;}draws[8];int32_t split_events;uint32_t split_positions[8];int32_t restore_events;}gpm2_commentary_wrap_out_t;
void gpm2_commentary_wrap_draw(const gpm2_commentary_wrap_in_t *in,gpm2_commentary_wrap_out_t *out);
typedef struct{uint8_t byte_6dd4f8;int32_t gettext_events;uint32_t control;uint32_t draw_args[4];uint32_t helper411d80[2];}gpm2_commentary_hint_out_t;
void gpm2_commentary_hint_paint(gpm2_commentary_hint_out_t *out);
typedef struct{int16_t word_69eb24;uint8_t byte_6adb1e;}gpm2_commentary_menu_gate_in_t;
typedef struct{int32_t gettext_events;uint32_t controls[2];int32_t dialog_events;int32_t helper406e20_events;int32_t menu_init_events;}gpm2_commentary_menu_gate_out_t;
void gpm2_commentary_menu_gate(const gpm2_commentary_menu_gate_in_t *in,gpm2_commentary_menu_gate_out_t *out);
typedef struct{int16_t word_645d02;uint32_t value_6dc704;}gpm2_commentary_menu_init_in_t;
typedef struct{uint32_t dword_69c99c;uint32_t callbacks[3];uint32_t ui_args[9];int32_t loader_events;uint32_t loader_args[3];uint32_t second_ui_args[9];int32_t helper4508b0_events;int32_t close_events;}gpm2_commentary_menu_init_out_t;
void gpm2_commentary_menu_init(const gpm2_commentary_menu_init_in_t *in,gpm2_commentary_menu_init_out_t *out);
typedef struct{uint32_t mode_717610;uint32_t flag_7153fc;int16_t word_645d02;int8_t byte_6e8ef0;uint32_t index_715090;uint32_t selected_value;}gpm2_commentary_mode_dispatch_in_t;
typedef struct{int32_t helper409dc0_events;int32_t helper4a3d20_events;int32_t call4e8400_events;int32_t call4c3df0_events;int32_t helper480000_events;int32_t helper450ad0_events;int32_t helper521050_events;}gpm2_commentary_mode_dispatch_out_t;
void gpm2_commentary_mode_dispatch(const gpm2_commentary_mode_dispatch_in_t *in,gpm2_commentary_mode_dispatch_out_t *out);
typedef struct{uint32_t mode_717610;uint32_t flag_7153fc;int16_t word_645d02;uint32_t selected_value;uint32_t offset_69c998;uint32_t count_69c99c;}gpm2_commentary_pager_in_t;
typedef struct{int32_t helper409dc0_events;int32_t call4e8400_events;int32_t call4c3df0_events;int32_t helper480000_events;int32_t helper450ad0_events;int32_t helper521050_events;uint32_t offset_out;int32_t fe20_events;uint32_t fe20_args[4];int32_t fe90_events;uint32_t fe90_args[4];int32_t close_events;}gpm2_commentary_pager_out_t;
void gpm2_commentary_pager_callback(const gpm2_commentary_pager_in_t *in,gpm2_commentary_pager_out_t *out);
typedef struct{uint8_t group_58[78];uint8_t byte_22[78];uint8_t byte_21[78];uint16_t word_5a[78];uint8_t driver_state[256];}gpm2_commentary_counter_in_t;
typedef struct{uint32_t count;uint32_t entries[16];}gpm2_commentary_counter_out_t;
void gpm2_commentary_group_counter(const gpm2_commentary_counter_in_t *in,gpm2_commentary_counter_out_t *out);
typedef struct{uint32_t value_6dc704;int16_t word_645d02;gpm2_commentary_counter_in_t counter;}gpm2_commentary_results_init_in_t;
typedef struct{int32_t loader_events;uint32_t loader_args[2][3];uint32_t count_out;uint32_t offset_out;uint32_t callbacks[3];uint32_t ui_args[3][9];int32_t fe20_events;int32_t helper4508b0_events;int32_t close_events;}gpm2_commentary_results_init_out_t;
void gpm2_commentary_results_init(const gpm2_commentary_results_init_in_t *in,gpm2_commentary_results_init_out_t *out);
typedef struct{uint32_t value_6f7344;int16_t word_645d02;}gpm2_commentary_simple_init_in_t;
typedef struct{uint32_t loader_args[3];uint32_t callbacks[3];uint32_t ui_args[9];int32_t helper4508b0_events;int32_t close_events;}gpm2_commentary_simple_init_out_t;
void gpm2_commentary_simple_init(const gpm2_commentary_simple_init_in_t *in,gpm2_commentary_simple_init_out_t *out);
typedef struct{uint32_t value_6dc704;int16_t word_645d02;gpm2_commentary_counter_in_t counter;}gpm2_commentary_extended_init_in_t;
typedef struct{uint32_t count_out;uint32_t index_out;uint32_t offset_out;uint32_t loader_args[2][3];uint32_t callbacks[3];uint32_t ui_args[4][9];int32_t fe20_events;int32_t helper4508b0_events;int32_t close_events;}gpm2_commentary_extended_init_out_t;
void gpm2_commentary_extended_init(const gpm2_commentary_extended_init_in_t *in,gpm2_commentary_extended_init_out_t *out);
typedef struct{uint32_t mode_717610;uint32_t flag_7153fc;uint32_t index_69c994;}gpm2_commentary_toggle_command_in_t;
typedef struct{int32_t helper409dc0_events;int32_t call4e8400_events;int32_t helper450ad0_events;uint32_t index_out;int32_t label_events;uint32_t label_control;uint32_t label_text;uint32_t offset_out;int32_t fe20_events;uint32_t fe20_first;int32_t fe90_events;uint32_t fe90_first;int32_t close_events;}gpm2_commentary_toggle_command_out_t;
void gpm2_commentary_toggle_command(const gpm2_commentary_toggle_command_in_t *in,gpm2_commentary_toggle_command_out_t *out);
typedef struct{uint32_t value_6e8ed0;uint8_t byte_6adb1e;uint32_t value_71760c;int16_t word_645d02;}gpm2_commentary_paged_init_in_t;
typedef struct{uint32_t copied_value;uint32_t loader_args[3];uint32_t index_out;uint32_t callbacks[3];uint32_t ui_args[4][9];int32_t ui_events;int32_t fe20_events;uint32_t fe20_first;int32_t helper4508b0_events;int32_t close_events;}gpm2_commentary_paged_init_out_t;
void gpm2_commentary_paged_init(const gpm2_commentary_paged_init_in_t *in,gpm2_commentary_paged_init_out_t *out);
typedef struct{uint32_t mode_717610;uint32_t flag_7153fc;uint32_t index_69c994;uint8_t byte_6adb1e;}gpm2_commentary_scroll_command_in_t;
typedef struct{int32_t helper409dc0_events;int32_t call4e8400_events;int32_t call4e4e90_events;int32_t helper450ad0_events;uint32_t index_out;int32_t fe20_events;uint32_t fe20_first;int32_t fe90_events;uint32_t fe90_first;int32_t close_events;}gpm2_commentary_scroll_command_out_t;
void gpm2_commentary_scroll_command(const gpm2_commentary_scroll_command_in_t *in,gpm2_commentary_scroll_command_out_t *out);
typedef struct{int32_t helper40bd30_events;uint32_t helper40bd30_arg;}gpm2_commentary_display_helper_out_t;
void gpm2_commentary_display_helper(gpm2_commentary_display_helper_out_t *out);
typedef struct{uint32_t mode_717610;int16_t word_645d02;}gpm2_commentary_simple_gate_in_t;
typedef struct{int32_t helper407920_events;int32_t call4e8400_events;int32_t call4c3df0_events;}gpm2_commentary_simple_gate_out_t;
void gpm2_commentary_simple_gate(const gpm2_commentary_simple_gate_in_t *in,gpm2_commentary_simple_gate_out_t *out);
typedef struct{uint32_t flag_57b2ee;uint32_t value_6f7344;uint32_t value_713cf0;int16_t word_645d02;}gpm2_commentary_dual_init_in_t;
typedef struct{uint8_t byte_5b0ae0;uint32_t dword_71be7c;uint32_t dword_5b0b04;int32_t helper4a2100_events;uint32_t loader_args[2][3];uint32_t callbacks[3];uint32_t ui_args[9];int32_t helper4508b0_events;int32_t close_events;int32_t timer_events;uint32_t timer_args[2];int32_t direct4eb040_events;int32_t helper411d80_events;uint32_t helper411d80_args[2];}gpm2_commentary_dual_init_out_t;
void gpm2_commentary_dual_init(const gpm2_commentary_dual_init_in_t *in,gpm2_commentary_dual_init_out_t *out);
typedef struct{uint32_t mode_717610;int16_t word_645d02;}gpm2_commentary_mode1_gate_in_t;
typedef struct{int32_t call4e8400_events;int32_t call4c3df0_events;int32_t helper480000_events;}gpm2_commentary_mode1_gate_out_t;
void gpm2_commentary_mode1_gate_a(const gpm2_commentary_mode1_gate_in_t *in,gpm2_commentary_mode1_gate_out_t *out);
void gpm2_commentary_mode1_gate_b(const gpm2_commentary_mode1_gate_in_t *in,gpm2_commentary_mode1_gate_out_t *out);
typedef struct{int32_t helper40bd30_events;uint32_t helper40bd30_arg;}gpm2_commentary_display47_out_t;
void gpm2_commentary_display47(gpm2_commentary_display47_out_t *out);
typedef struct{uint32_t mode_717610;}gpm2_commentary_refresh_gate_in_t;
typedef struct{int32_t helper407920_events;int32_t call4c3df0_events;}gpm2_commentary_refresh_gate_out_t;
void gpm2_commentary_refresh_gate(const gpm2_commentary_refresh_gate_in_t *in,gpm2_commentary_refresh_gate_out_t *out);
typedef struct{uint32_t value_6f7344;}gpm2_commentary_loader_init_in_t;
typedef struct{uint32_t loader_args[3];uint32_t callbacks[3];uint32_t ui_args[9];int32_t close_events;}gpm2_commentary_loader_init_out_t;
void gpm2_commentary_loader_init(const gpm2_commentary_loader_init_in_t *in,gpm2_commentary_loader_init_out_t *out);
typedef struct{int32_t helper4b3d40_events;uint32_t callbacks[3];uint32_t ui_args[9];int32_t close_events;}gpm2_commentary_standings_init_out_t;
void gpm2_commentary_standings_init(gpm2_commentary_standings_init_out_t *out);
typedef struct{uint32_t value_6f7344;}gpm2_commentary_timer_init_in_t;
typedef struct{uint32_t helper4b3530_args[2];int32_t helper4ec420_events;uint8_t byte_5b0ae0;uint32_t dword_5b0b04;uint32_t callbacks[3];uint32_t ui_args[9];int32_t close_events;uint32_t loader_args[3];uint32_t timer_args[2];}gpm2_commentary_timer_init_out_t;
void gpm2_commentary_timer_init(const gpm2_commentary_timer_init_in_t *in,gpm2_commentary_timer_init_out_t *out);
int32_t gpm2_commentary_sort_compare(uint32_t first_score,uint32_t second_score);
typedef struct{uint16_t word_5a[78];uint8_t byte_52[78];}gpm2_commentary_sort_build_in_t;
typedef struct{uint32_t active_count;uint8_t order[78];uint32_t pointers[8];}gpm2_commentary_sort_build_out_t;
void gpm2_commentary_sort_build(const gpm2_commentary_sort_build_in_t *in,gpm2_commentary_sort_build_out_t *out);
typedef struct{uint8_t driver_state[13];uint16_t score_word[13];}gpm2_commentary_driver_order_in_t;
typedef struct{uint32_t active_count;uint8_t order[13];uint32_t pointers[4];uint8_t order_bytes[13];}gpm2_commentary_driver_order_out_t;
void gpm2_commentary_driver_order(const gpm2_commentary_driver_order_in_t *in,gpm2_commentary_driver_order_out_t *out);
typedef struct{uint32_t value_6f7344;}gpm2_commentary_driver_init_in_t;
typedef struct{int32_t order_events;uint8_t byte_5b0ae0;uint32_t dword_5b0b04;uint32_t callbacks[3];uint32_t ui_args[9];int32_t close_events;uint32_t loader_args[3];uint32_t timer_args[2];}gpm2_commentary_driver_init_out_t;
void gpm2_commentary_driver_init(const gpm2_commentary_driver_init_in_t *in,gpm2_commentary_driver_init_out_t *out);
void gpm2_commentary_display4e(gpm2_commentary_display47_out_t *out);
typedef struct{uint32_t value_6f7344;}gpm2_commentary_timer2_init_in_t;
typedef struct{uint32_t helper4b3530_args[2];uint8_t byte_5b0ae0;uint32_t dword_5b0b04;uint32_t callbacks[3];uint32_t ui_args[9];int32_t close_events;uint32_t loader_args[3];uint32_t timer_args[2];}gpm2_commentary_timer2_init_out_t;
void gpm2_commentary_timer2_init(const gpm2_commentary_timer2_init_in_t *in,gpm2_commentary_timer2_init_out_t *out);
void gpm2_commentary_display4f(gpm2_commentary_display47_out_t *out);
typedef struct{uint32_t window_6e932c;}gpm2_timer_control_in_t;
typedef struct{int32_t import720884_events;uint32_t import720884_args[2];}gpm2_timer_control_out_t;
void gpm2_timer_control_close(const gpm2_timer_control_in_t *in,gpm2_timer_control_out_t *out);
typedef struct{uint32_t args[7];int32_t inner_result;const char *path;const char *sound_path;const gpm2_media_play_open_in_t *media_open;uint32_t *dword_5b03ec;gpm2_timer_lane_register_hook timer_lane_hook;void *timer_lane_user;}gpm2_timer_start_wrapper_in_t;
typedef struct{uint32_t forwarded[7];int32_t timer_events;uint32_t timer_args[2];int32_t timer_lane_hook_calls;uint32_t dword_5b03ec;int32_t result;int32_t media_open_result;gpm2_media_play_open_out_t media_open;}gpm2_timer_start_wrapper_out_t;
void gpm2_timer_start_wrapper(const gpm2_timer_start_wrapper_in_t *in,gpm2_timer_start_wrapper_out_t *out);
typedef struct{uint32_t value_5b03d8;uint8_t *memory;const uint8_t *source_memory;}gpm2_timer_memory_in_t;
typedef struct{uint32_t memory_args[3];}gpm2_timer_memory_out_t;
void gpm2_timer_memory_fill(const gpm2_timer_memory_in_t *in,gpm2_timer_memory_out_t *out);
void gpm2_timer_memory_copy(const gpm2_timer_memory_in_t *in,uint32_t source,gpm2_timer_memory_out_t *out);
typedef struct{const uint8_t *data;uint8_t shift_5b04a8;uint32_t existing_713cf4;uint32_t value_5b03e0;uint32_t value_6dacd0;uint8_t *table_memory;}gpm2_rle_palette_in_t;
typedef struct{uint8_t table[1024];int32_t free_events;uint32_t create_args[2];uint32_t map1_args[3];uint32_t map2_args[3];uint32_t memory1_args[4];uint32_t memory2_args[4];}gpm2_rle_palette_out_t;
void gpm2_rle_palette_load(const gpm2_rle_palette_in_t *in,gpm2_rle_palette_out_t *out);
typedef struct{uint32_t kind;uint32_t x;uint32_t row;uint32_t data;int32_t count;}gpm2_rle_call_t;
typedef struct{const uint8_t *data;int32_t line_count_5b0a84;uint32_t row_5b08d4;uint32_t limit_base_5b08d0;uint32_t xstart_5b04b0;uint8_t *memory_5b03d8;}gpm2_rle_rows_in_t;
typedef struct{uint32_t call_count;gpm2_rle_call_t calls[32];uint32_t memory_writes;}gpm2_rle_rows_out_t;
void gpm2_rle_rows_decode(const gpm2_rle_rows_in_t *in,gpm2_rle_rows_out_t *out);
void gpm2_rle_rows_decode_alt(const gpm2_rle_rows_in_t *in,gpm2_rle_rows_out_t *out);
void gpm2_rle_rows_decode_words(const gpm2_rle_rows_in_t *in,gpm2_rle_rows_out_t *out);
typedef struct{uint32_t obj_713cf4;uint32_t window_5b03e0;uint8_t flags_5b04bc;uint32_t width_5b08d0;uint32_t height_5b0a84;uint32_t x_5b04b8;uint32_t y_5b04c4;uint32_t target_6dacd0;}gpm2_blit_select_in_t;
typedef struct{int32_t map_events;int32_t kind;uint32_t args[10];}gpm2_blit_select_out_t;
void gpm2_blit_select(const gpm2_blit_select_in_t *in,gpm2_blit_select_out_t *out);
typedef struct{uint32_t base50;uint32_t read0;int32_t validate_result;uint8_t *header_71b1cc;gpm2_media_file_read_hook read_hook;gpm2_media_file_seek_hook seek_hook;void *user;}gpm2_offset_update_in_t;
typedef struct{int32_t import_events;int32_t validate_events;uint32_t field54;int32_t result;}gpm2_offset_update_out_t;
void gpm2_offset_update(const gpm2_offset_update_in_t *in,gpm2_offset_update_out_t *out);
typedef struct{uint32_t frame_5b04ac;uint32_t end_5b08dc;int32_t first_decode_result;uint32_t active_5b03ec;uint32_t exit_7191ec;int32_t second_decode_result;gpm2_media_state_t *state;const gpm2_frame_decode_in_t *frame_decode;const gpm2_offset_update_in_t *offset_update;gpm2_media_file_seek_hook seek_hook;void *user;gpm2_media_cleanup_hook cleanup_hook;void *cleanup_user;const gpm2_timer_cleanup_in_t *cleanup;}gpm2_timer_frame_in_t;
typedef struct{int32_t first_decode_events;int32_t reset_events;int32_t offset_events;int32_t import_events;int32_t second_decode_events;int32_t finish_events;int32_t cleanup_events;uint32_t frame_out;gpm2_frame_decode_out_t first_decode;gpm2_frame_decode_out_t second_decode;gpm2_offset_update_out_t offset;gpm2_timer_cleanup_out_t cleanup_detail;}gpm2_timer_frame_out_t;
void gpm2_timer_frame_callback(const gpm2_timer_frame_in_t *in,gpm2_timer_frame_out_t *out);
typedef struct{int32_t contains_result;int32_t open1_result;int32_t open2_result;int32_t validate_result;}gpm2_config_load_in_t;
typedef struct{int32_t contains_events;int32_t open_events;int32_t fallback_events;int32_t read_events;int32_t validate_events;int32_t init_events;uint32_t flag_out;int32_t result;}gpm2_config_load_out_t;
void gpm2_config_load(const char *path,const gpm2_config_load_in_t *in,gpm2_config_load_out_t *out);
typedef struct{uint32_t end_value;uint32_t delay_value;uint32_t values[3][8];}gpm2_config_table_in_t;
typedef struct{uint32_t end_out;uint32_t delay_out;uint32_t record_events;uint32_t values[3][8];uint8_t nul_events;}gpm2_config_table_out_t;
void gpm2_config_table_load(const gpm2_config_table_in_t *in,gpm2_config_table_out_t *out);

typedef struct{uint8_t buffer[1024];}gpm2_draw_buffer_t;
void gpm2_draw_pixel(gpm2_draw_buffer_t *out,uint32_t x,uint32_t row,uint8_t value);
void gpm2_draw_literal(gpm2_draw_buffer_t *out,uint32_t x,uint32_t row,const uint8_t *data,uint16_t count);
void gpm2_draw_repeat(gpm2_draw_buffer_t *out,uint32_t x,uint32_t row,uint8_t value,uint16_t count);
void gpm2_draw_words(gpm2_draw_buffer_t *out,uint32_t x,uint32_t row,uint16_t value,int32_t count);
typedef struct{int32_t empty_calls;uint32_t forwarded[3];uint32_t discarded_sum;}gpm2_empty_wrapper_out_t;
void gpm2_empty_wrapper(uint32_t a,uint32_t b,uint32_t c,gpm2_empty_wrapper_out_t *out);
typedef struct{uint32_t alloc_handle;uint32_t lock_ptr;const gpm2_media_memory_hooks_t *memory_hooks;uint32_t *descriptor;}gpm2_mem_alloc_in_t;
typedef struct{uint32_t alloc_args[2];int32_t lock_events;uint32_t field0;uint32_t field4;int32_t result;}gpm2_mem_alloc_out_t;
void gpm2_mem_alloc(uint32_t size,const gpm2_mem_alloc_in_t *in,gpm2_mem_alloc_out_t *out);
typedef struct{const gpm2_media_memory_hooks_t *memory_hooks;}gpm2_mem_free_in_t;
typedef struct{int32_t unlock_events;int32_t free_events;}gpm2_mem_free_out_t;
void gpm2_mem_free(uint32_t *descriptor,const gpm2_mem_free_in_t *in,gpm2_mem_free_out_t *out);
typedef struct{int32_t open_result;}gpm2_file_open_in_t;
typedef struct{uint32_t handle_out;int32_t result;}gpm2_file_open_out_t;
void gpm2_file_open(const char *path,const gpm2_file_open_in_t *in,gpm2_file_open_out_t *out);
typedef struct{uint32_t bytes_read;}gpm2_file_read_in_t;
typedef struct{uint32_t args[3];int32_t result;}gpm2_file_read_out_t;
void gpm2_file_read(uint32_t dest,uint32_t size,uint32_t handle,const gpm2_file_read_in_t *in,gpm2_file_read_out_t *out);
typedef struct{int32_t read_error;gpm2_media_file_read_hook read_hook;void *user;}gpm2_chunk_read_in_t;
typedef struct{uint32_t count;uint32_t chunks[8];int32_t result;}gpm2_chunk_read_out_t;
void gpm2_chunk_read(uint8_t *memory,uint32_t remaining,const gpm2_chunk_read_in_t *in,gpm2_chunk_read_out_t *out);
typedef struct{uint32_t n;uint32_t seq[32];}gpm2_ui_chain_out_t;
void gpm2_ui_chain_a30(uint32_t window,gpm2_ui_chain_out_t *out);
void gpm2_ui_chain_a60(gpm2_ui_chain_out_t *out);
void gpm2_ui_chain_a70(gpm2_ui_chain_out_t *out);
void gpm2_ui_chain_ad0(gpm2_ui_chain_out_t *out);
void gpm2_ui_chain_b00(gpm2_ui_chain_out_t *out);
void gpm2_ui_chain_b30(uint32_t value,gpm2_ui_chain_out_t *out);
void gpm2_ui_chain_b90(int32_t inner_result,gpm2_ui_chain_out_t *out);
void gpm2_ui_chain_bf0(gpm2_ui_chain_out_t *out);
void gpm2_ui_chain_c70(gpm2_ui_chain_out_t *out);
typedef struct{uint16_t y;uint8_t index;}gpm2_scroll_text_in_t;
typedef struct{uint32_t draw_events;uint16_t y_out;uint8_t index_out;int32_t invalidate_events;}gpm2_scroll_text_out_t;
void gpm2_scroll_text(const gpm2_scroll_text_in_t *in,gpm2_scroll_text_out_t *out);
typedef struct{uint8_t chars[32];}gpm2_marker_parse_in_t;
typedef struct{uint32_t count;uint32_t starts[16];uint32_t lengths[16];uint32_t clear1;uint32_t clear2;}gpm2_marker_parse_out_t;
void gpm2_marker_parse(const gpm2_marker_parse_in_t *in,gpm2_marker_parse_out_t *out);
typedef struct{uint32_t tick;uint32_t cycle;uint32_t index;uint32_t count;uint32_t starts[4];uint32_t lengths[4];uint8_t chars[8];}gpm2_marker_render_in_t;
typedef struct{uint32_t tick_out;uint32_t cycle_out;uint32_t index_out;uint32_t format_events;uint32_t text_events;uint32_t char_events;uint32_t draw_events;uint32_t invalidate_events;uint32_t refresh_events;int32_t skipped;}gpm2_marker_render_out_t;
void gpm2_marker_render(const gpm2_marker_render_in_t *in,gpm2_marker_render_out_t *out);
void gpm2_marker_refresh_callback(uint32_t flag,gpm2_ui_chain_out_t *out);
typedef struct{uint32_t draw_count;uint32_t y[8];int32_t box_events;uint8_t color;}gpm2_line_text_out_t;
void gpm2_line_text_paint(const char *text,gpm2_line_text_out_t *out);
void gpm2_ui2_f0e0(gpm2_ui_chain_out_t *out);
void gpm2_ui2_f140(gpm2_ui_chain_out_t *out);
void gpm2_ui2_f280(gpm2_ui_chain_out_t *out);
void gpm2_ui2_f290(gpm2_ui_chain_out_t *out);
void gpm2_ui2_f2b0(gpm2_ui_chain_out_t *out);
void gpm2_ui2_f310(gpm2_ui_chain_out_t *out);
void gpm2_ui2_f330(gpm2_ui_chain_out_t *out);
void gpm2_ui2_f350(gpm2_ui_chain_out_t *out);
typedef struct{uint32_t source_6e8ed0;int16_t count_6dc7e0;uint8_t table[4096];}gpm2_mode_dispatch_in_t;
typedef struct{uint32_t copied_source;uint32_t loader_events;int32_t count_out;uint32_t selected_byte;uint32_t lane;}gpm2_mode_dispatch_out_t;
void gpm2_mode_dispatch(uint32_t mode,const gpm2_mode_dispatch_in_t *in,gpm2_mode_dispatch_out_t *out);
typedef struct{int16_t count_6dc7e0;int16_t mode_645d02;uint16_t flags_6b4754;}gpm2_mode_ui_in_t;
typedef struct{int32_t count_out;uint32_t callback_base;uint32_t main_events;uint32_t child_events;uint32_t child_y[5];uint32_t child_ptr[5];uint32_t finalize_call;uint32_t close_events;uint32_t special_events;}gpm2_mode_ui_out_t;
void gpm2_mode_ui(const gpm2_mode_ui_in_t *in,gpm2_mode_ui_out_t *out);
typedef struct{int16_t scores[5];int16_t count_6dc7e0;int16_t mode_645d02;}gpm2_ranked_ui_in_t;
typedef struct{uint8_t order[5];int32_t scores_out[5];int32_t count_out;uint32_t callback_base;uint32_t main_events;uint32_t child_events;uint32_t child_y[5];uint32_t child_ptr[5];uint32_t finalize_call;uint32_t close_events;uint32_t special_arg;}gpm2_ranked_ui_out_t;
void gpm2_ranked_ui(const gpm2_ranked_ui_in_t *in,gpm2_ranked_ui_out_t *out);
typedef struct{uint32_t row;int16_t score;}gpm2_threshold_in_t;
typedef struct{uint32_t scaled;uint32_t row_limit;uint32_t resource_calls;uint32_t format_calls;uint32_t dialog_calls;}gpm2_threshold_out_t;
uint32_t gpm2_threshold_check(const gpm2_threshold_in_t *in,gpm2_threshold_out_t *out);
typedef struct{uint8_t selected;uint8_t states[14];uint8_t selections[14];uint32_t detail_color;}gpm2_table_render_in_t;
typedef struct{uint32_t row_count;uint8_t row_color[5];uint32_t row_y[5];uint32_t row_count_result[5];uint32_t detail_calls;int32_t detail_first;uint32_t detail_ptr;uint32_t detail_third;}gpm2_table_render_out_t;
void gpm2_table_render(const gpm2_table_render_in_t *in,gpm2_table_render_out_t *out);
uint32_t gpm2_participation_count(uint8_t selection,const uint8_t *states,const uint8_t *selections);
uint32_t gpm2_spacing_for_participants(uint8_t selection,const uint8_t *states,const uint8_t *selections);
typedef struct{int32_t randoms[16];}gpm2_random_assign_in_t;
typedef struct{int16_t values[5];uint32_t draws;}gpm2_random_assign_out_t;
void gpm2_random_assign(const gpm2_random_assign_in_t *in,gpm2_random_assign_out_t *out);
typedef struct{uint32_t table[8];uint32_t helper_result;}gpm2_scaled_call_in_t;
typedef struct{uint32_t table_value;int32_t scaled;uint32_t third;}gpm2_scaled_call_out_t;
uint32_t gpm2_scaled_table_call(uint32_t index,int32_t value,const gpm2_scaled_call_in_t *in,gpm2_scaled_call_out_t *out);
typedef struct{int16_t count_6dc7e0;int16_t mode_645d02;int32_t random_value;}gpm2_five_fixed_ui_in_t;
typedef struct{int32_t count_out;uint32_t callback_base;uint32_t main_events;uint32_t child_events;uint32_t child_y[5];uint32_t child_ptr[5];uint32_t finalize_call;int32_t random_quotient;uint32_t close_events;uint32_t special_arg;}gpm2_five_fixed_ui_out_t;
void gpm2_five_fixed_ui(const gpm2_five_fixed_ui_in_t *in,gpm2_five_fixed_ui_out_t *out);
uint32_t gpm2_scaled_table_call_b(uint32_t index,int32_t value,const gpm2_scaled_call_in_t *in,gpm2_scaled_call_out_t *out);
uint32_t gpm2_spacing_variant_b(uint8_t selection,const uint8_t *states,const uint8_t *selections);
uint32_t gpm2_participation_count_b(uint8_t selection,const uint8_t *states,const uint8_t *selections);
uint32_t gpm2_unsigned_round_helper(uint32_t value,uint32_t percent,uint32_t quantum);
typedef struct{int32_t randoms[16];}gpm2_capped_random_in_t;
typedef struct{uint8_t values[16];uint8_t counts[5];uint32_t draws;}gpm2_capped_random_out_t;
void gpm2_capped_random_distribution(const gpm2_capped_random_in_t *in,gpm2_capped_random_out_t *out);
uint32_t gpm2_inverse_scale_quantized(uint32_t value,uint32_t amount,uint32_t quantum);
uint32_t gpm2_signed_scale_select(uint32_t value,int32_t amount,uint32_t quantum);
uint32_t gpm2_participation_count_c(uint8_t selection,const uint8_t *states,const uint8_t *selections);
uint32_t gpm2_spacing_variant_c(uint8_t selection,const uint8_t *states,const uint8_t *selections);
typedef struct{uint32_t table[8];}gpm2_scaled_four_in_t;
typedef struct{uint32_t table_value;int32_t scaled;uint32_t third;}gpm2_scaled_four_out_t;
uint32_t gpm2_scaled_four_table_call(uint32_t index,int32_t value,const gpm2_scaled_four_in_t *in,gpm2_scaled_four_out_t *out);
typedef struct{int16_t scores[5];int16_t count_6dc7e0;int16_t mode_645d02;uint8_t selected;uint32_t source_6e8ed0;}gpm2_ranked_six_ui_in_t;
typedef struct{uint8_t order[5];int32_t scores_out[5];int32_t count_out;uint8_t selected_out;uint32_t copied_source;uint32_t loader_events;uint32_t callback_base;uint32_t main_events;uint32_t child_events;uint32_t child_y[6];uint32_t child_ptr[6];uint32_t finalize_call;uint32_t close_events;uint32_t special_arg;}gpm2_ranked_six_ui_out_t;
void gpm2_ranked_six_ui(const gpm2_ranked_six_ui_in_t *in,gpm2_ranked_six_ui_out_t *out);
uint32_t gpm2_scaled_four_table_call_b(uint32_t index,int32_t value,const gpm2_scaled_four_in_t *in,gpm2_scaled_four_out_t *out);
typedef struct{uint32_t resource_calls;uint32_t dialog_calls;}gpm2_range_validate_out_t;
uint32_t gpm2_range_validate_1_16(int32_t value,gpm2_range_validate_out_t *out);
typedef struct{uint32_t index_69c998;uint32_t table[8];}gpm2_table_dispatch_in_t;
typedef struct{uint32_t stored_command;uint32_t lane_index;uint32_t resource_id;uint32_t table_base;uint32_t table_value;uint32_t first_callback;uint32_t second_callback;uint32_t create_events;uint32_t draw_events;uint32_t finish_calls;}gpm2_table_dispatch_out_t;
void gpm2_table_dispatch(uint32_t command,const gpm2_table_dispatch_in_t *in,gpm2_table_dispatch_out_t *out);
typedef struct{uint32_t command;uint32_t target;uint8_t states[14];uint8_t selections[14];}gpm2_table_paint_in_t;
typedef struct{uint32_t lane_index;uint32_t selection_offset;uint32_t painted;uint32_t paint_x[14];uint32_t paint_y[14];uint8_t paint_index[14];uint32_t empty_draws;uint32_t footer_draws;uint32_t final_callback;uint32_t final_arg;}gpm2_table_paint_out_t;
void gpm2_table_paint(const gpm2_table_paint_in_t *in,gpm2_table_paint_out_t *out);
typedef struct{uint32_t lane_index;uint32_t target;uint32_t passed_arg;uint32_t calls;}gpm2_detail_dispatch_out_t;
void gpm2_detail_dispatch(uint32_t command,uint32_t arg,gpm2_detail_dispatch_out_t *out);
typedef struct{uint32_t command;int32_t length;}gpm2_table_input_in_t;
typedef struct{uint32_t close_calls;uint32_t redraw_lane;uint32_t redraw_target;int32_t length_out;uint32_t update_calls;uint32_t detail_calls;}gpm2_table_input_out_t;
void gpm2_table_input(uint32_t event,const gpm2_table_input_in_t *in,gpm2_table_input_out_t *out);
typedef struct{uint32_t handle;}gpm2_winscan_in_t;
typedef struct{uint32_t class_style;uint32_t class_callback;uint32_t init_extra0;uint32_t init_extra1;uint32_t cleanup_calls;uint32_t cleanup_args[8];uint32_t unregister_calls;uint32_t scan_matches;}gpm2_window_small_out_t;
void gpm2_window_small_init(gpm2_window_small_out_t *out);
void gpm2_window_small_close(gpm2_window_small_out_t *out);
void gpm2_window_small_one(uint32_t arg,gpm2_window_small_out_t *out);
void gpm2_window_small_all(gpm2_window_small_out_t *out);
void gpm2_window_small_scan(const uint32_t handles[8],uint32_t needle,gpm2_window_small_out_t *out);
typedef struct{uint32_t slot_valid;uint32_t object;uint32_t enabled;uint32_t owner;uint32_t peer;const uint8_t *records;int32_t record_count;gpm2_ui_state_t *ui_state;}gpm2_window_destroy_in_t;
typedef struct{int32_t focus_result;int32_t restore_result;gpm2_ui_window_focus_events_t focus_events;uint32_t final_calls;uint32_t forwarded;}gpm2_window_destroy_out_t;
void gpm2_window_destroy_deep(uint32_t slot,const gpm2_window_destroy_in_t *in,gpm2_window_destroy_out_t *out);
void gpm2_window_destroy_gate(int32_t slot,const gpm2_window_destroy_in_t *in,gpm2_window_destroy_out_t *out);
typedef struct{uint32_t type;uint32_t special_active;uint8_t *records;int32_t record_count;}gpm2_window_release_in_t;
typedef struct{uint32_t early_exit;uint32_t release_calls;uint32_t destroy_calls;uint32_t zeroed_fields;uint32_t child_close_type;uint32_t command_kind;uint32_t command_calls;uint32_t deep_calls;uint32_t redraw_calls;uint32_t memory_writes;}gpm2_window_release_out_t;
void gpm2_window_release(uint32_t slot,const gpm2_window_release_in_t *in,gpm2_window_release_out_t *out);
typedef struct{uint32_t type;uint8_t *records;int32_t record_count;}gpm2_window_close_type_in_t;
typedef struct{uint32_t scanned;uint32_t matches;uint32_t gate_calls;uint32_t release_calls;uint32_t memory_writes;int32_t closed_slots[7];}gpm2_window_close_type_out_t;
void gpm2_window_close_by_type4f4b70(const gpm2_window_close_type_in_t *in,gpm2_window_close_type_out_t *out);
typedef struct{uint32_t byte_flag;uint32_t type;uint32_t object;uint32_t enabled;uint32_t mode_byte;uint32_t special_active;uint32_t current_equal;}gpm2_slot_loop_in_t;
typedef struct{uint32_t calls5770[8];uint32_t count5770;uint32_t calls56e0[8];uint32_t count56e0;uint32_t calls5610[8];uint32_t count5610;uint32_t final50e0;uint32_t helper7d80;uint32_t show_calls;}gpm2_slot_loop_out_t;
void gpm2_slot_one_a(uint32_t slot,gpm2_slot_loop_out_t *out);
void gpm2_slot_all_a(gpm2_slot_loop_out_t *out);
void gpm2_slot_all_b(const gpm2_slot_loop_in_t *in,gpm2_slot_loop_out_t *out);
void gpm2_slot_all_c(const gpm2_slot_loop_in_t *in,gpm2_slot_loop_out_t *out);
void gpm2_slot_show(int32_t slot,const gpm2_slot_loop_in_t *in,gpm2_slot_loop_out_t *out);
typedef struct{uint32_t object;uint32_t enabled;int32_t validation;}gpm2_slot_visibility_in_t;
typedef struct{uint32_t hide_calls;uint32_t validation_calls;uint32_t middle_calls;uint32_t final_calls;}gpm2_slot_visibility_out_t;
void gpm2_slot_hide(int32_t slot,const gpm2_slot_visibility_in_t *in,gpm2_slot_visibility_out_t *out);
void gpm2_slot_refresh(int32_t slot,const gpm2_slot_visibility_in_t *in,gpm2_slot_visibility_out_t *out);
typedef struct{uint32_t objects[7];uint32_t enabled[7];uint32_t types[7];}gpm2_slot_query_in_t;
typedef struct{int32_t index;uint32_t active;uint32_t lookup_calls;}gpm2_slot_query_out_t;
uint32_t gpm2_slot_active_query(int32_t slot,const gpm2_slot_query_in_t *in);
int32_t gpm2_slot_find_type(uint32_t type,const gpm2_slot_query_in_t *in);
uint32_t gpm2_slot_type_active(uint32_t type,const gpm2_slot_query_in_t *in,gpm2_slot_query_out_t *out);
typedef struct{uint32_t objects[7];uint32_t enabled[7];uint32_t flags;int32_t validation;}gpm2_window_rect_in_t;
typedef struct{int32_t index;uint32_t validation_calls;uint32_t validation_slot;uint32_t middle_calls;uint32_t final_calls;uint32_t rect_calls;uint32_t rect_mode;uint32_t callback_calls;uint32_t clear_calls;}gpm2_window_rect_out_t;
int32_t gpm2_window_find_object(uint32_t object,const gpm2_window_rect_in_t *in);
void gpm2_window_refresh_object(uint32_t object,const gpm2_window_rect_in_t *in,gpm2_window_rect_out_t *out);
void gpm2_window_invalidate_current(const gpm2_window_rect_in_t *in,gpm2_window_rect_out_t *out);
void gpm2_window_invalidate_rect(gpm2_window_rect_out_t *out);
void gpm2_window_move_object(uint32_t object,const gpm2_window_rect_in_t *in,gpm2_window_rect_out_t *out);
typedef struct{int16_t mode;uint16_t override_flag;int16_t override_mode;uint32_t override_ok;}gpm2_record_text_in_t;
typedef struct{int32_t effective_mode;uint32_t direct_copy;uint32_t format_copy;uint32_t lookup_stride;uint32_t resource_id;uint32_t command_kind;uint32_t callback;uint32_t child_count;}gpm2_record_text_out_t;
void gpm2_record_text_init(const gpm2_record_text_in_t *in,gpm2_record_text_out_t *out);
void gpm2_mode_record_init(gpm2_record_text_out_t *out);
typedef struct{uint32_t type1_present;uint32_t event;uint16_t override_flag;int16_t current_mode;int16_t override_mode;uint8_t match_byte;uint8_t table[40];}gpm2_record_nav_in_t;
typedef struct{uint32_t text_init_calls;uint32_t window_update_calls;int32_t start_mode;int32_t candidate;uint32_t steps;uint32_t reset_override;uint32_t finish_calls;}gpm2_record_nav_out_t;
void gpm2_record_text_update(const gpm2_record_nav_in_t *in,gpm2_record_nav_out_t *out);
void gpm2_record_navigate(const gpm2_record_nav_in_t *in,gpm2_record_nav_out_t *out);
typedef struct{int32_t type1_slot;uint32_t enabled;int16_t current_mode;int16_t override_mode;uint16_t override_flag;uint32_t override_ok;int16_t record_width;int16_t record_height;int32_t client_width;int32_t client_height;uint32_t empty_byte;int32_t validation;}gpm2_record_layout_in_t;
typedef struct{int32_t effective_mode;int32_t x;int32_t y;int32_t width;int32_t height;uint32_t rect_calls;uint32_t rect_mode;uint32_t validation_calls;uint32_t clear_calls;uint32_t final_calls;}gpm2_record_layout_out_t;
void gpm2_record_layout(const gpm2_record_layout_in_t *in,gpm2_record_layout_out_t *out);
typedef struct{uint32_t create3_ok;uint32_t create7_ok;int32_t type3_slot;uint32_t active_object;uint32_t active_enabled;int32_t validation;}gpm2_panel_in_t;
typedef struct{uint32_t create_calls;uint32_t callbacks[2];uint32_t command_calls;uint32_t command_subtypes[2];uint32_t bitmap_calls;uint32_t helper_a_calls;uint32_t helper_b_calls;uint32_t layout_calls;uint32_t clear_calls;uint32_t validation_calls;uint32_t paint_calls;uint32_t final_calls;}gpm2_panel_out_t;
void gpm2_panel_create_pair(const gpm2_panel_in_t *in,gpm2_panel_out_t *out);
void gpm2_panel3_paint(const gpm2_panel_in_t *in,gpm2_panel_out_t *out);
typedef struct{int32_t type7_slot;uint32_t active_object;uint32_t active_enabled;int32_t validation;uint32_t mode;uint32_t arg;uint32_t global_gate;}gpm2_panel7_in_t;
typedef struct{uint32_t validation_calls;uint32_t paint_calls;uint32_t layout_calls;uint32_t table_calls;uint32_t clear_global;uint32_t reset_calls;uint32_t invalidate_calls;uint32_t final_calls;uint32_t dead_command_calls;}gpm2_panel7_out_t;
void gpm2_panel7_paint(const gpm2_panel7_in_t *in,gpm2_panel7_out_t *out);
void gpm2_panel7_input(uint32_t x,uint32_t y,const gpm2_panel7_in_t *in,gpm2_panel7_out_t *out);
typedef struct{uint32_t create_ok;uint8_t mode;}gpm2_type56_in_t;
typedef struct{uint32_t rect_calls;int32_t rect_slot_type;uint32_t create_type;uint32_t callback;uint32_t command_subtype;uint32_t bitmap_calls;uint32_t clear_calls;uint32_t background_calls;uint32_t centered_text_calls;uint32_t color;uint32_t fallback_a;uint32_t fallback_b;uint32_t fallback_c;}gpm2_type56_out_t;
void gpm2_type3_fixed_rect(gpm2_type56_out_t *out);
void gpm2_type5_create(const gpm2_type56_in_t *in,gpm2_type56_out_t *out);
void gpm2_type5_paint(const gpm2_type56_in_t *in,gpm2_type56_out_t *out);
void gpm2_type6_create(const gpm2_type56_in_t *in,gpm2_type56_out_t *out);
typedef struct{int32_t type6_slot;uint32_t active_object;uint32_t active_enabled;uint8_t mode;}gpm2_type6_paint_in_t;
typedef struct{uint32_t background_calls;uint32_t frame_calls;uint32_t centered_text_calls;uint32_t color;uint32_t fallback_a;uint32_t fallback_b;uint32_t fallback_c;}gpm2_type6_paint_out_t;
void gpm2_type6_paint(const gpm2_type6_paint_in_t *in,gpm2_type6_paint_out_t *out);
typedef struct{uint32_t type;uint32_t flags;uint32_t occupied_mask;uint32_t duplicate_type;uint32_t window_ok;uint32_t resource_ok;uint8_t *records;int32_t record_count;uint32_t *current_slot;uint32_t object;uint32_t device;uint32_t palette;uint32_t font;uint32_t cursor;uint32_t callback695f00;uint32_t callback695f04;uint32_t callback695f08;}gpm2_window_create_in_t;
typedef struct{uint32_t result;int32_t slot;uint32_t duplicate_destroy;uint32_t font_calls;uint32_t create_normal;uint32_t create_special;uint32_t state_writes;uint32_t finalize_calls;uint32_t release_calls;uint32_t byte_flag;uint32_t memory_writes;}gpm2_window_create_out_t;
void gpm2_window_create_shared(const gpm2_window_create_in_t *in,gpm2_window_create_out_t *out);
typedef struct{uint32_t object;uint32_t default_object;uint32_t callback695f00;uint32_t callback695f04;uint32_t callback695f08;uint8_t *records;int32_t record_count;}gpm2_window_activate_in_t;
typedef struct{uint32_t object_source;uint32_t alternate_resource_lane;uint32_t dword_copies;uint32_t enabled_value;uint32_t string_copies;uint32_t string_sizes[3];uint32_t memory_writes;}gpm2_window_activate_out_t;
void gpm2_window_activate(uint32_t slot,const gpm2_window_activate_in_t *in,gpm2_window_activate_out_t *out);
typedef struct{uint32_t slot;uint32_t dword_copies;uint32_t string_copies;uint32_t string_sizes[3];uint32_t final_copy;}gpm2_window_finalize_out_t;
void gpm2_window_finalize(uint32_t slot,gpm2_window_finalize_out_t *out);
typedef struct{int32_t current_slot;}gpm2_window_dc_in_t;
typedef struct{uint32_t rect_query;uint32_t dc_get;uint32_t palette_set;uint32_t paint_calls;uint32_t dc_release;}gpm2_window_dc_out_t;
void gpm2_window_dc_paint(const gpm2_window_dc_in_t *in,gpm2_window_dc_out_t *out);
void gpm2_window_noop_callback(void);
void gpm2_window_dc_paint_rect(const gpm2_window_dc_in_t *in,uint32_t x,uint32_t y,uint32_t w,uint32_t h,gpm2_window_dc_out_t *out);
typedef struct{uint8_t depth;int32_t slot;}gpm2_window_stack_in_t;
typedef struct{int32_t result;uint32_t message_type;uint32_t push_copies;uint32_t finalize_calls;uint8_t depth_after;}gpm2_window_push_out_t;
typedef struct{uint8_t depth;uint32_t saved_font;uint32_t window_valid;uint32_t saved_slot;}gpm2_window_pop_in_t;
typedef struct{int32_t result;uint32_t message_type;uint32_t restore_copies;uint32_t finalize_calls;uint32_t destroy_zero;uint8_t depth_after;}gpm2_window_pop_out_t;
void gpm2_window_push_validation(const gpm2_window_stack_in_t *in,gpm2_window_push_out_t *out);
void gpm2_window_pop_validation(const gpm2_window_pop_in_t *in,gpm2_window_pop_out_t *out);
typedef struct{uint8_t depth;}gpm2_context_reset_in_t;
typedef struct{uint8_t depth_after;uint32_t pop_calls;uint32_t push_calls;uint32_t activation_calls;uint32_t base_writes;}gpm2_context_reset_out_t;
void gpm2_context_pop_reset(const gpm2_context_reset_in_t *in,gpm2_context_reset_out_t *out);
void gpm2_context_depth_decrement(const gpm2_context_reset_in_t *in,gpm2_context_reset_out_t *out);
void gpm2_window_base_init(gpm2_context_reset_out_t *out);
typedef struct{uint32_t handle;uint32_t count;uint32_t start;uint32_t entries[7];}gpm2_history_lookup_in_t;
int32_t gpm2_history_lookup(const gpm2_history_lookup_in_t *in);
typedef struct{uint32_t handle;uint32_t count;uint32_t entries[7];}gpm2_history_insert_in_t;
typedef struct{int32_t slot;uint32_t count_after;uint32_t copy_calls;}gpm2_history_insert_out_t;
void gpm2_history_insert(const gpm2_history_insert_in_t *in,gpm2_history_insert_out_t *out);
typedef struct{int32_t counter;}gpm2_counter_in_t;
typedef struct{int32_t counter_after;uint8_t byte_after;uint32_t flag;uint32_t dc_get;uint32_t palette_set;uint32_t paint_calls;uint32_t dc_release;}gpm2_state_callback_out_t;
void gpm2_window0_dc_paint(uint32_t x,uint32_t y,uint32_t w,uint32_t h,gpm2_state_callback_out_t *out);
void gpm2_counter_decrement(gpm2_counter_in_t *in,gpm2_state_callback_out_t *out);
void gpm2_counter_increment(gpm2_counter_in_t *in,gpm2_state_callback_out_t *out);
void gpm2_counter_reset_inactive(gpm2_state_callback_out_t *out);
void gpm2_counter_reset_active(gpm2_state_callback_out_t *out);
void gpm2_flag_set_a(gpm2_state_callback_out_t *out);
void gpm2_flag_set_b(gpm2_state_callback_out_t *out);
typedef struct{uint32_t window_exists;uint32_t flags;}gpm2_dialog_destroy_in_t;
typedef struct{uint32_t result;uint32_t message_calls;uint32_t destroy_calls;}gpm2_dialog_destroy_out_t;
typedef struct{uint32_t zero_writes;}gpm2_dialog_clear_out_t;
typedef struct{uint32_t class_arg;uint32_t register_result;}gpm2_dialog_class_in_t;
typedef struct{uint32_t window_lookup;uint32_t string_load;uint32_t class_writes;uint32_t result;}gpm2_dialog_class_out_t;
void gpm2_dialog_destroy(const gpm2_dialog_destroy_in_t *in,gpm2_dialog_destroy_out_t *out);
void gpm2_dialog_clear(gpm2_dialog_clear_out_t *out);
void gpm2_dialog_register_class(const gpm2_dialog_class_in_t *in,gpm2_dialog_class_out_t *out);
typedef struct{uint32_t hook_exists;}gpm2_hook_unhook_in_t;
typedef struct{uint32_t result;uint32_t unhook_calls;}gpm2_hook_out_t;
typedef struct{int32_t code;int32_t x;int32_t y;}gpm2_hook_proc_in_t;
typedef struct{uint32_t point_copies;uint32_t dc_get;uint32_t paint_calls;uint32_t dc_release;uint32_t next_calls;}gpm2_hook_proc_out_t;
uint32_t gpm2_hook_install_deadlane(void);
void gpm2_hook_uninstall(const gpm2_hook_unhook_in_t *in,gpm2_hook_out_t *out);
void gpm2_hook_proc(const gpm2_hook_proc_in_t *in,gpm2_hook_proc_out_t *out);
typedef struct{uint32_t flag20;}gpm2_crosshair_paint_in_t;
typedef struct{uint32_t rect_queries;uint32_t format_calls;uint32_t color_sets;uint32_t text_calls;}gpm2_crosshair_paint_out_t;
typedef struct{uint32_t window_lookup;uint32_t callback_value;uint32_t message_calls;}gpm2_callback_install_out_t;
void gpm2_crosshair_paint(const gpm2_crosshair_paint_in_t *in,gpm2_crosshair_paint_out_t *out);
void gpm2_dialog_callback_install(gpm2_callback_install_out_t *out);
typedef struct{uint32_t message;uint32_t command;}gpm2_save_dialog_proc_in_t;
typedef struct{uint32_t result;uint32_t dc_get;uint32_t dc_release;uint32_t init_writes;uint32_t state_reads;uint32_t text_format;uint32_t list_message;uint32_t redraw;}gpm2_save_dialog_proc_out_t;
void gpm2_dialog_proc(const gpm2_save_dialog_proc_in_t *in,gpm2_save_dialog_proc_out_t *out);
typedef struct{uint32_t start;uint32_t valid_mask;}gpm2_candidate_search_in_t;
typedef struct{uint32_t counter;int32_t search_result;}gpm2_selection_in_t;
typedef struct{int32_t result;uint32_t byte_writes;uint32_t word_writes;}gpm2_candidate_search_out_t;
typedef struct{uint32_t counter_after;uint32_t search_arg;uint32_t failure_calls;uint32_t record_copy_bytes;uint32_t save_calls;}gpm2_selection_out_t;
typedef struct{uint32_t path_base;uint32_t format_calls;uint32_t save_calls;}gpm2_save_out_t;
int32_t gpm2_candidate_search(const gpm2_candidate_search_in_t *in,gpm2_candidate_search_out_t *out);
void gpm2_selection_cycle(const gpm2_selection_in_t *in,gpm2_selection_out_t *out);
void gpm2_record_save(uint32_t base,gpm2_save_out_t *out);
typedef struct{uint32_t callback_registers;uint32_t control_creates;uint32_t palette_ops;uint32_t text_format;uint32_t display_calls;uint32_t finish_calls;}gpm2_save_ui_out_t;
typedef struct{uint32_t state;uint32_t helper_result;}gpm2_save_state_in_t;
typedef struct{uint32_t mode_writes;uint32_t indirect_calls;uint32_t state_after;}gpm2_save_state_out_t;
void gpm2_save_ui_build(gpm2_save_ui_out_t *out);
void gpm2_save_state_callback(const gpm2_save_state_in_t *in,gpm2_save_state_out_t *out);
typedef struct{uint8_t init_state;int32_t selection;}gpm2_save_paint_in_t;
typedef struct{uint32_t init_calls;uint32_t alt_init_calls;uint32_t chrome_calls;uint32_t detail_calls;uint32_t terminal_a;uint32_t terminal_b;uint8_t state_after;}gpm2_save_paint_out_t;
void gpm2_save_paint(const gpm2_save_paint_in_t *in,gpm2_save_paint_out_t *out);
typedef struct{uint32_t record_byte;uint32_t arg;}gpm2_save_child_in_t;
typedef struct{uint32_t resource_id;uint32_t text_calls;uint32_t border_calls;uint32_t extra_calls;}gpm2_save_child_out_t;
void gpm2_save_child_a(const gpm2_save_child_in_t *in,gpm2_save_child_out_t *out);
void gpm2_save_child_b(const gpm2_save_child_in_t *in,uint32_t mode_byte,gpm2_save_child_out_t *out);
typedef struct{uint32_t count;uint32_t arg;uint16_t rows[3][32];}gpm2_save_list_in_t;
typedef struct{uint32_t header_draws;uint32_t rows_drawn;uint32_t fallback_dates;uint32_t formatted_dates;uint32_t row_step;uint32_t final_rects;}gpm2_save_list_out_t;
void gpm2_save_list_paint(const gpm2_save_list_in_t *in,gpm2_save_list_out_t *out);
typedef struct{uint32_t callback_registers;uint32_t control_creates;uint32_t finish_calls;uint32_t activation_calls;}gpm2_save_mode_ui_out_t;
typedef struct{uint32_t mode;int32_t selection;int32_t search_result;}gpm2_save_input_in_t;
typedef struct{int32_t selection_after;uint32_t search_calls;uint32_t failure_calls;uint32_t rebuild_calls;}gpm2_save_input_out_t;
void gpm2_save_mode_ui_create(gpm2_save_mode_ui_out_t *out);
void gpm2_save_mode_input(const gpm2_save_input_in_t *in,gpm2_save_input_out_t *out);
typedef struct{uint32_t calls;}gpm2_call_count_out_t;
typedef struct{uint8_t entries[256][4];uint32_t iterations;}gpm2_palette_out_t;
typedef struct{uint32_t first_entry;uint32_t rotations;uint32_t palette_creates;uint32_t palette_applies;}gpm2_palette_rotate_out_t;
void gpm2_save_empty_callback(void);
void gpm2_save_failure_sequence(gpm2_call_count_out_t *out);
void gpm2_palette_extract(const uint8_t source[1024],gpm2_palette_out_t *out);
void gpm2_palette_rotate(uint32_t entries[256],gpm2_palette_rotate_out_t *out);
void gpm2_window_callback_register(gpm2_call_count_out_t *out);
typedef struct{uint32_t mode;int32_t text_len;uint32_t save_count;int32_t search_same;uint32_t sound_enabled;}gpm2_save_dispatch_in_t;
typedef struct{uint32_t state_copies;uint32_t close_calls;uint32_t byte_writes;uint32_t helper_calls;uint32_t create_ui_calls;uint32_t transition_calls;uint32_t error_calls;uint32_t search_calls;uint32_t sound_paths;uint32_t finish_calls;int32_t length_after;uint32_t format_calls;uint32_t ui_update_calls;uint32_t callback_installs;uint32_t callback_id;}gpm2_save_dispatch_out_t;
void gpm2_save_input_dispatch(const gpm2_save_dispatch_in_t *in,gpm2_save_dispatch_out_t *out);
typedef struct{int32_t counter;}gpm2_wipe_in_t;
typedef struct{int32_t width;uint32_t first_blits;uint32_t second_blits;uint32_t rect_calls;int32_t counter_after;uint32_t finish_calls;}gpm2_wipe_out_t;
typedef struct{int32_t byte;}gpm2_save_byte_in_t;
typedef struct{uint32_t byte_writes;uint32_t child_calls;uint32_t format_calls;uint32_t ui_updates;}gpm2_save_byte_out_t;
typedef struct{uint32_t state_writes;uint32_t record_helpers;uint32_t child_calls;uint32_t selected_byte;}gpm2_record_state_out_t;
void gpm2_wipe_step(const gpm2_wipe_in_t *in,gpm2_wipe_out_t *out);
void gpm2_save_byte_update(const gpm2_save_byte_in_t *in,gpm2_save_byte_out_t *out);
void gpm2_record_state_update(const gpm2_save_byte_in_t *in,gpm2_record_state_out_t *out);
typedef struct{int32_t counter;}gpm2_noise_in_t;
typedef struct{uint32_t iterations;uint32_t random_calls;uint32_t pixel_draws;uint32_t rect_calls;int32_t counter_after;uint32_t finish_calls;}gpm2_noise_out_t;
void gpm2_noise_step(const gpm2_noise_in_t *in,gpm2_noise_out_t *out);
typedef struct{int32_t counter;}gpm2_grid_in_t;
typedef struct{uint32_t initial_draws;uint32_t tile_blits;uint32_t rect_calls;int32_t counter_after;uint32_t finish_calls;}gpm2_grid_out_t;
void gpm2_grid_step(const gpm2_grid_in_t *in,gpm2_grid_out_t *out);
typedef struct{uint32_t count;uint8_t extra[4];uint16_t length[4];uint16_t year[4];}gpm2_big_list_in_t;
typedef struct{uint32_t header_draws;uint32_t rows_drawn;uint32_t base_draws;uint32_t fallback_dates;uint32_t formatted_dates;uint32_t detail_lines;uint32_t final_row_effects;}gpm2_big_list_out_t;
void gpm2_big_list_paint(const gpm2_big_list_in_t *in,gpm2_big_list_out_t *out);
typedef struct{int32_t text_len;int32_t best;uint32_t flag_count;uint32_t first_stat_low;uint32_t first_target_match;uint32_t second_stat_low;}gpm2_transition_in_t;
typedef struct{uint32_t scan_iterations;uint32_t clamp_errors;int32_t length_after;uint32_t empty_errors;uint32_t confirm_errors;uint32_t early_return;uint32_t format_calls;uint32_t ui_updates;uint32_t sound_calls;uint32_t flag_iterations;uint32_t stat_adds;uint32_t byte_writes;uint32_t scaled_calls;uint32_t record_reset_iterations;uint32_t activation_calls;uint32_t record_init_writes;uint32_t final_calls;}gpm2_transition_out_t;
void gpm2_save_transition(const gpm2_transition_in_t *in,gpm2_transition_out_t *out);
typedef struct{uint32_t command;uint32_t flag;int32_t lookup_result;}gpm2_post_command_in_t;
typedef struct{uint32_t init_calls;uint32_t base_calls;uint32_t error_calls;uint32_t reset_calls;uint32_t lane_a_calls;uint32_t lane_b_calls;uint32_t lane_c_calls;uint32_t lane_d_calls;uint32_t success_calls;uint32_t failure_calls;}gpm2_post_command_out_t;
typedef struct{uint32_t pack_calls;uint32_t args[3];}gpm2_pack_out_t;
void gpm2_post_command(const gpm2_post_command_in_t *in,gpm2_post_command_out_t *out);
void gpm2_pack3_wrapper(uint32_t a,uint32_t b,uint32_t c,gpm2_pack_out_t *out);
typedef struct{uint32_t open_ok;uint8_t types[4];}gpm2_loader_in_t;
typedef struct{uint32_t fixed_reads;uint32_t outer_iterations;uint32_t table_writes;uint32_t type_counts[4];uint32_t close_calls;}gpm2_loader_out_t;
void gpm2_save_data_loader(const gpm2_loader_in_t *in,gpm2_loader_out_t *out);
typedef struct{uint32_t create_calls;uint32_t initial_value;}gpm2_small_create_out_t;
typedef struct{int32_t total;int32_t current;uint32_t mode_is_117;}gpm2_record_loop_in_t;
typedef struct{uint32_t iterations;uint32_t record_writes;uint32_t mode_zero_writes;uint32_t mode_one_writes;uint32_t callbacks;uint32_t final_calls;}gpm2_record_loop_out_t;
void gpm2_small_create(gpm2_small_create_out_t *out);
void gpm2_record_loop(const gpm2_record_loop_in_t *in,gpm2_record_loop_out_t *out);
typedef struct{uint32_t command;uint32_t valid;uint32_t header_equal;}gpm2_record_callback_in_t;
typedef struct{uint32_t scan_iterations;uint32_t reset_writes;uint32_t cleanup_calls;uint32_t action_calls;uint32_t error_calls;uint32_t alt_calls;uint32_t bool_arg;int32_t direct_arg;uint32_t final_actions;}gpm2_record_callback_out_t;
void gpm2_record_callback(const gpm2_record_callback_in_t *in,gpm2_record_callback_out_t *out);
typedef struct{uint32_t create_calls;uint32_t first_value;uint32_t second_value;}gpm2_small_forward_out_t;
typedef struct{uint32_t event;uint32_t gate;int32_t byte;}gpm2_byte_event_in_t;
typedef struct{uint32_t byte_writes;uint32_t nonzero_calls;uint32_t zero_calls;}gpm2_byte_event_out_t;
typedef struct{uint32_t event;}gpm2_output_event_in_t;
typedef struct{uint32_t output_writes;uint32_t pointer_id;uint32_t teardown_calls;}gpm2_output_event_out_t;
void gpm2_small_forward_create(gpm2_small_forward_out_t *out);
void gpm2_byte_event_callback(const gpm2_byte_event_in_t *in,gpm2_byte_event_out_t *out);
void gpm2_output_event_callback(const gpm2_output_event_in_t *in,gpm2_output_event_out_t *out);
typedef struct{uint32_t arg;uint32_t copied_field_is_two;int32_t first_create;int32_t second_create;uint32_t validate_ok;uint32_t global_is_99;}gpm2_session_dispatch_in_t;
typedef struct{uint32_t copy_operations;uint32_t string_copies;uint32_t create_calls;uint32_t validation_calls;uint32_t error_calls;uint32_t success_calls;uint32_t result;}gpm2_session_dispatch_out_t;
void gpm2_session_dispatch(const gpm2_session_dispatch_in_t *in,gpm2_session_dispatch_out_t *out);
typedef struct{uint32_t arg;}gpm2_action_select_in_t;
typedef struct{uint32_t teardown_calls;uint32_t nonzero_calls;uint32_t zero_calls;}gpm2_action_select_out_t;
typedef struct{uint32_t forward_calls;uint32_t first;uint32_t second;}gpm2_swap_forward_out_t;
void gpm2_action_select(const gpm2_action_select_in_t *in,gpm2_action_select_out_t *out);
void gpm2_swap_forward(uint32_t a,uint32_t b,gpm2_swap_forward_out_t *out);
typedef struct{uint32_t a;uint32_t b;uint32_t first_a_matches;uint32_t first_b_matches;uint32_t second_a_matches;uint32_t second_b_matches;}gpm2_player_swap_in_t;
typedef struct{uint32_t lookup_calls;uint32_t cross_byte_writes;uint32_t first_scan_iterations;uint32_t first_replacements;uint32_t second_scan_iterations;uint32_t second_replacements;uint32_t large_copy_operations;uint32_t state_byte_writes;uint32_t block_copy_operations;}gpm2_player_swap_out_t;
void gpm2_player_swap(const gpm2_player_swap_in_t *in,gpm2_player_swap_out_t *out);
typedef struct{uint32_t mode;}gpm2_file_dialog_create_in_t;
typedef struct{uint32_t create_calls;uint32_t callback_id;uint32_t message_id;}gpm2_file_dialog_create_out_t;
typedef struct{uint32_t message;uint32_t command;uint32_t text_len;uint32_t trailing_slash;}gpm2_file_dialog_proc_in_t;
typedef struct{uint32_t init_calls;uint32_t text_calls;uint32_t append_calls;uint32_t close_reads;uint32_t result_writes;uint32_t result;}gpm2_file_dialog_proc_out_t;
void gpm2_file_dialog_create(const gpm2_file_dialog_create_in_t *in,gpm2_file_dialog_create_out_t *out);
void gpm2_file_dialog_proc(const gpm2_file_dialog_proc_in_t *in,gpm2_file_dialog_proc_out_t *out);
typedef struct{int32_t parent_width;int32_t parent_height;int32_t child_width;int32_t child_height;}gpm2_center_in_t;
typedef struct{uint32_t rect_queries;uint32_t metric_calls;int32_t x;int32_t y;uint32_t move_calls;}gpm2_center_out_t;
void gpm2_center_dialog(const gpm2_center_in_t *in,gpm2_center_out_t *out);
typedef struct{uint32_t message;uint32_t command;uint32_t mode;uint32_t first_selection;uint32_t second_selection;}gpm2_alt_dialog_in_t;
typedef struct{uint32_t center_calls;uint32_t title_loads;uint32_t enable_calls;uint32_t radio_checks;uint32_t text_copies;uint32_t scan_loops;uint32_t baud_value;uint32_t end_dialogs;uint32_t result;}gpm2_alt_dialog_out_t;
void gpm2_alt_dialog_proc(const gpm2_alt_dialog_in_t *in,gpm2_alt_dialog_out_t *out);
typedef struct{uint32_t log_writes;uint32_t format_calls;}gpm2_diag_write_out_t;
typedef struct{uint32_t global_writes;uint32_t helper_calls;uint32_t type_value;}gpm2_diag_init_out_t;
typedef struct{uint32_t first_flag;uint32_t second_flag;}gpm2_diag_dispatch_in_t;
typedef struct{uint32_t indirect_calls;uint32_t direct_calls;uint32_t local_writes;}gpm2_diag_dispatch_out_t;
typedef struct{uint32_t forward_calls;uint32_t first_arg;uint32_t third_arg;}gpm2_diag_forward_out_t;
void gpm2_diag_write(gpm2_diag_write_out_t *out);
void gpm2_diag_init(uint32_t arg,gpm2_diag_init_out_t *out);
void gpm2_diag_dispatch(const gpm2_diag_dispatch_in_t *in,gpm2_diag_dispatch_out_t *out);
void gpm2_diag_forward(gpm2_diag_forward_out_t *out);
typedef struct{uint32_t index;}gpm2_diag_export_in_t;
typedef struct{uint32_t format_calls;uint32_t open_calls;uint32_t write_calls;uint32_t helper_calls;uint32_t byte_copies;uint32_t close_calls;uint32_t final_calls;uint32_t table_selections[4];}gpm2_diag_export_out_t;
void gpm2_diag_export(const gpm2_diag_export_in_t *in,gpm2_diag_export_out_t *out);
typedef struct{uint32_t local_reads;uint32_t external_writes;uint32_t calls;}gpm2_dead_copy_out_t;
void gpm2_dead_copy(gpm2_dead_copy_out_t *out);
typedef struct{uint32_t enabled;uint32_t player_count;uint32_t mode;}gpm2_state_init_in_t;
typedef struct{uint32_t initial_writes;uint32_t reset_iterations;uint32_t player_iterations;uint32_t search_iterations;uint32_t assignment_writes;uint32_t team_iterations;uint32_t static_byte_writes;uint32_t message_iterations;uint32_t copy_calls;uint32_t dispatch_calls;uint32_t terminal_calls;uint32_t format_calls;uint32_t mode2_calls;uint32_t final_writes;}gpm2_state_init_out_t;
void gpm2_state_init(const gpm2_state_init_in_t *in,gpm2_state_init_out_t *out);
typedef struct{uint32_t dead_writes;}gpm2_dead_state_out_t;
typedef struct{uint32_t enabled;}gpm2_pack4_in_t;
typedef struct{uint32_t byte_writes;uint32_t packed_bytes;uint32_t message_calls;}gpm2_pack4_out_t;
void gpm2_dead_state(gpm2_dead_state_out_t *out);
void gpm2_pack4_message(const gpm2_pack4_in_t *in,gpm2_pack4_out_t *out);
typedef struct{uint32_t allocation_success;uint32_t object_success;uint32_t final_result;}gpm2_comm_init_in_t;
typedef struct{uint32_t initial_global_writes;uint32_t allocation_calls;uint32_t object_writes;uint32_t object_calls;uint32_t close_calls;uint32_t communication_writes;uint32_t copy_calls;uint32_t helper_calls;uint32_t reset_iterations;uint32_t final_calls;uint32_t result;}gpm2_comm_init_out_t;
void gpm2_comm_init(const gpm2_comm_init_in_t *in,gpm2_comm_init_out_t *out);
typedef struct{uint32_t active;}gpm2_slot_close_in_t;typedef struct{uint32_t close_calls;uint32_t clear_writes;int32_t result;}gpm2_slot_close_out_t;
typedef struct{uint32_t active_mask;}gpm2_slot_scan_in_t;typedef struct{int32_t result;uint32_t iterations;}gpm2_slot_scan_out_t;
typedef struct{uint32_t enabled;}gpm2_shutdown_a_in_t;typedef struct{uint32_t helper_calls;uint32_t message_calls;uint32_t clear_writes;int32_t result;}gpm2_shutdown_a_out_t;
typedef struct{uint32_t mode;uint32_t flag;}gpm2_shutdown_b_in_t;typedef struct{uint32_t helper_calls;uint32_t message_calls;uint32_t clear_writes;int32_t result;}gpm2_shutdown_b_out_t;
typedef struct{uint32_t helper_calls;uint32_t free_calls;int32_t result;}gpm2_shutdown_final_out_t;
void gpm2_slot_close(const gpm2_slot_close_in_t *in,gpm2_slot_close_out_t *out);
void gpm2_slot_scan(const gpm2_slot_scan_in_t *in,gpm2_slot_scan_out_t *out);
int32_t gpm2_slot_scan_wrapper(const gpm2_slot_scan_in_t *in);
void gpm2_shutdown_a(const gpm2_shutdown_a_in_t *in,gpm2_shutdown_a_out_t *out);
void gpm2_shutdown_b(const gpm2_shutdown_b_in_t *in,gpm2_shutdown_b_out_t *out);
void gpm2_shutdown_final(gpm2_shutdown_final_out_t *out);
typedef struct{uint32_t argument;uint32_t registration_bits;}gpm2_class_init_in_t;
typedef struct{uint32_t owner_queries;uint32_t create_calls;uint32_t style_reads;uint32_t global_writes;uint32_t class_registrations;uint32_t resource_calls;uint32_t callback_values[3];uint32_t result;}gpm2_class_init_out_t;
void gpm2_class_init(const gpm2_class_init_in_t *in,gpm2_class_init_out_t *out);
typedef struct{uint32_t unregister_calls;}gpm2_comm_unregister_out_t;
typedef struct{uint32_t existing;}gpm2_comm_child_in_t;
typedef struct{uint32_t copy_calls;uint32_t message_calls;uint32_t create_calls;uint32_t show_calls;uint32_t update_calls;uint32_t move_calls;}gpm2_comm_child_out_t;
typedef struct{uint32_t create_calls;uint32_t dc_calls;uint32_t message_calls;uint32_t resource_loads;uint32_t show_calls;uint32_t update_calls;}gpm2_comm_window_out_t;
void gpm2_comm_unregister(gpm2_comm_unregister_out_t *out);
void gpm2_comm_child_window(const gpm2_comm_child_in_t *in,gpm2_comm_child_out_t *out);
void gpm2_comm_window_create(gpm2_comm_window_out_t *out);
uint32_t gpm2_comm_window_exists(uint32_t state);
typedef struct{uint32_t message;uint32_t wparam;uint32_t extension_match;uint32_t enum_count;}gpm2_comm_class_proc_in_t;
typedef struct{uint32_t send_messages;uint32_t helper_calls;uint32_t forward_calls;uint32_t copy_calls;uint32_t compare_calls;uint32_t enum_iterations;uint32_t text_updates;uint32_t close_calls;uint32_t free_calls;uint32_t result;}gpm2_comm_class_proc_out_t;
void gpm2_comm_class_proc(const gpm2_comm_class_proc_in_t *in,gpm2_comm_class_proc_out_t *out);
typedef struct{uint32_t message;uint32_t wparam;uint32_t notify_result;}gpm2_comm_main_proc_in_t;
typedef struct{uint32_t key_calls;uint32_t forward_calls;uint32_t create_calls;uint32_t gdi_setup_calls;uint32_t copy_calls;uint32_t measure_calls;uint32_t layout_calls;uint32_t cleanup_calls;uint32_t window_calls;uint32_t clear_writes;uint32_t move_calls;uint32_t center_calls;uint32_t command_calls;uint32_t result;}gpm2_comm_main_proc_out_t;
void gpm2_comm_main_proc(const gpm2_comm_main_proc_in_t *in,gpm2_comm_main_proc_out_t *out);
typedef struct{uint32_t message;}gpm2_comm_subclass_proc_in_t;
typedef struct{uint32_t subclass_calls;uint32_t forward_calls;}gpm2_comm_subclass_proc_out_t;
void gpm2_comm_subclass_proc(const gpm2_comm_subclass_proc_in_t *in,gpm2_comm_subclass_proc_out_t *out);
typedef struct{uint32_t message;uint32_t wparam;uint32_t lparam;uint32_t command_target_match;}gpm2_comm_window_proc_in_t;
typedef struct{uint32_t create_windows;uint32_t helper_calls;uint32_t resource_loads;uint32_t copy_calls;uint32_t measure_calls;uint32_t dc_calls;uint32_t focus_calls;uint32_t clear_writes;uint32_t move_calls;uint32_t dialog_creates;uint32_t subclass_calls;uint32_t update_calls;uint32_t forward_calls;uint32_t result;}gpm2_comm_window_proc_out_t;
void gpm2_comm_window_proc(const gpm2_comm_window_proc_in_t *in,gpm2_comm_window_proc_out_t *out);
typedef struct{uint32_t message;uint32_t command;uint32_t player_count;uint32_t selected_player;uint32_t flag_mask;uint32_t checked_mask;uint32_t radio_index;}gpm2_comm_dialog_in_t;
typedef struct{uint32_t center_calls;uint32_t radio_writes;uint32_t text_writes;uint32_t feature_writes;uint32_t speed_writes;uint32_t close_reads;uint32_t result_writes;uint32_t scan_iterations;uint32_t state_writes;uint32_t end_dialogs;uint32_t result;}gpm2_comm_dialog_out_t;
void gpm2_comm_dialog_proc(const gpm2_comm_dialog_in_t *in,gpm2_comm_dialog_out_t *out);
typedef struct{uint32_t player_count;uint32_t selected_player;uint32_t enable_mask;uint32_t sound_flag;uint32_t screen_flag;}gpm2_comm_process_in_t;
typedef struct{uint32_t format_calls;uint32_t length_calls;uint32_t append_calls;uint32_t window_messages;uint32_t scan_iterations;uint32_t send_calls;uint32_t sound_calls;uint32_t screen_calls;}gpm2_comm_process_out_t;
typedef struct{uint32_t byte_value;}gpm2_comm_byte_out_t;
typedef struct{uint32_t window_exists;}gpm2_comm_update_in_t;
typedef struct{uint32_t update_calls;uint32_t result;}gpm2_comm_update_out_t;
void gpm2_comm_process(const gpm2_comm_process_in_t *in,gpm2_comm_process_out_t *out);
void gpm2_comm_byte_set(gpm2_comm_byte_out_t *out);
void gpm2_comm_byte_clear(gpm2_comm_byte_out_t *out);
void gpm2_comm_update_window(const gpm2_comm_update_in_t *in,gpm2_comm_update_out_t *out);
typedef struct{uint32_t writes;}gpm2_comm_setter_out_t;
typedef struct{uint32_t count;uint32_t input_index;}gpm2_player_insert_in_t;
typedef struct{int32_t result;uint32_t copy_bytes;uint32_t selected;}gpm2_player_insert_out_t;
typedef struct{uint32_t count;uint32_t index;uint32_t selected;}gpm2_player_remove_in_t;
typedef struct{int32_t result;uint32_t shift_iterations;uint32_t copy_bytes;uint32_t selected_adjustments;uint32_t first_byte_writes;}gpm2_player_remove_out_t;
void gpm2_comm_set_all(gpm2_comm_setter_out_t *out);
void gpm2_comm_set_first(gpm2_comm_setter_out_t *out);
void gpm2_comm_set_second(gpm2_comm_setter_out_t *out);
void gpm2_comm_set_third(gpm2_comm_setter_out_t *out);
void gpm2_player_insert(const gpm2_player_insert_in_t *in,gpm2_player_insert_out_t *out);
void gpm2_player_remove(const gpm2_player_remove_in_t *in,gpm2_player_remove_out_t *out);
typedef struct{uint32_t forward_calls;}gpm2_packet_forward_out_t;
typedef struct{uint32_t mode;}gpm2_packet_setup_in_t;
typedef struct{uint32_t state_writes;uint32_t clear_iterations;uint32_t copy_bytes;uint32_t protocol;uint32_t flags_or2;uint32_t forward_calls;}gpm2_packet_setup_out_t;
void gpm2_packet_forward(gpm2_packet_forward_out_t *out);
void gpm2_packet_setup(const gpm2_packet_setup_in_t *in,gpm2_packet_setup_out_t *out);

typedef struct{uint32_t *counter_61b254;uint32_t *threshold_7191ec;uint32_t window_6e932c;uint8_t *icon_cycle_index;uint32_t *icon_control_flag;int32_t window_state_result;}gpm2_race_speech_timer_in_t;
typedef struct{int32_t killtimer_events;uint32_t killtimer_args[2];int32_t icon_events;int32_t icon_code;uint32_t counter_value;uint32_t threshold_value;int32_t result;}gpm2_race_speech_timer_out_t;
int32_t gpm2_race_speech_timer_tick(const gpm2_race_speech_timer_in_t *in,gpm2_race_speech_timer_out_t *out);
int32_t gpm2_race_speech_timer_stop(const gpm2_race_speech_timer_in_t *in,gpm2_race_speech_timer_out_t *out);

typedef struct{uint16_t mode_word_6b4754;int32_t open_result;uint32_t window_6e932c;int32_t speech_play_result;}gpm2_race_sound_file_play_in_t;
typedef struct{int32_t open_events;int32_t close_events;int32_t append_events;int32_t copy_events;char current_7192c0[128];char prior_7191f8[128];int32_t speech_play_events;uint32_t speech_window;char speech_text[128];int32_t result;}gpm2_race_sound_file_play_out_t;
int32_t gpm2_race_sound_file_play(int32_t flags,const char *filename,const gpm2_race_sound_file_play_in_t *in,gpm2_race_sound_file_play_out_t *out);

typedef struct{uint16_t mode_word_6b4754;uint32_t *current_5caf60;uint32_t *playback_61b258;const char *resource_text;gpm2_race_sound_file_play_in_t file_play;}gpm2_race_music_sample_in_t;
typedef struct{int32_t loadstring_events;int32_t loadstring_id;int32_t file_play_events;gpm2_race_sound_file_play_out_t file_play;int32_t sleep_events;char sleep_labels[2][48];uint32_t current_value;uint32_t playback_value;int32_t result;}gpm2_race_music_sample_out_t;
int32_t gpm2_race_music_sample_play(int32_t sound_index,const gpm2_race_music_sample_in_t *in,gpm2_race_music_sample_out_t *out);

/* FUN_004810e0 composed with its genuine FUN_004b3530 callee. Unlike the
   leaf key-cycle helper, this preserves oracle ordering: the playback dword
   is written, the window-state result selects the sound index, the sound
   helper runs, and only then the cycle byte increments/wraps. */
int32_t gpm2_race_key_one_icon_cycle_sound(uint8_t *cycle_index,
                                           uint32_t *control_flag,
                                           const gpm2_race_key_one_icon_cycle_in_t *in,
                                           const gpm2_race_music_sample_in_t *sound_in,
                                           gpm2_race_key_one_icon_cycle_out_t *out,
                                           gpm2_race_music_sample_out_t *sound_out);

typedef struct{uint32_t waveout_61b238;int32_t sndplay_result;int32_t waveclose_result;}gpm2_race_mm_wrapper_in_t;
typedef struct{int32_t entered;int32_t sndplay_events;uint32_t sndplay_args[2];int32_t waveclose_events;uint32_t waveclose_arg;int32_t result;}gpm2_race_mm_wrapper_out_t;
int32_t gpm2_race_mm_empty_3600(gpm2_race_mm_wrapper_out_t *out);
int32_t gpm2_race_mm_empty_3610(gpm2_race_mm_wrapper_out_t *out);
int32_t gpm2_race_mm_empty_3640(gpm2_race_mm_wrapper_out_t *out);
int32_t gpm2_race_mm_empty_3650(gpm2_race_mm_wrapper_out_t *out);
int32_t gpm2_race_mm_empty_3660(gpm2_race_mm_wrapper_out_t *out);
int32_t gpm2_race_mm_sound_stop(const gpm2_race_mm_wrapper_in_t *in,gpm2_race_mm_wrapper_out_t *out);
int32_t gpm2_race_mm_wave_close(const gpm2_race_mm_wrapper_in_t *in,gpm2_race_mm_wrapper_out_t *out);

typedef struct{int32_t open_result;const uint8_t *file_image;uint32_t file_size;const char *install_level;}gpm2_race_sound_init_in_t;
typedef struct{int32_t open_events;int32_t header_read_events;int32_t payload_read_events;int32_t close_events;int32_t profile_events;char profile_section[32];char profile_key[32];char profile_default[32];char profile_file[32];int32_t compare_events;int8_t mode_7191f0;uint32_t rate;uint8_t payload[16];int32_t result;}gpm2_race_sound_init_out_t;
int32_t gpm2_race_sound_initialize(const gpm2_race_sound_init_in_t *in,gpm2_race_sound_init_out_t *out);

typedef struct{uint32_t busy_55dc00;uint32_t state_55d5c4;}gpm2_network_state_in_t;
typedef struct{uint32_t *window_55d5c4;uint32_t callback_55d69c;uint32_t value_55d5c8;uint32_t cleanup_55d5d0;int32_t destroy_result;int32_t helper50a6f0_result;int32_t helper509e50_result;int32_t callback_result;int32_t helper50ab30_result;}gpm2_network_dialog_teardown_in_t;
typedef struct{int32_t destroy_events;uint32_t destroy_arg;int32_t helper50a6f0_events;int32_t helper509e50_events;uint32_t helper509e50_arg;int32_t callback_events;uint32_t callback_arg;int32_t helper50ab30_events;uint32_t window_value;int32_t result;}gpm2_network_dialog_teardown_out_t;
int32_t gpm2_network_dialog_teardown(const gpm2_network_dialog_teardown_in_t *in,gpm2_network_dialog_teardown_out_t *out);

typedef struct{uint32_t blocker_71b974;uint32_t owner_57b2c0;uint32_t network_57b2e6;uint8_t byte_66dc37;gpm2_network_dialog_teardown_in_t teardown;int32_t instance_result;uint32_t dialog_result;int32_t helper50ab80_result;uint32_t timer_result;}gpm2_network_dialog_create_in_t;
typedef struct{int32_t teardown_events;char copied_text[128];int32_t getwindowlong_events;uint32_t getwindowlong_args[2];int32_t create_dialog_events;uint32_t create_dialog_args[5];uint32_t dialog_state;uint32_t stored_55d5cc;uint32_t stored_55d69c;uint32_t stored_55d5c8;uint32_t stored_55d5d0;int32_t helper50ab80_events;int32_t helper50ab10_events;int32_t helper509e50_events;int32_t settimer_events;uint32_t settimer_args[4];uint32_t timer_state;int32_t result;}gpm2_network_dialog_create_out_t;
int32_t gpm2_network_dialog_create(const char *text,uint32_t value,uint32_t callback,const gpm2_network_dialog_create_in_t *in,gpm2_network_dialog_create_out_t *out);

typedef struct{uint8_t mode_6e8ef0;uint8_t byte_66dc37;uint32_t callback_695f00;uint32_t callback_58abe0;gpm2_network_dialog_create_in_t create;}gpm2_network_dialog_gate_in_t;
typedef struct{int32_t teardown_events;int32_t create_events;gpm2_network_dialog_create_out_t create;uint32_t forward_args[3];int32_t result;}gpm2_network_dialog_gate_out_t;
int32_t gpm2_network_dialog_gate(const char *text,uint32_t value,uint32_t callback,const gpm2_network_dialog_gate_in_t *in,gpm2_network_dialog_gate_out_t *out);
typedef struct{gpm2_network_dialog_gate_in_t gate;const char *resource_text;int32_t helper50a6f0_result;}gpm2_network_dialog_message_in_t;
typedef struct{uint8_t old_mode;uint8_t final_mode;int32_t loadstring_events;uint32_t loadstring_id;int32_t gate_events;gpm2_network_dialog_gate_out_t gate;int32_t helper50a6f0_events;int32_t result;}gpm2_network_dialog_message_out_t;
int32_t gpm2_network_dialog_message(const gpm2_network_dialog_message_in_t *in,gpm2_network_dialog_message_out_t *out);

typedef struct{uint32_t network_57b2ee;int32_t helper509e50_first;int32_t helper537790_result;}gpm2_network_display_lock_in_t;
typedef struct{int32_t helper509e50_events;uint32_t helper509e50_args[2];int32_t helper537790_events;uint32_t helper537790_arg;uint32_t lock_values[2];int32_t result;}gpm2_network_display_lock_out_t;
int32_t gpm2_network_display_lock_call(uint32_t value,const gpm2_network_display_lock_in_t *in,gpm2_network_display_lock_out_t *out);
typedef struct{int32_t dispatcher_result;}gpm2_network_forward_in_t;
typedef struct{uint32_t stored_55dbb0;uint32_t copied[6];uint32_t flags_after_mask;int32_t dispatcher_events;uint32_t dispatcher_args[5];int32_t result;}gpm2_network_forward_out_t;
int32_t gpm2_network_forward_record(uint32_t arg1,uint32_t flags,const uint32_t *record,uint32_t tail,const gpm2_network_forward_in_t *in,gpm2_network_forward_out_t *out);

typedef struct{uint32_t parent_6e932c;uint32_t dialog_55d5c4;uint32_t value_55d5cc;int32_t open_result;uint32_t dlgitem_result;gpm2_network_dialog_teardown_in_t teardown;const char *dialog_text;const char *resource_title0;const char *resource_title1;const char *resource_title2;const char *resource_button;int32_t rect_left;int32_t rect_top;int32_t rect_right;int32_t rect_bottom;}gpm2_network_dialog_proc_in_t;
typedef struct{int32_t helper503930_events;int32_t helper509970_events;uint32_t stored_541ea0;int32_t loadstring_events;uint32_t loadstring_ids[4];int32_t setwindowtext_events;uint32_t setwindowtext_targets[4];char setwindowtext[4][64];int32_t open_events;int32_t close_events;int32_t getdlgitem_events;int32_t show_events;uint32_t show_args[4][2];uint32_t busy_55dc00;uint32_t value_55d5c8;int32_t teardown_events;int32_t beginpaint_events;int32_t endpaint_events;int32_t clientrect_events;int32_t drawtext_events;int32_t rect[4];char drawtext[128];int32_t drawtext_len;int32_t result;}gpm2_network_dialog_proc_out_t;
int32_t gpm2_network_dialog_proc(uint32_t hwnd,uint32_t message,uint32_t wparam,uint32_t lparam,const gpm2_network_dialog_proc_in_t *in,gpm2_network_dialog_proc_out_t *out);

typedef struct{uint32_t network_sender_57b2e6;uint32_t window_57b2d6;uint32_t window_57b2d2;uint32_t parent_6e932c;uint8_t beep_71b958;uint8_t top_71b95c;uint8_t reposition_71b960;uint32_t callback_57b2f2;uint32_t callback_57b2f6;uint32_t callback_57b2fa;uint32_t callback_55dbb0;uint32_t callback_55d5b0;uint32_t queue_head_55d540;uint32_t count_55d54c;uint32_t expected_55d548;uint32_t case8_count;uint8_t case8_flag;uint32_t sendmessage_first_result;int32_t root_result;}gpm2_network_message_dispatch_in_t;
typedef struct{int32_t case_reached;int32_t sendmessage_events;uint32_t sendmessage_args[2][4];int32_t messagebeep_events;int32_t bringtop_events;int32_t reposition_events;int32_t callback_events;uint32_t callback_kind[3];int32_t forward_events;uint32_t forward_args[3][6];uint8_t case8_byte;uint32_t case8_count;int32_t helper504bb0_events;int32_t helper508460_events;uint32_t record_field10;uint32_t record_field14;uint32_t record_copy[6];uint32_t count_after;int32_t queue_callback_events;int32_t result;}gpm2_network_message_dispatch_out_t;
int32_t gpm2_network_message_dispatch(const uint8_t *packet,uint32_t *payload,const gpm2_network_message_dispatch_in_t *in,gpm2_network_message_dispatch_out_t *out);

typedef struct{int32_t entered;uint32_t values[7];int32_t result;}gpm2_network_sequence_reset_out_t;
int32_t gpm2_network_sequence_reset(gpm2_network_sequence_reset_out_t *out);

typedef struct{int32_t entered;int32_t result;}gpm2_network_small_out_t;
int32_t gpm2_network_empty_509b10(gpm2_network_small_out_t *out);
typedef struct{uint32_t timer_71b94c;int32_t killtimer_result;uint32_t flag_55dc0c;}gpm2_network_cleanup_in_t;
typedef struct{int32_t entered;int32_t killtimer_events;uint32_t killtimer_args[2];uint32_t timer_value;uint32_t callback_value;uint32_t flag_value;int32_t result;}gpm2_network_cleanup_out_t;
int32_t gpm2_network_timer_cleanup(const gpm2_network_cleanup_in_t *in,gpm2_network_cleanup_out_t *out);
int32_t gpm2_network_flag_set(gpm2_network_cleanup_out_t *out);
int32_t gpm2_network_flag_clear(gpm2_network_cleanup_out_t *out);
int32_t gpm2_network_flag_is_clear(const gpm2_network_cleanup_in_t *in,gpm2_network_cleanup_out_t *out);
int32_t gpm2_network_flag_value(const gpm2_network_cleanup_in_t *in,gpm2_network_cleanup_out_t *out);
typedef struct{uint32_t version;}gpm2_network_version_in_t;
typedef struct{int32_t entered;uint32_t written_value;int32_t result;}gpm2_network_misc_out_t;
int32_t gpm2_network_version_supported(const gpm2_network_version_in_t *in,gpm2_network_misc_out_t *out);
int32_t gpm2_network_queue_index_reset(gpm2_network_misc_out_t *out);
int32_t gpm2_network_dead_empty_50a850(gpm2_network_misc_out_t *out);
int32_t gpm2_network_dead_empty_50a8c0(gpm2_network_misc_out_t *out);
int32_t gpm2_network_dead_empty_50a960(gpm2_network_misc_out_t *out);
int32_t gpm2_network_dead_empty_50aac0(gpm2_network_misc_out_t *out);
int32_t gpm2_network_dead_one_50a9b0(gpm2_network_misc_out_t *out);
typedef struct{uint32_t hwnd;uint32_t version;int32_t getwindowlong_result;uint32_t createwindow_result;}gpm2_network_window_in_t;
typedef struct{int32_t version_events;int32_t getwindowlong_events;uint32_t getwindowlong_args[2];int32_t createwindow_events;uint32_t createwindow_args[12];uint32_t result_handle;int32_t result;}gpm2_network_window_out_t;
int32_t gpm2_network_window_create(const gpm2_network_window_in_t *in,gpm2_network_window_out_t *out);
typedef struct{uint32_t dialog_gate_71b9ec;}gpm2_network_session_cleanup_in_t;
typedef struct{int32_t teardown_events;int32_t helper509e50_events;uint32_t helper509e50_args[2];int32_t result;}gpm2_network_session_cleanup_out_t;
int32_t gpm2_network_session_cleanup(const gpm2_network_session_cleanup_in_t *in,gpm2_network_session_cleanup_out_t *out);
typedef struct{uint32_t parent_57b2c0;uint32_t object_57b2ca;uint32_t object_handler;uint32_t value_71b9a4;uint32_t dialog_result;uint32_t cleanup_gate_71b9ec;uint32_t terminal_55dc3c;uint32_t terminal_value_55dc38;}gpm2_network_session_dialog_in_t;
typedef struct{uint8_t byte_71b990;uint8_t byte_71b98c_initial;uint8_t byte_71b98c_final;uint32_t value_71b978_initial;uint32_t value_71b978_final;uint8_t byte_55dbd0;uint32_t stored_55dbe0;uint32_t value_55d5cc;uint32_t value_55d69c;int32_t helper53a4e0_events;uint32_t helper53a4e0_args[2];int32_t createdialog_events;uint32_t createdialog_args[5];uint32_t dialog_handle;int32_t helper53a290_events;uint32_t helper53a290_args[5];int32_t destroy_events;uint32_t destroy_args[2];int32_t cleanup_events;int32_t teardown_events;int32_t helper509e50_events;uint8_t byte_55d414;uint32_t value_71b974;int32_t terminal_callback_events;uint32_t terminal_value;int32_t helper450a70_events;uint32_t value_690a00;uint32_t value_6973c0;int32_t result;}gpm2_network_session_dialog_out_t;
int32_t gpm2_network_session_dialog(const gpm2_network_session_dialog_in_t *in,gpm2_network_session_dialog_out_t *out);
typedef struct{uint32_t parent_57b2c0;uint32_t object_57b2ca;uint32_t object_handler;uint32_t value_71b9a4;uint32_t value_71b9a0;uint32_t dialog_result;uint32_t terminal_value_55dc38;}gpm2_network_join_dialog_in_t;
typedef struct{int32_t sequence_reset_events;uint32_t sequence_values[7];int32_t helper53a4e0_events;int32_t createdialog_events;uint32_t createdialog_args[5];int32_t helper53a4f0_events;uint32_t helper53a4f0_args[4];int32_t destroy_events;uint8_t byte_71b98c_final;uint8_t byte_55d414;uint32_t value_71b978_final;int32_t terminal_callback_events;uint32_t terminal_value;int32_t helper450a70_events;uint32_t value_690a00;uint32_t value_6973c0;int32_t result;}gpm2_network_join_dialog_out_t;
int32_t gpm2_network_join_dialog(const gpm2_network_join_dialog_in_t *in,gpm2_network_join_dialog_out_t *out);
int32_t gpm2_network_empty_509d40(gpm2_network_small_out_t *out);
typedef struct{uint32_t network_57b2ee;uint32_t arg1;uint32_t arg2;uint32_t arg3;const uint8_t *payload;uint32_t payload_len;const char *install_path;int32_t create_result;int32_t write4_result;int32_t writepayload_result;int32_t close_result;uint32_t alloc_result;int32_t root_result;}gpm2_network_packet_forward_in_t;
typedef struct{int32_t lane;int32_t sprintf_events;char path[160];int32_t create_events;uint32_t create_args[2];int32_t write_events;uint32_t write_lens[2];uint32_t write4_value;uint8_t write_payload[64];int32_t close_events;int32_t helper5068a0_events;uint32_t helper5068a0_args[3];int32_t malloc_events;uint32_t malloc_size;uint32_t alloc_first;uint8_t alloc_payload[64];int32_t root_events;uint32_t root_args[6];int32_t free_events;int32_t result;}gpm2_network_packet_forward_out_t;
int32_t gpm2_network_packet_forward(const gpm2_network_packet_forward_in_t *in,gpm2_network_packet_forward_out_t *out);
typedef struct{uint32_t cursor_id;uint32_t main_window_6e932c;uint32_t class_cursor;uint32_t loaded_cursor;uint32_t setcursor_result;uint32_t network_57b2ee;uint32_t desktop_window;uint32_t instance_6f7348;const char *resource_text;uint32_t dialog_result;uint32_t cursor509e50_result;}gpm2_network_ui_cleanup_in_t;
typedef struct{int32_t showcursor_events;int32_t showcursor_args[2];int32_t getclasslong_events;uint32_t getclasslong_args[2];int32_t destroycursor_events;uint32_t destroycursor_args[2];int32_t loadcursor_events;uint32_t loadcursor_args[2];int32_t setclasslong_events;uint32_t setclasslong_args[3];int32_t setcursor_events;uint32_t setcursor_args[2];uint32_t cursor_result;int32_t mode_gate_events;int32_t helper509f00_events;int32_t desktop_events;int32_t clientrect_events;uint32_t clientrect_args[2];int32_t loadstring_events;uint32_t loadstring_args[4];char resource_text_copy[96];int32_t dialogforward_events;uint32_t dialogforward_args[3];uint32_t stored_71b9ec;int32_t cleanup509e50_events;uint32_t cleanup509e50_args[2];uint32_t stored_55dc10;int32_t result;}gpm2_network_ui_cleanup_out_t;
int32_t gpm2_network_cursor_cleanup(uint32_t cursor_id,const gpm2_network_ui_cleanup_in_t *in,gpm2_network_ui_cleanup_out_t *out);
int32_t gpm2_network_disconnect_gate(const gpm2_network_ui_cleanup_in_t *in,gpm2_network_ui_cleanup_out_t *out);
int32_t gpm2_network_disconnect_prompt(const gpm2_network_ui_cleanup_in_t *in,gpm2_network_ui_cleanup_out_t *out);
typedef struct{uint32_t arg1;uint32_t flags;const uint32_t *record;uint32_t arg4;}gpm2_network_record_forward_in_t;
typedef struct{uint32_t stored_55d5b0;uint32_t expected_55d548;uint32_t count_55d54c;uint32_t cleared[4];uint32_t record_copy[6];uint32_t selected_type;uint32_t flags_after;int32_t root_events;uint32_t root_args[6];int32_t wrapper_forward_events;uint32_t wrapper_args[4];int32_t result;}gpm2_network_record_forward_out_t;
int32_t gpm2_network_record_forward(const gpm2_network_record_forward_in_t *in,gpm2_network_record_forward_out_t *out);
int32_t gpm2_network_record_forward_wrapper(const gpm2_network_record_forward_in_t *in,gpm2_network_record_forward_out_t *out);
typedef struct{uint32_t block_71b944;uint32_t network_57b2ee;uint32_t object_57b2ca;uint32_t object_handler;uint32_t queue_57b294;uint32_t players_57b2ea;uint32_t local_57b2e6;uint32_t init_71b9e0;uint32_t type;uint32_t flags;uint32_t recipient;uint32_t flags4;uint32_t var0;uint32_t var1;const char *string_payload;int32_t send_result;}gpm2_network_root_in_t;
typedef struct{int32_t early;int32_t entered;uint32_t init_after_entry;int32_t sequence_reset_events;int32_t object_callback_events;uint32_t busy_55dc00;uint32_t recipient_first;uint32_t recipient_last;uint32_t payload_len;uint32_t payload_value;uint32_t payload_extra;uint8_t header_type0;uint32_t header_type;uint32_t header_sender;int32_t memset_events;uint32_t recipient_mask;uint32_t local_mask;uint32_t send_mask;uint32_t send_success_mask;uint32_t callback_mask;uint32_t send_lengths[8];int32_t type3_count_events;int32_t type3_copy_events;uint32_t varargs_consumed;int32_t result_unknown;int32_t result;}gpm2_network_root_out_t;
int32_t gpm2_network_root_dispatch(const gpm2_network_root_in_t *in,gpm2_network_root_out_t *out);
typedef struct{uint32_t players_57b2ea;uint32_t local_57b2e6;uint32_t index;}gpm2_network_player_remove_in_t;
typedef struct{uint32_t copy_events;uint32_t copies[8][2];uint32_t local_after;uint8_t first_byte;int32_t result;}gpm2_network_player_remove_out_t;
int32_t gpm2_network_player_remove(const gpm2_network_player_remove_in_t *in,gpm2_network_player_remove_out_t *out);
typedef struct{uint32_t arg1;const char *path;uint32_t arg3;const uint8_t *file_bytes;uint32_t file_size;uint32_t chunk_54e7f6;uint32_t throttle_54e7f2;uint32_t alloc_result;int32_t open_result;}gpm2_network_file_transfer_in_t;
typedef struct{int32_t open_events;uint32_t open_args[2];int32_t seek_events;uint32_t seek_args[4][3];int32_t malloc_events;uint32_t malloc_size;int32_t root_events;uint32_t root_types[8];uint32_t root_lens[8];uint8_t packet_head[8][3];int32_t displaywait_events;uint32_t displaywait_args[2];int32_t sleep_events;int32_t read_events;uint32_t read_lens[8];int32_t free_events;int32_t close_events;int32_t result;}gpm2_network_file_transfer_out_t;
int32_t gpm2_network_file_transfer(const gpm2_network_file_transfer_in_t *in,gpm2_network_file_transfer_out_t *out);
typedef struct{uint32_t cursor_55dba8;uint8_t count_57b2fe;const uint8_t *bytes;uint32_t len;int32_t helper508490_result;int32_t arg0;int32_t arg1;}gpm2_network_serialize_helper_in_t;
typedef struct{uint8_t emitted[96];uint32_t emitted_count;uint32_t cursor_delta;uint8_t count_after;int32_t helper508490_events;int32_t log_events;uint32_t log_args[2];uint8_t clear_54e7fa;uint8_t clear_66d254;uint32_t clear_57b3cc;int32_t value_57b3c8;int32_t value_55dbcc;int32_t result;}gpm2_network_serialize_helper_out_t;
int32_t gpm2_network_emit_byte(uint8_t value,gpm2_network_serialize_helper_out_t *out);
int32_t gpm2_network_emit_bytes(uint32_t len,const uint8_t *bytes,gpm2_network_serialize_helper_out_t *out);
int32_t gpm2_network_status_check(uint8_t value,const gpm2_network_serialize_helper_in_t *in,gpm2_network_serialize_helper_out_t *out);
int32_t gpm2_network_threshold_set(int32_t arg0,int32_t arg1,gpm2_network_serialize_helper_out_t *out);
typedef struct{uint32_t network_57b2ee;uint32_t object_57b2ca;uint32_t object_handler;uint8_t type;uint32_t value;uint32_t dword_71b984;uint32_t packet_len_57b2a6;const uint8_t *payload;uint32_t payload_len;uint16_t checksum;int32_t status_result;}gpm2_network_serializer_in_t;
typedef struct{int32_t entered;int32_t object_callback_events;int32_t log_events;int32_t disconnect_gate_events;uint8_t byte_71b990;uint32_t selected_len;uint32_t selected_source;uint32_t stored_55d410;uint8_t packet[192];uint32_t packet_len;uint16_t checksum_value;int32_t status_events;int32_t status_result;int32_t result;}gpm2_network_serializer_out_t;
int32_t gpm2_network_serializer(const gpm2_network_serializer_in_t *in,gpm2_network_serializer_out_t *out);
typedef struct{uint32_t counter_71b998;uint32_t counter_71b99c;uint32_t local_57b2e6;uint8_t active_54e7fa;uint32_t base_55dbcc;uint32_t hostbase_57b3c8;uint32_t elapsed_57b3cc;}gpm2_network_watchdog_in_t;
typedef struct{uint32_t counter_71b998_after;uint32_t counter_71b99c_after;uint32_t elapsed_after;int32_t reset_events;uint32_t reset_args[2];int32_t serializer_events;uint32_t serializer_args[2];int32_t result;}gpm2_network_watchdog_out_t;
int32_t gpm2_network_watchdog(const gpm2_network_watchdog_in_t *in,gpm2_network_watchdog_out_t *out);
typedef struct{uint32_t window_57b2d6;uint32_t text;uint32_t send_results[2];}gpm2_network_log_in_t;
typedef struct{int32_t sendmessage_events;uint32_t sendmessage_args[2][4];int32_t result;}gpm2_network_log_out_t;
int32_t gpm2_network_constant_one_509940(gpm2_network_small_out_t *out);
int32_t gpm2_network_empty_509960(gpm2_network_small_out_t *out);
int32_t gpm2_network_log_send(uint32_t text,const gpm2_network_log_in_t *in,gpm2_network_log_out_t *out);
int32_t gpm2_network_log_send_alt(uint32_t text,const gpm2_network_log_in_t *in,gpm2_network_log_out_t *out);
typedef struct{uint32_t object_57b2ca;uint32_t object_handler;uint32_t handler_len;uint8_t byte_71b988;uint8_t byte_71b9e8;uint8_t byte_71b990;uint32_t queue_57b294;uint32_t value_71b974;uint32_t network_57b2ee;uint8_t byte_71b98c;uint8_t first_542310;int32_t receive_result;}gpm2_network_receive_pump_in_t;
typedef struct{int32_t entered;uint8_t busy_after_set;int32_t receive_events;uint32_t receive_args[2];int32_t zero_events;uint32_t zero_index;int32_t helper508950_events;int32_t watchdog_events;uint8_t busy_final;int32_t result;}gpm2_network_receive_pump_out_t;
int32_t gpm2_network_receive_pump(const gpm2_network_receive_pump_in_t *in,gpm2_network_receive_pump_out_t *out);
typedef struct{uint8_t packet[160];uint8_t packet_len;uint32_t queue_count;uint8_t slots[2][127];uint8_t ui_flag_66dc37;}gpm2_network_queue_insert_in_t;
typedef struct{int32_t entered;int32_t early_exit;int32_t duplicate_events;int32_t duplicate_index;int32_t replace_events;int32_t replace_kind;uint8_t replaced[127];int32_t insert_events;uint32_t insert_index;uint8_t inserted[127];uint8_t source_terminator_zeroed;uint32_t queue_after;int32_t log_events;uint32_t log_args[5];int32_t helper50a3d0_events;int32_t cap_events;int32_t ui_events;uint8_t ui_byte;uint32_t ui_args[2];int32_t reset_events;int32_t result;}gpm2_network_queue_insert_out_t;
int32_t gpm2_network_queue_insert(const gpm2_network_queue_insert_in_t *in,gpm2_network_queue_insert_out_t *out);
typedef struct{uint8_t slots[3][127];uint32_t queue_count;uint8_t dispatch_results[3];uint8_t retransmit_flag_54e7fa;}gpm2_network_queue_process_in_t;
typedef struct{int32_t entered;int32_t early_exit;int32_t copy_events;uint8_t copied[127];int32_t dispatch_events;uint32_t dispatch_types[4];int32_t blocked_events;uint32_t blocked_index;uint8_t shifted[3][127];uint32_t queue_after;int32_t serializer_events;uint32_t serializer_args[2][2];int32_t log_events;uint32_t log_args[5];int32_t empty_log_events;int32_t result;}gpm2_network_queue_process_out_t;
int32_t gpm2_network_queue_process(const gpm2_network_queue_process_in_t *in,gpm2_network_queue_process_out_t *out);
typedef struct{uint32_t value_55d5c4;}gpm2_network_host_predicate_in_t;
typedef struct{int32_t entered;int32_t result;}gpm2_network_host_predicate_out_t;
typedef struct{uint8_t packet_type;uint8_t retry_count;}gpm2_network_retry_timeout_in_t;
typedef struct{int32_t entered;uint8_t retry_after_increment;int32_t display_lock_events;uint32_t display_lock_args[2];uint32_t value_71b974;uint8_t retry_final;uint32_t queue_count_final;int32_t session_dialog_events;int32_t result;}gpm2_network_retry_timeout_out_t;
int32_t gpm2_network_host_predicate(const gpm2_network_host_predicate_in_t *in,gpm2_network_host_predicate_out_t *out);
int32_t gpm2_network_retry_timeout(const gpm2_network_retry_timeout_in_t *in,gpm2_network_retry_timeout_out_t *out);
typedef struct{uint8_t packet[160];uint8_t packet_type_arg;uint8_t reentry;uint32_t host_value;uint32_t handler_len;uint8_t handshake_response[8];uint8_t handshake_echo[8];uint8_t post_response[8];uint8_t post_echo[8];uint8_t retry_count;uint8_t callback_present;uint32_t callback_mode;}gpm2_network_reliable_in_t;
typedef struct{int32_t entered;int32_t reentry_exit;int32_t fast_path;uint8_t busy_set;int32_t ack_send_events;int32_t ack_receive_events;int32_t packet_send_events;int32_t post_receive_events;uint8_t handshake_seen[8];uint8_t post_seen[8];uint8_t post_echo_seen[8];int32_t retry_events;int32_t retry_timeout_events;int32_t queue_insert_events;uint8_t busy_final;int32_t display_lock_events;int32_t session_dialog_events;int32_t callback_events;uint8_t callback_record[18];uint8_t callback_original[18];int32_t log_events;int32_t result;}gpm2_network_reliable_out_t;
int32_t gpm2_network_reliable_handler(const gpm2_network_reliable_in_t *in,gpm2_network_reliable_out_t *out);
typedef struct{uint8_t type;uint8_t busy_initial;uint8_t type4_queued;uint8_t retransmit_flag;uint32_t queue_count;uint8_t reliable_result;}gpm2_network_status_dispatch_in_t;
typedef struct{int32_t entered;int32_t log_events;int32_t queue_insert_events;uint8_t type4_queued_final;int32_t reliable_events;uint32_t reliable_args[2];uint8_t busy_final;int32_t result;}gpm2_network_status_dispatch_out_t;
int32_t gpm2_network_status_dispatch(const gpm2_network_status_dispatch_in_t *in,gpm2_network_status_dispatch_out_t *out);
typedef struct{uint32_t dialog_56c6a0;}gpm2_network_end_dialog_in_t;
typedef struct{int32_t entered;int32_t enddialog_events;uint32_t enddialog_args[2][2];int32_t result;}gpm2_network_end_dialog_out_t;
int32_t gpm2_network_end_dialog(const gpm2_network_end_dialog_in_t *in,gpm2_network_end_dialog_out_t *out);
typedef struct{uint8_t type;uint8_t payload[32];uint32_t payload_len;uint32_t alternate;uint32_t network_mode;}gpm2_network_submit_in_t;
typedef struct{int32_t entered;uint8_t buffered_type;uint8_t buffered_payload[32];int32_t serializer_events;uint32_t serializer_args[2][2];int32_t root_events;uint32_t root_args[6];int32_t result;}gpm2_network_submit_out_t;
int32_t gpm2_network_submit(const gpm2_network_submit_in_t *in,gpm2_network_submit_out_t *out);
typedef struct{uint8_t header[8];uint8_t payload[160];uint32_t handler_len;uint16_t checksum_value;uint32_t network_mode;uint32_t callback_present;}gpm2_network_transfer_in_t;
typedef struct{int32_t entered;int32_t ack_events;int32_t receive_events;int32_t payload_receive_events;uint32_t payload_len;uint8_t packet_type;uint8_t packet_sender;uint8_t response_events;uint8_t response[2];int32_t checksum_fail;int32_t root_dispatch_events;int32_t join_dialog_events;int32_t session_copy_events;int32_t object_callback_events;int32_t serializer_events;uint32_t serializer_args[2][2];int32_t queue_process_events;int32_t state_71b99c;int32_t lane;int32_t result;}gpm2_network_transfer_out_t;
int32_t gpm2_network_transfer_receive(const gpm2_network_transfer_in_t *in,gpm2_network_transfer_out_t *out);
typedef struct{uint32_t network_mode;uint32_t a1;uint32_t a2;uint32_t a3;uint32_t a4;}gpm2_network_mode_forward_in_t;
typedef struct{int32_t entered;int32_t root_events;uint32_t root_args[6];uint32_t root_payload[3];int32_t legacy_events;int32_t purge_events;int32_t result;}gpm2_network_mode_forward_out_t;
typedef struct{uint8_t reason;}gpm2_network_reset_display_in_t;
typedef struct{int32_t entered;int32_t helper5066c0_events;uint32_t queue_count_final;int32_t helper504cf0_events;int32_t dialog_teardown_events;uint32_t resource_id;int32_t loadstring_events;int32_t text_events;int32_t helper43b8a0_events;int32_t result;}gpm2_network_reset_display_out_t;
int32_t gpm2_network_type96_forward(const gpm2_network_mode_forward_in_t *in,gpm2_network_mode_forward_out_t *out);
int32_t gpm2_network_mode_purge_dispatch(const gpm2_network_mode_forward_in_t *in,gpm2_network_mode_forward_out_t *out);
int32_t gpm2_network_reset_display(const gpm2_network_reset_display_in_t *in,gpm2_network_reset_display_out_t *out);
typedef struct{uint32_t network_mode;uint8_t slots[3][127];uint32_t queue_count;uint8_t validator_results[4];}gpm2_network_queue_purge_in_t;
typedef struct{int32_t entered;int32_t early_exit;int32_t legacy_events;int32_t initial_log_events;int32_t final_log_events;int32_t delete_events;uint32_t queue_after;uint8_t slots_after[3][127];int32_t result;}gpm2_network_queue_purge_out_t;
int32_t gpm2_network_queue_purge(const gpm2_network_queue_purge_in_t *in,gpm2_network_queue_purge_out_t *out);
typedef struct{uint8_t first[32];uint8_t second[32];uint32_t active_56c744;uint32_t parent_57b2c4;uint32_t instance_6e932c;}gpm2_network_confirm_dialog_in_t;
typedef struct{int32_t entered;int32_t early_exit;uint8_t copied_first[32];uint8_t copied_second[32];uint32_t proc_value;int32_t dialog_events;uint32_t dialog_args[5];uint32_t active_final;int32_t result;}gpm2_network_confirm_dialog_out_t;
int32_t gpm2_network_confirm_dialog(const gpm2_network_confirm_dialog_in_t *in,gpm2_network_confirm_dialog_out_t *out);
typedef struct{int32_t source_open_result;int32_t dest_open_result;int32_t open_errno;int32_t dest_exists;int32_t dest_open_fallback;uint32_t file_size;uint8_t allocation_fail;int32_t read_results[4];int32_t write_results[4];uint8_t eof_after[4];int32_t errno_value;}gpm2_network_file_copy_in_t;
typedef struct{int32_t entered;int32_t source_open_events;int32_t dest_open_events;uint32_t dest_open_flags[2];int32_t filelength_events;uint32_t allocation_sizes[2];int32_t allocation_events;int32_t read_events;int32_t write_events;uint32_t copy_sizes[4];int32_t close_events;int32_t free_events;int32_t result;}gpm2_network_file_copy_out_t;
int32_t gpm2_network_file_copy(const gpm2_network_file_copy_in_t *in,gpm2_network_file_copy_out_t *out);
typedef struct{uint32_t window;uint32_t message;uint32_t wparam;uint32_t instance;uint8_t first[32];uint8_t second[32];int32_t rect[4];}gpm2_network_confirm_proc_in_t;
typedef struct{int32_t entered;int32_t center_events;int32_t set_text_events;int32_t show_events;int32_t enddialog_events;uint32_t enddialog_result;int32_t pump_events;int32_t beginpaint_events;int32_t endpaint_events;int32_t clientrect_events;int32_t rect_after[4];int32_t drawtext_events;uint32_t drawtext_flags;int32_t result;}gpm2_network_confirm_proc_out_t;
int32_t gpm2_network_confirm_proc(const gpm2_network_confirm_proc_in_t *in,gpm2_network_confirm_proc_out_t *out);
typedef struct{uint32_t network_mode;uint8_t flag_66dc37;}gpm2_network_shutdown_notify_in_t;
typedef struct{int32_t entered;int32_t record_events;uint32_t record_args[4];uint32_t record_value;int32_t dialog_teardown_events;int32_t helper5025b0_events;int32_t result;}gpm2_network_shutdown_notify_out_t;
int32_t gpm2_network_shutdown_notify(const gpm2_network_shutdown_notify_in_t *in,gpm2_network_shutdown_notify_out_t *out);
typedef struct{uint32_t window_57b2d2;uint32_t timer_55d424;}gpm2_network_misc_helpers_in_t;
typedef struct{int32_t entered;int32_t destroy_events;uint32_t destroy_arg;int32_t destroy_result;int32_t killtimer_events;uint32_t killtimer_args[2];int32_t dialog_teardown_events;uint32_t stored[3];int32_t result;}gpm2_network_misc_helpers_out_t;
int32_t gpm2_network_destroy_window(const gpm2_network_misc_helpers_in_t *in,gpm2_network_misc_helpers_out_t *out);
int32_t gpm2_network_callback_set3(uint32_t a1,uint32_t a2,uint32_t a3,gpm2_network_misc_helpers_out_t *out);
int32_t gpm2_network_callback_set_owner(uint32_t a1,gpm2_network_misc_helpers_out_t *out);
int32_t gpm2_network_callback_set_object(uint32_t a1,gpm2_network_misc_helpers_out_t *out);
int32_t gpm2_network_callback_set_extra(uint32_t a1,gpm2_network_misc_helpers_out_t *out);
int32_t gpm2_network_timer_teardown(const gpm2_network_misc_helpers_in_t *in,gpm2_network_misc_helpers_out_t *out);
typedef struct{uint32_t player_count;uint8_t record[34];uint8_t table_before[4][34];}gpm2_network_player_add_in_t;
typedef struct{int32_t entered;uint32_t selected_index;uint8_t table_after[4][34];int32_t result;}gpm2_network_player_add_out_t;
int32_t gpm2_network_player_add(const gpm2_network_player_add_in_t *in,gpm2_network_player_add_out_t *out);
typedef struct{uint32_t timer_55d424;uint32_t timer_proc_55d420;uint32_t record_field10;uint32_t window;uint32_t message;uint32_t instance_6e932c;uint32_t parent_57b2c4;uint32_t title_57b2ce;uint32_t dialog_timer_56c6a4;uint32_t arg_56c6a8;}gpm2_network_timer_dialog_in_t;
typedef struct{int32_t entered;int32_t killtimer_events;uint32_t killtimer_args[2];int32_t forward_events;uint32_t forward_args[4];int32_t settimer_events;uint32_t settimer_args[4];uint32_t timer_after;int32_t teardown_events;int32_t dialog_events;uint32_t dialog_args[5];int32_t center_events;int32_t settext_events;int32_t show_events;int32_t root_events;uint32_t root_args[5];int32_t paint_events;int32_t enddialog_events;uint32_t dialog_handle_final;int32_t result;}gpm2_network_timer_dialog_out_t;
int32_t gpm2_network_timer_proc(const gpm2_network_timer_dialog_in_t *in,gpm2_network_timer_dialog_out_t *out);
int32_t gpm2_network_timer_record_callback(const gpm2_network_timer_dialog_in_t *in,gpm2_network_timer_dialog_out_t *out);
int32_t gpm2_network_timer_dialog_launch(const gpm2_network_timer_dialog_in_t *in,gpm2_network_timer_dialog_out_t *out);
int32_t gpm2_network_timer_dialog_proc(const gpm2_network_timer_dialog_in_t *in,gpm2_network_timer_dialog_out_t *out);
int32_t gpm2_network_flag_set_506680(gpm2_network_misc_helpers_out_t *out);
int32_t gpm2_network_flag_clear_5066a0(gpm2_network_misc_helpers_out_t *out);
typedef struct{uint32_t player_count;uint32_t local_index;uint8_t mask_71b970;uint8_t player_names[4][32];const char *edit_text;uint32_t flag_71b968;uint32_t flag_71b964;}gpm2_network_player_broadcast_in_t;
typedef struct{int32_t entered;char text[160];int32_t sendmessage_events;int32_t root_events;uint32_t root_args[4][5];uint32_t recipients[4];int32_t sleep_events;int32_t helper4f50e0_events;int32_t result;}gpm2_network_player_broadcast_out_t;
int32_t gpm2_network_player_broadcast(const gpm2_network_player_broadcast_in_t *in,gpm2_network_player_broadcast_out_t *out);
typedef struct{int32_t compare_result;uint8_t count_55dbd0;}gpm2_network_retry_watch_in_t;
typedef struct{int32_t entered;int32_t compare_events;uint8_t count_after;int32_t serializer_events;uint32_t serializer_args[2];int32_t result;}gpm2_network_retry_watch_out_t;
int32_t gpm2_network_retry_watch(const gpm2_network_retry_watch_in_t *in,gpm2_network_retry_watch_out_t *out);
typedef struct{uint32_t arg0;uint8_t local_player_flag;uint32_t object_present;int32_t metric_18;int32_t sign_0c;uint32_t callback_argc;}gpm2_network_setup_helpers_in_t;
typedef struct{int32_t entered;int32_t teardown_events;int32_t helper504ca0_events;int32_t helper43b8a0_events;uint32_t value_57b3c8;uint32_t value_55dbcc;uint32_t value_57b3cc;uint32_t value_57b294;uint8_t byte_55dbd0;uint8_t byte_71b940;uint8_t byte_54e7fa;int32_t runtime538940_events;int32_t runtime538730_events;int32_t object_callback_events;uint32_t object_callback_args[2];int32_t helper44c2b0_events;int32_t result;}gpm2_network_setup_helpers_out_t;
int32_t gpm2_network_teardown_if_null(uint32_t arg0,const gpm2_network_setup_helpers_in_t *in,gpm2_network_setup_helpers_out_t *out);
int32_t gpm2_network_timing_reset(const gpm2_network_setup_helpers_in_t *in,gpm2_network_setup_helpers_out_t *out);
int32_t gpm2_network_runtime_pair(gpm2_network_setup_helpers_out_t *out);
int32_t gpm2_network_object_metric(const gpm2_network_setup_helpers_in_t *in,gpm2_network_setup_helpers_out_t *out);
int32_t gpm2_network_dead_timer_start(gpm2_network_setup_helpers_out_t *out);
typedef struct{uint32_t timer_55d424;uint32_t timer_proc_55d420;uint32_t record_field10;}gpm2_network_timer_chain_in_t;
typedef struct{int32_t killtimer_events;uint32_t killtimer_args[4][2];uint32_t local_one;int32_t prep507f10_events;uint32_t prep507f10_args[4];int32_t settimer_events;uint32_t settimer_args[4];uint32_t timer_after;int32_t helper508290_events;int32_t result;}gpm2_network_timer_chain_out_t;
int32_t gpm2_network_timer_callback_508210(const gpm2_network_timer_chain_in_t *in,gpm2_network_timer_chain_out_t *out);
int32_t gpm2_network_timer_record_508270(const gpm2_network_timer_chain_in_t *in,gpm2_network_timer_chain_out_t *out);
typedef struct{uint32_t window_71b9a8;int32_t client_left;int32_t client_right;int32_t viewport_x;uint32_t hdc;int32_t progress;int32_t total;int32_t old_55dbec;uint32_t brush4;uint32_t brush2;const char *format_text;int32_t field30;int32_t field40;int32_t field38;int32_t field4c;int8_t field5a;}gpm2_network_progress_paint_in_t;
typedef struct{int32_t entered;int32_t getdc_events;int32_t clientrect_events;int32_t viewport_events;int32_t x_margin;int32_t bar_width;int32_t y_base;int32_t y_mid;int32_t fillrect_events;uint32_t fillrect_brushes[2];int32_t progress_fill_width;int32_t loadstring_events;char text[160];int32_t textout_events;int32_t textout_args[5];int32_t releasedc_events;uint32_t copied[7];int32_t result;}gpm2_network_progress_paint_out_t;
int32_t gpm2_network_progress_paint(const gpm2_network_progress_paint_in_t *in,gpm2_network_progress_paint_out_t *out);
typedef struct{uint32_t network_57b2ee;uint32_t local_57b2e6;uint32_t callback_695f00;uint32_t timer_callback_71b9f0;uint32_t timer_71b9f4;uint32_t state_71b9f8;int32_t killtimer_result;uint32_t dialog_state_55d5c4;uint32_t timer_create_result;}gpm2_network_timeout_in_t;
typedef struct{int32_t cleanup_events;int32_t start_events;int32_t killtimer_events;uint32_t killtimer_args[2];int32_t settimer_events;uint32_t settimer_args[4];int32_t helper533c90_events;int32_t helper509e50_events;int32_t stateflag_events;int32_t flagclear_events;uint32_t timer_callback_value;uint32_t timer_value;uint32_t state_value;int32_t result;}gpm2_network_timeout_out_t;
int32_t gpm2_network_timeout_cleanup(const gpm2_network_timeout_in_t *in,gpm2_network_timeout_out_t *out);
int32_t gpm2_network_timeout_shutdown(const gpm2_network_timeout_in_t *in,gpm2_network_timeout_out_t *out);
int32_t gpm2_network_timeout_start(const gpm2_network_timeout_in_t *in,gpm2_network_timeout_out_t *out);
int32_t gpm2_network_timeout_dispatch(const gpm2_network_timeout_in_t *in,gpm2_network_timeout_out_t *out);
int32_t gpm2_network_empty_5072c0(gpm2_network_small_out_t *out);
int32_t gpm2_network_constant_one(gpm2_network_small_out_t *out);
int32_t gpm2_network_message_type_filter(int32_t type,gpm2_network_small_out_t *out);
int32_t gpm2_network_busy_check(uint32_t value,const gpm2_network_state_in_t *in,gpm2_network_small_out_t *out);
int32_t gpm2_network_state_flag(const gpm2_network_state_in_t *in,gpm2_network_small_out_t *out);

typedef struct{uint32_t network_57b2ee;uint32_t callback_58abe0;uint32_t gate_71be78;uint8_t *command_6510d0;int32_t processor_result;const gpm2_race_command_processor_in_t *command_processor;const gpm2_race_command_cleanup_in_t *command_cleanup;}gpm2_race_command_processor_wrapper_in_t;
typedef struct{int32_t processor_events;int32_t processor_result;gpm2_race_command_processor_out_t command_processor_detail;int32_t command_writes;int32_t cleanup_events;int32_t command_cleanup_result;gpm2_race_command_cleanup_out_t command_cleanup;}gpm2_race_command_processor_wrapper_out_t;
int32_t gpm2_race_command_processor_wrapper(const gpm2_race_command_processor_wrapper_in_t *in,gpm2_race_command_processor_wrapper_out_t *out);

int32_t gpm2_race_command_processor(const gpm2_race_command_processor_in_t *in,gpm2_race_command_processor_out_t *out);

typedef struct{uint8_t command_6510d0;int8_t target_weather_66d3b6;int8_t current_weather_645fca;uint8_t *color_6dd4f8;uint32_t hinstance_6f7348;const gpm2_ui_line_draw_in_t *line_draw;}gpm2_race_command_weather_redraw_in_t;
typedef struct{int32_t close_events;uint32_t close_arg;int32_t weather_command;int32_t color_writes;int32_t sprintf_events;char filename[32];int32_t window_region_update_events;int32_t window_region_update_args[2];int32_t strip_result;gpm2_ui_line_strip_out_t strip;int32_t border_result;gpm2_ui_border_draw_out_t border;int32_t loadstring_events;uint32_t loadstring_args[4];int32_t resource_id;int32_t text_render_events;int32_t text_render_args[4];}gpm2_race_command_weather_redraw_out_t;
int32_t gpm2_race_command_weather_redraw(const gpm2_race_command_weather_redraw_in_t *in,gpm2_race_command_weather_redraw_out_t *out);

typedef struct{int32_t placeholder;}gpm2_race_mode1_forward_in_t;
typedef struct{int32_t helper52c510_calls;int32_t helper52c510_args[2];}gpm2_race_mode1_forward_out_t;
int32_t gpm2_race_mode1_forward(int32_t value,const gpm2_race_mode1_forward_in_t *in,gpm2_race_mode1_forward_out_t *out);

typedef struct{const uint8_t *enabled_71b320;uint32_t value_71b324;const uint8_t *ui_records;int32_t ui_record_count;int8_t mode_6e8ef0;uint32_t field_695f00;}gpm2_race_mode_refresh_in_t;
typedef struct{int32_t loop_calls;int32_t loop_args[6];int32_t show_window_calls;int32_t show_window_results[6];uint32_t show_window_handles[6];int32_t final_calls;uint32_t final_arg;}gpm2_race_mode_refresh_out_t;
int32_t gpm2_race_mode_refresh(const gpm2_race_mode_refresh_in_t *in,gpm2_race_mode_refresh_out_t *out);

typedef struct{uint32_t *slots_55dbe4;int32_t slot_count;}gpm2_network_player_slots_reset_in_t;

typedef struct{int32_t writes;}gpm2_network_player_slots_reset_out_t;

typedef struct{const char *message;}gpm2_network_diagnostic_log_in_t;

typedef struct{int32_t calls;}gpm2_network_diagnostic_log_out_t;

typedef struct{uint32_t dplay_71eaa4;int32_t send_results[10];int32_t send_result_count;}gpm2_network_directplay_send_in_t;

typedef struct{int32_t status_initial;int32_t send_calls;uint32_t send_args[10][6];int32_t sleep_calls;int32_t sleep_milliseconds[10];int32_t diagnostic_calls;int32_t attempts_remaining;}gpm2_network_directplay_send_out_t;

typedef struct{uint32_t *dialog_56c6a0;}gpm2_network_dialog_end_in_t;

typedef struct{int32_t enddialog_calls;uint32_t dialog;int32_t result_arg;}gpm2_network_dialog_end_out_t;

typedef struct{uint8_t *table_55d430;int32_t table_capacity;}gpm2_network_slot_global_free_in_t;

typedef struct{int32_t globalfree_calls;uint32_t globalfree_handle;}gpm2_network_slot_global_free_out_t;

typedef struct{int32_t left;int32_t top;int32_t right;int32_t bottom;}gpm2_rect32_t;

typedef struct{gpm2_rect32_t parent_rect;gpm2_rect32_t child_rect;int32_t metric8;int32_t metric4;int32_t metric7;gpm2_rect32_t desktop_rect;}gpm2_network_window_position_in_t;

typedef struct{int32_t getclientrect_calls;uint32_t getclientrect_windows[2];int32_t metric_calls[3];int32_t desktop_calls;int32_t setwindowpos_calls;uint32_t setwindowpos_window;int32_t x;int32_t y;int32_t cx;int32_t cy;int32_t flags;}gpm2_network_window_position_out_t;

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

typedef struct{int32_t calls;int32_t memory_writes;}gpm2_compiled_out_noop_out_t;

typedef struct{uint32_t value_54e6b8;uint32_t value_55dc0c;}gpm2_network_state_flag_out_t;

typedef struct{uint32_t worker_fn_71b9f0;uint32_t thread_71b9f4;int32_t close_result;uint32_t network_mode_57b2ee;uint32_t pending_71b9f8;int32_t helper_507c30_result;}gpm2_network_message_worker_close_in_t;

typedef struct{uint32_t worker_after;uint32_t thread_after;int32_t close_calls;int32_t helper_533c90_calls;int32_t cursor_restore_calls;uint32_t cursor_restore_arg;int32_t helper_507c30_calls;int32_t flag_clear_calls;uint32_t pending_after;}gpm2_network_message_worker_close_out_t;

typedef struct{const uint8_t *message_6dc7e0;const gpm2_network_send_in_t *network_send;}gpm2_network_system_message_in_t;

typedef struct{int32_t network_send_calls;uint32_t type;uint32_t priority;uint32_t target;uint32_t flags;uint32_t payload_size;int32_t network_reconstructed;gpm2_network_send_out_t network;}gpm2_network_system_message_out_t;

typedef struct{int8_t mode_byte_6e8ef0;uint32_t value_6be6f0;gpm2_network_message_worker_close_in_t close;}gpm2_network_message_worker_callback_in_t;

typedef struct{int32_t close_reconstructed;gpm2_network_message_worker_close_out_t close;uint32_t pending_after;int32_t helper_533c90_calls;uint32_t helper_533c90_arg;int32_t cursor_override_calls;uint32_t cursor_override_arg;int32_t state_flag_set_calls;}gpm2_network_message_worker_callback_out_t;

typedef struct{uint8_t state_66dc37;uint32_t state_copy_66d188;uint8_t *records_638ba8;int32_t record_capacity;int16_t record_count_66d26a;uint8_t flags_6b4756;uint8_t flag_67d9c6;uint32_t network_mode_57b2ee;}gpm2_network_game_state_reset_in_t;

typedef struct{int32_t worker_close_calls;int32_t helper_50b040_calls;uint16_t mode_value;int32_t ui_flag_661137;int32_t network_helper_calls;int32_t helper_51f7a0_calls;int32_t helper_487f10_calls;int32_t record_clear_calls;int32_t state1_reset;int32_t final_helper_calls;int32_t special_transition;uint8_t state_after;uint8_t flag_67d9c6;int32_t helper_5191d0_calls;}gpm2_network_game_state_reset_out_t;

typedef struct{int32_t helper_calls;uint8_t flag_after;}gpm2_small_state_forwarders_out_t;

typedef struct{int32_t itoa_calls;int32_t itoa_value;int32_t itoa_radix;uint32_t itoa_buffer;int32_t show_calls;uint32_t show_args[2];int32_t helper407700_calls;uint32_t helper407700_args[3];int32_t helper4077d0_calls;uint32_t helper4077d0_args[3];}gpm2_ui_small_wrappers_out_t;

typedef struct{const uint8_t *table;int32_t table_capacity;uint32_t counter_715ca4;}gpm2_lookup_wrapper_in_t;

typedef struct{int32_t helper40fae0_calls;uint32_t helper40fae0_args[2];int32_t lookup_index;int32_t helper42a090_calls;uint32_t counter_after;int32_t helper443f50_calls;uint32_t helper443f50_arg;}gpm2_lookup_wrapper_out_t;

typedef struct{int32_t calls;uint32_t show_args[2];int32_t local_value;uint32_t helper44eaf0_arg;uint32_t helper4508f0_args[2];uint32_t flags_after;uint32_t helper406e20_arg;}gpm2_more_small_wrappers_out_t;

typedef struct{uint32_t flag_638cf4;}gpm2_stateful_small_wrappers_in_t;

typedef struct{uint16_t word645d02;int32_t helper40b0a0_calls;uint8_t byte6909da;int32_t helper462e80_calls;int32_t helper475730_calls;int32_t helper476b50_calls;uint32_t helper481270_arg;int32_t helper4875c0_calls;uint32_t state69c994;int32_t helper4a3e80_calls;int32_t network_close_calls;int32_t helper4a3e30_calls;}gpm2_stateful_small_wrappers_out_t;

typedef struct{uint32_t wave_handle_61b238;}gpm2_media_wrapper_in_t;

typedef struct{int32_t chdir_calls;uint32_t chdir_path;uint32_t sound_args[2];int32_t wave_close_calls;uint32_t wave_handle;int32_t helper40b0a0_calls;}gpm2_media_wrapper_out_t;

typedef struct{uint32_t args[4];uint32_t mode_57b2ee;uint32_t own_player_57b2e6;int8_t current_67db2b;uint16_t word_66e508;uint32_t argument;uint32_t helper50bb50_result;uint32_t helper4a1f20_result;uint8_t byte_66dc37;}gpm2_network_mode_misc_in_t;

typedef struct{int32_t pre_text_calls;int32_t forward_calls;uint32_t forward_args[4];int32_t network_send_calls;uint32_t network_type;int32_t network_size;uint8_t stored_67db2b;uint16_t word_645d02;uint32_t state_69c994;uint16_t word_66d40a;uint16_t word_61b262;int32_t helper5191d0;int32_t helper480420;int32_t helper4875a0;uint32_t helper50bb50_args[2];uint32_t result_69c998;uint16_t word_67db2c;uint16_t word_638cf0;uint32_t helper4a1f20_args[2];uint16_t word_645d00;int32_t helper4f4b30;uint8_t byte_66dc37;int32_t reset50add0;int32_t register50bf00;uint32_t register_args[2];}gpm2_network_mode_misc_out_t;

typedef struct{uint32_t argument;int32_t start;int32_t helper4a1f20_results[3];uint8_t table_byte;uint16_t initial_word_645d00;int32_t scan_results[3];}gpm2_network_mode_rotation_in_t;

typedef struct{int32_t helper4a1f20_calls;uint32_t candidate_args[2];uint16_t word_645d00;int32_t scan_calls;uint32_t scan_args[2];}gpm2_network_mode_rotation_out_t;

typedef struct{uint32_t dword_717610;uint8_t byte_66dc37;uint32_t mode_57b2ee;uint32_t own_player_57b2e6;uint32_t count_57b2ea;uint8_t calculate_results[8];uint8_t *result_bytes_646057;int32_t result_bytes_capacity;uint16_t word_6dc7e0;uint16_t word_66e508;}gpm2_network_mode_orchestrator_in_t;

typedef struct{int32_t helper4b3530;int32_t helper450010_calls;int32_t helper407920;uint32_t register_callback;int32_t helper50bca0;int32_t wait1500;int32_t helper523150;int32_t calculate_calls;int32_t last_calculate_arg;uint16_t word_638cf0;int32_t region411d80;int32_t helper42bf40;int32_t helper50bfa0;int32_t helper50cd80;uint8_t byte_715080;int32_t helper4a77e0;int32_t getdc_calls;int32_t helper51fc00;}gpm2_network_mode_orchestrator_out_t;

typedef struct{uint32_t counter_6610fc;int32_t helper450060_result;uint32_t mode_57b2ee;uint32_t own_player_57b2e6;int32_t random_raw;uint16_t word_6dc7e0;int32_t lookup441650_result;int32_t lookup441710_result;int32_t lookup4416b0_result;int32_t lookup4417d0_results[3];int16_t values441650[8];int16_t values441710[8];int16_t values4416b0[8];int8_t byte_table[8];}gpm2_network_mode_anim_in_t;

typedef struct{uint32_t counter;int32_t blit_calls;int32_t blit_x;int32_t rect_calls;int32_t helper450060;int32_t helper407920;uint32_t register_mode12;int32_t increment441650;int32_t increment441710;int32_t increment4416b0;int32_t byte_increments[3];}gpm2_network_mode_anim_out_t;

typedef struct{uint32_t args[4];int32_t forward_result;const uint32_t *left;const uint32_t *right;uint16_t word_66e508;uint32_t count_71760c;const uint8_t *records_692f9c;int32_t records_capacity;uint32_t argument;uint32_t dword_715078;int32_t helper450060_result;uint8_t selector_byte;int32_t random_raw;}gpm2_race_small_helpers_in_t;

typedef struct{int32_t forward4ce400;int32_t ui406e20;int32_t helper5270a0;int32_t helper4875a0;int32_t helper523390;int32_t helper50abc0;int32_t odd_value;int32_t helper511b00_arg;int32_t forward513600;uint32_t forward_args[4];int32_t helper513690;uint32_t state_717610;int32_t helper514fd0;uint32_t dword_715078;uint32_t table_offset;uint8_t value1;uint8_t value2;}gpm2_race_small_helpers_out_t;

typedef struct{uint32_t dword_695f00;int8_t byte_6e8ef0;uint8_t byte_66dc37;uint32_t argument;uint8_t *records_646080;int32_t records_capacity;const char *text;int16_t word_645d00;uint8_t byte_a;uint8_t byte_b;uint8_t table_byte;}gpm2_race_screen_helpers_in_t;

typedef struct{int32_t row_calls;int32_t row_y[10];int32_t row_stride;int32_t fill_calls;int32_t helper482840;int32_t text_render_calls;uint32_t text_arg;int32_t rect_calls;int32_t copy_calls;uint16_t word_67dbd4;int32_t helper512530_args[2];int32_t helper512530_calls;}gpm2_race_screen_helpers_out_t;

typedef struct{const uint8_t *chief_mechanic_records;}gpm2_formation_order_in_t;

typedef struct{uint8_t order[13];int32_t scores[13];int32_t staff_indexes[13];int32_t lookup_calls;int32_t sort_records;}gpm2_formation_order_out_t;

/* FUN_00511670: produce the thirteen-team formation order from the chief
 * mechanic table at oracle 0x006ad150. The first oracle argument (always six
 * at the FUN_005117d0 call site) is unused by the pinned machine code. */
int32_t gpm2_formation_order511670(const gpm2_formation_order_in_t *in,
                                   gpm2_formation_order_out_t *out);

typedef struct{uint8_t slot_values[13];uint32_t arg0;uint32_t arg1;uint32_t arg2;uint32_t result50bbd0;uint32_t result4a1f20;uint8_t *records_638ba8;uint32_t dword_69c99c;uint32_t helper514530_result;}gpm2_race_control_helpers_in_t;

typedef struct{int32_t helper511670;int32_t writes;uint32_t write_offsets[13];uint8_t write_values[13];uint32_t dword_69c994;uint32_t result50bbd0;uint32_t call50bbd0_args[2];uint32_t result4a1f20;uint32_t call4a1f20_args[2];int32_t helper489940;uint32_t dword_54dfcc;uint32_t dword_54dfc4;uint32_t dword_54dfc0;uint32_t dword_54dfa4;int32_t fill_calls;int32_t rect_calls;uint32_t helper514530_arg;int32_t text_render_calls;char formatted[40];}gpm2_race_control_helpers_out_t;

typedef struct{uint32_t dword_6e932c;uint32_t arg0;uint32_t arg1;uint32_t arg2;uint8_t byte_66dc37;int16_t word_66d40a;int16_t word_67d9d6;uint16_t table_word;uint32_t result4112e0;uint32_t dword_57b2ee;uint32_t dword_57b2e6;uint32_t dword_57b2ea;}gpm2_race_screen_orchestration_in_t;

typedef struct{int32_t prep_calls;uint32_t resource_ids[4];int32_t registrations;uint32_t register_args[6];int32_t helper405c90;int32_t helper406770;uint32_t final_args[2];uint8_t mode_byte;int32_t helper482840;int32_t text_variant;int32_t rect_calls;int32_t resets;int32_t control_calls;uint32_t control_args[3];int32_t helper516460;int32_t helper513690_direct;int32_t callback513690;int32_t lock_sets;int32_t item_calls;uint32_t item_ids[16];int32_t item_helper_calls;uint32_t item_helper_args[16];int32_t transition_calls;uint32_t transition_args[3];}gpm2_race_screen_orchestration_out_t;

typedef struct{uint32_t dword_6e932c;uint8_t byte_a;uint8_t byte_b;uint32_t current;int16_t word_67dbd4;uint8_t table_byte;}gpm2_race_table_helpers_in_t;

typedef struct{int32_t clears;uint16_t word_67dbd4;uint32_t helper512530_args[2];uint32_t helper512530_args2[2];uint32_t current;int32_t close_calls;int32_t prep_calls;uint32_t resource_ids[2];uint32_t register_args[6];uint32_t or_flag;int32_t placement_calls;uint32_t final_args[2];}gpm2_race_table_helpers_out_t;

typedef struct{uint32_t dword_66d1a8;uint32_t dword_713cf0;uint32_t dword_57b2ee;uint8_t byte_66dc37;int8_t byte_67db2b;uint8_t *records_638ba8;uint32_t arg0;uint32_t dword_6e8ed0;}gpm2_race_small_state_in_t;

typedef struct{int32_t helper4823f0;int32_t clears;int32_t calls;int32_t loads;uint32_t load_sizes[4];uint32_t load_addrs[4];uint32_t ui_args[6];uint32_t helper40bd30_args[1];uint8_t byte_715080;int32_t helper480420;int32_t helper4875a0;uint32_t dword_6dc704;uint8_t byte_67db2a;int32_t helper525ac0;}gpm2_race_small_state_out_t;

typedef struct{uint32_t dword_717610;uint32_t arg0;uint32_t result539c30;uint8_t *record;uint32_t dword_6e932c;uint8_t byte_66dc37;uint32_t dword_57b2ee;int16_t word_645d02;uint32_t dword_57b2e6;}gpm2_race_utility_in_t;

typedef struct{int32_t cleanup_calls;int32_t clears;int32_t helper4e8650;uint32_t window_args[2];uint32_t helper_args[1];uint32_t helper4f86d0_args[1];uint32_t helper5250f0_args[1];int32_t helper4f8830;uint32_t dword_69c994;int32_t helper532820;int32_t fixed_calls;uint32_t helper533ba0_args[1];int32_t helper533b50;}gpm2_race_utility_out_t;

typedef struct{int8_t byte_66d3b6;uint32_t dword_717610;int16_t word_67d9d6;int32_t arg0;uint32_t arg1;uint32_t args[4];uint32_t timer_result;uint32_t dword_57b2e6;uint32_t dword_54e128;uint32_t dword_57b2ee;}gpm2_race_forwarding_in_t;

typedef struct{int32_t clears;int32_t helper533b50;int32_t helper519760;int32_t helper52bcb0;uint32_t resource_ids[2];uint32_t session_args[2];int32_t tail_calls;uint32_t record_index;uint32_t send_args[6];uint32_t forward_type;uint32_t draw_args[4];uint32_t forward6_args[6];uint32_t dword_54dfa8;int32_t kill_timer;uint32_t timer_args[4];uint32_t dword_54e128;uint32_t kill_args[2];uint32_t dword_589fa4;uint32_t dword_717610;int32_t helper519670;uint32_t payload[2];}gpm2_race_forwarding_out_t;

typedef struct{uint32_t dword_57b2ee;uint32_t arg0;uint32_t arg1;uint32_t arg2;uint32_t dword_5424ec;uint32_t dword_54b97c;uint8_t byte_54cc30;uint32_t result539c00;uint32_t *out_cell;uint32_t dword_54cca4;uint32_t dword_71c8e4;uint32_t dword_54cb58;uint32_t dword_71c808;uint32_t kill_result;}gpm2_media_utility_in_t;

typedef struct{uint32_t payload[2];uint32_t send_args[6];uint32_t helper5352d0_args[4];int32_t close_calls;uint32_t dword_54cc2c;uint32_t install_args[5];int32_t count_delta;uint32_t free_arg;uint32_t write_args[8];uint32_t dword_71c7f8;uint32_t format_arg;uint8_t byte_71c800;uint32_t dword_71c804;uint32_t kill_args[2];uint32_t dword_71c808;}gpm2_media_utility_out_t;

typedef struct{uint32_t args[4];uint8_t byte_71c800;uint32_t dword_71c8dc;uint32_t dword_5498e4;uint32_t dword_54cca4;int8_t statuses[4];uint32_t values[4];uint32_t compare_results[4];uint32_t arg0;}gpm2_stream_scan_in_t;

typedef struct{uint32_t forward_args[3];uint32_t tail_args[3];uint32_t dword_5498b8;}gpm2_stream_scan_out_t;

typedef struct{uint32_t object;int32_t method_result;uint32_t args[5];uint32_t caps_field8;uint32_t arg0;uint32_t dword_57b2c0;}gpm2_directplay_wrapper_in_t;

typedef struct{int32_t method_calls;uint32_t method_offsets[2];uint32_t method_args[5];int32_t helper538a00;uint32_t timer_args[4];int32_t diagnostic_calls;}gpm2_directplay_wrapper_out_t;

typedef struct{uint32_t dword_57b2c0;uint32_t dword_71eaa8;uint32_t dword_6be6fc;uint32_t timer_result;uint8_t byte_57b2ea;}gpm2_network_small2_in_t;

typedef struct{int32_t idle_calls;int32_t infinite_loop;uint32_t kill_args[2];int32_t object_close;int32_t diagnostics;uint32_t install_args[5];}gpm2_network_small2_out_t;

typedef struct{uint32_t ecx;int32_t result;}gpm2_runtime_small_in_t;

typedef struct{uint32_t dword_71ed88;uint32_t call_args[2];}gpm2_runtime_small_out_t;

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

typedef struct {int32_t dword_6be744;int32_t dword_6e8eec;int32_t dword_6e9330;int32_t dword_6f734c;int32_t dword_715078;int32_t dword_715090;int32_t dword_715088;int32_t dword_6e932c;int32_t byte_6e8ef0;int32_t word_6adb1c;int32_t imported_key;uint32_t args[8];} gpm2_ui_control_in_t;

typedef struct {int32_t copy_slot;int32_t copy_source;int32_t update_args[2];int32_t update_count;int32_t stored_byte;int32_t render_args[4];int32_t indirect_calls;int32_t final_715090;int32_t final_715078;int32_t forward_args[5];int32_t table_value;int32_t table_slot;int32_t flags_or;int32_t frame_args[4];int32_t key_import_calls;int32_t final_word;int32_t reset_count;int32_t message_args[4];int32_t stored_value;int32_t store_index;int32_t kill_timer_args[2];int32_t helper980_calls;int32_t helpera840_calls;int32_t helper920_calls;int32_t indirect_e4_calls;int32_t indirect_e0_calls;} gpm2_ui_control_out_t;

typedef struct {int32_t dword_6e932c;int32_t dword_71506c;int32_t dword_71b1cc;int32_t import_result;int32_t table715068[4];uint32_t args[8];uint32_t handles[14];} gpm2_ui_timer_in_t;

typedef struct {int32_t stored_a;int32_t stored_b;int32_t quotient;int32_t index;int32_t update_args[4];int32_t update_count;int32_t global_a;int32_t global_b;int32_t message_args[4];int32_t final_status;int32_t cleared_index;int32_t kill_timer_args[2];int32_t helper_calls;int32_t helper_arg;int32_t table_index;int32_t table_value;int32_t helper5_args[5];int32_t close_count;int32_t closed[14];int32_t forward5_args[5];} gpm2_ui_timer_out_t;

typedef struct {int32_t dword_6e932c;int32_t byte_6dd4f8;int32_t byte_7153fc;int32_t word_6dc7e0;int32_t dword_715078;uint32_t args[8];int16_t rect[4];} gpm2_ui_misc_in_t;

typedef struct {int32_t globals[4];int32_t helper_args[8];int32_t helper_calls;int32_t message_args[4];int32_t region_args[5];int16_t rect[4];int32_t redraw_count;int32_t clear_count;int32_t loop_calls;int32_t first_loop_arg;int32_t last_loop_arg;int32_t mode_start;int32_t mode_end;int32_t fixed_args[4];int32_t table_index;} gpm2_ui_misc_out_t;

typedef struct {uint32_t window_device_context_6dacd0;uint32_t wing_memory_context_6f7380;} gpm2_ui_remapfli_in_t;

typedef struct {int32_t helper40fae0_calls;uint32_t helper40fae0_args[2];int32_t wingbitblt_calls;uint32_t wingbitblt_args[8];} gpm2_ui_remapfli_out_t;

typedef struct {uint8_t *framebuffer_6dd4f4;uint32_t framebuffer_capacity;} gpm2_ui_framebuffer_fill_in_t;

typedef struct {int32_t memset_calls;uint32_t memset_args[3];int32_t bytes_written;} gpm2_ui_framebuffer_fill_out_t;

typedef struct {uint8_t cheat_flag_6ba644;uint8_t *text_6dd6f4;uint32_t text_capacity;} gpm2_ui_cheat_mode_text_in_t;

typedef struct {int32_t strcpy_calls;uint32_t strcpy_destination;uint32_t strcpy_source;int32_t copied_bytes;} gpm2_ui_cheat_mode_text_out_t;

typedef struct {uint32_t dword_717610;int16_t word_645d02;} gpm2_ui_conditional_mode_dispatch_in_t;

typedef struct {int32_t helper4c3df0_calls;int32_t helper4cf1e0_calls;} gpm2_ui_conditional_mode_dispatch_out_t;

typedef struct {int16_t word_6dc7e0;int32_t helper4108b0_result;char *dest;uint32_t dest_capacity;} gpm2_ui_photo_filename_in_t;

typedef struct {int32_t helper4108b0_calls;int32_t helper4108b0_arg;int32_t sprintf_calls;uint32_t sprintf_format;int32_t sprintf_value;int32_t result_character;} gpm2_ui_photo_filename_out_t;

typedef struct {int32_t helper406e20_calls;uint32_t helper406e20_arg;int32_t helper523390_calls;int32_t helper5270a0_calls;} gpm2_ui_mode0_refresh_chain_out_t;

typedef struct {uint8_t *table;uint32_t table_capacity;} gpm2_word_table_in_t;

typedef struct {int32_t index1;int32_t index2;uint32_t byte_offset;uint32_t value;} gpm2_word_table_out_t;

typedef struct {uint32_t main_window_6e932c;uint32_t dword_7153f4;uint32_t timer_7153f8;int32_t killtimer_result;int32_t palette_probe_result;uint32_t framebuffer_58aa10;const char *base_text_6dadf0;const char *arg1_text;uint32_t arg1;uint32_t arg2;uint8_t *framebuffer_6dd4f4;uint8_t *background_6b75f0;uint8_t *buffer_67d820;uint32_t copy_capacity;} gpm2_ui_wave336_in_t;

typedef struct {uint32_t helper;uint32_t args[6];} gpm2_ui_wave336_event_t;

typedef struct {int32_t event_count;gpm2_ui_wave336_event_t events[8];uint32_t final_7153f4;uint32_t final_timer_7153f8;char concatenated[260];int32_t bytes_copied;} gpm2_ui_wave336_out_t;

typedef struct {uint32_t main_window_6e932c;uint32_t dword_717610;int32_t loader_result;uint8_t byte_5ca098;uint32_t dword_5ca098;uint32_t mode_715078;uint32_t dispatch_695f04;uint32_t data_buffer_6e8ed0;uint8_t index_5ca008;const uint32_t *copy_source;uint32_t *copy_table;uint32_t copy_table_capacity;void *allocation_66e53c;int32_t index1;int32_t index2;} gpm2_wave337_in_t;

typedef struct {int32_t event_count;gpm2_ui_wave336_event_t events[8];uint8_t final_byte_5ca008;uint8_t final_byte_5ca094;uint32_t final_dword_5ca098;uint32_t final_717610;uint32_t final_mode_715078;uint32_t final_6dc704;uint32_t final_638ba8;uint32_t final_allocation_66e53c;uint32_t result;uint32_t result_offset;int32_t copied_dwords;} gpm2_wave337_out_t;

typedef struct {uint32_t main_window_6e932c;uint8_t *framebuffer;uint8_t *background;uint32_t copy_capacity;int32_t row_start;int32_t row_end;const uint32_t *rect;uint32_t draw_source;uint32_t draw_flags;uint32_t mode_715078;uint32_t mode_717610;uint32_t dispatch_695f04;uint8_t byte_6e8ef0;uint32_t dispatch_6be6f4;uint32_t alloc_cars;uint32_t alloc_framebuffer;uint32_t data_buffer_6be738;uint32_t data_buffer_6e8ed0;int16_t word_645d00;uint8_t *record;const uint8_t *new_record;} gpm2_wave338_in_t;

typedef struct {int32_t event_count;gpm2_ui_wave336_event_t events[12];uint32_t rect_6b7600[4];uint32_t final_mode_715078;uint32_t final_mode_717610;uint32_t final_alloc_638ba8;uint32_t final_alloc_66e53c;uint32_t final_alloc_67d820;uint32_t final_alloc_66e538;uint32_t final_69c994;uint32_t intermediate_6dc704;uint32_t final_6dc704;uint8_t final_67db2a;int32_t bytes_copied;int32_t result;} gpm2_wave338_out_t;

typedef struct {const uint8_t *table;uint32_t table_capacity;int32_t arg1;int32_t arg2;int32_t arg3;int32_t left_value;int32_t right_value;int32_t base_value;} gpm2_wave339_in_t;

typedef struct {uint8_t *table;uint32_t table_capacity;uint8_t *framebuffer;uint8_t *background;uint8_t *dest;const uint8_t *source;const char *text;uint32_t copy_size;int32_t arg1;int32_t arg2;int32_t arg3;} gpm2_wave340_in_t;

typedef struct {int32_t result;uint8_t byte_result;int32_t bytes_copied;} gpm2_wave340_out_t;

typedef struct {const uint8_t *table;uint32_t table_capacity;int32_t arg1;int32_t arg2;} gpm2_wave341_in_t;

typedef struct {uint8_t *table;uint32_t table_capacity;int32_t arg1;int32_t arg2;int8_t byte_645fca;int32_t dword_645fca;uint8_t byte_6ac4d1;} gpm2_wave342_in_t;

typedef struct {int32_t result;int32_t scan_count;} gpm2_wave342_out_t;

typedef struct {uint8_t *table;uint8_t *table2;uint8_t *record;const uint8_t *new_record;uint8_t *source;uint8_t *dest;uint32_t table_capacity;uint32_t table2_capacity;uint32_t record_capacity;uint32_t copy_capacity;void *allocation;uint32_t timer_67d824;uint32_t dword_66d108;uint8_t byte_6e8ef0;uint8_t byte_690a04;int8_t byte_66d3b6;int8_t byte_645fca;uint8_t byte_6b1fac;uint8_t byte_6b1ca2;int32_t arg1;int32_t arg2;int16_t limit_66d3b4;} gpm2_wave343_in_t;

typedef struct {int32_t event_count;gpm2_ui_wave336_event_t events[320];int32_t result;uint32_t final_allocation_66e538;uint32_t final_timer_67d824;uint32_t final_66d108;uint32_t final_flags;uint32_t final_values[6];uint8_t final_645dda;uint8_t final_638ba7;int32_t bytes_copied;} gpm2_wave343_out_t;

typedef struct {uint8_t *table;uint8_t *table2;uint32_t table_capacity;uint32_t table2_capacity;int32_t arg1;int32_t arg2;int16_t index_69eb24;int16_t base_69cefa;uint8_t byte_66dc37;int16_t word_645d02;int32_t rand_result;int32_t limit_71760c;} gpm2_wave344_in_t;

typedef struct {uint8_t *table;uint8_t *source;uint8_t *dest;uint32_t table_capacity;uint32_t copy_capacity;const char *string;int32_t arg[8];int32_t value_69c874;int32_t value_697438;int32_t value_6dc7e0;int32_t value_69c99c;int32_t value_69c994;int32_t value_69c998;int32_t count_71760c;uint8_t byte_5c9488;uint8_t byte_5c9489;uint32_t flags_690a00;} gpm2_wave345_in_t;

typedef struct {uint8_t *table;uint32_t table_capacity;int32_t arg[8];int32_t mode_717610;int32_t state_715090;int32_t callback_6be6f0;int32_t value_697444;int32_t value_6dc7e0;uint8_t byte_6e8ef0;int32_t helper_result[4];} gpm2_wave346_in_t;

typedef struct {uint8_t *table;uint8_t *table2;uint8_t *dest;uint32_t table_capacity;uint32_t table2_capacity;uint32_t dest_capacity;const char *string;int32_t arg[8];int32_t rand_result;uint8_t byte_680396;uint32_t mask_69cefc;uint8_t byte_6adb1e;int16_t mode_716250;int32_t base_638ba8;} gpm2_wave347_in_t;

typedef struct {uint8_t *table;uint32_t table_capacity;int32_t arg[8];int32_t state1;int32_t state2;int32_t count;int32_t helper_result[4];uint8_t flag;uint16_t limit;} gpm2_wave348_in_t;

typedef struct gpm2_wave355_in_t {int32_t arg[8];int32_t helper_result[12];uint8_t *table;uint8_t *table2;uint32_t table_capacity;uint32_t table2_capacity;const char *string;uint8_t *string_out;int32_t value_715088;int32_t value_71760c;int32_t value_69c874;int32_t value_638ba8;int32_t value_6e5864;int32_t value_6e5868;int32_t value_53e1ac_state;int32_t value_5c9490;int32_t value_719f20;int32_t value_6e8b04;int32_t value_6e8ed0;int32_t value_69c994;int32_t value_718794;int32_t value_713cf0;int32_t value_6b7414;int32_t value_69c920;int32_t value_6e8eec;} gpm2_wave355_in_t;
int32_t gpm2_table_forward_screen46f210(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_button_relative_size44e800(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_button_grid_size44e900(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_button_absolute_rect44ea10(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_grid_size44e880(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_absolute_rect4066f0(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_format_forward4a6290(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_format_forward_alt4a6300(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_icon_marker_draw4d6460(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_status_init4870a0(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_stream_guard53a4c0(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_track_config_send4d6240(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_centred_heading46d880(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_stripe_draw_loop4a1880(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_save_dialog4ad480(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_options_resources4d21d0(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_open_dialog4ad420(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_confirm_mode453320(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_confirm_mode_alt4534a0(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_animated_button4a8000(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_two_part_heading4733b0(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_formatted_resource_draw418f70(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_mode_register4de790(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_track_countdown4d6e60(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_message_pump53a630(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_style_add5378f0(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_style_remove537890(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_speed_labels524fb0(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_sixteen_button_redraw452e80(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_global_handle_release408210(const gpm2_wave355_in_t *in, gpm2_wave343_out_t *out);


typedef struct {
    int32_t arg[8];
    int32_t helper_result[16];
    uint8_t *table;
    uint8_t *table2;
    uint32_t table_capacity;
    uint32_t table2_capacity;
    const uint8_t *bytes_69c930;
    uint32_t dword_57b2e6;
    uint32_t dword_57b2ee;
    uint8_t byte_57b2ea;
    uint32_t object_717604;
    uint32_t instance_6f7348;
    uint32_t buffer_6e8ed0;
    uint32_t buffer_713cf0;
    int32_t count_71760c;
    uint32_t uninitialized_seed;
    uint32_t mode_69c874;
    int32_t tm_mon;
    int32_t tm_mday;
    uint32_t pump_71ed8c;
    uint32_t tick_values[8];
} gpm2_wave356_in_t;

int32_t gpm2_resource_heading43bc80(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dplay_data_send44cfd0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_device_context_cleanup44e090(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_matching_record_scan44fee0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_word_state46f100(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_april_first_loader47e2f0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_sponsor_assets47e770(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_sponsor_screen_dispatch47f430(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_two_part_text4a4260(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_right_aligned_formatted_text4a6230(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_font_general_assets4d7f00(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_commentary_network_forward4e5950(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_stack_probe539c98(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_runtime_record_initialize53b8b0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_runtime_dword_report53b8f0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_runtime_header_type53c880(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_runtime_next_char53ca30(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_runtime_escape_byte53ccf0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_runtime_wait_receive53d5b0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_runtime_wait_pump53d9f0(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_runtime_read_retry53da20(const gpm2_wave356_in_t *in, gpm2_wave343_out_t *out);


typedef struct {
    int32_t arg[8];
    int32_t helper_result[20];
    uint8_t *table;
    uint8_t *table2;
    uint8_t *dest;
    uint32_t table_capacity;
    uint32_t table2_capacity;
    uint32_t dest_capacity;
    const char *string;
    uint8_t *string_out;
    uint32_t string_out_capacity;
    int32_t count_71760c;
    int16_t mode_716250;
    int16_t word_6dc7e0;
    uint8_t byte_6adb1e;
    uint32_t value_6e8eec;
    uint32_t value_6be744;
    uint32_t value_6f734c;
    int16_t count_646046;
    uint32_t count_71c7fc;
    uint32_t allocation_5487d8;
    uint32_t object_71eaa4;
} gpm2_wave357_in_t;

int32_t gpm2_network_savegame_file_send411b80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_record_mark_update44fe20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_currency_amount_text474e00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_finance_cost_differences4d0090(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_byte_refresh520980(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_row_batch526b00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_counted_realloc534dd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_netdde_start5351e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_com_object_release5384a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_crc16_frame_check53d050(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_com_object_create537f50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_scaled_icon_draw458be0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_resource_remainder_text475400(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_dialog_setup4105b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output449010(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output4bedf0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_chain4f9850(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output51c0e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_output526520(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_pair_chain4c9230(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output458d90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4725b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_key_dispatch41f210(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_chain4af9c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_menu_keys465ab0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_text_rows4203c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_key_dispatch4bc6b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_session_keys50cd80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_menu_keys4c5be0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_menu_keys4b82a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output42cc20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_session_output4fceb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_simulation_core431ca0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output4d3a40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_rows_output_core40bd30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_leaf_rows438bd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output470920(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_screen_rows4c9e00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output51c460(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output528d40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_key_dispatch49de50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4e5b00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch46b130(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_text_rows4134c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4e3510(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_leaf_rows4bfa50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_text_rows41b680(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_menu_rows52c5d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_key_dispatch483730(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_menu_keys45c0a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_key_dispatch514fd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch4e1190(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_menu_rows4680a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_collision_scan49aa90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output4c47e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4df870(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_text_rows417c60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_chain486220(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output4dd340(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_menu_rows482880(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output4d91a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_key_dispatch4c1e10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_output4259c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch414cd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output531c30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_menu_keys532e50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_leaf_chain4ae600(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_value_rows481810(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_output42bf70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_leaf_compute43a250(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output488930(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output5197b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_menu_rows49fc90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output51ae30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_key_dispatch474390(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output528120(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_chain4adb60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_menu_rows4ac150(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_leaf_chain510680(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_menu_rows4aa220(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_server_output534030(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_menu_keys41c8d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_chain4a2ce0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_menu_rows4a5360(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_key_dispatch52d820(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_leaf_chain50f5f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output487f10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_leaf_rows494890(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch45d7e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output51a3e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_leaf_chain419950(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_chain4a68a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_menu_keys52e910(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_leaf_rows45e370(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_value_rows46a260(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output527690(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_leaf_chain48a090(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output4da3c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_menu_rows4fc400(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4ce860(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_menu_rows4a9420(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_text_rows463140(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_screen_rows423b40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4d04d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output4daca0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_leaf_rows42b670(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_text_rows44eb90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_rows_output47bbc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_menu_rows4a42c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch4d0cc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output4d2dd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_recurse48aa60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_key_dispatch4c3df0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_table_rows4cbd90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_menu_rows43c3a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_key_dispatch525320(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch462210(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output4dc5f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_value_rows4a2340(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_text_rows4174c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_pair_rows4805b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_chain4281c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch4af1d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_race_output52bd30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_menu_keys4cd6a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch4d2690(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4def90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output4d8ab0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_menu_keys422a10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_text_dispatch409dc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_menu_rows46f960(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_session_output513690(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output52f410(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4e2d40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_action_output450ad0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output5210b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch429910(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output428a40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_menu_rows454f30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_leaf_chain50ffe0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_table_rows52abb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_rows_output513da0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_grid_rows457ed0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_leaf_output521730(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_grid_rows442b50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output478860(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_key_dispatch40f100(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_screen_output41fd80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_chain424d80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch4771b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output477fe0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_text_rows4f2290(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch40b590(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_value_rows4572b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_pair_rows453db0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_info_rows41ec30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_menu_rows5309c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_text_rows4f1110(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_rows_output4e8710(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4e9160(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_menu_keys4bc0b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_rows_output51fe30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4ea070(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_screen_rows41b090(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_key_dispatch5391f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch429170(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_recurse44bad0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_value_rows4523e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_race_output51e7c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_rows_output411de0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_rows_output451a80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output4dcd80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output442300(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_server_output5370e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output47aad0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch460720(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_leaf_lookup473900(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_menu_keys459890(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output47f9b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output459110(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_chain4c34b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_output43b340(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_key_dispatch45f690(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_leaf_dispatch44e240(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch44a6e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch472a20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output525f40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_key_dispatch440b00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output5185e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_key_dispatch478e80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_menu_keys45bae0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4db4b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_menu_keys4585a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_key_dispatch4cd1d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4f00f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4dc120(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_leaf_dispatch41e2a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output51e1a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch43ecc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output51eff0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_menu_keys45fc30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_chain4a5ce0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch4c54d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_key_dispatch4d1750(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_menu_keys45ad50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_output4f4bd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_key_dispatch4189d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output47ec10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_menu_dispatch502a10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4ea8e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_key_dispatch4940e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_leaf_lookup4952d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output473450(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch443460(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_chain4f3d40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_rows_chain4c1130(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_chain4f4600(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_leaf_dispatch45b630(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_output525ae0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_batch_chain4a0c50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_chain4f4190(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_output485b50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_chain4f38d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_chain45f220(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output479430(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4ec540(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output514b30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_rows_chain4cc8c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_rows_output469930(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_key_dispatch40fda0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4dbcf0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_key_dispatch4f5950(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output5300e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_rows_chain4cc4b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_key_dispatch41d550(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4d2240(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4248d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4ecb70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_output4a77e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_leaf_lookup431880(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_rows_chain487180(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_row_keys463a80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch47da40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_menu_keys44b680(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_session_output530580(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output440210(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4eb900(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output43cf50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_leaf_compute4254e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_leaf_dispatch412b30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_menu_keys455820(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output4c8680(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output45a680(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch4d7b20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output43e580(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output460350(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_key_dispatch476650(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_menu_keys4569e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_chain4e06a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output47b280(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_pair_chain5209f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_chain4c8a80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_rows_output416f20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_leaf_dispatch4cce10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4eb040(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_pair_dispatch4244a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch47cfa0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output456520(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_leaf_lookup445380(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_key_dispatch415b20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_output485790(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_media_key_dispatch4e0b10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_leaf_lookup474f00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_session_output480090(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_chain4f6ce0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_leaf_lookup5235a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_key_dispatch416490(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_chain4afd40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4695a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_server_output536360(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4799b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output5146b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4ad080(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_close_output522750(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_menu_keys41f5c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output475b50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_chain4a10c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_menu_keys447400(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_key_dispatch426a70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output455f10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_pair_chain431410(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_key_dispatch41fa00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output443f50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output426fe0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output44a170(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_pair_refresh46e4c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4e97d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_output50b100(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_close_chain4a83c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_pair_update46e0b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output51bd80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_rows_output4442c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_packet_output53c0f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output452f10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4ebdf0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_output524740(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_rows_chain419450(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_session_output481270(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_debug_rows_output401000(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_menu_keys454a30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_key_dispatch4f28d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4eb3f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_chain472180(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_chain42a680(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_menu_output45b1e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_batch_rows4e4860(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output40e920(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_pair_chain4c99d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_session_chain489aa0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_leaf_dispatch456dc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_rows_output4c0ca0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_setup50c600(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_server_output536840(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_table_rows4da0b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_pair_update46dd90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_leaf_lookup459eb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_chain444fd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_key_dispatch4cb750(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4db9d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_rows_chain4d5190(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_update51b890(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_dispatch47e8e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_close_output4a3e80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_text_rows4e4b90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_pair_refresh46e920(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4ad4e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_table_rows4a9d50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_menu_keys45d3f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_rows_output416180(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_row_keys460f80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch47f4a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_chain4a6590(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_close_chain4a39e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_value_lookup4c8f40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_packet_processing53b970(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_time_rows44ca00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_career_menu_entry43b8a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_paint_chain4d59a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_row_forward4108b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output448020(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_output_chain538a90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_rows_chain4494d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_timing_ordered_insert522e30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output4bf350(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_batch_chain44dae0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_keys480d60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_key_dispatch484ef0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_output46ac90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_chain465780(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_rows_output4cfb80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_key_dispatch4d85a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output4449f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_rows_output4650b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_pair_chain4641b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_chain4c2d30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_key_dispatch4ce500(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_command_processing53aa00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output494590(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_chain45aa80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch47b800(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_value_dispatch41e790(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_input_batch_dispatch402730(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_keys4777f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_dispatch43cca0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_rows_output47ccf0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_layout_rows414a10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_rows_output4cf4c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_batch_rows405830(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch43dcb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_screen_chain45a3c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_chain4c95b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_screen_layout462e80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_rows_dispatch445e60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_input_keys43f200(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_screen_keys444620(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_screen_keys452030(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_layout_chain415ee0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_row_forward4cdda0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_value_lookup4e9b20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_chain4a9060(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_chain457870(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_input_keys4a7350(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_output_dispatch538f30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_batch_rows4d54c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_drawing4544d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_close_rows4a18f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_rows_drawing43e940(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_input_dispatch43f590(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_input_dispatch440850(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_layout_rows456290(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_rows_chain445980(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output4deaa0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch467de0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_close_pair52e2d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output461900(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_rows_output43e1b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_screen_dispatch4cf8e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_grid_rows43d810(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output4a7c00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_drawing4ed080(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_text_rows_output43ae60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_value_lookup520490(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_screen_dispatch43d3a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_close_rows44f7b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_key_dispatch49d3a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_close_chain52e690(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_drawing41ac80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_table_rows4e4fb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_grid_layout474040(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_menu_keys4d81c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_chain_output40a980(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_text_output52fd50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_rows_output4644d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_rows_chain416930(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_row_forward4ab2b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_batch_dispatch4f9150(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_session_rows533d50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_rows_chain405c90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_forward_chain531890(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_mode_chain5244d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_text_batch_output408400(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_value_rows448da0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_rows_dispatch443cb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_text_rows_chain43b0e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_close_dispatch44fa80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_output_rows503d30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_grid_layout46d620(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_screen_setup5268a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_batch_chain457b20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_draw_dispatch4f17c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_display_rows_dispatch52b7e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output461b80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_chain49fa30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_value_lookup524aa0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_screen_draw448b50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_layout_chain42aa90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_forward_pair4aae80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_value_keys516dd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_batch_rows47c3e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_forward_chain489dd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_text_rows4ad7e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_value_dispatch4d6b20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_output_chain4f60b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_file_output4a2100(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_forward_pair4c2ff0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_rows_triple4ce1c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_paint_rows4d5ca0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_forward_pair427330(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_row_chain40b0a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dialog_screen_layout445730(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_value_rows4555d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_table_rows451830(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_close_chain450380(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_batch_output4127b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_row_forward447990(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_dialog_keys4a4c90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_chain413280(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_screen_rows459650(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_action_keys45efe0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_rows_output49daa0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_view_rows4d3660(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_value_rows476150(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_time_rows44d410(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_table_rows51fc00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_rows_output4f05b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_value_dispatch489540(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_row_keys41de80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_output453530(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_rows_output440620(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_drawing475920(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_display_rows5250f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_screen_layout42a220(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_screen_layout446fe0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_value_output47cad0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_drawing511ec0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_pair_output430cf0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_read_chain4bbd30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_mode_forward5242b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_screen_keys441380(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_menu_dispatch419000(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_time_output44d1e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_rows_output537cf0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_key_dispatch4d66d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_table_rows47a5e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_rows_output5122f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_callback_dispatch534f80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_pair_refresh46db80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_table_rows4a2ad0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_value_dispatch41a3d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_row_drawing4615a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_display_value_dispatch52fb30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_table_rows4d7390(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_menu_forward4de2e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_screen_keys47e0e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_command_dispatch4accc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_draw_dispatch47a7f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_menu_dispatch4d75a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_paint_chain4d5790(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_state_lookup4c59e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_menu_keys518fc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_string_rows535c10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_screen_rows43dfa0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_header_rows448940(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_session_setup519340(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_pair_drawing410640(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_key_dispatch431200(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_output45a1d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_mode_forward511840(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_display_update_rows52ba40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_value_rows476b50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_key_dispatch4a80f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_value_lookup431000(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_value_lookup4e2760(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_text_rows_output4d88d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_runtime_dispatch53a290(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_write_pair4bf170(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_draw_chain50c410(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_value_chain526e60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_text_rows4e5760(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_import_chain4d5f30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_key_dispatch448320(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_browser_keys453760(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch473e40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_value_dispatch410bb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_pair_screen464750(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_layout_screen452cb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_media_dispatch40e390(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_name_forward44ad40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_fill_text45ee00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dialog_output_setup4e0fa0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_screen_layout460c70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_screen_draw461290(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_value_output4655a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_text_blit_output50b460(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_menu_dispatch41e0c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dialog_rows_output403110(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_write_output427580(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_refresh_screen4103e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_race_send485330(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_setup_control_rows47f7e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_format_rows4d0300(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_dc_setup4f8cd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_dialog_output4ab0e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_import_setup44b050(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_control_rows484bc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_session_setup4a8840(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_rows_draw462050(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_redraw_rows4070e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_menu_screen43f840(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_fill_text_rows49d8e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_value_forward43fad0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_text_render_dispatch50b630(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_control_rows4d7f60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_fill_update46aad0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_batch_create449fb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_output_dispatch495850(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_send_file4d1de0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_font_rows_draw404f90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_text_output470270(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_value_forward4d77a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_screen_dispatch4f0ae0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_text_dispatch444df0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_text_fill42a4c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_message_output5361a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_control_rows4601a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_action_dispatch451200(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_pair_write51ed70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_dialog_keys479e70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_record_copy51f4e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_text_rows522ac0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_screen_keys442000(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dialog_value_write4197a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_value_rows4a51a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_dialog_write4bf8a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_value_dispatch41d970(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_fill_rows4a4af0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_control_rows526b70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_dialog_layout41ea80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_value_output414700(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_value_write43cad0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_screen_setup44b210(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_value_output4a1d00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_layout_draw43be40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_text_draw524cf0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_time_output44cd00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_record_update49a8f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_blit_draw40eec0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_packet_send53ce30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_difficulty_row_dispatch449c40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_dialog_setup4875c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_state_write5207e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_control_rows4438b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_track_table_text47a1a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_table_text4bbba0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_com_session_helper5387b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_mode_dispatch46d8f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_screen_refresh4877e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_screen_layout441860(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dialog_text_setup44c620(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_rows_draw4d7960(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_value_rows46d490(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_text_rows476ea0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_archive_value_read4acee0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_text_output402590(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_rows_draw477b50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_value_text47b670(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_server_setup536de0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_text_rows_update40e6e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_rows_draw462a80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_send_value47b0f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_session_write516750(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_update_dispatch463ea0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_comm_setup480420(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_value_write518310(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_key_dispatch41aef0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_dialog_helper42b4e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_value_draw476390(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_key_dispatch41db30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_receive_loop53bc70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_grid_layout40fc10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_rows_draw446130(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_text_output475480(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_setup45ebd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dialog_text_rows41ab00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_setup4508f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_screen_layout464f30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_framebuffer_helper409670(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_message_helper4bf630(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_input_scan475f90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_record_write51f8a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_text_draw43c0e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mouse_blit_update4ab8b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_packet_handler53ae20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_init_screen4cf1e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_record_offset_lookup414580(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_state_copy477030(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_value_update4ce040(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_row_values443a50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_menu_screen44c2b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_slot_write514530(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_screen_draw4548b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_table_value46d250(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_region_update_loop4a7e80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_stats_screen453c40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_pairs_screen457140(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_info_keys4efa60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_input_key_dispatch402ac0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_receive_process53b730(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_table_output464cd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_status_rows4159b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_header_render43da90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_screen_render441060(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_pair_update464030(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_grid_values446ac0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_sprite_grid4428f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_column_render447820(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_table_render447bd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_control_dialog484d80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_input_frame_update470100(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_car_pack522300(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_count_dialog41a990(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_debug_text_output407f50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_status_render446680(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_twelve_dialog_rows408990(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_text_pair_render40ae50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_status_cell445cf0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_result_value49dce0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_frame_paint_dispatch406ec0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_header_values43fca0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_callback_dispatch535510(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_log_close4297a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_mode_keys4463c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_value_render441e90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_packet_process53c490(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_header_draw452980(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_table_merge46d0f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_setup_error_handler479850(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_server_message536030(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_mode_setup49d640(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_position_rows50c190(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_time_row454370(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_layout_init405b30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_row_cycle449e50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_grid_draw446c30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_pair_refresh464920(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_menu_key441b60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_connect_message536f80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_row_draw407a50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_action_keys462cf0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_setup_screen_draw42a090(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_panel_draw43fe60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_result_pair_draw455db0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_pair_text42ace0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_lap_order_refresh4a8b90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_control_loop485500(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_list_row_renderer44a590(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_info_text40df80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_result_lines4eb740(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_time_compare44d030(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_browser_keys4c0fd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_info_close4e5330(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_cycle_draw410f70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_grid_draw52b560(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_row_render447d40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_row_keyboard446e70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_value_panel46afe0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_driver_column4c1a30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_result_column4c1cc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_font_bitmap_init40ed20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_resource_text_draw40f900(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_value_draw476d50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_options_dialog478710(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_order_update4c3a60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_row_status416b90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_view_message4d5040(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_bitmap_context_select4082b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_labels_draw417370(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_status_keys4cf780(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_speed_control526d10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_service_scan537620(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_pair_copy464a80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_result_copy50cc30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_table_value47d350(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_error_report536700(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_command_dispatch53d460(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_position_redraw454760(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_small_dialog_build4de950(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_table_fields511b00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_string_cleanup5315d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_display_update_loop409980(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_rows_draw410200(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_paired_state_update455c60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_position_editor43e430(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mouse_position_read4a1b80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_setup_dialog4dee50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_display_stripes402fb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_view_refresh4d69e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_menu_columns41a750(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_race_prepare518d50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_championship_draw45e230(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_race_dialog5191d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_select_dialog4421c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_error_text536b90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_menu_setup443160(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_packet_timeouts53c8e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_tile_copy4052d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_position_change46a030(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_tyre_compound_draw47c780(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_player_name_draw4a5000(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_driver_line4c17b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_menu_rows41a610(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_send_validate53be00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_driver_fields4c18f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_result_fields4c1b80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_control_buttons44b490(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_entry_enable4e2960(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_name_copy4f9bd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_player_dialog52aa70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_position_flash52e550(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_log_file_write4a6450(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_view_dialog477ea0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_status_text523150(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_row_keyboard416ce0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_connect_close535a00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_receive_poll53ace0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_four_line_text40f7c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_row_selection452b70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_value_text51e690(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_header_draw449390(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_tilemap_scroll4092f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_help_draw451410(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_driver_copy4c1620(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_points_row52b6b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_race_finish43c260(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_rank_text476520(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_name_value_text518e90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_send_frame53a4f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_drawing_text_flush44d760(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_error_box47a060(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_three_line_text40d500(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_message_handler44d9a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_setup_dialog4a8f30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_row_key_handler4148c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_lap_table_update4a8dd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_error_boxes479d40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_program_entry539d08(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_time_sender44cea0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_status_dialog460e50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_packet_dispatch53cbc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_number_lookup4de580(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_clock_sender44c070(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_name_dialog461470(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_display_pixels_refresh409430(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_text_copy44ddc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_name_grid_draw40dbd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_car_order4a0b20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_stats_view458c60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dialog_line_writer473090(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_leave_dialog4a4ed0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_car_slot_scan51fad0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_record_bytes_swap4277a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_table_write50ca80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_stream_command_read53d340(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_sprite_tile_draw4090a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_mode_dialog473290(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_string_free531720(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_service_shutdown534cb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_race_start51bbe0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_debug_log_write4056c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_position_update50c2f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_host_start44c8e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_value_pairs453b20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_game_start4a8720(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_text_columns_write4d1630(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_colored_text_draw403830(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_input_scan40ac00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_error_text_show4cccf0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_car_state5111e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_setup_dialog451710(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_info_dialog4e4e90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
typedef struct {
    uint32_t dword717608;
    uint8_t byte690a04;
    uint32_t dword71760c;
    uint32_t dword690a00;
    uint32_t dword6973c0;
    uint32_t dword717610;
    uint32_t callback695f00;
    uint32_t callback695f04;
    uint32_t callback695f08;
    uint32_t dword6909fc;
    uint32_t dword6e8eec;
    uint32_t dword6be744;
    uint32_t dword695f14;
    uint32_t dword695f10;
    uint32_t dword695f18;
    uint32_t dword690a08;
    uint32_t dword695ef0;
    uint32_t control0_type;
    uint32_t control0_left;
    uint32_t control0_top;
    uint32_t control0_right;
    uint32_t control0_bottom;
    uint32_t dword692fac;
    uint32_t dword692f6c;
    uint32_t dword6dc704;
    uint32_t dword6b741c;
    uint8_t byte6e8ef0;
} gpm2_control_registration44e120_state_t;

typedef struct {
    const uint8_t *records;
    int32_t record_count;
    gpm2_ui_state_t *ui_state;
} gpm2_control_registration44e0e0_window_in_t;

typedef struct {
    int32_t screen_close_calls;
    int32_t registration_calls;
    int32_t tooltip_calls;
    int32_t close_helper_calls;
    gpm2_window_destroy_out_t window_destroy;
} gpm2_control_registration44e120_out_t;

/* FUN_0044e120 and the byte-pinned FUN_0044e0e0 composition. The helper
   performs the genuine control-system registration state reset; tooltip and
   timer-close subsystems are counted boundaries. */
int32_t gpm2_control_registration44e120(uint32_t draw_callback,
                                        uint32_t action_callback,
                                        uint32_t fallback_callback,
                                        int32_t close_timer,
                                        gpm2_control_registration44e120_state_t *state,
                                        gpm2_control_registration44e120_out_t *out);
int32_t gpm2_control_registration_setup44e0e0(uint32_t draw_callback,
                                              uint32_t action_callback,
                                              uint32_t fallback_callback,
                                              gpm2_control_registration44e120_state_t *state,
                                              gpm2_control_registration44e120_out_t *out,
                                              const gpm2_control_registration44e0e0_window_in_t *window);

int32_t gpm2_control_state_reset44e120(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_finish_menu4df680(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_text_packet44c1a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_game_join4117b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_setup_panel47a4d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_state_update485fc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_menu_dispatch523440(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_staff_skill_fill45b510(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_finish_dispatch4e8470(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_wait402d00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_sprite_tile_copy409550(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_session_join44c500(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_position_dispatch4ded40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_speed_calc5221f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_startup_dialog534e70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_refresh_wait402e20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_staff_availability_scan42b030(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_position_panel_draw4253d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_text_file_write4bba90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_command_dispatch40b450(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_save_load4114f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_position_change_draw461ed0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_driver_dispatch4e46f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_main_race_dispatch40b310(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_options_dialog40e1c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_commentary_mode_action4467f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_label_create46f4f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_name_draw469f20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_tyre_wear_check47de60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_car_update51f690(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_service_register535760(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_grid_icons_draw47c8c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_team_menu_open4158a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_staff_dialog_open441ce0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_number_input_pair48a950(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_commentary_marker_draw4a38d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_mode_menu4e5220(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_row_highlight450160(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_row_control450270(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_text_panel_draw467c90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_speed_delta_draw47f320(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_position_row_draw4f1e20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_speed_row_draw4f2c30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_mode_action516ab0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_race_action517040(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_staff_part_scan42af30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_grid_init4d0200(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_time_close53d790(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_option_dispatch4e0580(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_status_draw4462c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_row_icon447300(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_best_staff_select4279b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_keyboard_layout_map427d10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_dialog_setup4d7290(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_stream_record_validate53c6e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_menu_open416830(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_grid_setup47c680(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_grid_text47c9d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_status_prompt4cba90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_lap_row_draw4f0ca0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_time_row_draw4f1a20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_staff_packet464bd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_text_create46f600(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_text_prompt4f07e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_text_prompt4f08e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_text_prompt4f09e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_track_distance_percent475610(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_input_dispatch47fef0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_option_toggle40dda0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_file_open411600(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_tile_copy408fa0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_dialog_proc413100(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_research_screen_open485690(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_resource_handles_load4080c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_track_dialog_setup462980(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_track_menu_action475820(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_reliability_bars_draw47f0a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_dialog_open40dad0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_number_draw47f1a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_menu_open5168e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_value_rows453a20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_row_draw441290(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_input_action472080(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_position_text_draw472930(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_command_scan51e0a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_path_leaf_copy53b5f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_difficulty_screen_open4499a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_setup_dialog47a3e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_position_order_sort47e7f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_staff_action_confirm4cf3d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_tile_draw4d64d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_screen_draw46a170(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_timing_record_compare4c33b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_speed_panel52c400(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_prize_table_init430f10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_staff_menu_open446900(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_scrollbar_draw449b50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_title_draw43bff0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_lap_info_draw461de0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_penalty_action4de850(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_pit_status_draw520f60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_width_adjust472f60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_team_menu_action43bcf0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_part_offer_install4a8ce0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_position_gap4a0930(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_age_update4aa050(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_icon_draw44ac50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_part_masks_init51deb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_info_draw41dcd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_setup_menu_open469e30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_new_part_create4cbca0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_staff_value_draw43ebd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_control_frame_draw451620(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_weighted_car_score4a7600(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_result_compare4e5610(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_track_bounds_scan431780(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_setting_adjust4653a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_temperature_band52a910(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_part_slot_replace4bf7b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_pit_command_set516bb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_part_eligible442a60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_valid_slot_value52a830(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_option_icons_draw411410(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_staff_available_check42b350(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_randomize_staff_stats42be60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_bytes_crypt43bb90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_results_header_draw477ce0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_players_setup4d6d80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_mode_handler519670(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_options_menu40dea0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_label_resource_copy43d6a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_available_parts_sort4c9d00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_week_names_draw446d90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_condition_labels_draw4742b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_game_date_convert53d6b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mouse_hit_scan407300(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_dialog_proc412fd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_menu_select4498b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_reliability_bar_draw462c10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_design_packet_send46daa0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_reliability_transfer489940(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_info_panel445c10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_framed_selection_text4497d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_sound_driver_load44dee0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_object_column_draw458b00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_menu_dispatch519530(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_label_width_draw44c800(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_best_part_scan4ab7d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_debug_status_write401630(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_help_screen_load4815c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_handshake_read53d0c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_staff_maxima_scan426f00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_standing_row_draw443bd0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_matching_values_negate4d8450(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_cursor_advance46f7d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_scaled_capacity_value418e90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_keyboard_action_dispatch478620(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_confirm_menu_setup47a9f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_role_reorder4278d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_packet_format53cd50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_tile_bytes_swap40afc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_right_labels_draw422940(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_three_column_text4280b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_assign440140(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_week_option_total454da0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_click_mode_transition409cf0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_status_lines_draw45d700(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_negative_records_compact4de6b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_empty_slots_draw514a50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_screen_start5184a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_thread_message_wait537790(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_action_dispatch42a9b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_four_label_box5169e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_pit_capacity_check49d290(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_byte_select4f16f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_input_byte_read53cae0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_bit_toggle40e0e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_option_menu_setup419220(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_frame_draw44af20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_improvement_check49d120(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_title_width_measure411340(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_message_show4654a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_bit_weight_sum495780(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_animation_frame_draw4d4f30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_sound_channel_open538e60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_palette_convert4013c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_team_names_draw4533b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_tooltip_popup451550(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_action_dispatch453250(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_choice_action_dispatch4cfe70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_two_label_panel422870(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_three_row_header43fa00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_record_table_sort4e5540(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_chunks_copy408670(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_retire_place49bad0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_marks_draw446550(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_button_register44b3c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_chain_send4cbb90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_counter_clamp528bb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_stream_fill53a890(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_packet_header_read53c610(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_detail_panel_draw4469f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_error_dialog_show40a770(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_info_panel_draw40ec50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_message_row_draw4192f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_timer_text_draw448800(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_visible_rows_draw44a4c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mouse_cursor_load44dfc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_mode_start50bcc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_state_active51ef20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_header_lines_draw43f4c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_action_dispatch52b340(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_asset_mode_setup412a50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_option_column_draw44c430(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_or_confirm518c80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_position_text_draw526450(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_active_row_advance46f700(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_advance41f930(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_selection_finish44f6e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_pair_bar_draw475ec0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_by_state_find440070(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_key_colour_map40d8d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_grid_byte_assign46d3d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_state_pair_assign52c510(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_option_total_scan454e70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_bytes_send46efc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_allocations_release535e20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_header_note_draw407bb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_thread_start4118c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_asset_screen_setup425900(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_states_refresh520720(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_screen_setup4df7b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_available_car_find427ab0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_action_dispatch4e33a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_error_columns_draw40e2d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_state_slot_check4731c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_car_incident_apply51f7e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_sound_buffer_refresh538260(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_font_bitmap_decode40fae0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_row_label_draw441aa0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_difficulty_panel_draw449a90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_setup_state486160(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_time_parts_write4aad90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_pit_choice_dispatch4d0140(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_time_refresh53d890(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_header_panel_draw40d6a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_choice_screen_setup4c4720(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_event_dispatch5274b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_screen_setup470860(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_team_defaults_set4a8a10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_team_defaults_clear4a8ad0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_command_valid4ce400(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_large_row_draw451140(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_protocol_rows_clear537960(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_class_register538da0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_value_classify457d80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_pit_window_check4290b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_resources_load518b90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_stream_write_exact53a110(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_link_open53a740(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_screen_setup528c80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_text_normalize411bf0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_table_reset4a8310(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_stream_read_exact53a060(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_event_queue528070(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_block_read403460(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_position_text_format430bb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_measured_row_draw4433b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_controls_setup4e3460(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_aligned_text_draw40d810(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_text_capitalize4110d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_confirm_screen_draw4486c0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_minimum_indexed_word46e810(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_matching_row_update447770(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_nibble_adjust4d1cb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_random_rect_seed4d6190(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_record_part_pointer5226a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_pair_packet_send46f160(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_com_enum_one538390(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_counter_update4a41b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_text_setup533c90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_resource_mode_dispatch4d71d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_system_menu_enable523390(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_modal_message_box44d8a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_minimum_indexed_value46e410(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_indexed_result_table4d1c00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_margin_compare4e2b20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_record_flag_write516ca0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_wrapping_table_scan52b420(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_close407030(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_category_counter426e40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_queue_write51dff0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_indexed_title_dialog456930(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_rect_order_compare4c3230(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_rect_reverse_compare4c32f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_special_rows_scan4d20a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_table_packet42b430(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_mask_clear51fa20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_record_packet_send531520(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_value_advance459df0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_reentrant_tick48b2a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_dispatch469d60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_overlap_check403710(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_pair_swap_advance40f060(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_mode_update532820(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_value_refresh43ffc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_counted_strings_write4adac0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_row_overlay_draw4d38a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_state_setup46f8b0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_shutdown5352d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_marker_classify4bbff0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_rectangle_border43dc10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_com_enum_send538030(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_marker_ranges4bbf50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_sixteen_row_dialog441df0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_handshake53a6a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_connection_run53afb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_flag_refresh40e870(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_reset_mode_region40a840(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_region_scan44fd80(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_numbered_row_draw40dd00(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_com_message_send538170(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_dialog_setup4411f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_object_close53bfe0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_token_read53c7e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_record_minimum_value42b1d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_indexed_dialog_setup45ed60(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_protocol_row_match537a20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mouse_region_detect409c50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_screen_setup410ea0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_packet_state53a960(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_kind_send5397a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_read_fallback4033d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_file_write_fallback403510(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_row_batch44b5f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_block_copy46ecc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_numbered_dialog_setup441a10(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_confirm_dialog_setup448630(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_info_panel_dispatch40a8e0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_object_poll53bf40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_system_menu_setup5232f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_draw_state_forward44d6d0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_table_flush4c3d30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_com_session_init5386a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_window_mode_update450650(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_timing_row_append522ca0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_timing_row_insert522da0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_number_input_dialog412f40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_speed_text_refresh525030(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_transaction536ce0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_pair_packet46f080(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_asset_block_load475730(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_editor_mode_setup4e2cc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_scaled_table_dispatch489a20(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_keyboard_sequence40bc70(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_indexed_sprite_draw4452f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_conditional_helper481050(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_record_copy_dispatch5270f0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_resend53a800(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_com_session_ready538730(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_string_archive_read4ada40(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_error_dialog516d50(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_text_markup_draw427c90(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_dde_data_handle535b30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_state_packet46d070(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_frame_payload_receive53d1a0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_staff_index_scan4c9950(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_horizontal_fill402f30(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_runtime_object_pair53b050(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_weighted_sum460130(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_commentary_mode_init4a1eb0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_icon_row_draw450820(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_com_object_method537fc0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_stream_escape_write53cfe0(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_track_dialog_setup530060(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_commentary_title_draw4ec220(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_item_cleanup538620(const gpm2_wave357_in_t *in, gpm2_wave343_out_t *out);

typedef struct gpm2_wave354_in_t {int32_t arg[8];int32_t helper_result[8];uint8_t *table;uint8_t *table2;uint32_t table_capacity;uint32_t table2_capacity;const char *string;uint8_t *string_out;int32_t value_69c874;int32_t value_715090;int32_t value_717610;int32_t value_6be738;int32_t value_66dc37;int32_t value_6dc7e0;int32_t value_6e8eec;int32_t value_6be744;int32_t value_6dd4f8;} gpm2_wave354_in_t;
int32_t gpm2_dde_post_advise535470(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_load_string_copy47e090(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_edit_text_dialog4130c0(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_dialog44d190(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_heading_draw43d340(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_decimal_label4432a0(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_long_label4432f0(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_color_heading428990(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_timearea_draw4488f0(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_track_edit_dialog4d5750(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_track_mode_register4ce7e0(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_driver_edit_dialog4d5000(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_position_mode_register521050(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_formatted_text_draw4a61e0(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_screen_register4eb8a0(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_system_menu_label523290(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_entry_refresh46f430(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_button_entry_refresh46f490(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_confirm_dialog47bb50(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_radar_screen_draw4757c0(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode2_screen_register4aa1c0(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_subclass_window44d950(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_result_marker_write52ffd0(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_handfont_screen424860(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_pit_sign_negative4d8530(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_money_draw410350(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_split_windows535250(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_optional_format_callback53c080(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_practice_screen52f3b0(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_colored_text_wrapper427c40(const gpm2_wave354_in_t *in, gpm2_wave343_out_t *out);

typedef struct gpm2_wave353_in_t {int32_t arg[8];int32_t helper_result[12];uint8_t *table;uint8_t *table2;uint32_t table_capacity;uint32_t table2_capacity;int32_t value_715088;int32_t byte_6e8ef0;int32_t value_717610;int32_t value_690a04;int32_t value_71760c;int32_t value_54dfac;int32_t value_54dfc8;int32_t value_716250;int32_t value_697434;int32_t value_69c900;int32_t value_71625a;int32_t value_6ba645;int32_t value_67d9d6;int32_t value_57b2ee;int32_t value_57b2e6;int32_t value_69c994;int32_t value_6f7380;int32_t value_715054;int32_t value_713cf4;int32_t value_71b944;int32_t value_66d3ac;int32_t value_54df34;int32_t value_66d16a;} gpm2_wave353_in_t;
int32_t gpm2_hit_scan4074b0(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_flag_test450060(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_flag_test4500e0(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_inactive_team_scan444910(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_track_eligibility4d14f0(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_button_panel_draw44f3c0(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_skip_button_scan4088f0(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_visible_button_scan44fce0(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_range_select524f00(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_color_text_draw407610(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode34_branch448770(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_mode_switch477dc0(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_screen_counter448590(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_refresh52a7a0(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_threshold_band4e2630(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_startup_chain401490(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_mode8_send416e90(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_shutdown_chain402a10(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_startup_result_branch411ac0(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_hex_pair_parse53ca70(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_position_advance527fb0(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_message_class535870(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_menu_mode_branch52bcb0(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_class_compare4e2aa0(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_count_matching_pit4de500(const gpm2_wave353_in_t *in, gpm2_wave343_out_t *out);

typedef struct gpm2_wave352_in_t {int32_t arg[8];int32_t helper_result[8];int32_t rand_result[4];uint8_t *table;uint8_t *table2;uint32_t table_capacity;uint32_t table2_capacity;const char *string;uint8_t *string_out;int32_t value_6be730;int32_t value_6be734;int32_t value_715090;int32_t value_717610;int32_t byte_6e8ef0;int32_t value_57b2ee;int32_t value_57b2e6;int32_t value_6dc7e0;} gpm2_wave352_in_t;
int32_t gpm2_bounded_random4035a0(const gpm2_wave352_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_trim_spaces477ad0(const gpm2_wave352_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_clear_mode_selection450770(const gpm2_wave352_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_mode_write52b4d0(const gpm2_wave352_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_resource_select457e40(const gpm2_wave352_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_switch453970(const gpm2_wave352_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_availability469520(const gpm2_wave352_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode2_scan4aa140(const gpm2_wave352_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_hit_encode403630(const gpm2_wave352_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_hit_encode324036a0(const gpm2_wave352_in_t *in, gpm2_wave343_out_t *out);

typedef struct gpm2_wave351_in_t {
    int32_t arg[8];int32_t helper_result[8];uint8_t *table;uint8_t *table2;uint32_t table_capacity;uint32_t table2_capacity;
    int32_t value_717610;int32_t value_690a00;int32_t value_71508c;int32_t value_6dc7e0;int32_t value_57b2e6;int32_t value_57b2ee;
    int32_t value_715078;int32_t value_69c994;int32_t value_66dc37;int32_t value_71755c;int32_t value_715090;int32_t value_69c99c;int32_t value_6e5718;
    int32_t byte_6e8ef0;
} gpm2_wave351_in_t;
int32_t gpm2_conditional_callback4a2080(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode15_guard46e8c0(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_bit_refresh524e90(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_next_active_team40bbf0(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_track_mode_send4d6660(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_timer_branch4a3d80(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_availability_test42b140(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_four_case_dispatch4415c0(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_race_screen_setup4a8080(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_next_matching_team4ab510(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_prev_matching_team4ab590(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_startup_branch411700(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_startup_branch411a40(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_timer_or_mode_callback4506e0(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode_table_dispatch4860d0(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_switch_table_lookup41ddc0(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_vertical_copy_loop405150(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_thirteen_button_init447210(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_conditional_button_state44f460(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_mode99_button_loop446620(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_network_mode_refresh4a5140(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_track_width_write4d1570(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_sixteen_item_loop452ae0(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_table_forward_init46f290(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);
int32_t gpm2_heading_redraw447270(const gpm2_wave351_in_t *in, gpm2_wave343_out_t *out);

typedef struct {uint8_t *table;uint8_t *table2;uint32_t table_capacity;uint32_t table2_capacity;const char *string;int32_t arg[8];int32_t helper_result[8];int32_t rand_result[3];int32_t value_6dc7e0;int32_t value_57b2e6;int32_t value_6e8ed0;int32_t value_69c998;int32_t value_717610;int32_t value_645d02;int32_t value_66e508;int32_t value_715090;int32_t value_6b7420;int32_t value_6e8b04;int32_t value_57b2ee;int32_t value_715074;int32_t value_6be730;int32_t value_6be734;int32_t value_6803a8;int32_t value_6803ac;uint8_t byte_6adb1e;uint8_t byte_6e8ef0;} gpm2_wave350_in_t;

int32_t gpm2_network_player_slots_reset(const gpm2_network_player_slots_reset_in_t *in,
                                        gpm2_network_player_slots_reset_out_t *out);

int32_t gpm2_network_diagnostic_log(const gpm2_network_diagnostic_log_in_t *in,
                                    gpm2_network_diagnostic_log_out_t *out);

int32_t gpm2_network_directplay_send(uint32_t arg1, uint32_t arg2, uint32_t arg3,
                                     const uint8_t *payload, uint32_t arg5,
                                     const gpm2_network_directplay_send_in_t *in,
                                     gpm2_network_directplay_send_out_t *out);

int32_t gpm2_network_dialog_end(const gpm2_network_dialog_end_in_t *in,
                                gpm2_network_dialog_end_out_t *out);

int32_t gpm2_network_slot_global_free(int32_t slot,
                                      const gpm2_network_slot_global_free_in_t *in,
                                      gpm2_network_slot_global_free_out_t *out);

int32_t gpm2_network_window_position(uint32_t window, uint32_t parent,
                                     const gpm2_network_window_position_in_t *in,
                                     gpm2_network_window_position_out_t *out);

int32_t gpm2_network_self_message(const uint8_t *header, uint8_t *payload,
                                  const gpm2_network_self_message_in_t *in,
                                  gpm2_network_self_message_out_t *out);

int32_t gpm2_network_send(uint32_t type, uint32_t priority, int32_t target, uint32_t flags,
                          const gpm2_network_send_in_t *in, gpm2_network_send_out_t *out);

int32_t gpm2_network_state_flag_set(gpm2_network_state_flag_out_t *out);

int32_t gpm2_network_state_flag_clear(gpm2_network_state_flag_out_t *out);

int32_t gpm2_network_message_worker_close(const gpm2_network_message_worker_close_in_t *in,
                                          gpm2_network_message_worker_close_out_t *out);

int32_t gpm2_network_system_message_fa(const gpm2_network_system_message_in_t *in,
                                       gpm2_network_system_message_out_t *out);

int32_t gpm2_network_system_message_fb(const gpm2_network_system_message_in_t *in,
                                       gpm2_network_system_message_out_t *out);

int32_t gpm2_network_message_worker_callback(uint32_t arg1, uint32_t arg2,
                                             uint32_t arg3, uint32_t arg4,
                                             const gpm2_network_message_worker_callback_in_t *in,
                                             gpm2_network_message_worker_callback_out_t *out);

int32_t gpm2_network_game_state_reset(int32_t arg, const gpm2_network_game_state_reset_in_t *in,
                                      gpm2_network_game_state_reset_out_t *out);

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

int32_t gpm2_ui_itoa_decimal(int32_t value, gpm2_ui_small_wrappers_out_t *out);

int32_t gpm2_ui_main_window_show3(uint32_t window, gpm2_ui_small_wrappers_out_t *out);

int32_t gpm2_ui_helper407700_one(uint32_t a, uint32_t b, gpm2_ui_small_wrappers_out_t *out);

int32_t gpm2_ui_helper407700_zero(uint32_t a, uint32_t b, gpm2_ui_small_wrappers_out_t *out);

int32_t gpm2_ui_helper4077d0_zero(uint32_t a, uint32_t b, gpm2_ui_small_wrappers_out_t *out);

int32_t gpm2_ui_helper4077d0_one(uint32_t a, uint32_t b, gpm2_ui_small_wrappers_out_t *out);

int32_t gpm2_ui_helper40fae0_table(uint32_t arg, gpm2_lookup_wrapper_out_t *out);

int32_t gpm2_lookup_word_71615a(uint32_t index, const gpm2_lookup_wrapper_in_t *in, gpm2_lookup_wrapper_out_t *out);

int32_t gpm2_lookup_word_7161fa(uint32_t index, const gpm2_lookup_wrapper_in_t *in, gpm2_lookup_wrapper_out_t *out);

int32_t gpm2_ui_remapfli_update(int32_t arg, const gpm2_ui_remapfli_in_t *in, gpm2_ui_remapfli_out_t *out);

int32_t gpm2_ui_framebuffer_fill10(const gpm2_ui_framebuffer_fill_in_t *in, gpm2_ui_framebuffer_fill_out_t *out);

int32_t gpm2_ui_cheat_mode_text_update(const gpm2_ui_cheat_mode_text_in_t *in, gpm2_ui_cheat_mode_text_out_t *out);

int32_t gpm2_ui_conditional_mode_dispatch(const gpm2_ui_conditional_mode_dispatch_in_t *in, gpm2_ui_conditional_mode_dispatch_out_t *out);

int32_t gpm2_ui_photo_filename_format(const gpm2_ui_photo_filename_in_t *in, gpm2_ui_photo_filename_out_t *out);

int32_t gpm2_ui_mode0_refresh_chain(gpm2_ui_mode0_refresh_chain_out_t *out);

int32_t gpm2_word69f3e0_read(int32_t index1, int32_t index2, const gpm2_word_table_in_t *in, gpm2_word_table_out_t *out);

uint32_t gpm2_word69f3e0_write(int32_t index1, int32_t index2, uint32_t value, const gpm2_word_table_in_t *in, gpm2_word_table_out_t *out);

uint32_t gpm2_word71615a_write(int32_t index, uint32_t value, const gpm2_word_table_in_t *in, gpm2_word_table_out_t *out);

uint32_t gpm2_word7161fa_write(int32_t index, uint32_t value, const gpm2_word_table_in_t *in, gpm2_word_table_out_t *out);

int32_t gpm2_ui_callback411780(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out);

int32_t gpm2_ui_callback411980(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out);

int32_t gpm2_ui_callback4119b0(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out);

int32_t gpm2_ui_timer_cleanup4119f0(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out);

int32_t gpm2_ui_callback411b50(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out);

int32_t gpm2_ui_mtcstrip_load411cd0(gpm2_ui_wave336_out_t *out);

int32_t gpm2_ui_mtcstrip_draw411d00(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out);

int32_t gpm2_ui_text_prepare411d30(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out);

int32_t gpm2_ui_framebuffer_to_background4126e0(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out);

int32_t gpm2_ui_framebuffer_to_buffer412720(const gpm2_ui_wave336_in_t *in, gpm2_ui_wave336_out_t *out);

int32_t gpm2_ui_timer_pair_close450620(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out);

int32_t gpm2_conditional_shutdown_chain4aae50(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out);

int32_t gpm2_cfgmain_screen_draw444d80(gpm2_wave337_out_t *out);

int32_t gpm2_records_load_or_default4e5490(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out);

int32_t gpm2_state_reset_chain4c3dc0(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out);

int32_t gpm2_dispatch_mode32_reset465a70(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out);

int32_t gpm2_chasbutt_load4d0100(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out);

int32_t gpm2_record44_copy4cbc60(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out);

int32_t gpm2_allocation_free4a3d20(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out);

uint32_t gpm2_table_cell_address42aef0(const gpm2_wave337_in_t *in, gpm2_wave337_out_t *out);

int32_t gpm2_framebuffer_rows_copy407ee0(const gpm2_wave338_in_t *in, gpm2_wave338_out_t *out);

int32_t gpm2_ui_shutdown_chain530fa0(gpm2_wave338_out_t *out);

int32_t gpm2_ui_rect_draw4129e0(const gpm2_wave338_in_t *in, gpm2_wave338_out_t *out);

int32_t gpm2_ui_allocations_reset4a7780(const gpm2_wave338_in_t *in, gpm2_wave338_out_t *out);

int32_t gpm2_ui_mode_close44fa20(const gpm2_wave338_in_t *in, gpm2_wave338_out_t *out);

int32_t gpm2_timer_dispatch4505d0(const gpm2_wave338_in_t *in, gpm2_wave338_out_t *out);

int32_t gpm2_dumgame_setup52aa10(const gpm2_wave338_in_t *in, gpm2_wave338_out_t *out);

int32_t gpm2_record26_append522d30(const gpm2_wave338_in_t *in, gpm2_wave338_out_t *out);

int32_t gpm2_compare_offset4_4e2610(const gpm2_wave339_in_t *in);

int32_t gpm2_noop4e83e0(void);

int32_t gpm2_noop4d6ed0(void);

int32_t gpm2_equals_two49d370(int32_t value);

int32_t gpm2_noop47d490(void);

uint8_t gpm2_table69f977_read46eef0(const gpm2_wave339_in_t *in);

uint8_t gpm2_table69f978_read46ee70(const gpm2_wave339_in_t *in);

int32_t gpm2_table69f136_limit4c1760(const gpm2_wave339_in_t *in);

uint8_t gpm2_table69ef14_read42ae40(const gpm2_wave339_in_t *in);

int32_t gpm2_table6b47f4_threshold4e2710(const gpm2_wave339_in_t *in);

int32_t gpm2_table69f339_below5_417310(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out);

int32_t gpm2_table69eb35_equals4522f0(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out);

int32_t gpm2_table6b47f4_scaled46d020(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out);

uint8_t gpm2_car_table_read522490(const gpm2_wave340_in_t *in);

int32_t gpm2_framebuffer_from_background412760(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out);

int32_t gpm2_table_name_copy46ec70(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out);

int32_t gpm2_table69f978_clear46edc0(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out);

int32_t gpm2_table69f977_write46ef20(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out);

int32_t gpm2_copy_to5ca010_4cb710(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out);

int32_t gpm2_copy_to5c94e0_4cb730(const gpm2_wave340_in_t *in, gpm2_wave340_out_t *out);

int32_t gpm2_count_type1_4ab610(const gpm2_wave341_in_t *in);

int32_t gpm2_count_type2_4ab680(const gpm2_wave341_in_t *in);

int32_t gpm2_count_not_type2_4ab6f0(const gpm2_wave341_in_t *in);

int32_t gpm2_count_type0_4ab760(const gpm2_wave341_in_t *in);

int32_t gpm2_count6_type2_4617c0(const gpm2_wave341_in_t *in);

int32_t gpm2_count6_type0_461830(const gpm2_wave341_in_t *in);

int32_t gpm2_count_nonzero_stride_41a890(const gpm2_wave341_in_t *in);

int32_t gpm2_sum_matching_word_47bae0(const gpm2_wave341_in_t *in);

int32_t gpm2_sum_zero_flags_47df70(const gpm2_wave341_in_t *in);

int32_t gpm2_sum_active_entries_47e000(const gpm2_wave341_in_t *in);

int32_t gpm2_next_type1_4449a0(const gpm2_wave342_in_t *in, gpm2_wave342_out_t *out);

int32_t gpm2_stride62_value4a76f0(const gpm2_wave342_in_t *in);

int32_t gpm2_dead_type_scan4c3bb0(const gpm2_wave342_in_t *in, gpm2_wave342_out_t *out);

int32_t gpm2_conditional_increment4d1d60(const gpm2_wave342_in_t *in);

int32_t gpm2_base_plus_five4e2bd0(const gpm2_wave342_in_t *in);

int32_t gpm2_subtract26_offset407cc0(const gpm2_wave342_in_t *in);

int32_t gpm2_subtract19_461fe0(const gpm2_wave342_in_t *in);

int32_t gpm2_subtract26_47f2a0(const gpm2_wave342_in_t *in);

int32_t gpm2_car_words_reset489770(const gpm2_wave342_in_t *in);

int32_t gpm2_empty_nested_loops4d2020(void);

int32_t gpm2_records_default4e54c0(const gpm2_wave342_in_t *in, gpm2_wave342_out_t *out);

int32_t gpm2_clamped_mode_value4e2c10(const gpm2_wave342_in_t *in);

int32_t gpm2_membership_low4c3a00(int32_t value);

int32_t gpm2_membership_high4ce4c0(int32_t value);

int32_t gpm2_record240_append4e77e0(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_clear4_records536d70(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_expand_bytes4d1fa0(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_free_alt_allocation4a3cf0(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_timer_state_cleanup4a3e30(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_conditional_flag_set450010(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_state_reset450a70(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_car_words_copy487020(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_conditional_nine_or_six487130(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_nested_table_predicate42b2c0(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_pair_scan49d7a0(const gpm2_wave343_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_nested_scaled_value4568d0(const gpm2_wave344_in_t *in);

int32_t gpm2_table_quotient_sum474e70(const gpm2_wave344_in_t *in);

int32_t gpm2_table_scaled_offset4e26c0(const gpm2_wave344_in_t *in);

int32_t gpm2_table_scaled_threshold4e2c60(const gpm2_wave344_in_t *in);

int32_t gpm2_crc16_block53a1d0(const gpm2_wave344_in_t *in);

int32_t gpm2_crc32_block53da80(const gpm2_wave344_in_t *in);

int32_t gpm2_endian_bytes53b940(const gpm2_wave344_in_t *in);

int32_t gpm2_conditional_word_subtract45c000(const gpm2_wave344_in_t *in);

int32_t gpm2_randomized_low_bound427750(const gpm2_wave344_in_t *in);

int32_t gpm2_variable_subtract_sum476ab0(const gpm2_wave344_in_t *in);

int32_t gpm2_scan_table41d4d0(const gpm2_wave344_in_t *in);

int32_t gpm2_scan_dword_table44ff50(const gpm2_wave344_in_t *in);

int32_t gpm2_count_type_filter452350(const gpm2_wave344_in_t *in);

int32_t gpm2_table_ratios_reset4724d0(const gpm2_wave344_in_t *in);

int32_t gpm2_scan_type5_4cf360(const gpm2_wave344_in_t *in);

int32_t gpm2_forward_type2_4555a0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_load_mbex42cbf0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_forward_five44b000(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_load_hotbutts42bf40(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_load_mainbutt42cbc0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_invoke_active47a030(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_format_state4a63f0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_format_state4a6420(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_format_mode4a6370(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_format_mode4a63b0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_draw_team_cell45f640(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_hash_mixer53a220(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_chain_pair4428c0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_clear_and_refresh494860(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_mode29_draw4d2660(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_mode29_bytes4de820(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_mode29_values4d7af0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_load_radgfx477e70(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_paired_draw473050(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_name_copy44f4a0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_qualdlog_draw494050(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_copy_framebuffer_pixel49d810(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_button_kind9_44e980(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_button_payload44e7c0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_button_kind11_44e780(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_button_kind10_44e9c0(const gpm2_wave345_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_conditional_refresh444db0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_mode13_chain47e7d0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_shutdown_chain4a8f00(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_timed_draw465570(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_restore_video44ea90(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_dialog_setup44e0e0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_load_helmet414540(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_triple_draw443340(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_conditional_mode11_4cf1b0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_set_editor_index43be10(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_conditional_sound_restore494090(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_zero_input_write44c7c0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_write_four_and_refresh4d65c0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_loop_five_slots41b640(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_loop_three_rows46eeb0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_conditional_menu_close44ac00(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_two_line_measure4e4810(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_conditional_restore4a2050(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_editor_index_chain43d670(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_conditional_rect44f4e0(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_selected_scroll517140(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_mark_six_one46ed50(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_mark_six_zero46ee00(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_default_driver42a010(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_time_serial53d950(const gpm2_wave346_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_date_serial53d610(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_path_basename53c460(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_table_entry_address408860(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_collect_active41a8f0(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_random_lock464470(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_available_bits4c9870(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_race_words_reset52bc30(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_lookup_rect409ba0(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_distance_defaults430c60(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_editor_mode_costs43d790(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_car_status_boolean4aba40(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_weighted_staff_score4c1580(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_table_predicate429720(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_all_zero_scan464eb0(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_cost_threshold49d1f0(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_range_class4d1da0(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_bit8_toggle40e580(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_finance_cost4cff40(const gpm2_wave347_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_race_mode_select467da0(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_mainmenu_reset449e00(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_track_edit_select4d6120(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_mode99_slot_loop43fe10(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_track_redraw_loop4d62f0(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_track_timer_cleanup4d6600(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_conditional_car_loop48a030(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_matching_buttons44ffb0(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_three_zero_scan464e40(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_nested_pair_loop430b50(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_mtcstrip_mode10_429f90(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_track_dialog_setup4d6290(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_pit_resources4618a0(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_button_row_loop42a450(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_sponsor_branch47b000(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_sponsor_branch47c640(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_sound_branch428180(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_sound_menu_branch4289f0(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_callback_branch46ec20(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_icon_draw46af70(const gpm2_wave348_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_button_enable44fe90(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_track_length_write4d15d0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_sync_marks46ef50(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_sum_fixed_cost4d0030(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_sum_indexed_cost4cffd0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_random_grid_init4e5700(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_pit_button_select4d8130(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_table_or_minus42ae80(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_password_flash4d3950(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_table_dword42b270(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_password_flash_alt4d39c0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_race_mode_branch4ec130(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_race_menu_select4707e0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_track_mode_init4d2150(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_race_display_mode480000(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_position_swap470770(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_menu_value_refresh4193c0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_race_exit_branch424d10(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_owner_buttons416e20(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_multiplayer_prompt4793d0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_personnel_resources413200(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_mtcstrip_loop444ce0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_first_active_screen4f5050(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_team_name_index535fb0(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_front_screen_refresh40ad20(const gpm2_wave350_in_t *in, gpm2_wave343_out_t *out);

int32_t gpm2_helper42a090_counter_increment(const gpm2_lookup_wrapper_in_t *in, gpm2_lookup_wrapper_out_t *out);

int32_t gpm2_helper443f50_one(gpm2_lookup_wrapper_out_t *out);

int32_t gpm2_helper443f50_zero(gpm2_lookup_wrapper_out_t *out);

int32_t gpm2_ui_main_window_show6(uint32_t window, gpm2_more_small_wrappers_out_t *out);

int32_t gpm2_local_constant5(gpm2_more_small_wrappers_out_t *out);

int32_t gpm2_large_stack_noop(gpm2_more_small_wrappers_out_t *out);

int32_t gpm2_helper44eaf0_forward(uint32_t arg, gpm2_more_small_wrappers_out_t *out);

int32_t gpm2_helper4508f0_type21_enable(gpm2_more_small_wrappers_out_t *out);

int32_t gpm2_helper4508f0_type21_disable(gpm2_more_small_wrappers_out_t *out);

int32_t gpm2_helper4508f0_zero_or_flag(gpm2_more_small_wrappers_out_t *out);

int32_t gpm2_helper406e20_zero(gpm2_more_small_wrappers_out_t *out);

int32_t gpm2_word645d02_clear_helper40b0a0(gpm2_stateful_small_wrappers_out_t *out);

int32_t gpm2_byte6909da_set_helper462e80(uint8_t value, gpm2_stateful_small_wrappers_out_t *out);

int32_t gpm2_helper40b0a0_forward_475710(gpm2_stateful_small_wrappers_out_t *out);

int32_t gpm2_cleanup475730_476b50(gpm2_stateful_small_wrappers_out_t *out);

int32_t gpm2_helper481270_one(gpm2_stateful_small_wrappers_out_t *out);

int32_t gpm2_helper4875c0_if_flag(const gpm2_stateful_small_wrappers_in_t *in,
                                  gpm2_stateful_small_wrappers_out_t *out);

int32_t gpm2_state69c994_one_helper4a3e80(gpm2_stateful_small_wrappers_out_t *out);

int32_t gpm2_network_close_helper4a3e30(gpm2_stateful_small_wrappers_out_t *out);

int32_t gpm2_chdir_game_data(gpm2_media_wrapper_out_t *out);

int32_t gpm2_sound_play_flags3(uint32_t sound, gpm2_media_wrapper_out_t *out);

int32_t gpm2_sound_stop_flags3(gpm2_media_wrapper_out_t *out);

int32_t gpm2_waveout_close(const gpm2_media_wrapper_in_t *in, gpm2_media_wrapper_out_t *out);

int32_t gpm2_dword4_difference(const uint8_t *a, const uint8_t *b, gpm2_media_wrapper_out_t *out);

int32_t gpm2_helper40b0a0_forward_4d7160(gpm2_media_wrapper_out_t *out);

int32_t gpm2_network_dialog_misc_proc(const gpm2_network_mode_misc_in_t *in,
                                      gpm2_network_mode_misc_out_t *out);

int32_t gpm2_network_mode_byte_update(const gpm2_network_mode_misc_in_t *in,
                                      gpm2_network_mode_misc_out_t *out);

int32_t gpm2_network_mode12_enter(const gpm2_network_mode_misc_in_t *in,
                                  gpm2_network_mode_misc_out_t *out);

int32_t gpm2_network_mode_two_calls(const gpm2_network_mode_misc_in_t *in,
                                    gpm2_network_mode_misc_out_t *out);

int32_t gpm2_network_mode_state_calculate(const gpm2_network_mode_misc_in_t *in,
                                          gpm2_network_mode_misc_out_t *out);

int32_t gpm2_network_mode_counter_step(const gpm2_network_mode_misc_in_t *in,
                                       gpm2_network_mode_misc_out_t *out);

int32_t gpm2_network_mode_register_callback(const gpm2_network_mode_misc_in_t *in,
                                            gpm2_network_mode_misc_out_t *out);

int32_t gpm2_network_mode_candidate_scan(const gpm2_network_mode_rotation_in_t *in,
                                         gpm2_network_mode_rotation_out_t *out);

int32_t gpm2_network_mode_rotation_scan(const gpm2_network_mode_rotation_in_t *in,
                                        gpm2_network_mode_rotation_out_t *out);

int32_t gpm2_network_mode_periodic_tick(const gpm2_network_mode_orchestrator_in_t *in,
                                        gpm2_network_mode_orchestrator_out_t *out);

int32_t gpm2_network_mode_recalculate_all(const gpm2_network_mode_orchestrator_in_t *in,
                                          gpm2_network_mode_orchestrator_out_t *out);

int32_t gpm2_network_mode_screen_enter(const gpm2_network_mode_orchestrator_in_t *in,
                                       gpm2_network_mode_orchestrator_out_t *out);

int32_t gpm2_network_mode_animation_tick(const gpm2_network_mode_anim_in_t *in,
                                         gpm2_network_mode_anim_out_t *out);

int32_t gpm2_network_mode_random_development_tick(const gpm2_network_mode_anim_in_t *in,
                                                  gpm2_network_mode_anim_out_t *out);

int32_t gpm2_race_command_filter_forward(const gpm2_race_small_helpers_in_t *in,
                                         gpm2_race_small_helpers_out_t *out);

int32_t gpm2_race_dword_compare(const gpm2_race_small_helpers_in_t *in,
                                gpm2_race_small_helpers_out_t *out);

int32_t gpm2_race_cleanup_chain_extra(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out);

int32_t gpm2_race_cleanup_chain_a(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out);

int32_t gpm2_race_cleanup_chain_b(const gpm2_race_small_helpers_in_t *in,gpm2_race_small_helpers_out_t *out);

int32_t gpm2_race_odd_lane_call(const gpm2_race_small_helpers_in_t *in,
                                gpm2_race_small_helpers_out_t *out);

int32_t gpm2_race_record64_find(const gpm2_race_small_helpers_in_t *in,
                                gpm2_race_small_helpers_out_t *out);

int32_t gpm2_race_forward_then_helper(const gpm2_race_small_helpers_in_t *in,
                                      gpm2_race_small_helpers_out_t *out);

int32_t gpm2_race_timeout_state_check(const gpm2_race_small_helpers_in_t *in,
                                      gpm2_race_small_helpers_out_t *out);

int32_t gpm2_race_random_table_write(const gpm2_race_small_helpers_in_t *in,
                                     gpm2_race_small_helpers_out_t *out);

int32_t gpm2_race_grid_rows_draw(const gpm2_race_screen_helpers_in_t *in,
                                 gpm2_race_screen_helpers_out_t *out);

int32_t gpm2_race_special_status_draw(const gpm2_race_screen_helpers_in_t *in,
                                      gpm2_race_screen_helpers_out_t *out);

int32_t gpm2_race_string_records_shift(const gpm2_race_screen_helpers_in_t *in,
                                       gpm2_race_screen_helpers_out_t *out);

int32_t gpm2_race_indexed_status_update(const gpm2_race_screen_helpers_in_t *in,
                                        gpm2_race_screen_helpers_out_t *out);

int32_t gpm2_race_slot_values_assign(const gpm2_race_control_helpers_in_t *in,
                                     gpm2_race_control_helpers_out_t *out);

int32_t gpm2_race_control_state_set(const gpm2_race_control_helpers_in_t *in,
                                    gpm2_race_control_helpers_out_t *out);

int32_t gpm2_race_numeric_status_draw(const gpm2_race_control_helpers_in_t *in,
                                      gpm2_race_control_helpers_out_t *out);

int32_t gpm2_race_control_id_lookup(const gpm2_race_control_helpers_in_t *in,
                                    gpm2_race_control_helpers_out_t *out);

int32_t gpm2_race_screen_open_a(const gpm2_race_screen_orchestration_in_t *in,
                                gpm2_race_screen_orchestration_out_t *out);

int32_t gpm2_race_screen_open_b(const gpm2_race_screen_orchestration_in_t *in,
                                gpm2_race_screen_orchestration_out_t *out);

int32_t gpm2_race_object_status_draw(const gpm2_race_screen_orchestration_in_t *in,
                                     gpm2_race_screen_orchestration_out_t *out);

int32_t gpm2_race_control_transition(const gpm2_race_screen_orchestration_in_t *in,
                                     gpm2_race_screen_orchestration_out_t *out);

int32_t gpm2_race_control_dispatch(const gpm2_race_screen_orchestration_in_t *in,
                                   gpm2_race_screen_orchestration_out_t *out);

int32_t gpm2_race_tables_reset(const gpm2_race_table_helpers_in_t *in,
                               gpm2_race_table_helpers_out_t *out);

int32_t gpm2_race_table_value_previous(const gpm2_race_table_helpers_in_t *in,
                                       gpm2_race_table_helpers_out_t *out);

int32_t gpm2_race_table_value_next(const gpm2_race_table_helpers_in_t *in,
                                   gpm2_race_table_helpers_out_t *out);

int32_t gpm2_race_screen_open_c(const gpm2_race_table_helpers_in_t *in,
                                gpm2_race_table_helpers_out_t *out);

int32_t gpm2_race_auxiliary_reset(const gpm2_race_small_state_in_t *in,
                                  gpm2_race_small_state_out_t *out);

int32_t gpm2_race_shutdown_chain(const gpm2_race_small_state_in_t *in,
                                 gpm2_race_small_state_out_t *out);

int32_t gpm2_race_data_tables_load(const gpm2_race_small_state_in_t *in,
                                   gpm2_race_small_state_out_t *out);

int32_t gpm2_race_data_block_load(const gpm2_race_small_state_in_t *in,
                                  gpm2_race_small_state_out_t *out);

int32_t gpm2_race_ui_element_create(const gpm2_race_small_state_in_t *in,
                                    gpm2_race_small_state_out_t *out);

int32_t gpm2_race_helper40bd30_55(const gpm2_race_small_state_in_t *in,
                                  gpm2_race_small_state_out_t *out);

int32_t gpm2_race_tick_gate(const gpm2_race_small_state_in_t *in,
                            gpm2_race_small_state_out_t *out);

int32_t gpm2_race_low_control_slot_scan(const gpm2_race_small_state_in_t *in,
                                        gpm2_race_small_state_out_t *out);

int32_t gpm2_race_state_initialize51df(const gpm2_race_small_state_in_t *in,
                                   gpm2_race_small_state_out_t *out);

int32_t gpm2_race_control_bytes_reset(const gpm2_race_small_state_in_t *in,
                                      gpm2_race_small_state_out_t *out);

int32_t gpm2_race_mode_cleanup_gate(const gpm2_race_utility_in_t *in,
                                    gpm2_race_utility_out_t *out);

int32_t gpm2_race_text_position_after_space(const gpm2_race_utility_in_t *in,
                                            gpm2_race_utility_out_t *out);

int32_t gpm2_race_dword66e50c_clear(const gpm2_race_utility_in_t *in,
                                    gpm2_race_utility_out_t *out);

int32_t gpm2_race_mode_helper_gate(const gpm2_race_utility_in_t *in,
                                   gpm2_race_utility_out_t *out);

int32_t gpm2_race_record_word30c_reset(const gpm2_race_utility_in_t *in,
                                       gpm2_race_utility_out_t *out);

int32_t gpm2_race_window_show_one(const gpm2_race_utility_in_t *in,
                                  gpm2_race_utility_out_t *out);

int32_t gpm2_race_zero_helper524cf0(const gpm2_race_utility_in_t *in,
                                    gpm2_race_utility_out_t *out);

int32_t gpm2_race_one_helper524f00(const gpm2_race_utility_in_t *in,
                                   gpm2_race_utility_out_t *out);

int32_t gpm2_race_wrapped_helper5250f0(const gpm2_race_utility_in_t *in,
                                       gpm2_race_utility_out_t *out);

int32_t gpm2_race_state10_enter(const gpm2_race_utility_in_t *in,
                                gpm2_race_utility_out_t *out);

int32_t gpm2_race_session_close_gate(const gpm2_race_utility_in_t *in,
                                     gpm2_race_utility_out_t *out);

int32_t gpm2_race_session_open_gate(const gpm2_race_utility_in_t *in,
                                    gpm2_race_utility_out_t *out);

int32_t gpm2_race_dword66d3a8_clear(const gpm2_race_forwarding_in_t *in,
                                    gpm2_race_forwarding_out_t *out);

int32_t gpm2_race_doubled_byte_plus51(const gpm2_race_forwarding_in_t *in,
                                      gpm2_race_forwarding_out_t *out);

int32_t gpm2_race_mode_tick_forward(const gpm2_race_forwarding_in_t *in,
                                    gpm2_race_forwarding_out_t *out);

int32_t gpm2_race_signed_div300_plus150(const gpm2_race_forwarding_in_t *in,
                                        gpm2_race_forwarding_out_t *out);

int32_t gpm2_race_network_setup_chain(const gpm2_race_forwarding_in_t *in,
                                      gpm2_race_forwarding_out_t *out);

int32_t gpm2_race_record_type30_send(const gpm2_race_forwarding_in_t *in,
                                     gpm2_race_forwarding_out_t *out);

int32_t gpm2_race_draw_and_forward(const gpm2_race_forwarding_in_t *in,
                                   gpm2_race_forwarding_out_t *out);

int32_t gpm2_race_forward6_zero(const gpm2_race_forwarding_in_t *in,
                                gpm2_race_forwarding_out_t *out);

int32_t gpm2_race_timer_start(const gpm2_race_forwarding_in_t *in,
                              gpm2_race_forwarding_out_t *out);

int32_t gpm2_race_timer_stop(const gpm2_race_forwarding_in_t *in,
                             gpm2_race_forwarding_out_t *out);

int32_t gpm2_race_timer_callback(const gpm2_race_forwarding_in_t *in,
                                 gpm2_race_forwarding_out_t *out);

int32_t gpm2_race_network_type29_send(const gpm2_race_forwarding_in_t *in,
                                      gpm2_race_forwarding_out_t *out);

int32_t gpm2_network_type29_arg_send(const gpm2_media_utility_in_t *in,
                                     gpm2_media_utility_out_t *out);

int32_t gpm2_network_type29_nine_send(const gpm2_media_utility_in_t *in,
                                      gpm2_media_utility_out_t *out);

int32_t gpm2_media_stream_close(const gpm2_media_utility_in_t *in,
                                gpm2_media_utility_out_t *out);

int32_t gpm2_media_stream_callback_install(const gpm2_media_utility_in_t *in,
                                           gpm2_media_utility_out_t *out);

int32_t gpm2_media_allocate_cell(const gpm2_media_utility_in_t *in,
                                 gpm2_media_utility_out_t *out);

int32_t gpm2_media_free_cell(const gpm2_media_utility_in_t *in,
                             gpm2_media_utility_out_t *out);

int32_t gpm2_media_stream_write_gate(const gpm2_media_utility_in_t *in,
                                     gpm2_media_utility_out_t *out);

int32_t gpm2_media_stream_event_callback(const gpm2_media_utility_in_t *in,
                                         gpm2_media_utility_out_t *out);

int32_t gpm2_media_timer_cleanup(const gpm2_media_utility_in_t *in,
                                 gpm2_media_utility_out_t *out);

int32_t gpm2_stream_write_forward(const gpm2_stream_scan_in_t *in,
                                  gpm2_stream_scan_out_t *out);

int32_t gpm2_stream_free_slot_scan(const gpm2_stream_scan_in_t *in,
                                   gpm2_stream_scan_out_t *out);

int32_t gpm2_stream_value_slot_scan(const gpm2_stream_scan_in_t *in,
                                    gpm2_stream_scan_out_t *out);

int32_t gpm2_stream_name_slot_scan(const gpm2_stream_scan_in_t *in,
                                   gpm2_stream_scan_out_t *out);

int32_t gpm2_stream_value_slot_forward(const gpm2_stream_scan_in_t *in,
                                       gpm2_stream_scan_out_t *out);

int32_t gpm2_stream_flag_callback(const gpm2_stream_scan_in_t *in,
                                  gpm2_stream_scan_out_t *out);

int32_t gpm2_dplay_method10(const gpm2_directplay_wrapper_in_t *in,
                            gpm2_directplay_wrapper_out_t *out);

int32_t gpm2_dplay_method24(const gpm2_directplay_wrapper_in_t *in,
                            gpm2_directplay_wrapper_out_t *out);

int32_t gpm2_dplay_method30(const gpm2_directplay_wrapper_in_t *in,
                            gpm2_directplay_wrapper_out_t *out);

int32_t gpm2_dplay_method50(const gpm2_directplay_wrapper_in_t *in,
                            gpm2_directplay_wrapper_out_t *out);

int32_t gpm2_dplay_caps_field8(const gpm2_directplay_wrapper_in_t *in,
                               gpm2_directplay_wrapper_out_t *out);

int32_t gpm2_dplay_available(const gpm2_directplay_wrapper_in_t *in,
                             gpm2_directplay_wrapper_out_t *out);

int32_t gpm2_dplay_method64(const gpm2_directplay_wrapper_in_t *in,
                            gpm2_directplay_wrapper_out_t *out);

int32_t gpm2_dplay_method74(const gpm2_directplay_wrapper_in_t *in,
                            gpm2_directplay_wrapper_out_t *out);

int32_t gpm2_dplay_close_and_probe(const gpm2_directplay_wrapper_in_t *in,
                                   gpm2_directplay_wrapper_out_t *out);

int32_t gpm2_dplay_timer_reset(const gpm2_directplay_wrapper_in_t *in,
                               gpm2_directplay_wrapper_out_t *out);

int32_t gpm2_network_idle_loop(const gpm2_network_small2_in_t *in,
                               gpm2_network_small2_out_t *out);

int32_t gpm2_network_timer_object_close(const gpm2_network_small2_in_t *in,
                                        gpm2_network_small2_out_t *out);

int32_t gpm2_network_callback_install(const gpm2_network_small2_in_t *in,
                                      gpm2_network_small2_out_t *out);

int32_t gpm2_network_player_count_read(const gpm2_network_small2_in_t *in,
                                       gpm2_network_small2_out_t *out);

uint32_t gpm2_import_thunk_target(uint32_t va);

int32_t gpm2_import_thunk_count(void);

int32_t gpm2_runtime_heap_constants(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out);

int32_t gpm2_runtime_naked_ret(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out);

int32_t gpm2_runtime_ecx_store(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out);

int32_t gpm2_runtime_jump53daf0(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out);

int32_t gpm2_runtime_method68_mask(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out);

int32_t gpm2_runtime_alloc_forward(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out);

int32_t gpm2_runtime_free_forward(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out);

int32_t gpm2_runtime_method50_normalize(const gpm2_runtime_small_in_t *in,gpm2_runtime_small_out_t *out);

uint32_t gpm2_runtime_crc32c_step(uint32_t ecx,uint32_t edx,const uint32_t *table);

uint32_t gpm2_runtime_forward53da50(uint32_t edx,uint32_t arg,uint32_t *out0,uint32_t *out1);

int32_t gpm2_empty_jump40f750(void);

int32_t gpm2_empty_jump428040(void);

int32_t gpm2_empty_helper_wave245(void);

int32_t gpm2_zero_return447e90(void);

int32_t gpm2_helper40bd30_arg(int32_t x);

int32_t gpm2_zero_helper406e20(void);

int32_t gpm2_word5b7960_read(int16_t x);

int32_t gpm2_forward4f51e0(int32_t x);

int32_t gpm2_flag717608_set(void);

int32_t gpm2_zero537ac0(void);

int32_t gpm2_ui_data_dir_commit(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out);

int32_t gpm2_ui_constant_one4015f0(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out);

int32_t gpm2_ui_message_box_format(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out);

int32_t gpm2_ui_path_load_join(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out);

int32_t gpm2_ui_render_signed_number(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out);

int32_t gpm2_ui_render_unsigned_number(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out);

int32_t gpm2_ui_render_vertical_text(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out);

int32_t gpm2_ui_fill_47b80(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out);

int32_t gpm2_ui_mode11_scoped_call(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out);

int32_t gpm2_ui_forward_and_store(const gpm2_ui_small_in_t *in,gpm2_ui_small_out_t *out);

int32_t gpm2_ui_copy_slot_and_update(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out);

int32_t gpm2_ui_render_offset_text(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out);

int32_t gpm2_ui_update_finish(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out);

int32_t gpm2_ui_forward_type9(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out);

int32_t gpm2_ui_forward_type10(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out);

int32_t gpm2_ui_draw_frame407470(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out);

int32_t gpm2_ui_key_match(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out);

int32_t gpm2_ui_counter50_tick(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out);

int32_t gpm2_ui_message_and_store(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out);

int32_t gpm2_ui_timer_close_mode(const gpm2_ui_control_in_t *in,gpm2_ui_control_out_t *out);

int32_t gpm2_ui_timer_install(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out);

int32_t gpm2_ui_timer_install_fixed(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out);

int32_t gpm2_ui_timer_update(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out,int32_t index);

int32_t gpm2_ui_timer_stop80(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out);

int32_t gpm2_ui_timer_refresh(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out);

int32_t gpm2_ui_timer_close0(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out);

int32_t gpm2_ui_timer_close1(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out);

int32_t gpm2_ui_table_helper407c70(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out);

int32_t gpm2_ui_close_handles14(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out);

int32_t gpm2_ui_region_forward408280(const gpm2_ui_timer_in_t *in,gpm2_ui_timer_out_t *out);

int32_t gpm2_ui_store3_and_mode_helper(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out);

int32_t gpm2_ui_system_parameters40a750(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out);

int32_t gpm2_ui_region_store40ada0(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out);

int32_t gpm2_ui_region_redraw40adf0(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out);

int32_t gpm2_ui_helper1_40b2f0(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out);

int32_t gpm2_ui_pending_clear40bd00(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out);

int32_t gpm2_ui_display_refresh40d630(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out);

int32_t gpm2_ui_current_text40d760(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out);

int32_t gpm2_ui_reset_records40d7b0(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out);

int32_t gpm2_ui_mode11_loop40ee70(const gpm2_ui_misc_in_t *in,gpm2_ui_misc_out_t *out);

#endif
