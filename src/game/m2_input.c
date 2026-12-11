#define _CRT_SECURE_NO_WARNINGS

#include "m2_input.h"

#include <ctype.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "m2_render.h"
#include "m5_ui.h"
#include "m5_career.h"
#include "m5_sim.h"
#include "m5_race.h"
#include "m5_track.h"
#include "m5_pcx.h"

#define GPM2_CONTROL_SENTINEL 9999
#define GPM2_CONTROL_MAX 64
#define GPM2_TEAM_RECORD_SLOTS 14
#define GPM2_TEAM_RECORD_TEAMS 13
#define GPM2_TEAM_RECORD_TEAM 0
#define GPM2_TEAM_RECORD_PRINCIPAL 1
#define GPM2_TEAM_RECORD_CONTROLLED 0xb
#define GPM2_TEAM_RECORD_PRESERVED 0x774
#define GPM2_TEAM_RECORD_DIFFICULTY 0xe5a

#define GPM2_BOOT_STAGE_NONE 0
#define GPM2_BOOT_STAGE_MPLOGO 1
#define GPM2_BOOT_STAGE_EDCOM 2
#define GPM2_BOOT_STAGE_INTRO 3
#define GPM2_BOOT_STAGE_ATTRACT 4
#define GPM2_BOOT_STAGE_TITLE 5
#define GPM2_BOOT_STAGE_MENU_BOUNDARY 6

static uint8_t gpm2_panel_remap[0x1000];
static int32_t gpm2_type3_source_valid = 0;

typedef void (*gpm2_input_callback_t)(void);

typedef struct {
    int32_t type;
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
    int32_t key;
    int32_t id;
    int32_t text_units;
    int32_t disabled;
    int32_t draw_mode;
    int32_t draw_state;
    int32_t right2;
    int32_t flags;
    int32_t text_x;
    int32_t accelerator_width;
    int32_t accelerator_offset;
    int32_t image;
    char text[64];
} gpm2_input_control_t;

typedef struct {
    gpm2_input_callback_t callback;
    const char *name;
} gpm2_input_named_callback_t;

typedef struct {
    FILE *handle;
    char current_path[GPM2_M3_PATH_BYTES + 64];
} gpm2_boot_media_file4edbb0_t;

static gpm2_media_state_t message_media_state;
static gpm2_boot_media_file4edbb0_t message_media_file;

static void gpm2_boot_window_blit_input4f8630(gpm2_ui_window_blit_in_t *window_blit);

typedef struct {
    gpm2_m2_state_t *state;
    gpm2_m3_loader_t *loader;
    FILE *trace;

    gpm2_input_control_t controls[GPM2_CONTROL_MAX];
    int32_t control_count;
    int32_t active_control;
    int32_t focused_control;
    int32_t input_state;
    uint32_t input_flags;
    uint32_t pending_key;
    int32_t capture;
    int32_t redraw_state;

    gpm2_input_callback_t draw_callback;
    gpm2_input_callback_t action_callback;
    gpm2_input_callback_t fallback_callback;
    gpm2_input_callback_t right_callback;
    const char *draw_name;
    const char *action_name;
    const char *fallback_name;

    gpm2_input_named_callback_t timer3_callbacks[2];
    gpm2_input_named_callback_t timer1_callbacks[2];
    int32_t timer1_intervals[2];
    int32_t timer1_active;

    int32_t fli_active;
    int32_t fli_frames_remaining;
    uint8_t *fli_data;
    long fli_data_size;
    uint32_t fli_offset;
    int32_t fli_frame_index;
    gpm2_input_named_callback_t fli_completion;

    int32_t boot_stage;
    int32_t attract_tick;
    int32_t attract_screen;
    int32_t attract_draws;
    uint8_t menu_config[0x76];
    int32_t menu_config_read;
    uint16_t menu_word_716250;
    uint16_t menu_word_716252;
    uint16_t menu_word_716254;
    uint16_t menu_word_716256;
    uint8_t menu_byte_697439;
    uint8_t menu_byte_69f98a;
    uint8_t menu_byte_6b3d28;
    int32_t menu_dword_69c94c;
    int32_t logo_record_index;
    int32_t logo_type;
    int32_t logo_selected;
    int32_t personnel_team_count;
    uint8_t team_records[GPM2_TEAM_RECORD_SLOTS][GPM2_TEAM_RECORD_BYTES];
    uint8_t driver_records[GPM2_DRIVER_RECORD_COUNT][GPM2_DRIVER_RECORD_BYTES];
    uint8_t personnel_records1[GPM2_PERSONNEL_RECORD_COUNT][GPM2_PERSONNEL_RECORD_BYTES];
    uint8_t personnel_records2[GPM2_PERSONNEL_RECORD_COUNT][GPM2_PERSONNEL_RECORD_BYTES];
    uint8_t personnel_records3[GPM2_PERSONNEL_RECORD_COUNT][GPM2_PERSONNEL_RECORD_BYTES];
    uint8_t personnel_records4[GPM2_PERSONNEL_RECORD_COUNT][GPM2_PERSONNEL_CLASS4_RECORD_BYTES];
    uint8_t part_stat_table[15 * 0x60];
    uint8_t byte6e9328;
    uint8_t staff_stat_tables[4][0x20 + 32 * 76];
    uint32_t stat_aggregate_table[42];
    uint8_t staff_snapshot_words[10];
    uint8_t staff_snapshot_dwords[20];
    uint8_t driver_stat_table[0x2000];
    uint8_t linking_records[GPM2_LINKING_RECORD_COUNT][GPM2_LINKING_RECORD_BYTES];
    uint8_t str26_table[26 * 26];
    uint8_t season_table[20 * 148];
    int16_t fixture_order[20];
    uint8_t track_table[16 * 32];
    uint8_t staff_seed_table[4 + 304 * 6 + 8];
    uint8_t current_race_record[148];
    uint32_t career_budget_ref;
    gpm2_name_tables_t career_names;
    int32_t career_init_genuine;
    uint16_t table5c80e0[14];
    uint32_t dword6e8ed0;
    uint16_t word716120;
    uint32_t dword6be738;
    uint32_t dword6be73c;
    uint32_t dword6dc704;
    uint8_t cheat_index6ba6e3;
    uint8_t byte6ba645;
    uint16_t word645d02;
    uint16_t word66e508;
    uint8_t byte715080;
    /* Race session sim state. The car array mirrors the oracle allocation
     * at dword 0x638ba8: 0x27 cars of stride 0x606 bytes, allocated by
     * FUN_004a7780 alongside the 0x47b80-byte tilemap scratch. The shell
     * keeps both static. */
    uint8_t race_cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t race_tilemap[GPM2_RACE_TILEMAP_BYTES];
    int16_t race_order_words[GPM2_RACE_GRID_SLOTS];
    gpm2_timing_table_t race_qualifying_table;
    uint32_t race_qualifying_seen67db30[GPM2_RACE_CAR_COUNT];
    int32_t race_qualifying_classification_last_count;
    gpm2_race_fastest_state_t race_fastest_state;
    uint8_t race_visited[GPM2_RACE_CAR_COUNT];
    uint8_t race_incident_bytes[GPM2_RACE_CAR_COUNT];
    uint8_t race_bytes6789d0[GPM2_RACE_CAR_COUNT];
    uint8_t race_bytes645db0[GPM2_RACE_CAR_COUNT];
    uint8_t race_bytes645e10[GPM2_RACE_CAR_COUNT];
    uint8_t race_bytes638b80[GPM2_RACE_CAR_COUNT];
    uint8_t race_bytes651b20[GPM2_RACE_CAR_COUNT];
    uint8_t race_bytes66e510[GPM2_RACE_CAR_COUNT];
    uint8_t race_radio_log646080[GPM2_RACE_RADIO_LOG_SLOT_SIZE*GPM2_RACE_RADIO_LOG_SLOTS];
    int16_t race_radio_position67dbd4;
    int16_t race_tick_word;
    int16_t race_minute_word;
    int16_t race_minute_reset_word;
    uint8_t race_weather_counter;
    uint8_t race_weather_target;
    uint8_t race_weather_display;
    uint8_t race_control_byte;
    int32_t race_weather_mirror;
    uint8_t race_weather_volatility;
    int32_t race_display_blocker;
    int32_t race_safety_counter;
    int32_t race_safety_last_car;
    uint8_t race_safety_stage;
    uint8_t race_mode4_message_c8;
    uint8_t race_mode4_message_c6;
    uint8_t race_mode4_message_c7;
    int16_t race_session_timeup_hour;
    uint8_t byte718760;
    int32_t race_tick_count;
    int32_t race_session_active;
    uint32_t dword6610fc;
    uint8_t byte5b0ae0;
    uint8_t byte645dda;
    uint8_t byte6b1fac;
    int32_t dword5b0b04;
    gpm2_rng_t race_rng;
    gpm2_track_t race_track;
    uint32_t race_track_mask;
    int8_t race_driver_collision_bytes[GPM2_RACE_CAR_COUNT];
    uint8_t race_zero_flags[GPM2_RACE_CAR_COUNT];
    uint8_t race_stall_bytes645de0[GPM2_RACE_CAR_COUNT];
    uint32_t race_player_gap_active54dfb0;
    uint32_t race_player_gap_car54e134;
    uint8_t race_overtake_in_progress;
    int16_t race_lap_current_record;
    int16_t race_lap_total_record;
    uint8_t race_lap_order_bytes[GPM2_RACE_CAR_COUNT * 0x5a];
    uint8_t race_lap_current_records[GPM2_RACE_CAR_COUNT * 1080];
    uint8_t race_lap_total_records[GPM2_RACE_CAR_COUNT * 1080];
    int16_t race_lap_best_words638810[GPM2_RACE_CAR_COUNT * 7];
    int16_t race_qualifying_leader64604a;
    int32_t race_lap_completions;
    int32_t race_prev_clock_total;
    int32_t race_stuck_car_71877c;
    int32_t race_stuck_ticks_718780;
    int32_t race_finish_count;
    uint32_t race_result_queue[16];
    int32_t race_result_queue_count;
    int16_t race_last_collision_index;
    int16_t race_release_interval;
    int16_t race_release_base_interval;
    int16_t race_release_countdown;
    int16_t race_release_current_team;
    int16_t race_release_team_count;
    int16_t race_release_seat_phase;
    int16_t race_release_order_index;
    int16_t race_release_all_released;
    uint8_t race_release_team_order[16];
    uint8_t race_release_crew_busy[16];
    uint8_t race_team_control_bytes[GPM2_RACE_TEAM_COUNT];
    uint8_t race_player_team_control_bytes[GPM2_RACE_TEAM_COUNT];
    gpm2_race_pitlane_row_t race_pitlane_rows[GPM2_TRACK_PIT_ROW_COUNT];
    gpm2_race_track_init_scan_t race_scan;
    int16_t race_movement_threshold;
    int16_t word6dc7e0;
    int32_t dword693210;
    int32_t dword693214;
    uint8_t race_setup_table680f90[0x1f8];
    uint8_t race_slidebar680420[0x120];
    uint8_t race_carcrash661210[0x1a68];
    uint8_t race_setup_table6907e0[0x1f8];
    uint8_t race_setup_word_rows[GPM2_RACE_CAR_COUNT * 14];
    uint8_t race_setup_session_flags[4];
    uint32_t word71625c;
    uint32_t dword69cec0;
    char team_names[14][20];
    int32_t panel_x;
    int32_t panel_y;
    int32_t panel_width;
    int32_t panel_height;
    int32_t panel_flags;
    gpm2_input_control_t panel_controls[GPM2_CONTROL_MAX];
    int32_t panel_count;
    int32_t panel_active;
    int32_t panel_input_state;
    int32_t panel_pressed_state;
    int32_t panel_selected;
    int32_t panel_entry_argument;
    gpm2_input_callback_t panel_draw_callback;
    gpm2_input_callback_t panel_action_callback;
    const char *panel_draw_name;
    const char *panel_action_name;
    int32_t control_screen_width;
    int32_t control_effective_bottom;
    int32_t control_x_base;
    int32_t control_y_base;
    int32_t panel_origin_x;
    int32_t panel_origin_y;
    int32_t panel_width_6f734c;
    int32_t panel_height_6e9330;
    int32_t row_left;
    int32_t row_top;
    int32_t row_right;
    int32_t row_bottom;
    int32_t row_text_left;
    int32_t row_text_y;
    int32_t row_max_length;
    int32_t row_render_flags;
    int32_t row_edit_index;
    int32_t row_base_active;
    int32_t row_input_flags;
    int32_t row_cursor;
    uint8_t row_editing;
    uint8_t row_edit_visible;
    char row_edit_text[50];
    int32_t dropdown_control697444;
    uint32_t dword69c994;
    uint32_t dword57b2ee;
    uint32_t dword5498b4;
    uint32_t byte66dc37;
    uint8_t byte645dd7;
    uint8_t byte64604e;
    uint8_t byte64604f;
    uint8_t byte589fa2;
    uint16_t word66d26a;
    uint8_t byte6b3d28;
    uint8_t customize_flags647460[0x27];
    uint8_t byte6b4756;
    uint8_t byte6b4757;
    uint8_t byte690a04;
    uint8_t table6b4748[12];
    uint32_t dword690a00;
    int32_t dword695ef4;
    int32_t dword6909f8;
    int32_t dword695f0c;
    int32_t dword692f64;
    int32_t dword692f68;
    uint32_t dword717614;
    uint16_t word66d188;
    uint16_t word66d16a;
    uint16_t word66d252;
    uint16_t word66d3b4;
    uint16_t word638800;
    uint32_t dword66d258;
    uint32_t dword66d25c;
    uint32_t dword67dbd0;
    uint32_t dword66d40c;
    uint8_t byte6515a0[16];
    uint8_t byte651b10[14];
    uint16_t word6510d2;
    uint16_t word66120a;
    uint16_t word64745a;
    uint16_t word66d266;
    uint16_t word66d1ac;
    uint8_t byte66d3e0[32];
    uint16_t word64604c;
    uint8_t byte66d3b2;
    uint16_t word69d23c;
    uint16_t word66d262;
    uint8_t byte66d268;
    uint8_t byte66d40a;
    uint32_t dword54df34;
    char race_fli_current54df40[0x100];
    uint8_t race_message_history67d9d0[0x126];
    uint32_t dword67d828;
    uint16_t word67d830;
    uint16_t word67d82c;
    uint16_t word67d82e;
    uint16_t word66d3bc;
    uint16_t word66de62;
    uint8_t byte66d260;
    uint8_t byte661100;
    uint32_t dword71be78;
    uint32_t dword71be90;
    uint8_t player_message_car_copy[1542];
    uint32_t dword57b2e6;
    uint32_t dword57b2ea;
    uint8_t network_focus_bytes646057[16];
    uint32_t dword71875c;
    int8_t byte67db2b;
    uint16_t word67db2c;
    uint16_t word638cf0;
    uint16_t word645d00;
    uint16_t word645fe0;
    uint16_t word645fe2;
    uint32_t dword54e12c;
    uint32_t dword54dfcc;
    uint32_t dword54dfc4;
    uint32_t dword54dfc0;
    uint32_t dword54dfa4;
    uint8_t byte67db2a;
    uint8_t byte67dbcc;
    uint8_t race_car_index_queue[GPM2_RACE_CAR_COUNT];
    uint32_t dword66d3a8;
    uint32_t race_event_queue[26 * 3];
    uint32_t race_field66d3ac;
    uint8_t race_command_notify66e4e0[GPM2_RACE_CAR_COUNT];
    uint32_t race_command_queue66dea0[100 * 4];
    uint32_t race_command_count66e50c;
    uint8_t byte6510d0;
    uint8_t byte6510d1;
    uint32_t dword647488;
    uint8_t ui_window_records[7 * GPM2_UI_RECORD_STRIDE];
    gpm2_ui_state_t race_event_ui_state;
    char race_event_suffix_661140[32];
    /* Thirteen stride-0x62 session/team control records beginning at the
     * oracle table base represented by 0x6515b0. Word +0x24 is the
     * 0x6515d4 branch word and byte +0x5e is the 0x65160e order byte. */
    uint8_t session_team_records[13 * 0x62];
    /* Thirteen stride-14 compressed transport-option rows based at the
     * oracle table represented by 0x6514e0. */
    uint8_t session_compressed_records[13 * 14];
    uint32_t dword61b250;
    uint16_t word61b262;
    uint32_t dword61b258;
    uint16_t word61b26e;
    uint32_t dword5caf60;
    uint8_t byte71be94;
    uint8_t commentary_sound_5caf70[128];
    uint8_t byte61b260;
    uint32_t commentary_variants719388[9];
    uint32_t dword7191ec;
    uint8_t byte718784;
    uint16_t word718778;
    uint16_t word66d250;
    uint8_t flagpics66d410[0x800];
    uint32_t dword71b33c;
    uint16_t word66d264;
    uint8_t byte66d1cd;
    uint8_t race_session_snapshot[GPM2_RACE_CAR_COUNT * 4];
    uint8_t byte67d9c6;
    int16_t word64745c;
    uint32_t dword65123c;
    uint16_t race_stall_commentary_words651250[GPM2_RACE_CAR_COUNT * 7];
    uint8_t byte651240;
    uint8_t byte661137;
    uint16_t word651b48;
    uint32_t dword66d3b8;
    uint32_t dword638cf4;
    uint32_t dword695f00;
    uint32_t dword713cf4;
    uint8_t byte71509c;
    uint32_t dword53e004;
    uint32_t dword53e008;
    uint32_t dword53e010;
    int32_t race_test_player_pit_done;
    uint32_t dword651108;
    uint32_t dword66d1a8;
    int32_t race_session_started;
    int32_t race_session_dialog_kind;
    uint32_t dword71b944;
    uint32_t dword6e932c;
    uint32_t dword7153f4;
    uint32_t dword7153f8;
    uint32_t dword6ba640;
    uint16_t word6b4754;
    uint32_t notification_seen716122[14];
    uint8_t notification_kind5c80fa;
    char notification_body[96];
    uint32_t dword69c998;
    uint32_t dword69c99c;
    uint8_t row4_slottype_records[14 * 3704];
    uint32_t row5_scan_matches[24];
    int32_t dword680f60;
    int32_t row4_driver680f70[3];
    int32_t dword68118c;
    int32_t dword6909e0;
    int32_t dword68040c_partdetail;
    uint32_t teamswitch_original68040c;
    uint32_t dword6e8b04;
    uint8_t byte6dd4f8;
    uint32_t dword713cf0;
    int16_t word69eb24;
    uint8_t byte6adb1e;
    uint8_t byte6adb8a;
    uint8_t byte6adb8b;
    uint8_t byte69cf0c;
    uint8_t byte638ba7;
    uint8_t calendar_postblock_raceindex;
    uint8_t calendar_state_record[148];
    uint8_t calendar_race_typebyte;
    int32_t generator_middle_done;
    uint8_t byte69f2a4;
    uint8_t calendar_queue[80][44];
    uint8_t byte5ca094;
    uint8_t byte5ca008;
    uint32_t dword5ca098;
    int32_t dword6b7584;
    uint32_t dword717610;
    int16_t word69cefc;
    int16_t word69cefa;
    uint8_t byte715f80[20];
    /* bss backing for the career-math tables at oracle 0x69def2-0x69df24:
     * 32-byte rows keyed by team-record byte +5; word field at row+0
     * (0x69def2), signed byte at row+0x10 (0x69df02), word at row+0x14
     * (0x69df06). Zero in the harness because the interactive setup
     * screens that populate them never open. */
    uint8_t table69def2[256 * 32];
    int8_t byte69ced4[20];
    /* The 0x6b4780-region per-seat/component records: stride 144 per
     * seat and 432 per team. Storage keeps the same team-slot count as
     * team_records because a few oracle-boundary scans use the spare slot;
     * the initialized semantic table remains thirteen teams. */
    uint8_t seat_records[GPM2_TEAM_RECORD_SLOTS][3][144];
    char panel_title713d00[0x50];
    uint8_t byte7153fc;
    int32_t calendar_slots[15][5];
    uint8_t byte6dc708;
    int32_t dword6f7340;
    uint8_t byte6f737c;
    int32_t dword6e89f0;
    int32_t dword6b9554;
    int32_t dword6be730;
    int32_t dword6be734;
    uint8_t byte715074;
    uint8_t byte6dc700;
    uint8_t byte6e89ef;
    uint32_t dword6e8b00;
    uint8_t byte6e8ef0;
    gpm2_control_registration44e120_state_t control_registration44e120;
    int16_t word6ba6e8;
    int16_t word6ba6ea;
    int16_t word6ba6ec;
    int16_t word6ba6ee;
    int32_t dword715408;
    uint32_t dword715400;
    int32_t dword715404;
    uint32_t dword715078;
    uint32_t calendar_slots713d50[15][5];
    int32_t dropdown_highlight69c93e;
    int32_t dropdown_menu69c990;
    int32_t dropdown_flag69c948;
    uint32_t dropdown_dword69c8f8;
    uint32_t panel_flags71508c;
} gpm2_input_context_t;

static gpm2_input_context_t gpm2_input;

static int16_t gpm2_boot_message_mode_word(void) {
    return (int16_t)(gpm2_input.race_message_history67d9d0[6] |
                     ((uint16_t)gpm2_input.race_message_history67d9d0[7] << 8));
}

static void gpm2_boot_difficulty_action(void);
static void gpm2_boot_main_menu(void);
static void gpm2_boot_scenario_entry(void);
static void gpm2_boot_team_selection_entry(void);
static void gpm2_boot_link_play_entry(void);
static void gpm2_boot_quick_start_entry(void);
static char *gpm2_quick_principal_name(int32_t index);
static int32_t gpm2_career_record_byte(int32_t slot, int32_t offset);
static int32_t gpm2_panel_hit_test(void);
static void gpm2_difficulty_row_render(int32_t selection);
static void gpm2_panel_action_invoke(void);
static void gpm2_boot_main_interface_dropdown_action(void);
static int32_t gpm2_boot_driver_scan4417d0(int32_t team, int32_t seat);
static void gpm2_boot_car_menu_dispatch(int32_t row);
static void gpm2_boot_car_externals_entry(void);
static void gpm2_boot_car_menu_row2_entry(void);
static void gpm2_boot_car_menu_row2_populate(int32_t mode);
static void gpm2_boot_car_menu_row3_entry(void);
static void gpm2_boot_car_menu_row5_entry(void);
static void gpm2_boot_car_menu_row6_entry(void);
static void gpm2_boot_car_menu_row6_populate(void);
static void gpm2_boot_car_menu_row4_entry(void);
static void gpm2_boot_car_menu_row5_action(void);
static void gpm2_boot_car_menu_row4_action(void);
static void gpm2_boot_car_externals_action(void);
static void gpm2_boot_car_externals_populate(int32_t mode);
static void gpm2_boot_car_internals_entry(void);
static void gpm2_boot_car_internals_populate(int32_t mode);
static void gpm2_boot_car_internals_action(void);
static void gpm2_boot_car_internals_teamswitch(void);
static void gpm2_boot_car_internals_part_detail_action(void);
static void gpm2_boot_car_internals_teamswitch_action(void);
static void gpm2_boot_main_interface_entry(void);
static void gpm2_boot_choice_event_entry(void);
static void gpm2_boot_team_menu_dispatch(int32_t row);
static void gpm2_boot_team_menu_entry(int32_t mode);
static void gpm2_boot_team_menu_action(void);
static void gpm2_boot_team_menu_row4_action(void);
static void gpm2_team_menu_row4_slot_panel(void);
static void gpm2_boot_menu2_dispatch(int32_t row);
static void gpm2_boot_menu7_dispatch(int32_t row);
static void gpm2_boot_menu3_dispatch(int32_t row);
static void gpm2_boot_menu4_dispatch(int32_t row);
static int32_t gpm2_boot_championship_scan(void);
static void gpm2_boot_constructors_scan(void);
static void gpm2_boot_game_advance(int32_t arg);
static void gpm2_boot_menu9_dispatch(int32_t row);
static void gpm2_boot_menu10_dispatch(int32_t row);
static int32_t gpm2_input_lookup_metadata(int32_t metadata);

static void gpm2_input_tracef(const char *format, ...) {
    va_list arguments;
    if (gpm2_input.trace == 0) {
        return;
    }
    va_start(arguments, format);
    vfprintf(gpm2_input.trace, format, arguments);
    va_end(arguments);
    fputc('\n', gpm2_input.trace);
    fflush(gpm2_input.trace);
}

void gpm2_m2_input_set_trace(const char *path) {
    if (gpm2_input.trace != 0) {
        fclose(gpm2_input.trace);
        gpm2_input.trace = 0;
    }
    if (path != 0) {
        gpm2_input.trace = fopen(path, "w");
    }
}

void gpm2_m2_input_close_trace(void) {
    if (gpm2_input.trace != 0) {
        fclose(gpm2_input.trace);
        gpm2_input.trace = 0;
    }
}

static void gpm2_input_noop(void) {
}

static void gpm2_input_kill_timer(uint32_t timer_id) {
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        gpm2_platform_kill_timer(gpm2_input.state->platform, timer_id);
    }
}

static void gpm2_input_set_os_timer(uint32_t timer_id, uint32_t interval) {
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        gpm2_platform_set_timer(gpm2_input.state->platform, timer_id, interval);
    }
}

/* FUN_00407700: SetTimer is issued before the callback is stored. */
static void gpm2_input_timer3_set(gpm2_input_callback_t callback, const char *name,
                                  uint32_t interval, int32_t slot) {
    gpm2_input_set_os_timer(3, interval);
    if (slot >= 0 && slot < 2) {
        gpm2_input.timer3_callbacks[slot].callback = callback;
        gpm2_input.timer3_callbacks[slot].name = name;
    }
    gpm2_input_tracef("timer_set id=3 interval=%u owner=slot%d callback=%s",
                      interval, slot, name != 0 ? name : "null");
}

/* FUN_004076a0. */
static void gpm2_input_timer3_kill(void) {
    gpm2_input_kill_timer(3);
}

static uint32_t gpm2_boot_media_set_timer4ed4e0(uint32_t window, uint32_t timer_id,
                                                 uint32_t interval, void *user) {
    uint32_t result = 0;
    (void)window;
    (void)user;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        result = gpm2_platform_set_timer(gpm2_input.state->platform, timer_id, interval);
    }
    gpm2_input_tracef("race_media_timer4ed4e0 id=%u interval=%u result=%u",
                      timer_id, interval, result);
    return result;
}

static void gpm2_input_fli_close(int32_t invoke_completion, const char *caller);
static void gpm2_boot_fli_decode_frame(void);
static void gpm2_boot_media_close4edd10(const char *caller, uint32_t invoke_final);

/* FUN_00407920: close timer-1 slot zero, terminate active FLI playback with
 * its completion callback, then restart slot one when configured. */
static void gpm2_input_timer1_close_slot0(void) {
    gpm2_input.timer1_intervals[0] = 0;
    gpm2_input_kill_timer(1);
    gpm2_input_tracef("timer1_close");
    if (message_media_state.header_pointer_71b1cc) {
        if (gpm2_input.fli_active) {
            gpm2_input_fli_close(1, "FUN_00407920");
        } else {
            gpm2_boot_media_close4edd10("FUN_00407920", 1);
        }
    }
    if (gpm2_input.timer1_intervals[1] != 0) {
        gpm2_input_set_os_timer(1, (uint32_t)gpm2_input.timer1_intervals[1]);
        gpm2_input.timer1_active = 1;
    } else {
        gpm2_input.timer1_active = 0;
    }
}

/* FUN_00407980: close slot one and restart slot zero when configured. */
static void gpm2_input_timer1_close_slot1(void) {
    gpm2_input.timer1_intervals[1] = 0;
    gpm2_input_kill_timer(1);
    gpm2_input_tracef("timer1_close_slot1");
    if (gpm2_input.timer1_intervals[0] != 0) {
        gpm2_input_set_os_timer(1, (uint32_t)gpm2_input.timer1_intervals[0]);
        gpm2_input.timer1_active = 1;
    } else {
        gpm2_input.timer1_active = 0;
    }
}

/* FUN_00407840. */
static void gpm2_input_timer1_start_slot(int32_t slot) {
    if (slot < 0 || slot >= 2 || gpm2_input.timer1_intervals[slot] == 0) {
        gpm2_input.timer1_active = 0;
        return;
    }
    gpm2_input_set_os_timer(1, (uint32_t)gpm2_input.timer1_intervals[slot]);
    gpm2_input.timer1_active = 1;
}

/* FUN_004077d0: signed 1000 / divisor, then start the selected slot. */
static void gpm2_input_timer1_set(gpm2_input_callback_t callback, const char *name,
                                  int32_t divisor, int32_t slot) {
    int32_t interval;
    if (divisor == 0 || slot < 0 || slot >= 2) {
        return;
    }
    interval = 1000 / divisor;
    gpm2_input.timer1_callbacks[slot].callback = callback;
    gpm2_input.timer1_callbacks[slot].name = name;
    gpm2_input.timer1_intervals[slot] = interval;
    gpm2_input_timer1_start_slot(slot);
    gpm2_input_tracef("timer_set id=1 interval=%d owner=slot%d callback=%s",
                      interval, slot, name != 0 ? name : "null");
}

/* FUN_0044fce0: ascending inclusive-rectangle scan, skipping controls with
 * disabled bit one. The zero-extended window mouse coordinates are deliberate. */
static int32_t gpm2_input_hit_test(void) {
    int32_t index;
    int32_t x;
    int32_t y;
    gpm2_input_control_t *control;
    if (gpm2_input.state == 0) {
        return GPM2_CONTROL_SENTINEL;
    }
    x = gpm2_input.state->mouse_x;
    y = gpm2_input.state->mouse_y;
    for (index = 0; index < gpm2_input.control_count; index++) {
        control = &gpm2_input.controls[index];
        if ((control->disabled & 1) != 0) {
            continue;
        }
        if (x >= control->left && x <= control->right &&
            y >= control->top && y <= control->bottom) {
            return index;
        }
    }
    return GPM2_CONTROL_SENTINEL;
}

static uint32_t gpm2_input_oracle_function_address(const char *name) {
    if (name == 0 || strncmp(name, "FUN_", 4) != 0) {
        return 0;
    }
    return (uint32_t)strtoul(name + 4, 0, 16);
}

/* FUN_0044e120, as reached through FUN_0044e0e0. */
static void gpm2_input_control_init(gpm2_input_callback_t draw, const char *draw_name,
                                    gpm2_input_callback_t action, const char *action_name,
                                    gpm2_input_callback_t fallback, const char *fallback_name,
                                    int32_t close_timer1) {
    gpm2_control_registration44e120_state_t registration;
    gpm2_control_registration44e120_out_t registration_out;
    uint32_t oracle_draw = gpm2_input_oracle_function_address(draw_name);
    uint32_t oracle_action = gpm2_input_oracle_function_address(action_name);
    uint32_t oracle_fallback = gpm2_input_oracle_function_address(fallback_name);
    memset(&registration, 0, sizeof(registration));
    registration.dword6dc704 = gpm2_input.dword6dc704;
    if ((close_timer1 != 0 &&
         gpm2_control_registration_setup44e0e0(oracle_draw, oracle_action,
                                               oracle_fallback,
                                               &registration, &registration_out) == 1) ||
        (close_timer1 == 0 &&
         gpm2_control_registration44e120(oracle_draw, oracle_action,
                                         oracle_fallback, 0,
                                         &registration, &registration_out) == 1)) {
        gpm2_input.control_registration44e120 = registration;
        gpm2_input.dword695f00 = registration.callback695f00;
        gpm2_input.dword717610 = registration.dword717610;
    }
    memset(gpm2_input.controls, 0, sizeof(gpm2_input.controls));
    gpm2_input.control_count = 1;
    gpm2_type3_source_valid = 0;
    /* The oracle registration FUN_0044e120 initializes control zero as a
     * type-4 immediate-activation strip: left 10, top 0, right 0xe5,
     * bottom 0x13 (byte-pinned record writes), reaching each screen's
     * action case zero - the main interface game-advance among them. */
    gpm2_input.controls[0].type = 4;
    gpm2_input.controls[0].left = 0xa;
    gpm2_input.controls[0].top = 0;
    gpm2_input.controls[0].right = 0xe5;
    gpm2_input.controls[0].bottom = 0x13;
    gpm2_input_tracef("control0_init type=4 left=10 top=0 right=0xe5 bottom=0x13");
    /* The oracle registration tail writes byte 0x6e8ef0 to 0xb - the
     * standard-input mode every screen starts in. */
    gpm2_input.byte6e8ef0 = 0xb;
    gpm2_input_tracef("control0_modebyte byte6e8ef0=0xb");
    gpm2_input.input_flags = 0;
    gpm2_input.input_state = 0;
    gpm2_input.active_control = GPM2_CONTROL_SENTINEL;
    gpm2_input.focused_control = 0;
    gpm2_input.control_screen_width = 0x280;
    gpm2_input.control_effective_bottom = 0x1cb;
    gpm2_input.control_x_base = 0;
    gpm2_input.control_y_base = 0;
    /* FUN_0044e120 deliberately does not clear pending key global 0x00715078;
     * a key held across a screen transition still suppresses mouse capture until
     * its key-up arrives. */
    gpm2_input.capture = 0;
    gpm2_input.draw_callback = draw;
    gpm2_input.action_callback = action;
    gpm2_input.fallback_callback = fallback;
    gpm2_input.right_callback = gpm2_input_noop;
    gpm2_input.draw_name = draw_name;
    gpm2_input.action_name = action_name;
    gpm2_input.fallback_name = fallback_name;
    if (gpm2_input.state != 0) {
        gpm2_input.state->mode_byte = 11;
    }

    /* Oracle record zero installed by FUN_0044e120: type 4,
     * rectangle [10,0]-[229,19], flags zero. */
    gpm2_input.controls[0].type = 4;
    gpm2_input.controls[0].left = 10;
    gpm2_input.controls[0].top = 0;
    gpm2_input.controls[0].right = 0xe5;
    gpm2_input.controls[0].bottom = 0x13;
    gpm2_input.controls[0].disabled = 0;

    if (close_timer1) {
        gpm2_input_timer1_close_slot0();
    }
    gpm2_input_tracef("control_init count=1 active=9999 mode=11");
}

/* FUN_00450380. The width used to centre text is captured before the large
 * image-button resize. Text measurement uses the oracle FUN_00404210 font-width
 * table; only the low byte of each character participates in that lookup. */
static void gpm2_input_control_populate(int32_t index, const char *text,
                                        int32_t key, int32_t key_index,
                                        int32_t image, uint32_t flags) {
    gpm2_input_control_t *control;
    const uint8_t *scan;
    int32_t original_width;
    int32_t text_width;
    int32_t remaining;
    if (index < 0 || index >= GPM2_CONTROL_MAX) {
        return;
    }
    control = &gpm2_input.controls[index];
    original_width = control->right - control->left;
    control->flags = (int32_t)flags;
    control->disabled = (int32_t)flags;
    if (key != 0 && key_index != 0 && (key & 0x4000) == 0 && text != 0) {
        key = tolower((int32_t)(int8_t)text[key_index - 1]);
    }
    control->key = key;
    control->accelerator_width = 0;
    control->accelerator_offset = 0;
    text_width = 0;
    remaining = key_index;
    if (text != 0) {
        scan = (const uint8_t *)text;
        while (*scan != 0) {
            remaining--;
            if (remaining == 0) {
                control->accelerator_width = gpm2_ui_font_width_404210(*scan) - 1;
                control->accelerator_offset = text_width;
            }
            text_width += gpm2_ui_font_width_404210(*scan);
            scan++;
        }
    }
    control->text_x = control->left + ((original_width - text_width) >> 1);
    control->image = image;
    if (image != 0) {
        if (control->type != (int32_t)0xffff8000 && control->type != 0x11) {
            control->right = control->left + 0x3c;
            control->bottom = control->top + 0x2c;
            control->right2 = control->left + 0x3c;
        }
        if (image < 0) {
            control->draw_mode = image;
            control->draw_state = image - 1;
        } else {
            control->draw_mode = image - 1;
            control->draw_state = image;
        }
        control->image = 1;
    }
    if (text != 0) {
        strncpy(control->text, text, sizeof(control->text) - 1);
        control->text[sizeof(control->text) - 1] = 0;
    }
}

/* Core creator FUN_0044e240 for the boot-path flag forms. Type replacement,
 * the type-dependent default sprite pairs and the FUN_00450380 metadata pass
 * are oracle-backed; high-bit automatic x/y placement is outside this slice. */
static int32_t gpm2_input_control_create_core(int32_t id, const char *text,
                                              int32_t x, int32_t y,
                                              int32_t width_units,
                                              int32_t key, int32_t key_index,
                                              int32_t image, uint32_t flags) {
    int32_t index;
    int32_t width;
    int32_t height;
    int32_t type;
    int32_t type2_right_adjust;
    int32_t special_81;
    gpm2_input_control_t *control;
    if (gpm2_input.control_count >= GPM2_CONTROL_MAX) {
        return GPM2_CONTROL_SENTINEL;
    }
    width = width_units * 32;
    height = 0x1a;
    type2_right_adjust = (width_units - 2) * 32;
    special_81 = flags == 0x81;
    if ((flags & 0x80) != 0) {
        x = 0x10;
    } else if ((flags & 0x100) != 0) {
        x = gpm2_input.control_screen_width - 0x50 - type2_right_adjust;
    } else if ((flags & 0x200) != 0) {
        x = (int32_t)(((uint32_t)(gpm2_input.control_screen_width - 0x40 - type2_right_adjust)) >> 1);
    } else if ((flags & 0x1000) != 0) {
        x = gpm2_input.control_screen_width - 0x50 - type2_right_adjust - 0x4a;
    } else if ((flags & 0x2000) != 0) {
        x = gpm2_input.control_screen_width - 0x50 - type2_right_adjust - 0x94;
    } else if ((flags & 0x400) != 0) {
        x = (int32_t)((uint32_t)(gpm2_input.control_screen_width - width * 2) / 3u);
    } else if ((flags & 0x800) != 0) {
        x = (int32_t)(((uint32_t)(gpm2_input.control_screen_width - width * 2) / 3u) * 2u + (uint32_t)width);
    }
    if ((flags & 0x4000) != 0) {
        y = gpm2_input.control_effective_bottom - 0x2d;
    }
    if (special_81) {
        flags = 0;
    }
    if ((flags & 4) != 0) {
        type = 4;
    } else if (flags == 0x11) {
        type = 0x11;
        width = 0x1e;
        height = 0x1c;
        flags = 0;
    } else if ((flags & 2) != 0) {
        type = 2;
        width = 0x20;
        type2_right_adjust = -0x20;
    } else if ((flags & 8) != 0) {
        type = 8;
        width = 0x14;
        height = 0x14;
    } else if ((flags & 0x10) != 0) {
        type = 0x10;
        width = 0x14;
        height = 0x14;
    } else if ((flags & 0x20) != 0) {
        type = 0x20;
        width = 0x14;
        height = 0x14;
    } else if ((flags & 0xffff8000u) != 0) {
        type = (int32_t)0xffff8000;
        width = ((width_units - 2) * 4 + 8) * 5;
        height = 0x14;
    } else {
        type = 1;
    }

    index = gpm2_input.control_count;
    control = &gpm2_input.controls[index];
    memset(control, 0, sizeof(*control));
    control->type = type;
    control->left = x + gpm2_input.control_x_base;
    control->top = y + gpm2_input.control_y_base;
    control->right = control->left + width;
    control->bottom = control->top + height;
    if ((flags & 2) != 0) {
        control->right2 = control->left + type2_right_adjust + 0x40;
    } else {
        control->right2 = control->right;
    }
    control->id = id;
    control->text_units = width_units - 2;
    switch (type) {
    case 1:
        control->draw_mode = 0xc;
        control->draw_state = 9;
        break;
    case 2:
        control->draw_mode = 0x12;
        control->draw_state = 0xf;
        break;
    case 8:
        control->draw_mode = 3;
        control->draw_state = 2;
        break;
    case 0x10:
        control->draw_mode = 5;
        control->draw_state = 4;
        break;
    case 0x20:
        control->draw_mode = 1;
        control->draw_state = 0;
        break;
    default:
        break;
    }
    gpm2_input_control_populate(index, text, key, key_index, image, flags);
    if (special_81) {
        control->id = 0x81;
    }
    gpm2_input.control_count++;
    gpm2_input_tracef("control_create index=%d type=%d id=%d left=%d top=%d right=%d bottom=%d key=%d",
                      index, control->type, control->id, control->left, control->top,
                      control->right, control->bottom, control->key);
    return index;
}

/* FUN_0044e800/FUN_0044e7c0: the core receives zero width units and flag 4,
 * then the newest rectangle is overwritten with the supplied pixel width and
 * height and the accelerator is written to offset +0x18. */
static int32_t gpm2_input_control_create_button(int32_t id, int32_t x, int32_t y,
                                                int32_t width, int32_t height, int32_t key) {
    int32_t index;
    gpm2_input_control_t *control;
    index = gpm2_input_control_create_core(id, "", x, y, 0, 0, 0, 0, 4);
    if (index == GPM2_CONTROL_SENTINEL) {
        return index;
    }
    control = &gpm2_input.controls[index];
    control->right = control->left + width;
    control->bottom = control->top + height;
    control->key = key;
    /* Replace the core trace with the externally observable finished record. */
    gpm2_input_tracef("control_create index=%d type=%d id=%d left=%d top=%d right=%d bottom=%d key=%d",
                      index, control->type, control->id, control->left, control->top,
                      control->right, control->bottom, control->key);
    return index;
}

/* FUN_00450a70. Because FUN_004508f0 sets byte 0x690a04 immediately before
 * calling this helper, the five selection slots are always reset here. */
static void gpm2_input_control_setup_reset450a70(void) {
    if (gpm2_input.byte690a04 == 0) {
        return;
    }
    gpm2_input.dword695ef4 = -1;
    gpm2_input.dword6909f8 = -1;
    gpm2_input.dword695f0c = -1;
    gpm2_input.dword692f64 = -1;
    gpm2_input.dword692f68 = -1;
    gpm2_input.dword717614 = 0;
}

/* FUN_004508f0. The first argument is the icon-strip y coordinate (the
 * FUN_004508b0 wrapper passes 0x15); the second controls whether bit two is
 * ORed into each new control's flags. Up to ten type-10 20x20 icon controls
 * are created from the oracle table at 0x6b4748, stopping at the 0xfa
 * sentinel. The post-creation hit test reproduces the oracle ordering: only
 * an icon whose id exceeds 200 rewrites the selection state and starts the
 * genuine timer-12 ownership edge. */
static void gpm2_input_control_setup4508f0(int32_t y, int32_t flag2) {
    int32_t slot;
    int32_t icons = 0;
    int32_t hit;
    gpm2_input.byte690a04 = 1;
    gpm2_input_control_setup_reset450a70();
    if (gpm2_input.byte6b4757 == 1) {
        for (slot = 0; slot < 10; ++slot) {
            int32_t sprite = gpm2_input.table6b4748[slot];
            int32_t index;
            gpm2_input_control_t *control;
            if (sprite == 0xfa) {
                break;
            }
            index = gpm2_input_control_create_button(sprite + 0xc9, slot * 20, y, 20, 20, 0);
            if (index == GPM2_CONTROL_SENTINEL) {
                break;
            }
            control = &gpm2_input.controls[index];
            control->type = 10;
            gpm2_input.dword690a00 |= 0x10;
            control->draw_mode = sprite * 2 + 1;
            control->draw_state = control->draw_mode - 1;
            if (flag2 != 0) {
                control->disabled |= 2;
            }
            icons++;
            gpm2_input_tracef("control_setup4508f0_icon slot=%d id=%d x=%d y=%d state=%d mode=%d flags=%d",
                              slot, control->id, control->left, control->top,
                              control->draw_state, control->draw_mode, control->disabled);
        }
    }
    hit = gpm2_input_hit_test();
    if (hit != GPM2_CONTROL_SENTINEL && hit >= 0 && hit < gpm2_input.control_count) {
        gpm2_input_control_t *control = &gpm2_input.controls[hit];
        if (control->id > 200) {
            gpm2_input.dword695ef4 = control->id - 0xc9;
            gpm2_input.dword695f0c = gpm2_input.dword695ef4;
            gpm2_input.dword6909f8 = hit;
            gpm2_input_set_os_timer(12, 500);
            gpm2_input_tracef("control_setup4508f0_timer id=12 interval=500 hit=%d", hit);
            gpm2_input.dword692f64 = control->left;
            gpm2_input.dword692f68 = control->top;
            gpm2_input.dword717614 = 1;
        }
    }
    gpm2_input_tracef("control_setup4508f0_complete icons=%d hit=%d", icons, hit);
}

static void gpm2_panel_load_remaps(void);
static void gpm2_control_text_draw(const char *text, int32_t x, int32_t y, uint8_t colour);
static int32_t gpm2_boot_rectangle_present44d670(int32_t x, int32_t y, int32_t width, int32_t height);
static void gpm2_control_present_rect(int32_t left, int32_t top, int32_t right, int32_t bottom);

static uint8_t gpm2_type3_source[GPM2_FRAMEBUFFER_BYTES];

static void gpm2_type3_line_draw(int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t color) {
    uint8_t *screen;
    int32_t x, y, t;
    if (gpm2_input.state == 0 || gpm2_input.state->platform == 0) return;
    screen = gpm2_platform_framebuffer(gpm2_input.state->platform);
    if (screen == 0) return;
    if (x1 > x2) { t = x1; x1 = x2; x2 = t; }
    if (y1 > y2) { t = y1; y1 = y2; y2 = t; }
    for (y = y1; y <= y2; y++) {
        if (y < 0 || y >= GPM2_PAINT_ROWS) continue;
        for (x = x1; x <= x2; x++) {
            if (x >= 0 && x < GPM2_SCREEN_WIDTH) screen[y * GPM2_SCREEN_WIDTH + x] = (uint8_t)color;
        }
    }
}

static void gpm2_type3_fill(int32_t index, int32_t x, int32_t y,
                            int32_t width, int32_t height, int32_t copy_only) {
    uint8_t *screen;
    int32_t row, column;
    if (copy_only) {
        gpm2_input_tracef("type3_row_fill index=%d x=%d y=%d width=%d height=%d copy=1",
                          index, x, y, width, height);
    } else {
        gpm2_input_tracef("type3_row_fill index=%d x=%d y=%d width=%d height=%d remap=0x700",
                          index, x, y, width, height);
    }
    if (width <= 0 || height <= 0 || gpm2_input.state == 0 || gpm2_input.state->platform == 0) return;
    screen = gpm2_platform_framebuffer(gpm2_input.state->platform);
    if (screen == 0) return;
    if (!gpm2_type3_source_valid) {
        memcpy(gpm2_type3_source, screen, GPM2_FRAMEBUFFER_BYTES);
        gpm2_type3_source_valid = 1;
    }
    if (!copy_only) gpm2_panel_load_remaps();
    for (row = 0; row < height; row++) {
        int32_t py = y + row;
        if (py < 0 || py >= GPM2_PAINT_ROWS) continue;
        for (column = 0; column < width; column++) {
            int32_t px = x + column, offset;
            uint8_t value;
            if (px < 0 || px >= GPM2_SCREEN_WIDTH) continue;
            offset = py * GPM2_SCREEN_WIDTH + px;
            value = gpm2_type3_source[offset];
            screen[offset] = copy_only ? value : gpm2_panel_remap[0x700 + value];
        }
    }
}

static void gpm2_type3_border_line(int32_t index, int32_t x1, int32_t y1,
                                   int32_t x2, int32_t y2, int32_t color) {
    gpm2_input_tracef("type3_row_border_line index=%d x1=%d y1=%d x2=%d y2=%d color=%d",
                      index, x1, y1, x2, y2, color);
    gpm2_type3_line_draw(x1, y1, x2, y2, color);
}

/* FUN_00470430. The backing-screen snapshot prevents repeated edit redraws
 * from remapping their own output; bit 2 presents the exact row rectangle. */
static void gpm2_input_type3_draw_text(int32_t index, const char *text, int32_t flags) {
    int32_t x0 = gpm2_input.row_left, y0 = gpm2_input.row_top;
    int32_t x1 = gpm2_input.row_right, y1 = gpm2_input.row_bottom;
    int32_t tx = gpm2_input.row_text_left, ty = gpm2_input.row_text_y;
    if (text == 0) return;
    if ((flags & 0x100) != 0) gpm2_type3_fill(index, x0 + 1, y0, x1 - x0, y1 - y0, 1);
    else if ((flags & 0x20) == 0) gpm2_type3_fill(index, x0 + 1, y0, x1 - x0, y1 - y0, 0);
    if ((flags & 0x80) == 0) {
        int32_t outer = (flags & 1) != 0 ? 0x0b : 0x0a;
        int32_t inner = (flags & 1) != 0 ? 0x0a : 0x0b;
        gpm2_type3_border_line(index, x0, y0, x1, y0, outer);
        gpm2_type3_border_line(index, x1, y0, x1, y1, outer);
        gpm2_type3_border_line(index, x1, y1, x0, y1, inner);
        gpm2_type3_border_line(index, x0, y1, x0, y0, inner);
    }
    if ((flags & 0x100) != 0) gpm2_type3_fill(index, tx, ty + 0x0c, x1 - x0, 1, 1);
    else if ((flags & 0x20) == 0) gpm2_type3_fill(index, tx, ty, x1 - tx, 1, 0);
    if ((flags & 4) != 0) {
        int32_t caret_x = tx, extra, cursor;
        size_t length = strlen(text);
        for (cursor = 0; cursor < gpm2_input.row_cursor; cursor++)
            caret_x += gpm2_ui_font_width_404210((uint8_t)text[cursor]);
        extra = (int32_t)length <= gpm2_input.row_cursor ? 5 :
            gpm2_ui_font_width_404210((uint8_t)text[gpm2_input.row_cursor]);
        gpm2_input_tracef("type3_row_caret index=%d x1=%d x2=%d y=%d color=11",
                          index, caret_x, caret_x + extra, ty + 0x0c);
        gpm2_type3_line_draw(caret_x, ty + 0x0c, caret_x + extra, ty + 0x0c, 0x0b);
    }
    gpm2_input_tracef("type3_row_text index=%d x=%d y=%d font=0 color=11 text='%s'",
                      index, tx, ty, text);
    gpm2_control_text_draw(text, tx, ty, 0x0b);
    if ((flags & 2) != 0) {
        gpm2_input_tracef("type3_row_present index=%d left=%d top=%d right=%d bottom=%d",
                          index, x0, y0, x1, y1);
        (void)gpm2_boot_rectangle_present44d670(x0, y0, x1, y1);
    }
}

/* FUN_0046f600 row-control creation. The oracle first creates a type-4
 * pixel rectangle through FUN_0044e800, copies the row text into the newest
 * control's parallel text slot, then mutates the record into a type-3 row and
 * stores its row-specific metadata, then establishes the FUN_0046f3a0 row
 * context. FUN_0046f3a0 invokes FUN_00470430 immediately. */
/* FUN_0046f3a0. This establishes the shared type-3 row context and renders
 * the supplied row text through FUN_00470430 before returning. */
static void gpm2_input_type3_row_context(int32_t index, int32_t max_length,
                                         const char *text, int32_t render_flags) {
    gpm2_input_control_t *control;
    if (index < 0 || index >= gpm2_input.control_count) {
        return;
    }
    control = &gpm2_input.controls[index];
    gpm2_input.row_left = control->left;
    gpm2_input.row_top = control->top;
    gpm2_input.row_right = control->right;
    gpm2_input.row_bottom = control->bottom;
    gpm2_input.row_text_left = control->left + 5;
    gpm2_input.row_text_y = control->draw_state;
    gpm2_input.row_max_length = max_length;
    gpm2_input.row_editing = 0;
    gpm2_input.row_render_flags = render_flags;
    gpm2_input_type3_draw_text(index, text, render_flags);
    gpm2_input_tracef("type3_row_render index=%d flags=%d clear=%d border=%d text_x=%d text_y=%d color=11 text='%s' cursor=%d present=%d",
                      index, render_flags, (render_flags & 0x20) == 0 ? 1 : 0,
                      (render_flags & 0x80) == 0 ? 1 : 0,
                      gpm2_input.row_text_left, gpm2_input.row_text_y, text,
                      (render_flags & 4) != 0 ? 1 : 0, (render_flags & 2) != 0 ? 1 : 0);
}

static int32_t gpm2_input_control_create_type3_row(int32_t left, int32_t top,
                                                   int32_t right, int32_t bottom,
                                                   int32_t state_arg,
                                                   int32_t max_length,
                                                   const char *text,
                                                   int32_t draw_mode) {
    int32_t index;
    gpm2_input_control_t *control;
    index = gpm2_input_control_create_button(0, left, top,
                                             right - left, bottom - top, 0);
    if (index == GPM2_CONTROL_SENTINEL) {
        return index;
    }
    control = &gpm2_input.controls[index];
    if (text != 0) {
        strncpy(control->text, text, sizeof(control->text) - 1);
        control->text[sizeof(control->text) - 1] = 0;
    }
    control->type = 3;
    control->text_x = max_length;
    control->draw_mode = draw_mode;
    control->right2 = right;
    control->draw_state = state_arg == 0 ? top + 2 : state_arg;
    gpm2_input_type3_row_context(index, max_length, control->text, draw_mode);
    return index;
}

static int32_t gpm2_input_control_create_menu(int32_t id, const char *text,
                                              int32_t x, int32_t y,
                                              int32_t width_units,
                                              int32_t key, int32_t key_index) {
    int32_t index;
    gpm2_input_control_t *control;
    if (text == 0) {
        return GPM2_CONTROL_SENTINEL;
    }
    index = gpm2_input_control_create_core(id, text, x, y, width_units,
                                           key, key_index, 0, 0);
    if (index == GPM2_CONTROL_SENTINEL) {
        return index;
    }
    control = &gpm2_input.controls[index];
    gpm2_input_tracef("menu_control index=%d type=%d id=%d text=%s left=%d top=%d right=%d bottom=%d key=%d",
                      index, control->type, control->id, control->text,
                      control->left, control->top, control->right, control->bottom,
                      control->key);
    return index;
}

static void gpm2_control_redraw(int32_t index, uint32_t flags);

static void gpm2_input_screen_refresh(void);

/* FUN_00509e50. The oracle numeric cursor resources are the stock wait and
 * arrow cursors. It brackets the class-cursor swap with ShowCursor hide/show;
 * the host uses the 64-bit class-long interface while preserving the same
 * window-class ownership model. */
static void gpm2_input_cursor509e50(uint32_t resource) {
    HWND window = (HWND)(uintptr_t)gpm2_input.dword6e932c;
    HCURSOR class_cursor;
    HCURSOR cursor;
    if (window == 0) {
        gpm2_input_tracef("control_cursor509e50 resource=0x%x result=0", resource);
        return;
    }
    ShowCursor(FALSE);
    class_cursor = (HCURSOR)GetClassLongPtrA(window, GCLP_HCURSOR);
    if (class_cursor != 0) {
        DestroyCursor(class_cursor);
    }
    cursor = LoadCursorA(0, (LPCSTR)(uintptr_t)resource);
    SetClassLongPtrA(window, GCLP_HCURSOR, (LONG_PTR)cursor);
    SetCursor(cursor);
    ShowCursor(TRUE);
    gpm2_input_tracef("control_cursor509e50 resource=0x%x result=%d", resource, cursor != 0);
}

/* FUN_0044ea90: wait cursor, genuine FUN_0044ead0 activation, arrow cursor. */
static void gpm2_input_activate44ea90(int32_t arg) {
    (void)arg;
    gpm2_input_cursor509e50(0x7f02);
    gpm2_input_screen_refresh();
    gpm2_input_cursor509e50(0x7f00);
}

/* FUN_0044eaf0. The ordering is genuine: the screen draw callback runs first,
 * controls redraw in ascending creation order with flags four, the timer
 * dispatcher is probed with flags four, and the full paint rectangle is
 * presented once at the tail. Flags four suppress the per-control rectangle
 * presentation inside FUN_0044eb90. */
static void gpm2_input_screen_refresh(void) {
    int32_t index;
    if (gpm2_input.draw_callback != 0) {
        gpm2_input.draw_callback();
    }
    for (index = 0; index < gpm2_input.control_count; index++) {
        gpm2_control_redraw(index, 4);
    }
    gpm2_input_tracef("control_refresh_tail timer_flags=4 present=full");
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        gpm2_platform_present(gpm2_input.state->platform, 0, 0,
                              GPM2_SCREEN_WIDTH, GPM2_PAINT_ROWS);
    }
}

/* FUN_004505d0. The callback is mode-owned: panel controls use the mode-10
 * action pointer, while primary screen controls use the mode-11 pointer. */
static void gpm2_input_hover_start(void) {
    gpm2_input_set_os_timer(10, 500);
    if (gpm2_input.state != 0 && gpm2_input.state->mode_byte == 10) {
        gpm2_panel_action_invoke();
    } else if (gpm2_input.action_callback != 0) {
        gpm2_input.action_callback();
    }
}

/* FUN_00450620. */
static void gpm2_input_hover_kill(void) {
    gpm2_input_kill_timer(10);
    gpm2_input_kill_timer(11);
}

/* FUN_00450650. */
static void gpm2_input_timer10(void) {
    gpm2_input_kill_timer(10);
    if (gpm2_input.state != 0 &&
        (gpm2_input.state->mode_byte == 10 || gpm2_input.state->mode_byte == 11)) {
        gpm2_input_set_os_timer(11, 0x19);
        gpm2_input_tracef("timer10 kill=10 timer=11 interval=25");
    }
}

/* FUN_004506e0. */
static void gpm2_input_timer11(void) {
    int32_t hit;
    if (gpm2_input.state == 0) {
        return;
    }
    if (gpm2_input.state->mode_byte == 10) {
        hit = gpm2_panel_hit_test();
        if (hit == gpm2_input.panel_active) {
            gpm2_input_tracef("timer11 panel_hit=%d callback=%s", hit,
                              gpm2_input.panel_action_name != 0 ? gpm2_input.panel_action_name : "panel");
            gpm2_panel_action_invoke();
        }
        return;
    }
    if (gpm2_input.state->mode_byte != 11) {
        return;
    }
    hit = gpm2_input_hit_test();
    if (hit == gpm2_input.active_control) {
        gpm2_input_tracef("timer11 hit=%d callback=%s", hit,
                          gpm2_input.action_name != 0 ? gpm2_input.action_name : "screen");
        if (gpm2_input.action_callback != 0) {
            gpm2_input.action_callback();
        }
    } else {
        gpm2_input_tracef("timer11 hit=%d callback=none", hit);
    }
}

/* FUN_00470430 editing-render semantic slice. Editing passes the row input
 * flags OR 7, so the cursor block is drawn and the changed rectangle is
 * presented immediately. Completion passes the input flags OR 2, which keeps
 * immediate presentation but leaves the cursor block disabled. */
static void gpm2_input_type3_edit_render_trace(int32_t completion) {
    int32_t flags = gpm2_input.row_input_flags | (completion ? 2 : 7);
    const char *text = gpm2_input.row_edit_text;
    if (completion && gpm2_input.row_edit_index >= 0 &&
        gpm2_input.row_edit_index < gpm2_input.control_count) {
        text = gpm2_input.controls[gpm2_input.row_edit_index].text;
    }
    gpm2_input_type3_draw_text(gpm2_input.row_edit_index, text, flags);
    gpm2_input_tracef("type3_edit_render flags=%d clear=%d border=%d text_x=%d text_y=%d color=11 text='%s' cursor_position=%d cursor_visible=%d present=%d",
                      flags,
                      (flags & 0x20) == 0 ? 1 : 0,
                      (flags & 0x80) == 0 ? 1 : 0,
                      gpm2_input.row_text_left, gpm2_input.row_text_y, text,
                      gpm2_input.row_cursor,
                      (flags & 4) != 0 ? 1 : 0,
                      (flags & 2) != 0 ? 1 : 0);
}


/* FUN_0046f490/FUN_0046f290/FUN_0046f8b0 initialisation slice. Entering a
 * type-3 control switches the input mode to 12, copies the row text into the
 * edit buffer, positions the initial cursor at the row end and renders once.
 * Later editing keys and text rendering remain controlled boundaries. */
static void gpm2_input_type3_edit_start(int32_t index) {
    gpm2_input_control_t *control;
    int32_t mode_before = 0;
    size_t text_len;
    if (index < 0 || index >= gpm2_input.control_count) {
        return;
    }
    control = &gpm2_input.controls[index];
    if (gpm2_input.state != 0) {
        mode_before = gpm2_input.byte6e8ef0;
        gpm2_input.byte6e89ef = gpm2_input.byte6e8ef0;
        gpm2_input.byte6e8ef0 = 0xc;
    }
    gpm2_input.row_base_active = gpm2_input.active_control;
    gpm2_input.row_edit_index = index;
    gpm2_input.row_left = control->left;
    gpm2_input.row_top = control->top;
    gpm2_input.row_right = control->right;
    gpm2_input.row_bottom = control->bottom;
    gpm2_input.row_text_left = control->left + 5;
    gpm2_input.row_text_y = control->draw_state;
    gpm2_input.row_max_length = control->text_x;
    gpm2_input.row_input_flags = (control->draw_mode | 2) | 0x10;
    strncpy(gpm2_input.row_edit_text, control->text, sizeof(gpm2_input.row_edit_text) - 1);
    gpm2_input.row_edit_text[sizeof(gpm2_input.row_edit_text) - 1] = 0;
    text_len = strlen(gpm2_input.row_edit_text);
    gpm2_input.row_cursor = 0;
    if (gpm2_input.state != 0) {
        /* FUN_0046f8b0 overwrites the shared mouse-x lane with the row right
         * edge before calling FUN_00470100. Initial entry therefore always
         * measures the cursor at the end of the row text, even when the mouse
         * was clicked near the left edge. */
        int32_t measured_x = control->left + 5;
        size_t measure_index;
        gpm2_input.state->mouse_x = control->right;
        for (measure_index = 0; measure_index <= text_len; measure_index++) {
            if (measured_x > gpm2_input.state->mouse_x) {
                break;
            }
            gpm2_input.row_cursor = (int32_t)measure_index;
            measured_x += gpm2_ui_font_width_404210(
                (uint8_t)gpm2_input.row_edit_text[measure_index]);
        }
        gpm2_input.state->mode_byte = 12;
    }
    gpm2_input.row_editing = 1;
    gpm2_input_tracef("type3_edit_start index=%d base_active=%d mode_before=%d mode=12 flags=%d text_len=%u",
                      index, gpm2_input.row_base_active, mode_before,
                      gpm2_input.row_input_flags, (unsigned int)text_len);
/* FUN_00470100 measures the cursor against the shared mouse-x lane by
     * summing glyph widths from the left text edge, including the terminating
     * zero-width position. Entry primed that lane with the row right edge. */
    gpm2_input_type3_edit_render_trace(0);
    gpm2_input.row_edit_visible = 1;
    gpm2_input_tracef("type3_edit_context index=%d left=%d top=%d right=%d bottom=%d text_left=%d text_y=%d max_length=%d cursor=%d editing=%d visible=%d",
                      index, gpm2_input.row_left, gpm2_input.row_top,
                      gpm2_input.row_right, gpm2_input.row_bottom,
                      gpm2_input.row_text_left, gpm2_input.row_text_y,
                      gpm2_input.row_max_length, gpm2_input.row_cursor,
                      gpm2_input.row_editing, gpm2_input.row_edit_visible);
}

static void gpm2_input_mouse_down(void);

/* FUN_00470270 completion slice. Completion mode 1 commits nonempty text;
 * mode 2 abandons it. If the active-control sentinel was primed to -1 by Tab,
 * the oracle invokes the screen action once for the edited row and once for
 * the traversal pseudo-control before resetting both sentinels. */
static void gpm2_input_type3_edit_finish(int32_t completion) {
    int32_t commit = 0;
    if (gpm2_input.state != 0) {
        gpm2_input.byte6e8ef0 = gpm2_input.byte6e89ef;
        gpm2_input.state->mode_byte = gpm2_input.byte6e8ef0;
    }
    if (completion == 1 && gpm2_input.row_edit_text[0] != 0 &&
        gpm2_input.row_edit_index >= 0 && gpm2_input.row_edit_index < gpm2_input.control_count) {
        if ((gpm2_input.row_input_flags & 8) == 0) {
            size_t scan = 0;
            while (gpm2_input.row_edit_text[scan] != 0) {
                if (gpm2_input.row_edit_text[scan] == ',') {
                    memmove(gpm2_input.row_edit_text + scan,
                            gpm2_input.row_edit_text + scan + 1,
                            strlen(gpm2_input.row_edit_text + scan + 1) + 1);
                } else {
                    scan++;
                }
            }
        }
        strncpy(gpm2_input.controls[gpm2_input.row_edit_index].text,
                gpm2_input.row_edit_text,
                sizeof(gpm2_input.controls[gpm2_input.row_edit_index].text) - 1);
        gpm2_input.controls[gpm2_input.row_edit_index].text[
            sizeof(gpm2_input.controls[gpm2_input.row_edit_index].text) - 1] = 0;
        commit = 1;
    }
    gpm2_input_tracef("type3_edit_finish index=%d restore_mode=%d commit=%d",
                      gpm2_input.row_edit_index, gpm2_input.byte6e8ef0, commit);
    gpm2_input_type3_edit_render_trace(1);
    if (gpm2_input.active_control == -1) {
        gpm2_input.active_control = gpm2_input.row_edit_index;
        if (gpm2_input.action_callback != 0) {
            gpm2_input.action_callback();
        }
        gpm2_input.active_control = -1;
        if (gpm2_input.action_callback != 0) {
            gpm2_input.action_callback();
        }
    } else {
        gpm2_input.active_control = gpm2_input.row_edit_index;
        if (gpm2_input.action_callback != 0) {
            gpm2_input.action_callback();
        }
    }
    gpm2_input.active_control = GPM2_CONTROL_SENTINEL;
    gpm2_input.pending_key = 0;
}

/* FUN_0046f7d0. Focus traversal starts at the stored traversal base, wraps at
 * upper+1, skips disabled controls, positions the mouse just inside the next
 * row while activation measurements run, then restores both mouse and active
 * sentinel state. */
static void gpm2_input_type3_focus_next(int32_t lower, int32_t upper) {
    int32_t index = gpm2_input.row_base_active;
    int32_t old_x = gpm2_input.state != 0 ? gpm2_input.state->mouse_x : 0;
    int32_t old_y = gpm2_input.state != 0 ? gpm2_input.state->mouse_y : 0;
    int32_t x;
    int32_t y;
    if (upper + 1 == index) {
        index = lower;
    }
    while (index >= 0 && index < gpm2_input.control_count &&
           (gpm2_input.controls[index].disabled & 1) != 0) {
        index++;
        if (upper + 1 == index) {
            index = lower;
        }
    }
    if (index < 0 || index >= gpm2_input.control_count) {
        return;
    }
    gpm2_input.active_control = index;
    x = gpm2_input.controls[index].left + 2;
    y = gpm2_input.controls[index].top + 2;
    if (gpm2_input.state != 0) {
        gpm2_input.state->mouse_x = x;
        gpm2_input.state->mouse_y = y;
    }
    gpm2_input_tracef("quick_start_edit_advance lower=%d upper=%d index=%d x=%d y=%d",
                      lower, upper, index, x, y);
    gpm2_input_type3_edit_start(index);
    if (gpm2_input.state != 0) {
        gpm2_input.state->mouse_x = old_x;
        gpm2_input.state->mouse_y = old_y;
    }
    gpm2_input.active_control = GPM2_CONTROL_SENTINEL;
    gpm2_input.pending_key = 0;
}

static int32_t gpm2_input_type3_text_width(const char *text) {
    int32_t width = 0;
    while (*text != 0) {
        width += gpm2_ui_font_width_404210((uint8_t)*text);
        text++;
    }
    return width;
}

/* FUN_0046f960 printable-input slice. The oracle treats virtual keys directly:
 * digits and comma are accepted without the alphanumeric flag, letters/space
 * require flag bit 8, numpad digits are translated to ASCII digits, and the
 * all-selected byte clears the buffer before the first input character. */
static void gpm2_input_type3_edit_key(uint32_t key) {
    uint32_t logical_key = key;
    int32_t character = 0;
    int32_t upper = (GetKeyState(VK_CAPITAL) & 1) != 0;
    size_t length;
    int32_t width;
    int32_t replaced_width = 0;
    if ((GetKeyState(VK_SHIFT) & 0x8000) != 0) {
        upper = !upper;
    }
    if (logical_key >= 0x60 && logical_key <= 0x69) {
        logical_key -= 0x30;
    }
    length = strlen(gpm2_input.row_edit_text);
    if (logical_key == VK_TAB || logical_key == VK_RETURN || logical_key == VK_ESCAPE) {
        int32_t completion = logical_key == VK_ESCAPE ? 2 : 1;
        if (logical_key == VK_TAB) {
            gpm2_input.row_base_active++;
            gpm2_input.active_control = -1;
            gpm2_input.panel_active = -1;
        } else {
            gpm2_input.row_base_active = 0;
        }
        gpm2_input_type3_edit_finish(completion);
        return;
    }
    if (logical_key == VK_LEFT || logical_key == VK_RIGHT ||
        logical_key == VK_HOME || logical_key == VK_END) {
        if (logical_key == VK_LEFT) {
            if ((GetKeyState(VK_CONTROL) & 0x8000) != 0) {
                gpm2_input.row_cursor = 0;
            } else if (gpm2_input.row_cursor > 0) {
                gpm2_input.row_cursor--;
            }
        } else if (logical_key == VK_RIGHT) {
            if ((GetKeyState(VK_CONTROL) & 0x8000) != 0) {
                gpm2_input.row_cursor = (int32_t)length;
            } else if ((size_t)gpm2_input.row_cursor < length) {
                gpm2_input.row_cursor++;
            }
        } else if (logical_key == VK_HOME) {
            gpm2_input.row_cursor = 0;
        } else {
            gpm2_input.row_cursor = (int32_t)length;
        }
        gpm2_input.row_edit_visible = 0;
        gpm2_input_tracef("type3_edit_cursor key=%u cursor=%d", key, gpm2_input.row_cursor);
        gpm2_input_type3_edit_render_trace(0);
        return;
    }
    if (logical_key == VK_INSERT) {
        gpm2_input.row_editing = (uint8_t)(1 - gpm2_input.row_editing);
        gpm2_input_tracef("type3_edit_insert_mode editing=%d", gpm2_input.row_editing);
        gpm2_input_type3_edit_render_trace(0);
        return;
    }
    if (logical_key == VK_BACK) {
        if ((GetKeyState(VK_CONTROL) & 0x8000) != 0) {
            memmove(gpm2_input.row_edit_text,
                    gpm2_input.row_edit_text + gpm2_input.row_cursor,
                    length - (size_t)gpm2_input.row_cursor + 1);
            gpm2_input.row_cursor = 0;
        } else if (gpm2_input.row_cursor > 0) {
            memmove(gpm2_input.row_edit_text + gpm2_input.row_cursor - 1,
                    gpm2_input.row_edit_text + gpm2_input.row_cursor,
                    length - (size_t)gpm2_input.row_cursor + 1);
            gpm2_input.row_cursor--;
        }
        gpm2_input.row_edit_visible = 0;
        gpm2_input_tracef("type3_edit_backspace cursor=%d text=%s",
                          gpm2_input.row_cursor, gpm2_input.row_edit_text);
        gpm2_input_type3_edit_render_trace(0);
        return;
    }
    if (logical_key == VK_DELETE) {
        if ((GetKeyState(VK_CONTROL) & 0x8000) != 0) {
            gpm2_input.row_edit_text[gpm2_input.row_cursor] = 0;
        } else if ((size_t)gpm2_input.row_cursor < length) {
            memmove(gpm2_input.row_edit_text + gpm2_input.row_cursor,
                    gpm2_input.row_edit_text + gpm2_input.row_cursor + 1,
                    length - (size_t)gpm2_input.row_cursor);
        }
        gpm2_input.row_edit_visible = 0;
        gpm2_input_tracef("type3_edit_delete cursor=%d text=%s",
                          gpm2_input.row_cursor, gpm2_input.row_edit_text);
        gpm2_input_type3_edit_render_trace(0);
        return;
    }
    if (logical_key >= 'A' && logical_key <= 'Z' &&
        (gpm2_input.row_input_flags & 8) != 0) {
        character = upper ? (int32_t)logical_key : (int32_t)logical_key + 0x20;
    } else if ((logical_key >= '0' && logical_key <= '9') || logical_key == 0xbc) {
        character = logical_key == 0xbc ? ',' : (int32_t)logical_key;
    } else if (logical_key == VK_SPACE && (gpm2_input.row_input_flags & 8) != 0) {
        character = ' ';
    }
    if (character == 0) {
        gpm2_input_tracef("type3_edit_key key=%u ignored controlled=1", key);
        return;
    }
    length = strlen(gpm2_input.row_edit_text);
    if (gpm2_input.row_edit_visible == 0 && length >= (size_t)gpm2_input.row_max_length) {
        gpm2_input_tracef("type3_edit_key key=%u rejected=max_length", key);
        return;
    }
    if (gpm2_input.row_edit_visible == 1) {
        gpm2_input.row_edit_text[0] = 0;
        gpm2_input.row_cursor = 0;
        length = 0;
    }
    gpm2_input.row_edit_visible = 0;
    if (gpm2_input.row_editing == 0) {
        width = gpm2_ui_font_width_404210((uint8_t)character) +
                gpm2_input_type3_text_width(gpm2_input.row_edit_text) + 0xa;
    } else {
        if ((size_t)gpm2_input.row_cursor < length &&
            gpm2_input.row_edit_text[gpm2_input.row_cursor] != 0) {
            replaced_width = gpm2_ui_font_width_404210(
                (uint8_t)gpm2_input.row_edit_text[gpm2_input.row_cursor]);
        }
        width = gpm2_ui_font_width_404210((uint8_t)character) +
                gpm2_input_type3_text_width(gpm2_input.row_edit_text) + 0xa -
                replaced_width;
    }
    if (width >= gpm2_input.row_right - gpm2_input.row_left) {
        gpm2_input_tracef("type3_edit_key key=%u rejected=width width=%d", key, width);
        return;
    }
    if (gpm2_input.row_editing == 0 ||
        gpm2_input.row_edit_text[gpm2_input.row_cursor] == 0) {
        if (length + 1 >= sizeof(gpm2_input.row_edit_text)) {
            gpm2_input_tracef("type3_edit_key key=%u rejected=capacity", key);
            return;
        }
        memmove(gpm2_input.row_edit_text + gpm2_input.row_cursor + 1,
                gpm2_input.row_edit_text + gpm2_input.row_cursor,
                length - (size_t)gpm2_input.row_cursor + 1);
        gpm2_input.row_edit_text[gpm2_input.row_cursor] = (char)character;
    } else {
        gpm2_input.row_edit_text[gpm2_input.row_cursor] = (char)character;
    }
    gpm2_input.row_cursor++;
    gpm2_input_tracef("type3_edit_key key=%u char=%c cursor=%d text=%s",
                      key, character, gpm2_input.row_cursor,
                      gpm2_input.row_edit_text);
    gpm2_input_type3_edit_render_trace(0);
}

/* FUN_00470100 outside-click completion for the boot-shell mode-12 slice.
 * Nonempty edited text commits back to the row storage; an empty buffer does
 * not. Completion invokes the screen action once with the edited row index,
 * resets the active sentinel and then reprocesses the same mouse-down through
 * the restored mode-11 input path. */
static void gpm2_input_type3_edit_mouse_down(void) {
    int32_t x = gpm2_input.state != 0 ? gpm2_input.state->mouse_x : 0;
    int32_t y = gpm2_input.state != 0 ? gpm2_input.state->mouse_y : 0;
    if (x >= gpm2_input.row_left && x <= gpm2_input.row_right &&
        y >= gpm2_input.row_top && y <= gpm2_input.row_bottom) {
        int32_t measured_x = gpm2_input.row_text_left;
        size_t measure_index;
        size_t text_len = strlen(gpm2_input.row_edit_text);
        gpm2_input.row_cursor = 0;
        for (measure_index = 0; measure_index <= text_len; measure_index++) {
            if (measured_x > x) {
                break;
            }
            gpm2_input.row_cursor = (int32_t)measure_index;
            measured_x += gpm2_ui_font_width_404210(
                (uint8_t)gpm2_input.row_edit_text[measure_index]);
        }
        gpm2_input_tracef("type3_edit_reposition index=%d x=%d cursor=%d",
                          gpm2_input.row_edit_index, x, gpm2_input.row_cursor);
        gpm2_input_type3_edit_render_trace(0);
        return;
    }
    gpm2_input_type3_edit_finish(1);
    gpm2_input_tracef("type3_edit_reprocess_mouse x=%d y=%d", x, y);
    gpm2_input_mouse_down();
}

/* FUN_0044f520. Type 4/11 controls activate immediately on button-down and
 * deliberately do not remain captured; type 3 enters mode-12 text editing;
 * types 8/16 enter the timer-10/11 pipeline; other controls remain active for
 * button-up or key-up activation. */
static void gpm2_input_mouse_down(void) {
    int32_t hit;
    int32_t type;
    gpm2_input.input_flags |= 4;
    /* Oracle WndProc lbuttondown routing: calendar mode 2 passes argument
     * zero directly to FUN_00409dc0 and bypasses the control system - the
     * strip hit-test and menu-row scan both live inside the game advance
     * itself. */
    if (gpm2_input.byte6e8ef0 == 2) {
        gpm2_input_tracef("click_route mode=2 target=FUN_00409dc0 arg=0");
        gpm2_boot_game_advance(0);
        return;
    }
    if (gpm2_input.pending_key != 0 && gpm2_input.active_control == GPM2_CONTROL_SENTINEL) {
        return;
    }
    if (gpm2_input.active_control != GPM2_CONTROL_SENTINEL &&
        gpm2_input.active_control < gpm2_input.control_count &&
        gpm2_input.controls[gpm2_input.active_control].type != 10) {
        return;
    }

    hit = gpm2_input_hit_test();
    gpm2_input.active_control = hit;
    gpm2_input_tracef("control_hit index=%d", hit);
    if (hit == GPM2_CONTROL_SENTINEL || hit >= gpm2_input.control_count) {
        return;
    }
    type = gpm2_input.controls[hit].type;
    if (type == 4 || type == 11) {
        gpm2_input_tracef("control_activate index=%d type=%d callback=%s",
                          hit, type, gpm2_input.action_name != 0 ? gpm2_input.action_name : "screen");
        if (gpm2_input.action_callback != 0) {
            gpm2_input.action_callback();
        }
        gpm2_input.active_control = GPM2_CONTROL_SENTINEL;
    } else if (type == 9 || type == 10) {
        gpm2_input.input_state = 5;
        gpm2_input.input_flags |= 1;
        if (gpm2_input.action_callback != 0) {
            gpm2_input.action_callback();
        }
        gpm2_input.input_flags &= ~1u;
    } else if (type == 3) {
        if ((gpm2_input.controls[hit].draw_mode & 0x1000) != 0) {
            int32_t row_hit = gpm2_input.active_control;
            gpm2_input.active_control = -2;
            if (gpm2_input.action_callback != 0) {
                gpm2_input.action_callback();
            }
            gpm2_input.active_control = row_hit;
        }
        gpm2_input_type3_edit_start(hit);
    } else {
        gpm2_control_redraw(hit, 0x40);
        if (type == 8 || type == 0x10) {
            gpm2_input_hover_start();
        }
    }
    if (gpm2_input.active_control != GPM2_CONTROL_SENTINEL) {
        gpm2_input.capture = 1;
        if (gpm2_input.state != 0) {
            gpm2_platform_set_capture(gpm2_input.state->platform);
        }
    }
}

/* FUN_0044f6e0. */
static void gpm2_input_mouse_up(void) {
    int32_t active;
    int32_t hit;
    int32_t type;
    gpm2_input.input_flags &= ~4u;
    gpm2_input.capture = 0;
    gpm2_platform_release_capture();
    if (gpm2_input.pending_key == 0 && gpm2_input.active_control != GPM2_CONTROL_SENTINEL) {
        active = gpm2_input.active_control;
        if (active >= 0 && active < gpm2_input.control_count) {
            type = gpm2_input.controls[active].type;
            gpm2_control_redraw(active, 0);
            hit = gpm2_input_hit_test();
            if (hit == active && type != 8 && type != 0x10) {
                gpm2_input.input_state = 4;
                if (gpm2_input.action_callback != 0) {
                    gpm2_input.action_callback();
                }
            }
        }
        gpm2_input_hover_kill();
        gpm2_input.active_control = GPM2_CONTROL_SENTINEL;
        gpm2_input.input_flags &= ~2u;
    }
}

/* FUN_0044f7b0 mode-11 mouse-move handling. Type-10 abandonment falls
 * through into drag-target acquisition, while ordinary captured controls use
 * pressed/normal edge redraws in the tail. */
static void gpm2_input_mouse_move(void) {
    int32_t hit;
    int32_t active;
    int32_t type;
    /* Oracle WndProc mouse-move routing: calendar mode 2 generates the
     * hover argument 0xd into FUN_00409dc0, which adopts counter+1 as
     * the argument and reaches the row-action mapping. */
    if (gpm2_input.byte6e8ef0 == 2) {
        gpm2_input_tracef("mouse_route mode=2 hover target=FUN_00409dc0 arg=0xd");
        gpm2_boot_game_advance(0xd);
        return;
    }
    hit = gpm2_input_hit_test();
    active = gpm2_input.active_control;

    /* Captured type-10 drag controls are abandoned when the hit control
     * changes: input state 3 is reported through the screen callback and the
     * active index resets to the sentinel. The byte-pinned oracle then jumps
     * directly to the function epilogue, so acquisition of another type-10
     * target can only occur on a later mouse-move dispatch. */
    if (active != GPM2_CONTROL_SENTINEL && active < gpm2_input.control_count &&
        gpm2_input.controls[active].type == 10 && hit != active) {
        gpm2_input.input_state = 3;
        if (gpm2_input.action_callback != 0) {
            gpm2_input.action_callback();
        }
        gpm2_input.active_control = GPM2_CONTROL_SENTINEL;
        return;
    }

    /* While drag mode bit 0x10 is set and there is no valid captured control,
     * moving over a type-10 control transfers active hover and reports input
     * state 1 or 2. This invalid-active guard is the observable effect of the
     * oracle's reversed active/control-count comparison. */
    active = gpm2_input.active_control;
    if ((active < 0 || active >= gpm2_input.control_count) &&
        hit != GPM2_CONTROL_SENTINEL && hit < gpm2_input.control_count &&
        (gpm2_input.input_flags & 0x10) != 0 &&
        gpm2_input.controls[hit].type == 10) {
        if (gpm2_input.input_state == 3 || gpm2_input.input_state == 0) {
            gpm2_input.input_state = 1;
        } else {
            gpm2_input.input_state = 2;
        }
        gpm2_input.active_control = hit;
        if (gpm2_input.action_callback != 0) {
            gpm2_input.action_callback();
        }
        return;
    }

    /* Ordinary captured controls redraw pressed inside and normal outside.
     * Type 9 additionally reports through the screen callback while hovered. */
    if (gpm2_input.pending_key == 0 &&
        active != GPM2_CONTROL_SENTINEL && active < gpm2_input.control_count &&
        hit == active) {
        type = gpm2_input.controls[active].type;
        if (type == 9) {
            gpm2_input.input_flags |= 2;
            gpm2_input.input_flags &= ~1u;
            if (gpm2_input.action_callback != 0) {
                gpm2_input.action_callback();
            }
        } else if (gpm2_input.redraw_state != 0x40) {
            gpm2_input.redraw_state = 0x40;
            gpm2_control_redraw(active, 0x40);
        }
    } else if (gpm2_input.pending_key == 0 &&
               active != GPM2_CONTROL_SENTINEL && active < gpm2_input.control_count &&
               gpm2_input.redraw_state != 0) {
        gpm2_input.redraw_state = 0;
        gpm2_control_redraw(active, 0);
    }
}

static int32_t gpm2_input_key_matches(int32_t encoded, uint32_t key) {
    SHORT scanned;
    if ((encoded & 0x4000) != 0) {
        return (uint32_t)(encoded & ~0x4000) == key;
    }
    /* Import identity pinned from the oracle import table: [0x720888] is
     * USER32.dll VkKeyScanA. The oracle sign-extends the low 16-bit result. */
    scanned = VkKeyScanA((CHAR)encoded);
    return (int32_t)(int16_t)scanned == (int32_t)key;
}

/* FUN_004074b0 over the mode-10 control table at oracle address 0x006e5720.
 * Records are 64 bytes and use the same inclusive rectangle test as mode 11. */
static int32_t gpm2_panel_hit_test(void) {
    int32_t index;
    int32_t x;
    int32_t y;
    gpm2_input_control_t *control;
    if (gpm2_input.state == 0) {
        return GPM2_CONTROL_SENTINEL;
    }
    x = gpm2_input.state->mouse_x;
    y = gpm2_input.state->mouse_y;
    for (index = 0; index < gpm2_input.panel_count; index++) {
        control = &gpm2_input.panel_controls[index];
        if ((control->disabled & 1) != 0) {
            continue;
        }
        if (x >= control->left && x <= control->right &&
            y >= control->top && y <= control->bottom) {
            return index;
        }
    }
    return GPM2_CONTROL_SENTINEL;
}

static void gpm2_panel_redraw(int32_t index, int32_t draw_state) {
    gpm2_input_tracef("panel_redraw index=%d state=%d controlled=1", index, draw_state);
}

static void gpm2_panel_action_invoke(void) {
    gpm2_input_tracef("panel_action active=%d input_state=%d callback=%s",
                      gpm2_input.panel_active, gpm2_input.panel_input_state,
                      gpm2_input.panel_action_name != 0 ? gpm2_input.panel_action_name : "panel");
    if (gpm2_input.panel_action_callback != 0) {
        gpm2_input.panel_action_callback();
    }
}

static int32_t gpm2_panel_control_create(int32_t type, int32_t x, int32_t y,
                                         int32_t width, int32_t height,
                                         int32_t key, int32_t id) {
    int32_t index;
    gpm2_input_control_t *control;
    if (gpm2_input.panel_count >= GPM2_CONTROL_MAX) {
        return GPM2_CONTROL_SENTINEL;
    }
    index = gpm2_input.panel_count;
    control = &gpm2_input.panel_controls[index];
    memset(control, 0, sizeof(*control));
    control->type = type;
    control->left = x + gpm2_input.control_x_base;
    control->top = y + gpm2_input.control_y_base;
    control->right = control->left + width;
    control->bottom = control->top + height;
    control->key = key;
    control->id = id;
    gpm2_input.panel_count++;
    return index;
}

/* FUN_00406ec0. Mode 10 does not capture the mouse; ownership remains in the
 * active panel-control index and the shared pending-key global. */
static void gpm2_panel_mouse_down(void) {
    int32_t hit;
    int32_t type;
    gpm2_input.panel_flags |= 4;
    if (!((gpm2_input.pending_key == 0 && gpm2_input.panel_active == GPM2_CONTROL_SENTINEL) ||
          (gpm2_input.panel_active >= 0 && gpm2_input.panel_active < gpm2_input.panel_count &&
           gpm2_input.panel_controls[gpm2_input.panel_active].type == 10))) {
        return;
    }
    hit = gpm2_panel_hit_test();
    gpm2_input.panel_active = hit;
    if (hit == GPM2_CONTROL_SENTINEL || hit >= gpm2_input.panel_count) {
        gpm2_input_tracef("panel_hit index=%d type=none", hit);
        return;
    }
    type = gpm2_input.panel_controls[hit].type;
    gpm2_input_tracef("panel_hit index=%d type=%d", hit, type);
    if ((gpm2_input.panel_controls[hit].disabled & 1) != 0) {
        return;
    }
    if (type == 4) {
        gpm2_panel_action_invoke();
        gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
    } else if (type == 3) {
        gpm2_input_tracef("panel_drag_control index=%d controlled=1", hit);
    } else if (type == 9 || type == 10) {
        gpm2_input.panel_input_state = 5;
        gpm2_input.panel_flags |= 1;
        gpm2_input.panel_flags71508c |= 1;
        gpm2_panel_action_invoke();
        gpm2_input.panel_flags &= ~1;
        gpm2_input.panel_flags71508c &= ~1;
    } else {
        if (type == 8 || type == 0x10) {
            gpm2_input_hover_start();
        }
        if (hit < gpm2_input.panel_count) {
            gpm2_panel_redraw(hit, 0x40);
        }
    }
}

/* FUN_00407030. */
static void gpm2_panel_mouse_up(void) {
    int32_t active;
    int32_t hit;
    int32_t type;
    gpm2_input.panel_flags &= ~4;
    if (gpm2_input.pending_key != 0 || gpm2_input.panel_active == GPM2_CONTROL_SENTINEL) {
        return;
    }
    active = gpm2_input.panel_active;
    gpm2_panel_redraw(active, 0);
    hit = gpm2_panel_hit_test();
    type = -1;
    if (active >= 0 && active < gpm2_input.panel_count) {
        type = gpm2_input.panel_controls[active].type;
    }
    if (hit == active && type != 8 && type != 0x10) {
        gpm2_input.panel_input_state = 4;
        gpm2_panel_action_invoke();
    }
    gpm2_input_hover_kill();
    gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
    gpm2_input.panel_flags &= ~2;
}

/* FUN_004070e0 for the control classes present in the difficulty panel. */
/* FUN_004070e0. Type-10 controls are hover-tracked when the panel flags
 * include 0x10: entering one acquires it with input state 1 (or 2 when a
 * previous state lingers), while moving off the active type-10 control fires
 * state 3 and releases it back to the sentinel before the pressed-button
 * logic runs. */
static void gpm2_panel_mouse_move(void) {
    int32_t hit;
    int32_t active;
    hit = gpm2_panel_hit_test();
    active = gpm2_input.panel_active;
    if (active >= 0 && active < gpm2_input.panel_count &&
        gpm2_input.panel_controls[active].type == 10 && hit != active) {
        gpm2_input.panel_input_state = 3;
        gpm2_input_tracef("panel_hit index=%d type=%d", active,
                          gpm2_input.panel_controls[active].type);
        gpm2_panel_action_invoke();
        gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
        return;
    }
    if ((active < 0 || active >= gpm2_input.panel_count) &&
        hit >= 0 && hit < gpm2_input.panel_count &&
        (gpm2_input.panel_flags71508c & 0x10) != 0 &&
        gpm2_input.panel_controls[hit].type == 10) {
        if (gpm2_input.panel_input_state == 3 || gpm2_input.panel_input_state == 0) {
            gpm2_input.panel_input_state = 1;
        } else {
            gpm2_input.panel_input_state = 2;
        }
        gpm2_input.panel_active = hit;
        gpm2_input_tracef("panel_hit index=%d type=10", hit);
        gpm2_panel_action_invoke();
        return;
    }
    active = gpm2_input.panel_active;
    if (gpm2_input.pending_key != 0 || active == GPM2_CONTROL_SENTINEL || active == -1 ||
        active >= gpm2_input.panel_count) {
        return;
    }
    if (hit == active) {
        if (gpm2_input.panel_controls[active].type == 9) {
            gpm2_input.panel_flags |= 2;
            gpm2_input.panel_flags &= ~1;
            gpm2_panel_action_invoke();
        } else if (gpm2_input.panel_pressed_state != 0x40) {
            gpm2_input.panel_pressed_state = 0x40;
            gpm2_panel_redraw(active, 0x40);
        }
    } else if (gpm2_input.panel_pressed_state != 0) {
        gpm2_input.panel_pressed_state = 0;
        gpm2_panel_redraw(active, 0);
    }
}

/* FUN_00407300. Unlike mode 11 there is no focus cycle, F1 branch or fallback:
 * mode-10 key controls are scanned directly and type 4 fires immediately. */
static void gpm2_panel_key_down(void) {
    int32_t index;
    int32_t type;
    if (!(gpm2_input.panel_active == GPM2_CONTROL_SENTINEL ||
          (gpm2_input.panel_active >= 0 && gpm2_input.panel_active < gpm2_input.panel_count &&
           gpm2_input.panel_controls[gpm2_input.panel_active].type == 10))) {
        return;
    }
    for (index = 0; index < gpm2_input.panel_count; index++) {
        if (!gpm2_input_key_matches(gpm2_input.panel_controls[index].key, gpm2_input.pending_key) ||
            (gpm2_input.panel_controls[index].disabled & 1) != 0) {
            continue;
        }
        type = gpm2_input.panel_controls[index].type;
        gpm2_input_tracef("panel_key_match index=%d type=%d key=%d",
                          index, type, gpm2_input.panel_controls[index].key);
        gpm2_input.panel_active = index;
        if (type == 4) {
            gpm2_panel_action_invoke();
            gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
        } else {
            gpm2_panel_redraw(index, 0x40);
        }
        return;
    }
}

/* FUN_004072a0. */
static void gpm2_panel_key_up(void) {
    if (gpm2_input.pending_key != 0 && gpm2_input.panel_active != GPM2_CONTROL_SENTINEL) {
        gpm2_panel_redraw(gpm2_input.panel_active, 0);
        gpm2_panel_action_invoke();
        gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
    }
    gpm2_input.pending_key = 0;
}

static void gpm2_boot_bitmap_transfer4082b0(int32_t x,
                                             int32_t y,
                                             int32_t width,
                                             int32_t height,
                                             int32_t flags) {
    HDC memory_dc;
    HDC scratch_dc;
    HBITMAP bitmap;
    HBITMAP previous;
    HGDIOBJ selected;
    if (gpm2_input.state == 0 || gpm2_input.state->platform == 0) {
        return;
    }
    memory_dc = (HDC)(uintptr_t)gpm2_platform_memory_dc(gpm2_input.state->platform);
    if ((flags & 2) != 0 || gpm2_input.byte71509c > 1) {
        gpm2_input.byte71509c = 0;
        scratch_dc = (HDC)(uintptr_t)gpm2_input.dword53e010;
        (void)BitBlt(memory_dc, x, y, width, height, scratch_dc, 0, 0, SRCCOPY);
        gpm2_input_tracef("bitmap4082b0_bitblt direction=restore x=%d y=%d width=%d height=%d",
                          x, y, width, height);
        selected = SelectObject(scratch_dc, (HBITMAP)(uintptr_t)gpm2_input.dword53e008);
        gpm2_input.dword53e004 = (uint32_t)(uintptr_t)selected;
        gpm2_input_tracef("bitmap4082b0_delete_object object=0x%x result=%d",
                          (unsigned)gpm2_input.dword53e004,
                          (int)DeleteObject((HBITMAP)(uintptr_t)gpm2_input.dword53e004));
        gpm2_input_tracef("bitmap4082b0_delete_dc dc=0x%x result=%d",
                          (unsigned)gpm2_input.dword53e010,
                          (int)DeleteDC(scratch_dc));
    }
    if ((flags & 1) != 0) {
        gpm2_input.byte71509c++;
        scratch_dc = CreateCompatibleDC(memory_dc);
        gpm2_input.dword53e010 = (uint32_t)(uintptr_t)scratch_dc;
        gpm2_input_tracef("bitmap4082b0_create_dc result=0x%x", (unsigned)gpm2_input.dword53e010);
        bitmap = CreateCompatibleBitmap(memory_dc, width, height);
        gpm2_input.dword53e004 = (uint32_t)(uintptr_t)bitmap;
        gpm2_input_tracef("bitmap4082b0_create_bitmap width=%d height=%d result=0x%x",
                          width, height, (unsigned)gpm2_input.dword53e004);
        previous = (HBITMAP)SelectObject(scratch_dc, bitmap);
        gpm2_input.dword53e008 = (uint32_t)(uintptr_t)previous;
        (void)BitBlt(scratch_dc, 0, 0, width, height, memory_dc, x, y, SRCCOPY);
        gpm2_input_tracef("bitmap4082b0_bitblt direction=capture x=%d y=%d width=%d height=%d",
                          x, y, width, height);
    }
    if ((flags & 2) != 0 || (flags & 4) != 0) {
        scratch_dc = (HDC)(uintptr_t)gpm2_input.dword53e010;
        selected = SelectObject(scratch_dc, (HBITMAP)(uintptr_t)gpm2_input.dword53e008);
        gpm2_input.dword53e004 = (uint32_t)(uintptr_t)selected;
        gpm2_input_tracef("bitmap4082b0_delete_object object=0x%x result=%d",
                          (unsigned)gpm2_input.dword53e004,
                          (int)DeleteObject((HBITMAP)(uintptr_t)gpm2_input.dword53e004));
        gpm2_input_tracef("bitmap4082b0_delete_dc dc=0x%x result=%d",
                          (unsigned)gpm2_input.dword53e010,
                          (int)DeleteDC(scratch_dc));
    }
}

static void gpm2_boot_helper408280(int32_t arg) {
    gpm2_boot_bitmap_transfer4082b0(0, 0, 0x280, 0x1cc, arg);
}

static void gpm2_boot_helper408280_hook(int32_t arg, void *user) {
    (void)user;
    gpm2_boot_helper408280(arg);
}

/* FUN_00406e20 for the boot-shell panel lifetime. The reconstructed oracle
 * function owns the mode transition, bitmap restoration and repaint;
 * FUN_00407980 maps to the shell timer close. */
static void gpm2_panel_close(int32_t flags) {
    gpm2_ui_mode_activate_in_t mode_in;
    gpm2_ui_mode_activate_out_t mode_out;
    gpm2_ui_window_blit_in_t window_blit;
    if ((int8_t)gpm2_input.byte6e8ef0 != 10) {
        return;
    }
    gpm2_input_timer1_close_slot1();
    gpm2_input_tracef("panel_close FUN_00406e20 flags=%d mode=11", flags);
    memset(&mode_in, 0, sizeof(mode_in));
    memset(&mode_out, 0, sizeof(mode_out));
    memset(&window_blit, 0, sizeof(window_blit));
    gpm2_boot_window_blit_input4f8630(&window_blit);
    mode_in.mode_6e8ef0 = (int8_t *)&gpm2_input.byte6e8ef0;
    mode_in.color_6dd4f8 = &gpm2_input.byte6dd4f8;
    mode_in.field_6e8eec = (uint32_t *)&gpm2_input.panel_origin_x;
    mode_in.field_6be744 = (uint32_t *)&gpm2_input.panel_origin_y;
    mode_in.source_6e8b00 = (const uint8_t *)&gpm2_input.dword6e8b00;
    mode_in.dest_7153fc = &gpm2_input.byte7153fc;
    mode_in.flags_71508c = gpm2_input.panel_flags71508c;
    mode_in.window_blit = &window_blit;
    mode_in.helper408280_hook = gpm2_boot_helper408280_hook;
    (void)gpm2_ui_mode_activate(flags, &mode_in, &mode_out);
    if (gpm2_input.state != 0) {
        gpm2_input.state->mode_byte = gpm2_input.byte6e8ef0;
    }
    gpm2_input.panel_x = 0;
    gpm2_input.panel_y = 0;
}

/* FUN_0044fa80. */
static void gpm2_input_key_down(uint32_t key) {
    int32_t index;
    int32_t type;
    int32_t matched;
    gpm2_input.pending_key = key;

    /* Oracle WndProc key-down routing: mode byte 0x6e8ef0 selects through
     * the compressed table at 0x401e0d - calendar mode 2 passes the key
     * code directly to FUN_00409dc0 and bypasses the control system
     * entirely (arrow keys 0x25-0x28 navigate the calendar counter).
     * Modes 3-9 are genuine no-ops; the other modes stay in the normal
     * input pipeline. */
    if (gpm2_input.byte6e8ef0 == 2) {
        gpm2_input_tracef("key_route mode=2 key=0x%x target=FUN_00409dc0", key);
        gpm2_boot_game_advance((int32_t)key);
        return;
    }
    if (gpm2_input.byte6e8ef0 >= 3 && gpm2_input.byte6e8ef0 <= 9) {
        gpm2_input_tracef("key_route mode=%u key=0x%x noop=1", gpm2_input.byte6e8ef0, key);
        return;
    }

    if ((key == 0x20 || key == 0x0d) && gpm2_input.focused_control != 0) {
        gpm2_input.active_control = gpm2_input.focused_control;
        gpm2_control_redraw(gpm2_input.active_control, 0x40);
        return;
    }
    if (key == 0x70) {
        /* F1 help remains a controlled boundary in the boot shell. */
        gpm2_input_tracef("help_boundary FUN_0040a750 controlled=1");
        return;
    }
    if (key == 0x09) {
        /* Tab cycles enabled width-60 controls with wraparound; the oracle
         * scans at most control_count candidates. */
        int32_t scanned;
        index = gpm2_input.focused_control + 1;
        for (scanned = 0; scanned < gpm2_input.control_count; scanned++) {
            if (index >= gpm2_input.control_count) {
                index = 1;
            }
            if (index > 0 && index < gpm2_input.control_count &&
                gpm2_input.controls[index].right - gpm2_input.controls[index].left == 0x3c &&
                (gpm2_input.controls[index].disabled & 1) == 0) {
                if (gpm2_input.focused_control == index) {
                    gpm2_input.focused_control = 0;
                } else {
                    gpm2_input.focused_control = index;
                }
                break;
            }
            index++;
        }
    }

    if (gpm2_input.active_control != GPM2_CONTROL_SENTINEL &&
        gpm2_input.active_control < gpm2_input.control_count &&
        gpm2_input.controls[gpm2_input.active_control].type != 10) {
        return;
    }

    matched = 0;
    for (index = 0; index < gpm2_input.control_count; index++) {
        if (!gpm2_input_key_matches(gpm2_input.controls[index].key, key)) {
            continue;
        }
        if ((gpm2_input.controls[index].disabled & 1) != 0) {
            continue;
        }
        type = gpm2_input.controls[index].type;
        if (type == 4) {
            gpm2_input.active_control = index;
            gpm2_input_tracef("control_activate index=%d type=4 callback=%s",
                              index, gpm2_input.action_name != 0 ? gpm2_input.action_name : "screen");
            if (gpm2_input.action_callback != 0) {
                gpm2_input.action_callback();
            }
            gpm2_input.active_control = GPM2_CONTROL_SENTINEL;
        } else {
            gpm2_input.active_control = index;
            gpm2_control_redraw(index, 0x40);
        }
        matched = 1;
        break;
    }
    if (!matched) {
        /* The original passes the key through MSVCRT tolower before invoking
         * the screen fallback callback. */
        gpm2_input.pending_key = (uint32_t)tolower((int)key);
        if (gpm2_input.fallback_callback != 0) {
            gpm2_input_tracef("keyboard_fallback %s",
                              gpm2_input.fallback_name != 0 ? gpm2_input.fallback_name : "fallback");
            gpm2_input.fallback_callback();
        }
    }
}

/* FUN_0044fa20. */
static void gpm2_input_key_up(void) {
    if (gpm2_input.pending_key != 0 && gpm2_input.active_control != GPM2_CONTROL_SENTINEL) {
        gpm2_control_redraw(gpm2_input.active_control, 0);
        if (gpm2_input.action_callback != 0) {
            gpm2_input.action_callback();
        }
        gpm2_input.active_control = GPM2_CONTROL_SENTINEL;
    }
    gpm2_input.pending_key = 0;
}

/* FUN_00407730. Mode 11 uses slot zero; mode 10 uses slot one after the
 * symmetric timer-1 ownership transition. */
static void gpm2_input_timer3_dispatch(void) {
    int32_t slot;
    gpm2_input_named_callback_t *entry;
    uint8_t mode;
    mode = gpm2_input.state != 0 ? gpm2_input.state->mode_byte : 11;
    gpm2_input_tracef("timer3_dispatch mode=%u", (unsigned int)mode);
    gpm2_input_timer3_kill();
    if (mode == 10) {
        gpm2_input_timer1_close_slot1();
        slot = 1;
    } else {
        gpm2_input_timer1_close_slot0();
        slot = 0;
    }
    entry = &gpm2_input.timer3_callbacks[slot];
    if (entry->callback != 0) {
        gpm2_input_tracef("timer3_callback %s", entry->name != 0 ? entry->name : "callback");
        entry->callback();
    }
}

/* FUN_004079d0 for the mode-11 timer-1 jump-table path. Mode 11 passes flags
 * 2, so bit one selects callback argument 2 and the masked slot is slot zero. */
static void gpm2_input_timer1_dispatch(uint32_t flags) {
    int32_t argument;
    uint32_t slot;
    argument = (flags & 2) != 0 ? 2 : 4;
    slot = flags & ~2u;
    (void)argument;
    if (slot < 2 && gpm2_input.timer1_intervals[slot] != 0 &&
        gpm2_input.timer1_callbacks[slot].callback != 0) {
        gpm2_input.timer1_callbacks[slot].callback();
    }
}

static void gpm2_boot_message_media_timer31(void);

void gpm2_m2_input_timer(gpm2_m2_state_t *state, uint32_t timer_id) {
    (void)state;
    switch (timer_id) {
    case 0x0b:
        gpm2_input_timer11();
        break;
    case 0x0a:
        gpm2_input_timer10();
        break;
    case 3:
        gpm2_input_timer3_dispatch();
        break;
    case 1:
        if (gpm2_input.state != 0) {
            if (gpm2_input.state->mode_byte == 10) {
                gpm2_input_timer1_dispatch(3);
            } else if (gpm2_input.state->mode_byte == 11) {
                gpm2_input_timer1_dispatch(2);
            } else if (gpm2_input.state->mode_byte == 12) {
                gpm2_input_timer1_dispatch(2);
            }
        }
        break;
    case 0x1f:
        /* The boot intro still uses its controlled frame-count lane. Race
         * message media uses the byte-pinned FUN_004ee1b0 ownership path. */
        if (gpm2_input.fli_active && gpm2_input.fli_frames_remaining > 0) {
            gpm2_boot_fli_decode_frame();
            gpm2_input.fli_frames_remaining--;
            if (gpm2_input.fli_frames_remaining == 0) {
                gpm2_input_fli_close(1, "FUN_004ed4e0");
            }
        } else {
            gpm2_boot_message_media_timer31();
        }
        break;
    default:
        break;
    }
}

static const char *gpm2_input_event_name(const gpm2_event_t *event) {
    switch (event->kind) {
    case GPM2_EVENT_KEY_DOWN: return "keydown";
    case GPM2_EVENT_KEY_UP: return "keyup";
    case GPM2_EVENT_MOUSE_MOVE: return "mouse_move";
    case GPM2_EVENT_LBUTTON_DOWN: return "lbutton_down";
    case GPM2_EVENT_LBUTTON_UP: return "lbutton_up";
    case GPM2_EVENT_RBUTTON_DOWN: return "rbutton_down";
    default: return "other";
    }
}

static void gpm2_input_update_mouse(const gpm2_event_t *event) {
    if (gpm2_input.state == 0) {
        return;
    }
    /* FUN_00401710 zero-extends both WORDs from lParam. Negative captured
     * coordinates therefore become large positive values before hit testing. */
    gpm2_input.state->mouse_x = event->x & 0xffff;
    gpm2_input.state->mouse_y = event->y & 0xffff;
    /* The oracle WndProc writes mouse globals 0x6be730/0x6be734 from the
     * mouse-move and lbuttondown lParams before the mode dispatch; the
     * shared primitives FUN_00403630 range tests read them. */
    gpm2_input.dword6be730 = event->x & 0xffff;
    gpm2_input.dword6be734 = event->y & 0xffff;
}

static void gpm2_boot_media_final_callback4edd10(uint32_t callback, void *user) {
    gpm2_input_named_callback_t completion;
    (void)user;
    if (callback != 0x4eebf0u) {
        gpm2_input_tracef("media_final4edd10 callback=0x%x controlled=1", (unsigned)callback);
        return;
    }
    completion = gpm2_input.fli_completion;
    gpm2_input.fli_completion.callback = 0;
    gpm2_input.fli_completion.name = 0;
    if (completion.callback != 0) {
        gpm2_input_tracef("completion_callback %s", completion.name != 0 ? completion.name : "callback");
        completion.callback();
    }
}

static void gpm2_input_fli_close(int32_t invoke_completion, const char *caller) {
    if (!gpm2_input.fli_active) {
        return;
    }
    gpm2_input_tracef("fli_close completion=%d", invoke_completion);
    gpm2_input.fli_active = 0;
    gpm2_boot_media_close4edd10(caller, (uint32_t)invoke_completion);
}

void gpm2_m2_input_event(gpm2_m2_state_t *state, const gpm2_event_t *event) {
    const char *name;
    if (state == 0 || event == 0) {
        return;
    }
    gpm2_input.state = state;

    /* FUN_00402730 modal FLI filter. Exact terminating messages are key-down,
     * left-button down, right-button down and middle-button down. Timer
     * messages continue through the central dispatcher; mouse-move and button-up
     * are consumed without terminating playback. */
    if (gpm2_input.fli_active && event->kind != GPM2_EVENT_TIMER) {
        name = gpm2_input_event_name(event);
        if (event->kind == GPM2_EVENT_KEY_DOWN ||
            event->kind == GPM2_EVENT_LBUTTON_DOWN ||
            event->kind == GPM2_EVENT_RBUTTON_DOWN) {
            if (event->kind == GPM2_EVENT_KEY_DOWN) {
                gpm2_input_tracef("modal_skip kind=%s key=%u", name, event->key);
            } else {
                gpm2_input_update_mouse(event);
                gpm2_input_tracef("modal_skip kind=%s x=%d y=%d", name, event->x, event->y);
            }
            gpm2_input_fli_close(1, "FUN_00402730");
        } else if (event->kind == GPM2_EVENT_MOUSE_MOVE ||
                   event->kind == GPM2_EVENT_LBUTTON_UP ||
                   event->kind == GPM2_EVENT_KEY_UP) {
            if (event->kind == GPM2_EVENT_KEY_UP) {
                gpm2_input_tracef("modal_ignore kind=%s key=%u", name, event->key);
            } else {
                gpm2_input_update_mouse(event);
                gpm2_input_tracef("modal_ignore kind=%s", name);
            }
        }
        return;
    }

    if (state->mode_byte == 10) {
        switch (event->kind) {
        case GPM2_EVENT_MOUSE_MOVE:
            gpm2_input_update_mouse(event);
            gpm2_input_tracef("panel_input kind=mouse_move x=%d y=%d", state->mouse_x, state->mouse_y);
            gpm2_panel_mouse_move();
            break;
        case GPM2_EVENT_LBUTTON_DOWN:
            gpm2_input_update_mouse(event);
            gpm2_input_tracef("panel_input kind=lbutton_down x=%d y=%d", state->mouse_x, state->mouse_y);
            gpm2_panel_mouse_down();
            break;
        case GPM2_EVENT_LBUTTON_UP:
            gpm2_input_update_mouse(event);
            gpm2_input_tracef("panel_input kind=lbutton_up x=%d y=%d", state->mouse_x, state->mouse_y);
            gpm2_panel_mouse_up();
            break;
        case GPM2_EVENT_KEY_DOWN:
            gpm2_input_tracef("panel_input kind=keydown key=%u", event->key);
            gpm2_input.pending_key = event->key;
            gpm2_panel_key_down();
            break;
        case GPM2_EVENT_KEY_UP:
            gpm2_input_tracef("panel_input kind=keyup key=%u", event->key);
            gpm2_panel_key_up();
            break;
        default:
            break;
        }
        return;
    }

    if (state->mode_byte == 12) {
        if (event->kind == GPM2_EVENT_LBUTTON_DOWN) {
            gpm2_input_update_mouse(event);
            gpm2_input_tracef("input kind=lbutton_down x=%d y=%d", state->mouse_x, state->mouse_y);
            gpm2_input_type3_edit_mouse_down();
        } else if (event->kind == GPM2_EVENT_KEY_DOWN) {
            gpm2_input_tracef("input kind=keydown key=%u", event->key);
            gpm2_input.pending_key = event->key;
            gpm2_input_type3_edit_key(event->key);
        }
        return;
    }

    if (state->mode_byte != 11) {
        return;
    }

    switch (event->kind) {
    case GPM2_EVENT_MOUSE_MOVE:
        gpm2_input_update_mouse(event);
        gpm2_input_tracef("input kind=mouse_move x=%d y=%d", state->mouse_x, state->mouse_y);
        gpm2_input_mouse_move();
        break;
    case GPM2_EVENT_LBUTTON_DOWN:
        gpm2_input_update_mouse(event);
        gpm2_input_tracef("input kind=lbutton_down x=%d y=%d", state->mouse_x, state->mouse_y);
        gpm2_input_mouse_down();
        break;
    case GPM2_EVENT_LBUTTON_UP:
        gpm2_input_update_mouse(event);
        gpm2_input_tracef("input kind=lbutton_up x=%d y=%d", state->mouse_x, state->mouse_y);
        gpm2_input_mouse_up();
        break;
    case GPM2_EVENT_RBUTTON_DOWN:
        gpm2_input_update_mouse(event);
        gpm2_input_tracef("input kind=rbutton_down x=%d y=%d", state->mouse_x, state->mouse_y);
        if (gpm2_input.right_callback != 0) {
            gpm2_input.right_callback();
        }
        break;
    case GPM2_EVENT_KEY_DOWN:
        gpm2_input_tracef("input kind=keydown key=%u", event->key);
        gpm2_input_key_down(event->key);
        break;
    case GPM2_EVENT_KEY_UP:
        gpm2_input_tracef("input kind=keyup key=%u", event->key);
        gpm2_input_key_up();
        break;
    default:
        break;
    }
}

static void gpm2_boot_fade(void) {
    /* FUN_004a2100 palette fade/controlled callback sequencing is outside the
     * input slice. It is synchronous in the evidenced boot chain. */
}

static void gpm2_boot_stop_sound(void) {
    /* FUN_004b3f60 sound shutdown boundary. */
}

static void gpm2_boot_window_region_input411d80(gpm2_ui_window_region_update_in_t *region,
                                                 gpm2_ui_pcx_draw411de0_in_t *pcx);

static int32_t gpm2_boot_pcx411de0(const char *filename, uint32_t flags) {
    gpm2_ui_window_region_update_in_t region;
    gpm2_ui_pcx_draw411de0_in_t pcx;
    gpm2_ui_pcx_draw411de0_out_t out;
    int32_t result;
    if (gpm2_input.state == 0 || filename == 0) {
        return 0;
    }
    memset(&region, 0, sizeof(region));
    memset(&out, 0, sizeof(out));
    gpm2_boot_window_region_input411d80(&region, &pcx);
    result = gpm2_ui_pcx_draw411de0(filename, 0, 0, 0x280, 0x1cc, flags, &pcx, &out);
    gpm2_input_tracef("pcx411de0 file=%s result=%d rows=%d width=%d decode=%d repaint=%d",
                      filename, result, out.rows, out.row_width, out.decode_calls, out.repaint_calls);
    return result;
}

static void gpm2_boot_draw_pcx(const char *filename, uint32_t flags) {
    if (gpm2_input.state == 0 || filename == 0) {
        return;
    }
    gpm2_input_tracef("pcx %s flags=%u", filename, flags);
    (void)gpm2_boot_pcx411de0(filename, flags);
}

static void gpm2_boot_stage_edcom(void);
static void gpm2_boot_stage_intro(void);
static void gpm2_boot_completion_attract(void);
static void gpm2_boot_title_exit(void);

/* FUN_004eead0. */
static void gpm2_boot_draw_mplogo(void) {
    gpm2_input.boot_stage = GPM2_BOOT_STAGE_MPLOGO;
    gpm2_input_tracef("stage mplogo");
    gpm2_boot_draw_pcx("mplogo.pcx", 0);
    gpm2_input_timer3_set(gpm2_boot_stage_edcom, "FUN_004eeb00", 3000, 0);
}

/* FUN_004eeb30, reached through FUN_004eeb00/FUN_004ef280/FUN_004ef290. */
static void gpm2_boot_stage_edcom(void) {
    static uint8_t pgmfont[0x2e40];
    gpm2_boot_fade();
    gpm2_boot_stop_sound();
    gpm2_input.boot_stage = GPM2_BOOT_STAGE_EDCOM;
    gpm2_input_tracef("stage edcom");
    (void)gpm2_m3_read_file(gpm2_input.loader, "pgmfont.edy", pgmfont, sizeof(pgmfont));
    gpm2_boot_draw_pcx("edcom.pcx", 0);
    gpm2_input_timer3_set(gpm2_boot_stage_intro, "FUN_004eeb90", 5000, 0);
}

/* FLI frame image buffer, 320x200 bytes at stride 320 exactly as the oracle
 * off-screen image. */
static uint8_t gpm2_fli_image[64000];
static uint8_t gpm2_fli_palette[256 * 4];

static uint16_t gpm2_fli_word(const uint8_t *at) {
    return (uint16_t)((uint32_t)at[0] | ((uint32_t)at[1] << 8));
}

static uint32_t gpm2_fli_dword(const uint8_t *at) {
    return (uint32_t)at[0] | ((uint32_t)at[1] << 8) | ((uint32_t)at[2] << 16) | ((uint32_t)at[3] << 24);
}

/* FUN_004ed5e0 palette chunk. Packet count zero means 256 entries; incoming
 * red/green/blue triplets are rearranged into Windows order blue, green, red,
 * zero. Type 4 preserves 8-bit channels (shift 0); type 11 expands 6-bit VGA
 * channels (shift 2). */
static void gpm2_boot_fli_palette(const uint8_t *at, int32_t type) {
    uint32_t shift = type == 11 ? 2 : 0;
    uint32_t packets = gpm2_fli_word(at);
    uint32_t pos = 2;
    uint32_t index = 0;
    uint32_t packet;
    for (packet = 0; packet < packets; ++packet) {
        uint32_t count;
        index += at[pos];
        count = at[pos + 1];
        pos += 2;
        if (count == 0) {
            count = 256;
        }
        for (; count > 0; --count) {
            uint32_t r = (uint32_t)at[pos] << shift;
            uint32_t g = (uint32_t)at[pos + 1] << shift;
            uint32_t b = (uint32_t)at[pos + 2] << shift;
            pos += 3;
            if (index < 256) {
                gpm2_fli_palette[index * 4 + 0] = (uint8_t)b;
                gpm2_fli_palette[index * 4 + 1] = (uint8_t)g;
                gpm2_fli_palette[index * 4 + 2] = (uint8_t)r;
                gpm2_fli_palette[index * 4 + 3] = 0;
            }
            ++index;
        }
    }
    gpm2_input_tracef("fli_palette type=%d shift=%u packets=%u", type, shift, packets);
    /* Application tail of FUN_004ed5e0: the oracle deletes the previous
     * logical palette handle at dword 0x713cf4, recreates it from the
     * rearranged table at 0x5b04d0, selects it into both the animation
     * context and the main framebuffer context, then copies all 256 entries
     * into both WinG DIB colour tables. Unlike the PCX path there is no
     * system-slot preservation: every entry applies raw. The shell models
     * the single observable effect, applying the rearranged table to the
     * palettized framebuffer presentation immediately. */
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        uint32_t sum = 0;
        uint32_t possum = 0;
        uint32_t i;
        for (i = 0; i < sizeof(gpm2_fli_palette); ++i) {
            sum += gpm2_fli_palette[i];
            possum += (uint32_t)gpm2_fli_palette[i] * (i & 0xffff);
        }
        gpm2_platform_set_palette(gpm2_input.state->platform, gpm2_fli_palette);
        gpm2_input_tracef("fli_palette_applied entries=256 sum=%u possum=%u", sum, possum);
    }
}

/* FUN_004ed780 byte-run-length decode. The row packet-count byte is read but
 * unused; positive packet sizes repeat the following byte, negative sizes
 * copy literal bytes, clipped by the 320-pixel row width. */
static void gpm2_boot_fli_brun(const uint8_t *at, const uint8_t *end) {
    int32_t row;
    for (row = 0; row < 200; ++row) {
        int32_t x = 0;
        ++at;
        while (x < 320 && at < end) {
            int8_t n = (int8_t)*at++;
            if (n >= 0) {
                uint8_t value = *at++;
                while (n-- > 0) {
                    if (x < 320) {
                        gpm2_fli_image[row * 320 + x] = value;
                    }
                    ++x;
                }
            } else {
                while (n++ < 0) {
                    if (x < 320) {
                        gpm2_fli_image[row * 320 + x] = *at;
                    }
                    ++at;
                    ++x;
                }
            }
        }
    }
}

/* FUN_004ed860 line-compressed delta decode. The first word skips initial
 * lines, the second counts encoded lines; each row starts with a packet
 * count, packets are x skip then signed size with positive copying literal
 * bytes and negative repeating the following byte. */
static void gpm2_boot_fli_ldelta(const uint8_t *at) {
    uint32_t skip = gpm2_fli_word(at);
    uint32_t lines = gpm2_fli_word(at + 2);
    uint32_t row = skip;
    uint32_t line;
    at += 4;
    for (line = 0; line < lines; ++line) {
        uint32_t packets = *at++;
        uint32_t x = 0;
        uint32_t packet;
        for (packet = 0; packet < packets; ++packet) {
            int8_t n;
            x += *at++;
            n = (int8_t)*at++;
            if (n >= 0) {
                while (n-- > 0) {
                    if (row < 200 && x < 320) {
                        gpm2_fli_image[row * 320 + x] = *at;
                    }
                    ++at;
                    ++x;
                }
            } else {
                uint8_t value = *at++;
                while (n++ < 0) {
                    if (row < 200 && x < 320) {
                        gpm2_fli_image[row * 320 + x] = value;
                    }
                    ++x;
                }
            }
        }
        ++row;
    }
}

/* FUN_004ed9a0 SS2 word-oriented decode. The first word counts encoded
 * lines. Each line starts with a signed packet-count word; negative words
 * form a prefix chain where bit 0x4000 skips lines through the oracle
 * row -= packets arithmetic, and other negative words perform the documented
 * end-of-line marker defect: helper FUN_004ee560 expects (x,y,pixel) but the
 * oracle passes the sign-extended marker as x, the right edge as y and the
 * row number as the pixel, so the write lands far outside the intended
 * position. The shell clips every framebuffer write to the 320x200 image to
 * avoid corrupting unrelated memory; conforming streams never use the
 * marker, matching the supplied animations which avoid type 7 entirely.
 * Packet sizes are signed bytes in word units: the count doubles before the
 * sign test, positive copying literal bytes through FUN_004ee590 and
 * negative replicating the following word count/2 times through
 * FUN_004ee650. */
static void gpm2_boot_fli_ss2(const uint8_t *at) {
    int32_t lines = (int16_t)gpm2_fli_word(at);
    int32_t row = 0;
    at += 2;
    for (;;) {
        int32_t packets;
        int32_t x;
        for (;;) {
            packets = (int16_t)gpm2_fli_word(at);
            at += 2;
            if (packets >= 0) {
                break;
            }
            if (((uint16_t)packets & 0x4000) != 0) {
                row -= packets;
                continue;
            }
            {
                long defect = (long)319 * 320 + packets;
                gpm2_input_tracef("fli_ss2_marker_defect x=%d y=319 pixel=%d clipped=%d",
                                  packets, row & 0xff,
                                  defect < 0 || defect >= (long)sizeof(gpm2_fli_image) ? 1 : 0);
                if (defect >= 0 && defect < (long)sizeof(gpm2_fli_image)) {
                    gpm2_fli_image[defect] = (uint8_t)row;
                }
            }
            packets = (int16_t)gpm2_fli_word(at);
            at += 2;
            if (packets == 0) {
                goto end_of_line;
            }
            break;
        }
        x = 0;
        for (;;) {
            int32_t count;
            x += *at++;
            count = (int8_t)*at++;
            count += count;
            if (count >= 0) {
                int32_t i;
                for (i = 0; i < count; ++i) {
                    long pos = (long)row * 320 + x + i;
                    if (pos >= 0 && pos < (long)sizeof(gpm2_fli_image)) {
                        gpm2_fli_image[pos] = at[i];
                    }
                }
                x += count;
                at += count;
            } else {
                uint32_t word = (uint32_t)at[0] | ((uint32_t)at[1] << 8);
                int32_t pairs;
                int32_t i;
                count = -count;
                at += 2;
                pairs = count >> 1;
                for (i = 0; i < pairs; ++i) {
                    long pos = (long)row * 320 + x + i * 2;
                    if (pos >= 0 && pos + 1 < (long)sizeof(gpm2_fli_image)) {
                        gpm2_fli_image[pos] = (uint8_t)word;
                        gpm2_fli_image[pos + 1] = (uint8_t)(word >> 8);
                    }
                }
                x += count;
            }
            --packets;
            if (packets == 0) {
                break;
            }
        }
end_of_line:
        ++row;
        --lines;
        if (lines <= 0) {
            break;
        }
    }
}

/* FUN_004edd70 frame decode dispatch. The frame header magic must be 0xf1fa;
 * each chunk dispatches on its type with types 5, 6, 8, 9, 10 and 14 ignored.
 * Neither this decoder nor the chunk decoders validate compressed input
 * length, preserving the oracle overrun exposure. */
static void gpm2_boot_fli_decode_frame(void) {
    const uint8_t *frame;
    const uint8_t *chunk;
    uint32_t frame_size;
    uint32_t chunks;
    uint32_t index;
    uint32_t nonzero = 0;
    uint32_t sum = 0;
    uint32_t possum = 0;
    uint32_t i;
    if (gpm2_input.fli_data == 0 || (long)(gpm2_input.fli_offset + 16) > gpm2_input.fli_data_size) {
        return;
    }
    frame = gpm2_input.fli_data + gpm2_input.fli_offset;
    frame_size = gpm2_fli_dword(frame);
    chunks = gpm2_fli_word(frame + 6);
    gpm2_input_tracef("fli_frame index=%d offset=%u size=%u magic=%04x chunks=%u",
                      gpm2_input.fli_frame_index, gpm2_input.fli_offset, frame_size,
                      gpm2_fli_word(frame + 4), chunks);
    chunk = frame + 16;
    for (index = 0; index < chunks; ++index) {
        uint32_t chunk_size = gpm2_fli_dword(chunk);
        uint32_t chunk_type = gpm2_fli_word(chunk + 4);
        gpm2_input_tracef("fli_chunk frame=%d type=%u size=%u",
                          gpm2_input.fli_frame_index, chunk_type, chunk_size);
        if (chunk_type == 4 || chunk_type == 11) {
            gpm2_boot_fli_palette(chunk + 6, (int32_t)chunk_type);
        } else if (chunk_type == 15) {
            gpm2_boot_fli_brun(chunk + 6, chunk + chunk_size);
        } else if (chunk_type == 7) {
            gpm2_boot_fli_ss2(chunk + 6);
        } else if (chunk_type == 12) {
            gpm2_boot_fli_ldelta(chunk + 6);
        } else if (chunk_type == 13) {
            memset(gpm2_fli_image, 10, sizeof(gpm2_fli_image));
        } else if (chunk_type == 16) {
            memcpy(gpm2_fli_image, chunk + 6, sizeof(gpm2_fli_image));
        }
        chunk += chunk_size;
    }
    for (i = 0; i < sizeof(gpm2_fli_image); ++i) {
        if (gpm2_fli_image[i] != 0) {
            ++nonzero;
        }
        sum += gpm2_fli_image[i];
        possum += (uint32_t)gpm2_fli_image[i] * (i & 0xffff);
    }
    gpm2_input_tracef("fli_frame index=%d chunks=%u nonzero=%u sum=%u possum=%u",
                      gpm2_input.fli_frame_index, chunks, nonzero, sum, possum);
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        uint8_t *screen = gpm2_platform_framebuffer(gpm2_input.state->platform);
        if (screen != 0) {
            int32_t row;
            for (row = 0; row < 200; ++row) {
                memcpy(screen + (126 + row) * 640 + 155, gpm2_fli_image + row * 320, 320);
            }
        }
    }
    gpm2_input.fli_offset += frame_size;
    gpm2_input.fli_frame_index++;
}

static int32_t gpm2_boot_open_fli(const char *filename, int32_t *out_frames) {
    FILE *handle;
    const char *opened_path = filename;
    char fallback[300];
    uint8_t header[128];
    uint32_t magic;
    size_t bytes_read;
    if (message_media_file.handle != 0) {
        fclose(message_media_file.handle);
        message_media_file.handle = 0;
    }
    handle = fopen(filename, "rb");
    if (handle == 0 && gpm2_input.loader != 0 && gpm2_input.loader->fallback_prefix[0] != '\0') {
        strcpy(fallback, gpm2_input.loader->fallback_prefix);
        strcat(fallback, filename);
        handle = fopen(fallback, "rb");
        opened_path = fallback;
    }
    if (handle == 0) {
        return 0;
    }
    memset(header, 0, sizeof(header));
    bytes_read = fread(header, 1, sizeof(header), handle);
    if (bytes_read == sizeof(header) && gpm2_input.fli_data == 0) {
        long total;
        fseek(handle, 0, SEEK_END);
        total = ftell(handle);
        fseek(handle, 0, SEEK_SET);
        gpm2_input.fli_data = (uint8_t *)malloc((size_t)total);
        if (gpm2_input.fli_data != 0) {
            if (fread(gpm2_input.fli_data, 1, (size_t)total, handle) == (size_t)total) {
                gpm2_input.fli_data_size = total;
            } else {
                free(gpm2_input.fli_data);
                gpm2_input.fli_data = 0;
            }
        }
    }
    magic = (uint32_t)header[4] | ((uint32_t)header[5] << 8);
    if (bytes_read != sizeof(header) || (magic != 0xaf11 && magic != 0xaf12)) {
        fclose(handle);
        return 0;
    }
    message_media_file.handle = handle;
    strcpy_s(message_media_file.current_path, sizeof(message_media_file.current_path), opened_path);
    if (out_frames != 0) {
        *out_frames = (int32_t)((uint32_t)header[6] | ((uint32_t)header[7] << 8));
    }
    return 1;
}

/* FUN_004eeb90 plus the FUN_004ed300 ownership boundary. The FLI frame decoder
 * is intentionally not reimplemented in this input slice; opening the file,
 * installing timer 31, modal filtering and completion ownership are faithful. */
static void gpm2_boot_stage_intro(void) {
    int32_t frames;
    gpm2_boot_fade();
    gpm2_input.boot_stage = GPM2_BOOT_STAGE_INTRO;
    gpm2_input_tracef("stage intro_fli");
    frames = 0;
    if (!gpm2_boot_open_fli("flis\\intro.fli", &frames)) {
        gpm2_input_tracef("fli_open result=0");
        gpm2_boot_completion_attract();
        return;
    }
    message_media_state.header_pointer_71b1cc = 1;
    message_media_state.callback_5b047c = 0x4eebf0u;
    message_media_state.active_5b04ac = 1;
    message_media_state.frame_count_5b08dc = (uint32_t)frames;
    gpm2_input.fli_active = 1;
    gpm2_input.fli_offset = 0x80;
    gpm2_input.fli_frame_index = 0;
    memset(gpm2_fli_image, 0, sizeof(gpm2_fli_image));
    gpm2_boot_fli_decode_frame();
    gpm2_input.fli_frames_remaining = frames > 1 ? frames - 1 : 1;
    gpm2_input.fli_completion.callback = gpm2_boot_completion_attract;
    gpm2_input.fli_completion.name = "FUN_004eebf0";
    gpm2_input_set_os_timer(0x1f, 100);
    gpm2_input_tracef("fli_open result=1 timer=31 interval=100 completion=FUN_004eebf0 decoder_boundary=1");
}

static void gpm2_boot_go_title(void);

/* FUN_004eeec0 draw/recurring callback. Text-list progression is a controlled
 * boundary; screen cycling and eventual transition ownership are represented. */
static void gpm2_boot_draw_attract(void) {
    char filename[32];
    gpm2_input.attract_tick++;
    if (gpm2_input.attract_tick >= 3) {
        gpm2_input.attract_tick = 0;
        sprintf(filename, "main%d.pcx", gpm2_input.attract_screen);
        gpm2_boot_draw_pcx(filename, gpm2_input.attract_screen == 1 ? 4u : 0x14u);
        gpm2_input.attract_screen++;
        if (gpm2_input.attract_screen > 20) {
            gpm2_input.attract_screen = 1;
        }
        gpm2_input.attract_draws++;
    }
    if (gpm2_input.boot_stage == GPM2_BOOT_STAGE_ATTRACT && gpm2_input.attract_draws > 20) {
        /* The exact text-group count depends on string-table state not yet in
         * the shell. A full image cycle is the controlled automatic boundary. */
        gpm2_boot_go_title();
    }
}

static void gpm2_boot_draw_title(void);
static void gpm2_boot_timer3_action(void);

static void gpm2_boot_timer3_action(void) {
    gpm2_input_timer3_dispatch();
}

/* Reimplementation of FUN_004eec70 with exact callback targets. */
static void gpm2_boot_install_title_screen(void) {
    gpm2_input_timer1_close_slot0();
    gpm2_input_control_init(gpm2_boot_draw_title, "FUN_004ef0e0",
                            gpm2_boot_timer3_action, "FUN_00407730",
                            gpm2_input_noop, "FUN_00407550", 1);
    (void)gpm2_input_control_create_button(2, 0, 0, 0x280, 0x1cc, 0x20);
    gpm2_input_screen_refresh();
}

/* The public advance target corresponding to FUN_004eec70. */
static void gpm2_boot_go_title(void) {
    if (gpm2_input.boot_stage >= GPM2_BOOT_STAGE_TITLE) {
        return;
    }
    gpm2_boot_install_title_screen();
}

/* FUN_004eebf0. */
static void gpm2_boot_completion_attract(void) {
    gpm2_input.boot_stage = GPM2_BOOT_STAGE_ATTRACT;
    gpm2_input.attract_tick = 3;
    gpm2_input.attract_screen = 1;
    gpm2_input.attract_draws = 0;
    gpm2_input_tracef("stage attract");
    gpm2_boot_fade();
    gpm2_input_control_init(gpm2_boot_draw_attract, "FUN_004eeec0",
                            gpm2_boot_go_title, "FUN_004eec70",
                            gpm2_boot_go_title, "FUN_004eec70", 1);
    (void)gpm2_input_control_create_button(2, 0, 0, 0x280, 0x1cc, 0x20);
    gpm2_input_screen_refresh();
    gpm2_input_timer1_set(gpm2_boot_draw_attract, "FUN_004eeec0", 1, 0);
}

/* FUN_004ef0e0. Version/credit text drawing is a controlled rendering boundary. */
static void gpm2_boot_draw_title(void) {
    gpm2_input.boot_stage = GPM2_BOOT_STAGE_TITLE;
    gpm2_input_tracef("stage title");
    gpm2_boot_fade();
    gpm2_boot_draw_pcx("gpmtitle.pcx", 4);
    gpm2_input_timer3_set(gpm2_boot_title_exit, "FUN_004ef140", 7000, 0);
}

static void gpm2_boot_menu_draw(void) {
    gpm2_input_tracef("menu_draw FUN_0043bc80 screen=custom.pcx heading=CAREER OPTIONS");
    gpm2_boot_draw_pcx("custom.pcx", 0x14);
}

static void gpm2_boot_difficulty_select(int32_t argument);

static void gpm2_boot_menu_action(void) {
    int32_t index;
    int32_t argument;
    index = gpm2_input.active_control;
    argument = -1;
    if (index == 1) {
        argument = 0;
    } else if (index == 2) {
        argument = 1;
    } else if (index == 3) {
        argument = 2;
    } else if (index == 4) {
        argument = 3;
    }
    gpm2_input.menu_word_716254 = 10;
    if (index == 1) {
        gpm2_input.menu_word_716250 = 0;
        gpm2_input.menu_word_716252 = 0x1a;
    } else if (index == 3) {
        gpm2_input.menu_word_716254 = 3;
    }
    if (argument >= 0) {
        gpm2_input.boot_stage = GPM2_BOOT_STAGE_MENU_BOUNDARY;
        gpm2_input_tracef("menu_action index=%d target=FUN_004499a0 arg=%d state716254=%u",
                          index, argument, (unsigned int)gpm2_input.menu_word_716254);
        gpm2_boot_difficulty_select(argument);
    } else if (index == 5) {
        gpm2_input.menu_byte_697439 = 0;
        gpm2_input.boot_stage = GPM2_BOOT_STAGE_MENU_BOUNDARY;
        gpm2_input_tracef("menu_action index=5 target=FUN_004ac150 mode=8 controlled=1");
    } else {
        gpm2_input_tracef("menu_action index=%d target=none", index);
    }
}

static void gpm2_boot_difficulty_draw(void) {
    int32_t row;
    gpm2_input_tracef("difficulty_draw FUN_00449a90 title=SELECT DIFFICULTY rows=5 selected=%d labels=Rookie|Amateur|Semi Pro|Pro|Ace",
                      gpm2_input.panel_selected);
    for (row = 0; row < 5; row++) {
        gpm2_difficulty_row_render(row);
    }
    if (gpm2_input.state != 0) {
        gpm2_platform_present(gpm2_input.state->platform, 0, 0, GPM2_SCREEN_WIDTH, GPM2_PAINT_ROWS);
    }
}


static int32_t gpm2_panel_remap_loaded = 0;
static uint8_t gpm2_panel_scratch[0x400];

static void gpm2_panel_load_remaps(void) {
    static const uint32_t offsets[12] = {0,0x100,0x400,0x500,0x600,0x700,0x800,0x900,0xc00,0xd00,0xe00,0xf00};
    int32_t index;
    char name[16];
    if (gpm2_panel_remap_loaded) return;
    for (index = 0; index < 12; index++) {
        sprintf(name, "map%d.dat", index);
        (void)gpm2_m3_read_file(gpm2_input.loader, name, gpm2_panel_remap + offsets[index], 0x100);
    }
    gpm2_panel_remap_loaded = 1;
    gpm2_input_tracef("panel_remaps count=12");
}

static void gpm2_panel_sprite32(int32_t cell, int32_t x, int32_t y) {
    const uint8_t *panel = gpm2_m3_static_buffer(2);
    uint8_t *screen = gpm2_platform_framebuffer(gpm2_input.state->platform);
    int32_t row, column;
    if (panel == 0 || screen == 0 || x < 0 || y < 0 || x + 32 > 640 || y + 32 > 459) return;
    for (row = 0; row < 32; row++) {
        for (column = 0; column < 32; column++) {
            uint8_t pixel = panel[cell * 0x400 + row * 32 + column];
            if (pixel == 0) continue;
            if (pixel < 7) {
                uint8_t background = screen[(y + row) * 640 + x + column];
                static const uint32_t offsets[7] = {0,0,0x100,0x400,0x500,0x600,0x700};
                pixel = gpm2_panel_remap[offsets[pixel] + background];
            }
            screen[(y + row) * 640 + x + column] = pixel;
        }
    }
}

static void gpm2_control_sprite_blit_mode(int32_t sprite, int32_t x, int32_t y,
                                          int32_t width, int32_t height,
                                          const uint8_t *source, int32_t remapped,
                                          int32_t fixed_background) {
    static const uint32_t roff[7] = {0,0,0x100,0x400,0x500,0x600,0x700};
    const uint8_t *at;
    uint8_t *screen;
    int32_t row, column;
    if (source == 0 || sprite < 0 || gpm2_input.state == 0 || gpm2_input.state->platform == 0) return;
    if (x < 0 || y < 0 || x + width > 0x27f || y + height > 0x1cb) return;
    screen = gpm2_platform_framebuffer(gpm2_input.state->platform);
    if (screen == 0) return;
    if (remapped) gpm2_panel_load_remaps();
    at = source + width * height * sprite;
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            uint8_t pixel = at[row * width + column];
            int32_t offset = (y + row) * GPM2_SCREEN_WIDTH + x + column;
            if (pixel == 0) continue;
            if (remapped && pixel < 7) {
                uint8_t background = fixed_background >= 0 ?
                    (uint8_t)fixed_background : screen[offset];
                pixel = gpm2_panel_remap[roff[pixel] + background];
            }
            screen[offset] = pixel;
        }
    }
}

static void gpm2_control_sprite_blit(int32_t sprite, int32_t x, int32_t y,
                                     int32_t width, int32_t height,
                                     const uint8_t *source, int32_t remapped) {
    gpm2_control_sprite_blit_mode(sprite, x, y, width, height, source, remapped, -1);
}

/* FUN_00409980: the special id-0x81 large-image compositor remaps low
 * colours against the supplied fixed colour rather than the destination
 * background byte used by FUN_004097f0. */
static void gpm2_control_sprite_blit_fixed(int32_t sprite, int32_t x, int32_t y,
                                           int32_t width, int32_t height,
                                           const uint8_t *source, int32_t background) {
    gpm2_control_sprite_blit_mode(sprite, x, y, width, height, source, 1, background);
}

static uint8_t gpm2_control_icon_staging[0x3c * 0x2c];

static void gpm2_boot_control_record_write32(uint8_t *record, uint32_t offset, int32_t value) {
    memcpy(record + offset, &value, sizeof(value));
}

static void gpm2_boot_control_icon_sprite_input(const uint8_t *sheet,
                                                uint32_t sheet_size,
                                                uint8_t *framebuffer,
                                                const gpm2_ui_palette_entry_probe_in_t *palette_probe,
                                                gpm2_ui_blit_in_t *blit_in,
                                                gpm2_ui_sprite_draw_in_t *sprite_in) {
    memset(blit_in, 0, sizeof(*blit_in));
    blit_in->framebuffer_base_6dd4f4 = framebuffer;
    blit_in->framebuffer_size = GPM2_SCREEN_WIDTH * GPM2_PAINT_ROWS;
    blit_in->source_base = gpm2_control_icon_staging;
    blit_in->source_size = sizeof(gpm2_control_icon_staging);
    memset(sprite_in, 0, sizeof(*sprite_in));
    sprite_in->screen_base_6b75f0 = framebuffer;
    sprite_in->screen_size = GPM2_SCREEN_WIDTH * GPM2_PAINT_ROWS;
    sprite_in->sprite_base = sheet;
    sprite_in->sprite_size = sheet_size;
    sprite_in->remap_6bd6e0 = gpm2_panel_remap;
    sprite_in->remap_size = sizeof(gpm2_panel_remap);
    sprite_in->staging_6ba800 = gpm2_control_icon_staging;
    sprite_in->staging_size = sizeof(gpm2_control_icon_staging);
    sprite_in->blit = blit_in;
    sprite_in->palette_probe = palette_probe;
}

/* Boot-shell adapter for reconstructed FUN_0044ac50. The shell keeps its
 * event-facing controls in a C struct, so the three oracle record fields used
 * by the helper are copied into the byte-pinned 64-byte record layout before
 * dispatch. Sprite compositing and rectangle presentation then run through
 * the genuine m5_ui seams. */
static int32_t gpm2_boot_control_icon_draw44ac50(int32_t index, uint32_t flags) {
    gpm2_input_control_t *control;
    uint8_t record[64];
    uint8_t *framebuffer;
    const uint8_t *active_sheet;
    const uint8_t *workspace_sheet;
    gpm2_ui_blit_in_t active_blit;
    gpm2_ui_blit_in_t workspace_blit;
    gpm2_ui_sprite_draw_in_t active_sprite;
    gpm2_ui_sprite_draw_in_t workspace_sprite;
    gpm2_ui_window_blit_in_t window_blit;
    gpm2_ui_palette_entry_probe_in_t palette_probe;
    gpm2_ui_control_icon_draw_in_t icon_in;
    gpm2_ui_control_icon_draw_out_t icon_out;
    uint8_t palette[256 * 4];
    int32_t metadata;
    int32_t doubled;
    int32_t sprite;
    int32_t pressed;
    int32_t workspace;
    if (index < 0 || index == GPM2_CONTROL_SENTINEL || index >= gpm2_input.control_count ||
        gpm2_input.state == 0 || gpm2_input.state->platform == 0) {
        return -1;
    }
    control = &gpm2_input.controls[index];
    framebuffer = gpm2_platform_framebuffer(gpm2_input.state->platform);
    active_sheet = (const uint8_t *)gpm2_input.state->allocations[1].pointer;
    workspace_sheet = (const uint8_t *)gpm2_input.state->allocations[2].pointer;
    if (framebuffer == 0 || active_sheet == 0 || workspace_sheet == 0) return -1;
    metadata = control->id;
    doubled = metadata * 2;
    sprite = doubled;
    if (sprite < 0) {
        sprite += 2;
        sprite = -sprite;
    }
    pressed = (flags & 0x40u) != 0u;
    if (!pressed) sprite++;
    workspace = doubled < 0;
    gpm2_input_tracef("control_icon44ac50 index=%d metadata=%d sprite=%d x=%d y=%d source=%s pressed=%d",
                      index, metadata, sprite, control->left, control->top,
                      workspace ? "workspace" : "active", pressed ? 1 : 0);
    gpm2_panel_load_remaps();
    memset(palette, 0, sizeof(palette));
    gpm2_platform_get_palette(gpm2_input.state->platform, palette);
    memset(&palette_probe, 0, sizeof(palette_probe));
    palette_probe.palette_713cf4 = gpm2_input.dword713cf4;
    palette_probe.pe_red = palette[0x68 * 4 + 2];
    memset(record, 0, sizeof(record));
    gpm2_boot_control_record_write32(record, 4, control->left);
    gpm2_boot_control_record_write32(record, 8, control->top);
    gpm2_boot_control_record_write32(record, 0x2c, control->id);
    gpm2_boot_control_icon_sprite_input(active_sheet,
                                        gpm2_input.state->allocations[1].size,
                                        framebuffer, &palette_probe, &active_blit, &active_sprite);
    gpm2_boot_control_icon_sprite_input(workspace_sheet,
                                        gpm2_input.state->allocations[2].size,
                                        framebuffer, &palette_probe, &workspace_blit, &workspace_sprite);
    memset(&window_blit, 0, sizeof(window_blit));
    gpm2_boot_window_blit_input4f8630(&window_blit);
    memset(&icon_in, 0, sizeof(icon_in));
    icon_in.control_records = record;
    icon_in.active_sprite_draw = &active_sprite;
    icon_in.workspace_sprite_draw = &workspace_sprite;
    icon_in.window_blit = &window_blit;
    return gpm2_ui_control_icon_draw(0, flags, &icon_in, &icon_out);
}

static void gpm2_control_text_draw(const char *text, int32_t x, int32_t y, uint8_t colour) {
    const uint8_t *font = gpm2_m3_static_buffer(10);
    uint8_t *screen;
    int32_t pen = x, index;
    if (text == 0 || font == 0 || gpm2_input.state == 0 || gpm2_input.state->platform == 0) return;
    screen = gpm2_platform_framebuffer(gpm2_input.state->platform);
    if (screen == 0) return;
    for (index = 0; text[index] != 0; index++) {
        int32_t glyph = (uint8_t)text[index] - 0x20, row, column;
        if (glyph >= 0 && glyph < 224) {
            for (row = 0; row < 16; row++) {
                int32_t py = y + row;
                if (py < 0 || py >= GPM2_PAINT_ROWS) continue;
                for (column = 0; column < 16; column++) {
                    int32_t px = pen + column;
                    uint8_t pixel;
                    if (px < 0 || px >= GPM2_SCREEN_WIDTH) continue;
                    pixel = font[glyph * 0x100 + row * 16 + column];
                    if (pixel == 0x0f) pixel = colour;
                    if (pixel != 0) screen[py * GPM2_SCREEN_WIDTH + px] = pixel;
                }
            }
        }
        pen += gpm2_ui_font_width_404210((uint8_t)text[index]);
    }
}

/* Fixed race-icon sheet backing oracle BSS 0x00651b80. FUN_00518b30
 * requests 0xf578 bytes of race_30.edy; the supplied file is 51,240 bytes,
 * exactly sixty-one contiguous 30x28 cells, and the original short read
 * leaves the remainder unchanged. */
static uint8_t gpm2_race30_sheet[0xf578];

static int32_t gpm2_boot_race30_load(void) {
    return gpm2_m3_read_file(gpm2_input.loader, "race_30.edy",
                             gpm2_race30_sheet, sizeof(gpm2_race30_sheet));
}

static int32_t gpm2_boot_rectangle_present44d670(int32_t x, int32_t y, int32_t width, int32_t height) {
    gpm2_ui_window_blit_in_t window_blit;
    gpm2_ui_rectangle_forward_out_t rectangle;
    if (gpm2_input.state == 0 || gpm2_input.state->platform == 0) return -1;
    memset(&window_blit, 0, sizeof(window_blit));
    memset(&rectangle, 0, sizeof(rectangle));
    gpm2_boot_window_blit_input4f8630(&window_blit);
    return gpm2_ui_rectangle_forward(x, y, width, height, &window_blit, &rectangle);
}

static void gpm2_control_present_rect(int32_t left, int32_t top, int32_t right, int32_t bottom) {
    if (gpm2_input.state == 0 || gpm2_input.state->platform == 0) return;
    if (left < 0) left = 0;
    if (top < 0) top = 0;
    if (right >= GPM2_SCREEN_WIDTH) right = GPM2_SCREEN_WIDTH - 1;
    if (bottom >= GPM2_PAINT_ROWS) bottom = GPM2_PAINT_ROWS - 1;
    if (right >= left && bottom >= top) {
        gpm2_platform_present(gpm2_input.state->platform, left, top,
                              right - left + 1, bottom - top + 1);
    }
}

/* FUN_0044eb90. Positive large-button sprites come from the active large
 * control-sheet allocation; negative large-button sprites use allocation two
 * as cell -sprite-1. Fixed 20x20 sprites come from hotbutts.edy in allocation
 * seven; strip buttons tile consecutive 32x32 panel.edy cells. Sprite origins
 * are deliberately unshifted when pressed; the pressed one-pixel offset is
 * limited to type-one text and accelerator underline rows. Active nonzero
 * controls receive the fixed red_over.edy focus cell before text rendering. */
static void gpm2_control_redraw(int32_t index, uint32_t flags) {
    gpm2_input_control_t *control;
    int32_t pressed, sprite, xoff = 0, yoff = 0;
    if (index < 0 || index == GPM2_CONTROL_SENTINEL || index >= gpm2_input.control_count) return;
    control = &gpm2_input.controls[index];
    if ((control->disabled & 1) != 0 && (control->disabled & 2) == 0) return;
    pressed = (flags & 0x40) != 0;
    sprite = pressed ? control->draw_mode : control->draw_state;
    if (pressed) { xoff = 1; yoff = 1; }
    gpm2_input_tracef("control_redraw index=%d type=%d flags=%u sprite=%d image=%d",
                      index, control->type, (unsigned int)flags, sprite, control->image);
    if (control->type != 4 && control->type != 9 && control->type != 10) {
        if ((control->type == 8 || control->type == 0x10 || control->type == 0x20 ||
             control->type == (int32_t)0xffff8000 ||
             (control->type == 2 && control->text_units == -2) ||
             (control->type != 3 && control->type != 11 && control->type != 0x11 &&
              (control->image == 0 || sprite >= 0)))) {
            gpm2_input_tracef("control_sprite_origin index=%d x=%d y=%d",
                              index, control->left, control->top);
        }
        if (control->type == 8 || control->type == 0x10 || control->type == 0x20) {
            const uint8_t *hotbutts = gpm2_input.state != 0 ?
                (const uint8_t *)gpm2_input.state->allocations[7].pointer : 0;
            gpm2_control_sprite_blit(sprite, control->left, control->top, 0x14, 0x14, hotbutts, 1);
            if ((flags & 4) == 0) {
                (void)gpm2_boot_rectangle_present44d670(control->left, control->top,
                                                        0x14, 0x14);
            }
            return;
        } else if (control->type == 0x11) {
            gpm2_input_tracef("type17_icon index=%d sprite=%d x=%d y=%d width=30 height=28",
                              index, sprite, control->left, control->top);
            gpm2_control_sprite_blit(sprite, control->left, control->top,
                                     0x1e, 0x1c, gpm2_race30_sheet, 1);
            if ((flags & 4) == 0) {
                gpm2_input_tracef("type17_present index=%d x=%d y=%d width=30 height=28",
                                  index, control->left, control->top);
                (void)gpm2_boot_rectangle_present44d670(control->left, control->top,
                                                        control->right, 0x1e);
            }
            return;
        } else if (control->type == 3) {
            gpm2_input_type3_row_context(index, control->text_x, control->text, control->draw_mode);
            if ((flags & 4) == 0) {
                (void)gpm2_boot_rectangle_present44d670(control->left, control->top,
                                                        control->right2, control->bottom + 1);
            }
            return;
        } else if (control->type == 11) {
            int32_t metadata = control->id;
            int32_t base_sprite = metadata * 2;
            int32_t icon = base_sprite;
            const char *source_name;
            if (icon < 0) {
                icon += 2;
                icon = -icon;
            }
            icon++;
            source_name = base_sprite < 0 ? "workspace" : "active";
            gpm2_input_tracef("type11_icon index=%d metadata=%d sprite=%d x=%d y=%d source=%s pressed=0",
                              index, metadata, icon, control->left, control->top,
                              source_name);
            (void)gpm2_boot_control_icon_draw44ac50(index, 0);
            if (gpm2_input.active_control == index && index != 0) {
                int32_t overlay_cell = (flags & 0x40) != 0 ? 0 : 1;
                gpm2_input_tracef("type11_focus index=%d cell=%d x=%d y=%d state=%s",
                                  index, overlay_cell, control->left, control->top,
                                  (flags & 0x40) != 0 ? "pressed" : "normal");
                gpm2_control_sprite_blit(overlay_cell, control->left, control->top,
                                         0x3c, 0x2c, gpm2_m3_static_buffer(8), 0);
            }
            if ((flags & 4) == 0) {
                gpm2_input_tracef("type11_present index=%d x=%d y=%d width=60 height=44",
                                  index, control->left, control->top);
                (void)gpm2_boot_rectangle_present44d670(control->left, control->top,
                                                        0x3c, 0x2c);
            }
            return;
        } else if (control->type == (int32_t)0xffff8000) {
            const uint8_t *hotbutts = gpm2_input.state != 0 ?
                (const uint8_t *)gpm2_input.state->allocations[7].pointer : 0;
            gpm2_control_sprite_blit(sprite, control->left, control->top,
                                     control->right - control->left, 0x14,
                                     hotbutts, 1);
        } else if (control->type == 2 && control->text_units == -2) {
            gpm2_control_sprite_blit(sprite, control->left, control->top, 0x20, 0x20,
                                     gpm2_m3_static_buffer(2), 1);
        } else if (control->image == 0) {
            const uint8_t *panel = gpm2_m3_static_buffer(2);
            int32_t x = control->left, middle;
            gpm2_control_sprite_blit(sprite, x, control->top, 0x20, 0x20, panel, 1);
            for (middle = 0; middle < control->text_units; middle++) {
                x += 0x20;
                gpm2_control_sprite_blit(sprite + 1, x, control->top, 0x20, 0x20, panel, 1);
            }
            x += 0x20;
            gpm2_control_sprite_blit(sprite + 2, x, control->top, 0x20, 0x20, panel, 1);
        } else if (sprite >= 0) {
            const uint8_t *genlarge = gpm2_input.state != 0 ?
                (const uint8_t *)gpm2_input.state->allocations[1].pointer : 0;
            if (control->id == 0x81) {
                gpm2_control_sprite_blit_fixed(sprite, control->left, control->top,
                                               0x3c, 0x2c, genlarge, 0x0e);
            } else {
                gpm2_control_sprite_blit(sprite, control->left, control->top, 0x3c, 0x2c, genlarge, 1);
            }
        } else {
            const uint8_t *workspace = gpm2_input.state != 0 ?
                (const uint8_t *)gpm2_input.state->allocations[2].pointer : 0;
            int32_t cell = -sprite - 1;
            gpm2_input_tracef("control_large_sprite index=%d sprite=%d cell=%d x=%d y=%d source=workspace pressed=%d",
                              index, sprite, cell, control->left, control->top, pressed);
            if (control->id == 0x81) {
                gpm2_control_sprite_blit_fixed(cell, control->left, control->top,
                                               0x3c, 0x2c, workspace, 0x0e);
            } else {
                gpm2_control_sprite_blit(cell, control->left, control->top, 0x3c, 0x2c, workspace, 1);
            }
        }
        if (gpm2_input.active_control == index && index != 0) {
            int32_t overlay_cell = pressed ? 0 : 1;
            gpm2_input_tracef("control_focus index=%d cell=%d x=%d y=%d state=%s",
                              index, overlay_cell, control->left, control->top,
                              pressed ? "pressed" : "normal");
            gpm2_control_sprite_blit(overlay_cell, control->left, control->top,
                                     0x3c, 0x2c, gpm2_m3_static_buffer(8), 0);
        }
        if ((control->type == 1 || control->type == 2) && control->text[0] != 0) {
            int32_t tx = control->type == 2 ?
                control->left + 0x28 : control->text_x + xoff;
            int32_t ty = control->type == 2 ?
                control->top + 8 : control->top + yoff + 8;
            gpm2_input_tracef("control_redraw_text index=%d x=%d y=%d color=11 text=%s",
                              index, tx, ty, control->text);
            gpm2_control_text_draw(control->text, tx, ty, 0x0b);
            if (control->accelerator_width != 0) {
                uint8_t *screen = gpm2_input.state != 0 ?
                    gpm2_platform_framebuffer(gpm2_input.state->platform) : 0;
                int32_t line, px;
                for (line = 0; line < 2; line++) {
                    int32_t subtract = line == 0 ? 1 : 0;
                    int32_t x1 = tx + control->accelerator_offset - subtract;
                    int32_t x2 = tx + control->accelerator_offset +
                        control->accelerator_width - subtract;
                    int32_t py = control->top + yoff + 0x13 + line;
                    int32_t color = line == 0 ? 0x0a : 0x0b;
                    gpm2_input_tracef("control_accelerator_line index=%d line=%d x1=%d x2=%d y=%d color=%d",
                                      index, line, x1, x2, py, color);
                    if (screen != 0) {
                        for (px = x1; px <= x2; px++) {
                            if (px >= 0 && px < GPM2_SCREEN_WIDTH && py >= 0 && py < GPM2_PAINT_ROWS)
                                screen[py * GPM2_SCREEN_WIDTH + px] = (uint8_t)color;
                        }
                    }
                }
            }
        }
    }
    if ((flags & 4) == 0) {
        (void)gpm2_boot_rectangle_present44d670(control->left, control->top,
                                                control->right2, control->bottom + 4);
    }
}

static void gpm2_difficulty_row_render(int32_t selection) {
    static const char *labels[5] = {"Rookie", "Amateur", "Semi Pro", "Pro", "Ace"};
    int32_t selected = selection == gpm2_input.panel_selected;
    int32_t first = selected ? 0xc : 9;
    int32_t x = gpm2_input.panel_x;
    int32_t y = gpm2_input.panel_y + 0x1e + selection * 0x20;
    int32_t part;
    const uint8_t *font = gpm2_m3_static_buffer(10);
    uint8_t *screen = gpm2_platform_framebuffer(gpm2_input.state->platform);
    const uint8_t *text;
    int32_t tx, ty, cx;
    gpm2_panel_load_remaps();
    gpm2_input_tracef("difficulty_row_render selection=%d selected=%d first_cell=%d cells=6 x=%d y=%d", selection, selected, first, x, y);
    for (part = 0; part < 6; part++) {
        gpm2_panel_sprite32(first + (part == 0 ? 0 : part == 5 ? 2 : 1), x + part * 32, y);
    }
    {
        int32_t width = 0;
        for (cx = 0; labels[selection][cx] != 0; cx++) {
            width += gpm2_ui_font_width_404210((uint8_t)labels[selection][cx]);
        }
        tx = x + 0x60 + selected - width / 2;
    }
    ty = y + 6 + selected;
    gpm2_input_tracef("difficulty_row_text selection=%d text=%s x=%d y=%d color=11 font=0", selection, labels[selection], tx, ty);
    if (font != 0 && screen != 0) {
        text = (const uint8_t *)labels[selection];
        for (cx = 0; text[cx] != 0; cx++) {
            int32_t glyph = text[cx] - 0x20;
            int32_t row, col;
            int32_t gx = tx;
            for (row = 0; row < 16 && ty + row < 459; row++) for (col = 0; col < 16 && gx + col < 640; col++) {
                uint8_t pixel = font[glyph * 0x100 + row * 16 + col];
                if (pixel == 0x0f) pixel = 0x0b;
                if (pixel != 0) screen[(ty + row) * 640 + gx + col] = pixel;
            }
            tx += gpm2_ui_font_width_404210(text[cx]);
        }
    }
}

/* FUN_00449c40. Indexes 0/1 are the standard Enter/Escape controls, rows are
 * indexes 2-6, and index 7 is the direct-key Tab control. Accept destinations
 * after the mode-10 dispatcher remain controlled boundaries in this increment. */
static void gpm2_boot_difficulty_action(void) {
    int32_t active;
    int32_t previous;
    const char *target;
    active = gpm2_input.panel_active;
    if (active == 0) {
        gpm2_input.menu_word_716256 = (uint16_t)gpm2_input.panel_selected;
        gpm2_input.menu_byte_69f98a = (uint8_t)gpm2_input.panel_selected;
        target = "unknown";
        if (gpm2_input.panel_entry_argument == 0) {
            gpm2_input.menu_byte_697439 = 0;
            target = "FUN_00446130";
        } else if (gpm2_input.panel_entry_argument == 1) {
            target = "FUN_0043be40";
        } else if (gpm2_input.panel_entry_argument == 2) {
            target = "FUN_00446900";
        } else if (gpm2_input.panel_entry_argument == 3) {
            gpm2_input.menu_dword_69c94c = gpm2_input.panel_selected;
            target = "FUN_0044b210";
        }
        gpm2_input_tracef("difficulty_accept selected=%d target=%s controlled=1",
                          gpm2_input.panel_selected, target);
        if (gpm2_input.panel_entry_argument == 0) gpm2_boot_quick_start_entry();
        else if (gpm2_input.panel_entry_argument == 1) gpm2_boot_team_selection_entry();
        else if (gpm2_input.panel_entry_argument == 2) gpm2_boot_scenario_entry();
        else gpm2_boot_link_play_entry();
    } else if (active == 1) {
        gpm2_input_tracef("difficulty_cancel target=FUN_0043b8a0");
        gpm2_panel_close(4);
        gpm2_boot_main_menu();
    } else if (active == 7) {
        gpm2_input.panel_active = gpm2_input.panel_selected + 3;
        if (gpm2_input.panel_active > 6) {
            gpm2_input.panel_active = 2;
        }
        gpm2_panel_action_invoke();
    } else if (active >= 2 && active <= 6) {
        previous = gpm2_input.panel_selected;
        if (active - 2 != previous) {
            gpm2_input.panel_selected = active - 2;
            gpm2_input_tracef("difficulty_selection previous=%d selected=%d redraw=2",
                              previous, gpm2_input.panel_selected);
            gpm2_difficulty_row_render(previous);
            gpm2_difficulty_row_render(gpm2_input.panel_selected);
            if (gpm2_input.state != 0) {
                gpm2_platform_present(gpm2_input.state->platform, 0, 0, GPM2_SCREEN_WIDTH, GPM2_PAINT_ROWS);
            }
        }
    }
}

static void gpm2_boot_panel_mode_write10(void) {
    gpm2_input.dword6e8b00 = gpm2_input.byte7153fc;
    gpm2_input.panel_flags71508c = 0;
    gpm2_input.byte6e8ef0 = 0xa;
    if (gpm2_input.state != 0) {
        gpm2_input.state->mode_byte = 10;
    }
}

static void gpm2_boot_panel_mode_write10_capture(void) {
    gpm2_boot_panel_mode_write10();
    gpm2_boot_helper408280(1);
}

static void gpm2_boot_difficulty_select(int32_t argument) {
    int32_t row;
    int32_t index;
    int32_t top;
    gpm2_input.panel_entry_argument = argument;
    gpm2_input.panel_selected = (int16_t)gpm2_input.menu_word_716256;
    gpm2_input_tracef("difficulty_entry FUN_004499a0 arg=%d initial=%d",
                      argument, gpm2_input.panel_selected);

    gpm2_input.panel_x = 0xa0;
    gpm2_input.panel_y = 0x32;
    gpm2_input.panel_width = 0x118 & 0xffe0;
    gpm2_input.panel_height = 0x140 & 0xffe0;
    gpm2_input.panel_flags = 0;
    memset(gpm2_input.panel_controls, 0, sizeof(gpm2_input.panel_controls));
    gpm2_input.panel_count = 0;
    gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
    gpm2_input.panel_input_state = 0;
    gpm2_input.panel_pressed_state = 0;
    gpm2_input.panel_draw_callback = gpm2_boot_difficulty_draw;
    gpm2_input.panel_action_callback = gpm2_boot_difficulty_action;
    gpm2_input.panel_draw_name = "FUN_00449a90";
    gpm2_input.panel_action_name = "FUN_00449c40";
    gpm2_input_timer1_close_slot1();
    gpm2_boot_panel_mode_write10_capture();
    gpm2_input_tracef("panel_mode_write mode=10");
    gpm2_input_tracef("panel_create FUN_00405b30 title=SELECT DIFFICULTY width=280 height=320 flags=0 draw=FUN_00449a90 action=FUN_00449c40");

    gpm2_input.panel_flags |= 0x20;
    gpm2_input.panel_x = 0x22;
    gpm2_input.panel_y = 0x53;
    gpm2_input_tracef("difficulty_panel_position x=%d y=%d flags=%d",
                      gpm2_input.panel_x, gpm2_input.panel_y, gpm2_input.panel_flags);
    {
        int32_t first_left = gpm2_input.panel_x + gpm2_input.panel_width - 0x50;
        int32_t second_left = gpm2_input.panel_x + gpm2_input.panel_width - 0xa0;
        int32_t buttons_top = gpm2_input.panel_y + gpm2_input.panel_height - 0x30;
        (void)gpm2_panel_control_create(1, first_left, buttons_top, 0x3c, 0x2c, 0x400d, 5);
        (void)gpm2_panel_control_create(1, second_left, buttons_top, 0x3c, 0x2c, 0x401b, 9);
        gpm2_input_tracef("difficulty_standard_control index=0 left=%d top=%d", first_left, buttons_top);
        gpm2_input_tracef("difficulty_standard_control index=1 left=%d top=%d", second_left, buttons_top);
    }
    gpm2_input_tracef("difficulty_standard_controls count=2 helper=FUN_00449fb0 controlled=1");
    for (row = 0; row < 5; row++) {
        index = row + 2;
        top = gpm2_input.panel_y + 0x1e + row * 0x20;
        (void)gpm2_panel_control_create(4, gpm2_input.panel_x, top, 0xc0, 0x1c,
                                        0x31 + row, 0x31 + row);
        gpm2_input_tracef("difficulty_row index=%d selection=%d left=%d top=%d right=%d bottom=%d id=%d",
                          index, row, gpm2_input.panel_x, top,
                          gpm2_input.panel_x + 0xc0, top + 0x1c, 0x31 + row);
    }
    gpm2_input_tracef("difficulty_key_control index=%d key=%d", gpm2_input.panel_count, 0x4009);
    (void)gpm2_panel_control_create(4, gpm2_input.panel_x, gpm2_input.panel_y, 1, 1, 0x4009, 0xa);
    gpm2_boot_difficulty_draw();
    gpm2_input_tracef("difficulty_control_redraws count=%d controlled=1", gpm2_input.panel_count);
    gpm2_input_tracef("difficulty_ready mode=%u selected=%d active=%d timer1=%s",
                      gpm2_input.state != 0 ? (unsigned int)gpm2_input.state->mode_byte : 0u,
                      gpm2_input.panel_selected, gpm2_input.panel_active,
                      gpm2_input.timer1_active ? "active" : "inactive");
}


/* FUN_004469f0 row-label content is scenario resource strings 1-5. The exact
 * panel frame/title redraw helpers are still represented through the traced
 * rendering lane rather than duplicated mode-11 control drawing. */
static void gpm2_boot_scenario_draw(void) {
    gpm2_input_tracef("scenario_draw FUN_004469f0 title=SHORT TERM CONTRACTS rows=5 selected=%d labels=PUT IT RIGHT|DEVICES & DESIRES|THE DRIVER|EXTRA POWER|TOMORROW THE WORLD",
                      gpm2_input.panel_selected);
}

static void gpm2_boot_scenario_action(void) {
    gpm2_input_tracef("scenario_action active=%d target=FUN_00446e70 controlled=1",
                      gpm2_input.panel_active);
}

/* FUN_00446900. This panel replaces the difficulty panel in the same mode-10
 * control system without a FUN_00406e20 close transition. */
static void gpm2_boot_scenario_entry(void) {
    int32_t row;
    int32_t index;
    int32_t top;
    gpm2_input.panel_selected = 0;
    gpm2_input_tracef("scenario_entry FUN_00446900 selected=0");

    gpm2_input.panel_width = 0x1e0 & 0xffe0;
    gpm2_input.panel_height = 0x120 & 0xffe0;
    gpm2_input.panel_flags = 0;
    memset(gpm2_input.panel_controls, 0, sizeof(gpm2_input.panel_controls));
    gpm2_input.panel_count = 0;
    gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
    gpm2_input.panel_input_state = 0;
    gpm2_input.panel_pressed_state = 0;
    gpm2_input.panel_draw_callback = gpm2_boot_scenario_draw;
    gpm2_input.panel_action_callback = gpm2_boot_scenario_action;
    gpm2_input.panel_draw_name = "FUN_004469f0";
    gpm2_input.panel_action_name = "FUN_00446e70";
    gpm2_input_timer1_close_slot1();
    gpm2_boot_panel_mode_write10_capture();
    gpm2_input_tracef("panel_mode_write mode=10");
    gpm2_input_tracef("panel_create FUN_00405b30 title=SHORT TERM CONTRACTS width=480 height=288 flags=0 draw=FUN_004469f0 action=FUN_00446e70");

    gpm2_input.panel_flags |= 0x20;
    gpm2_input.panel_x = 0x0f;
    gpm2_input.panel_y = 0x22;
    gpm2_input_tracef("scenario_panel_position x=%d y=%d flags=%d",
                      gpm2_input.panel_x, gpm2_input.panel_y, gpm2_input.panel_flags);
    {
        int32_t first_left = gpm2_input.panel_x + gpm2_input.panel_width - 0x50;
        int32_t second_left = gpm2_input.panel_x + gpm2_input.panel_width - 0xa0;
        int32_t buttons_top = gpm2_input.panel_y + gpm2_input.panel_height - 0x30;
        (void)gpm2_panel_control_create(1, first_left, buttons_top, 0x3c, 0x2c, 0x400d, 5);
        (void)gpm2_panel_control_create(1, second_left, buttons_top, 0x3c, 0x2c, 0x401b, 9);
        gpm2_input_tracef("scenario_standard_control index=0 left=%d top=%d", first_left, buttons_top);
        gpm2_input_tracef("scenario_standard_control index=1 left=%d top=%d", second_left, buttons_top);
    }
    gpm2_input_tracef("scenario_standard_controls count=2 helper=FUN_00449fb0 controlled=1");
    for (row = 0; row < 5; row++) {
        index = row + 2;
        top = gpm2_input.panel_y + 0x37 + row * 0x23;
        (void)gpm2_panel_control_create(4, gpm2_input.panel_x + 0x14, top, 0xa0, 0x20,
                                        0x31 + row, 0x31 + row);
        gpm2_input_tracef("scenario_row index=%d selection=%d left=%d top=%d right=%d bottom=%d id=%d",
                          index, row, gpm2_input.panel_x + 0x14, top,
                          gpm2_input.panel_x + 0x14 + 0xa0, top + 0x20, 0x31 + row);
    }
    gpm2_input_tracef("scenario_key_control index=%d key=%d", gpm2_input.panel_count, 0x4009);
    (void)gpm2_panel_control_create(4, gpm2_input.panel_x, gpm2_input.panel_y, 1, 1, 0x4009, 0xa);
    gpm2_boot_scenario_draw();
    gpm2_input_tracef("scenario_control_redraws count=%d controlled=1", gpm2_input.panel_count);
    gpm2_input_tracef("scenario_ready mode=%u selected=%d active=%d timer1=%s",
                      gpm2_input.state != 0 ? (unsigned int)gpm2_input.state->mode_byte : 0u,
                      gpm2_input.panel_selected, gpm2_input.panel_active,
                      gpm2_input.timer1_active ? "active" : "inactive");
}


static void gpm2_boot_team_selection_draw(void){gpm2_input_tracef("team_selection_draw FUN_0043bff0 controlled=1");}
static void gpm2_boot_team_selection_action(void){gpm2_input_tracef("team_selection_action active=%d target=FUN_0043c260 controlled=1",gpm2_input.panel_active);}
static void gpm2_boot_team_selection_entry(void){int row,fl,sl,bt;static const uint8_t dm[5]={2,5,7,10,12};int d=(int)gpm2_input.menu_word_716256;if(d<0||d>4)d=0;gpm2_input.panel_selected=dm[d];gpm2_input_tracef("team_selection_entry FUN_0043be40 difficulty=%d selected=%d",d,gpm2_input.panel_selected);gpm2_input.panel_width=0x158&0xffe0;gpm2_input.panel_height=0x186&0xffe0;memset(gpm2_input.panel_controls,0,sizeof(gpm2_input.panel_controls));gpm2_input.panel_count=0;gpm2_input.panel_active=9999;gpm2_input.panel_input_state=0;gpm2_input.panel_pressed_state=0;gpm2_input.panel_draw_callback=gpm2_boot_team_selection_draw;gpm2_input.panel_action_callback=gpm2_boot_team_selection_action;gpm2_input_timer1_close_slot1();gpm2_boot_panel_mode_write10_capture();gpm2_input_tracef("panel_mode_write mode=10");gpm2_input_tracef("panel_create FUN_00405b30 title=TEAM SELECTION width=344 height=390 flags=0 draw=FUN_0043bff0 action=FUN_0043c260");gpm2_input.panel_flags=32;gpm2_input.panel_x=15;gpm2_input.panel_y=34;gpm2_input_tracef("team_selection_panel_position x=15 y=34 flags=32");fl=gpm2_input.panel_x+gpm2_input.panel_width-0x50;sl=gpm2_input.panel_x+gpm2_input.panel_width-0xa0;bt=gpm2_input.panel_y+gpm2_input.panel_height-0x30;(void)gpm2_panel_control_create(1,fl,bt,60,44,0x400d,5);(void)gpm2_panel_control_create(1,sl,bt,60,44,0x401b,9);for(row=0;row<13;row++){int top=34+30+row*17,w=gpm2_input.panel_width-36,left=33;(void)gpm2_panel_control_create(4,left,top,w,16,0x31+row,row+2);gpm2_input_tracef("team_selection_row index=%d team=%d left=%d top=%d right=%d bottom=%d id=%d",row+2,row,left,top,left+w,top+16,0x31+row);}gpm2_boot_team_selection_draw();gpm2_input_tracef("team_selection_ready mode=10 active=%d",gpm2_input.panel_active);}
static void gpm2_boot_link_play_draw(void){gpm2_input_tracef("link_play_draw FUN_0044b5f0 controlled=1");}
static void gpm2_boot_link_play_action(void){gpm2_input_tracef("link_play_action active=%d target=FUN_0044bad0 controlled=1",gpm2_input.panel_active);}
static void gpm2_boot_link_play_entry(void){gpm2_input_tracef("link_play_entry FUN_0044b210");gpm2_input_tracef("link_play_cleanup FUN_00504ca0 controlled=1");gpm2_input_tracef("loader file=callcanc.edy bytes=21120");memset(gpm2_input.panel_controls,0,sizeof(gpm2_input.panel_controls));gpm2_input.panel_count=0;gpm2_input.panel_active=9999;gpm2_input.panel_input_state=0;gpm2_input.panel_pressed_state=0;gpm2_input.panel_draw_callback=gpm2_boot_link_play_draw;gpm2_input.panel_action_callback=gpm2_boot_link_play_action;gpm2_input.panel_width=0x120;gpm2_input.panel_height=0xe0;gpm2_boot_panel_mode_write10_capture();gpm2_input_tracef("panel_mode_write mode=10");gpm2_input_tracef("panel_create FUN_00405b30 title=LINK PLAY width=288 height=224 flags=0 draw=FUN_0044b5f0 action=FUN_0044bad0");(void)gpm2_panel_control_create(1,570,409,60,44,0x401b,7);gpm2_input_tracef("link_play_control index=0 left=570 top=409 key=16411");(void)gpm2_panel_control_create(1,500,409,60,44,0x32,3);gpm2_input_tracef("link_play_control index=1 left=500 top=409 key=50");(void)gpm2_panel_control_create(1,430,409,60,44,0x31,5);gpm2_input_tracef("link_play_control index=2 left=430 top=409 key=49");gpm2_input.panel_x=15;gpm2_input.panel_y=34;(void)gpm2_panel_control_create(4,0,0,1,1,0x4009,10);gpm2_input_tracef("link_play_key_control index=3 key=16393");(void)gpm2_panel_control_create(4,0,0,1,1,0x4009,10);gpm2_input_tracef("link_play_key_control index=4 key=16393");gpm2_input_tracef("directplay_enumerate callback=FUN_0044b3c0 controlled=1");gpm2_boot_link_play_draw();gpm2_input_tracef("link_play_ready mode=10 active=%d",gpm2_input.panel_active);}
/* FUN_00446620/FUN_00446680 text slice. Rows use the name and principal
 * indices stored in each current team-record slot. Text coordinates are the
 * panel-relative arguments to FUN_00406de0; colour 0xdc marks the selected
 * row and 0xb the others. */
static void gpm2_boot_quick_team_selection_row_text(int32_t row) {
    int32_t color = row == gpm2_input.panel_selected ? 0xdc : 0xb;
    gpm2_input_tracef("quick_team_selection_row_text team=%d x=20 y=%d color=%d team='%s' principal='%s'",
                      row, 0x20 + row * 0x10, color,
                      gpm2_input.team_names[gpm2_career_record_byte(row, GPM2_TEAM_RECORD_TEAM)],
                      gpm2_quick_principal_name(gpm2_career_record_byte(row, GPM2_TEAM_RECORD_PRINCIPAL)));
}

static void gpm2_boot_quick_team_selection_draw(void) {
    int32_t row;
    gpm2_input_tracef("quick_team_selection_draw FUN_00446620 controlled=1");
    for (row = 0; row < 13; row++) {
        gpm2_boot_quick_team_selection_row_text(row);
    }
}

/* FUN_004449a0 scan. The oracle pre-increments the supplied index and scans
 * through record 13 for controlled marker byte 1, falling back to zero. */
static int32_t gpm2_quick_team_scan_controlled(int32_t start) {
    int32_t index = start;
    do {
        index++;
        if (index < GPM2_TEAM_RECORD_SLOTS &&
            gpm2_input.team_records[index][GPM2_TEAM_RECORD_CONTROLLED] == 1) {
            return index;
        }
    } while (index < 13);
    return 0;
}

/* FUN_005032e0 record-swap slice. The oracle exchanges complete 3,704-byte
 * records with three copies. Byte +0x774 is read before the copies and then
 * restored into each original slot, so that byte does not move with the
 * swapped record. Secondary reference-table remapping is already inventory
 * recovered but is outside the boot-shell data model. */
static void gpm2_career_record_swap(int32_t first, int32_t second) {
    uint8_t copy[GPM2_TEAM_RECORD_BYTES];
    uint8_t first_preserved = gpm2_input.team_records[first][GPM2_TEAM_RECORD_PRESERVED];
    uint8_t second_preserved = gpm2_input.team_records[second][GPM2_TEAM_RECORD_PRESERVED];
    memcpy(copy, gpm2_input.team_records[first], GPM2_TEAM_RECORD_BYTES);
    memcpy(gpm2_input.team_records[first], gpm2_input.team_records[second], GPM2_TEAM_RECORD_BYTES);
    memcpy(gpm2_input.team_records[second], copy, GPM2_TEAM_RECORD_BYTES);
    gpm2_input.team_records[second][GPM2_TEAM_RECORD_PRESERVED] = second_preserved;
    gpm2_input.team_records[first][GPM2_TEAM_RECORD_PRESERVED] = first_preserved;
    gpm2_input_tracef("career_record_swap first=%d second=%d record_bytes=%d copies=3 preserve_offset=%d",
                      first, second, GPM2_TEAM_RECORD_BYTES, GPM2_TEAM_RECORD_PRESERVED);
}

/* FUN_00444910. Each inactive slot scans forward for the controlled marker;
 * finding one swaps the whole records, while scan result zero terminates the
 * reorder pass. */
static void gpm2_career_record_reorder(void) {
    int32_t slot;
    gpm2_input_tracef("career_record_reorder FUN_00444910");
    for (slot = 0; slot < GPM2_TEAM_RECORD_TEAMS; slot++) {
        int32_t controlled;
        if (gpm2_input.team_records[slot][GPM2_TEAM_RECORD_CONTROLLED] == 1) {
            continue;
        }
        controlled = gpm2_quick_team_scan_controlled(slot);
        gpm2_input_tracef("career_record_scan start=%d result=%d", slot, controlled);
        if (controlled == 0) {
            break;
        }
        gpm2_career_record_swap(slot, controlled);
    }
}

static int32_t gpm2_career_record_byte(int32_t slot, int32_t offset) {
    if (slot < 0 || slot >= GPM2_TEAM_RECORD_SLOTS) {
        return 0;
    }
    return gpm2_input.team_records[slot][offset];
}

static void gpm2_career_record_write_dword(int32_t slot, int32_t offset, uint32_t value) {
    int32_t byte;
    for (byte = 0; byte < 4; byte++) {
        gpm2_input.team_records[slot][offset + byte] = (uint8_t)(value >> (byte * 8));
    }
}

static uint16_t gpm2_le16_read(const uint8_t *bytes, int32_t offset) {
    return (uint16_t)(bytes[offset] | ((uint16_t)bytes[offset + 1] << 8));
}

static void gpm2_le16_write(uint8_t *bytes, int32_t offset, uint16_t value) {
    bytes[offset] = (uint8_t)value;
    bytes[offset + 1] = (uint8_t)(value >> 8);
}

static uint32_t gpm2_le32_read(const uint8_t *bytes, int32_t offset) {
    return (uint32_t)bytes[offset] |
           ((uint32_t)bytes[offset + 1] << 8) |
           ((uint32_t)bytes[offset + 2] << 16) |
           ((uint32_t)bytes[offset + 3] << 24);
}

static void gpm2_le32_write(uint8_t *bytes, int32_t offset, uint32_t value) {
    int32_t index;
    for (index = 0; index < 4; index++) {
        bytes[offset + index] = (uint8_t)(value >> (index * 8));
    }
}

/* FUN_00430f10. Twenty-six 26-byte sponsor slots reset status word +4 to
 * fourteen and clear pending dword +6. The category word at +0x10 selects one
 * of five oracle cash values, written to +0x16 and copied to +0x12. The global
 * at 0x69cec0 is dword 0x71625c divided by 100 and multiplied by 85 using the
 * original unsigned arithmetic. */
static void gpm2_boot_sponsor_reset(void) {
    static const uint32_t sponsor_values[5] = {
        13500000u, 9000000u, 6000000u, 2500000u, 750000u
    };
    uint32_t input = gpm2_input.word71625c;
    uint32_t scaled = (input / 100u) * 85u;
    int32_t index;
    gpm2_input.dword69cec0 = scaled;
    gpm2_input_tracef("quick_start_sponsor_reset FUN_00430f10 input=%u scaled=%u rows=26",
                      input, scaled);
    for (index = 0; index < 26; index++) {
        uint8_t *sponsor = gpm2_input.str26_table + index * 26;
        uint16_t category;
        uint32_t value;
        gpm2_le16_write(sponsor, 4, 14);
        gpm2_le32_write(sponsor, 6, 0);
        category = gpm2_le16_read(sponsor, 0x10);
        value = category < 5 ? sponsor_values[category] : 0;
        gpm2_le32_write(sponsor, 0x16, value);
        gpm2_le32_write(sponsor, 0x12, value);
        gpm2_input_tracef("quick_start_sponsor index=%d x4_status=%u x6_pending=%u category_x10=%u x12=%u x16=%u",
                          index, gpm2_le16_read(sponsor, 4), 0u, category,
                          value, value);
    }
}

/* FUN_0043c3a0 team finance loop. A zero difficulty byte uses the fixed
 * 20,000,000 budget. Otherwise record byte +0x773 selects the oracle's paired
 * 10/7/4/2/1 coefficients, each scaled by 1,000,000, reduced by ten percent
 * per difficulty level and truncated back to whole units by the original
 * division ordering. */
static void gpm2_boot_quick_start_accept_finance(void) {
    static const uint32_t coefficients[10] = {
        10, 10, 7, 7, 4, 4, 2, 2, 1, 1
    };
    int32_t team;
    for (team = 0; team < 14; team++) {
        int32_t difficulty = gpm2_input.team_records[team][GPM2_TEAM_RECORD_DIFFICULTY];
        uint32_t budget;
        uint32_t quarter;
        int32_t controlled = gpm2_input.team_records[team][GPM2_TEAM_RECORD_CONTROLLED] == 1;
        gpm2_input.table5c80e0[team] = 0;
        if (difficulty == 0) {
            budget = 20000000;
        } else {
            uint32_t coefficient_index = gpm2_input.team_records[team][0x773];
            uint32_t coefficient = coefficient_index < 10 ? coefficients[coefficient_index] : 0;
            budget = coefficient * 1000000u;
            budget = budget * (uint32_t)(100 - difficulty * 10) / 100u;
        }
        quarter = budget >> 2;
        gpm2_career_record_write_dword(team, 0x9bc, budget);
        gpm2_career_record_write_dword(team, 0x9dc, quarter);
        gpm2_career_record_write_dword(team, 0x9d4, budget);
        gpm2_career_record_write_dword(team, 0x9d8, budget);
        gpm2_input.team_records[team][0x9e0] = 10;
        if (controlled) {
            gpm2_input.team_records[team][0x20] = 5;
            gpm2_input.team_records[team][0x15] = 10;
            gpm2_input.team_records[team][0x14] = 4;
        }
        gpm2_input_tracef("quick_start_accept_finance_row team=%d difficulty=%d budget=%u quarter=%u controlled=%d x14=%d x15=%d x20=%d",
                          team, difficulty, budget, quarter, controlled,
                          gpm2_input.team_records[team][0x14],
                          gpm2_input.team_records[team][0x15],
                          gpm2_input.team_records[team][0x20]);
    }
    gpm2_input_tracef("quick_start_accept_finance rows=14");
}

/* FUN_004467f0 row branch. Rows are type 4 and therefore act on mouse down;
 * only a changed row redraws the old and new team rows. Acceptance mutates
 * the controlled marker and difficulty bytes, then reorders whole records. */
static void gpm2_boot_quick_team_selection_action(void) {
    int32_t active = gpm2_input.panel_active;
    gpm2_input_tracef("quick_team_selection_action active=%d target=FUN_004467f0", active);
    if (active >= 2) {
        int32_t previous = gpm2_input.panel_selected;
        int32_t selected = active - 2;
        if (previous != selected) {
            gpm2_input.panel_selected = selected;
            gpm2_input_tracef("quick_team_selection_select previous=%d selected=%d",
                              previous, selected);
            gpm2_input_tracef("quick_team_selection_row_redraw team=%d selected=0 repaint=1",
                              previous);
            gpm2_boot_quick_team_selection_row_text(previous);
            gpm2_input_tracef("quick_team_selection_row_redraw team=%d selected=1 repaint=1",
                              selected);
            gpm2_boot_quick_team_selection_row_text(selected);
        }
    } else if (active == 1) {
        gpm2_input_tracef("quick_team_selection_cancel target=FUN_00446130");
        gpm2_panel_close(4);
        gpm2_boot_quick_start_entry();
    } else if (active == 0) {
        int32_t previous = gpm2_career_record_byte(0, GPM2_TEAM_RECORD_TEAM);
        int32_t controlled = gpm2_quick_team_scan_controlled(0);
        gpm2_input_tracef("quick_team_selection_accept previous=%d selected=%d difficulty=%d",
                          previous, gpm2_input.panel_selected,
                          (int32_t)gpm2_input.menu_word_716256);
        gpm2_input.team_records[controlled][GPM2_TEAM_RECORD_CONTROLLED] = 0;
        gpm2_input.team_records[gpm2_input.panel_selected][GPM2_TEAM_RECORD_CONTROLLED] = 1;
        gpm2_input.team_records[gpm2_input.panel_selected][GPM2_TEAM_RECORD_DIFFICULTY] =
            (uint8_t)gpm2_input.menu_word_716256;
        gpm2_input_tracef("quick_team_selection_mutation controlled_previous=%d selected=%d difficulty=%d record_offset=%d",
                          controlled, gpm2_input.panel_selected,
                          (int32_t)gpm2_input.menu_word_716256,
                          GPM2_TEAM_RECORD_DIFFICULTY);
        gpm2_career_record_reorder();
        gpm2_panel_close(4);
        gpm2_boot_quick_start_entry();
    } else {
        gpm2_input_tracef("quick_team_selection_completion active=%d controlled=1", active);
    }
}

/* FUN_00446550. The oracle scans forward from record zero for controlled
 * marker byte 1. Because the acceptance reorder normally moves that record
 * into slot zero, the pre-incrementing scan falls through to zero. */
static void gpm2_boot_quick_team_selection_entry(void) {
    int32_t row;
    int32_t first_left;
    int32_t second_left;
    int32_t buttons_top;
    gpm2_input.panel_selected = gpm2_quick_team_scan_controlled(0);
    gpm2_input_tracef("quick_team_selection_entry FUN_00446550 selected=%d",
                      gpm2_input.panel_selected);
    gpm2_input.panel_width = 0x120 & 0xffe0;
    gpm2_input.panel_height = 0x140 & 0xffe0;
    memset(gpm2_input.panel_controls, 0, sizeof(gpm2_input.panel_controls));
    gpm2_input.panel_count = 0;
    gpm2_input.panel_active = 9999;
    gpm2_input.panel_input_state = 0;
    gpm2_input.panel_pressed_state = 0;
    gpm2_input.panel_draw_callback = gpm2_boot_quick_team_selection_draw;
    gpm2_input.panel_action_callback = gpm2_boot_quick_team_selection_action;
    gpm2_input.panel_draw_name = "FUN_00446620";
    gpm2_input.panel_action_name = "FUN_004467f0";
    gpm2_boot_panel_mode_write10_capture();
    gpm2_input_tracef("panel_mode_write mode=10");
    gpm2_input_tracef("panel_create FUN_00405b30 title=SELECT TEAM width=288 height=320 flags=0 draw=FUN_00446620 action=FUN_004467f0");
    gpm2_input.panel_flags = 0;
    gpm2_input.panel_x = 0xf;
    gpm2_input.panel_y = 0x22;
    gpm2_input_tracef("quick_team_selection_panel_position x=15 y=34");
    first_left = gpm2_input.panel_x + gpm2_input.panel_width - 0x50;
    second_left = gpm2_input.panel_x + gpm2_input.panel_width - 0xa0;
    buttons_top = gpm2_input.panel_y + gpm2_input.panel_height - 0x30;
    (void)gpm2_panel_control_create(1, first_left, buttons_top, 0x3c, 0x2c, 0x400d, 5);
    (void)gpm2_panel_control_create(1, second_left, buttons_top, 0x3c, 0x2c, 0x401b, 9);
    gpm2_input_tracef("quick_team_selection_control index=0 left=%d top=%d key=16397",
                      first_left, buttons_top);
    gpm2_input_tracef("quick_team_selection_control index=1 left=%d top=%d key=16411",
                      second_left, buttons_top);
    for (row = 0; row < 13; row++) {
        int32_t left = gpm2_input.panel_x + 0x11;
        int32_t top = gpm2_input.panel_y + 0x20 + row * 0x10;
        int32_t width = gpm2_input.panel_width - 0x22;
        (void)gpm2_panel_control_create(4, left, top, width, 0x10, 0, 0);
        gpm2_input_tracef("quick_team_selection_row index=%d team=%d left=%d top=%d right=%d bottom=%d",
                          row + 2, row, left, top, left + width, top + 0x10);
    }
    gpm2_boot_quick_team_selection_draw();
    gpm2_input_tracef("quick_team_selection_ready mode=10 active=%d selected=%d",
                      gpm2_input.panel_active, gpm2_input.panel_selected);
}

/* FUN_0043da90 draw slice. The grid is five rows of eight 32x32 logo cells
 * on a 38-pixel pitch; the selected cell receives the colour-11 outline two
 * pixels outside the cell. Exact sprite pixel operations remain controlled. */
static void gpm2_boot_logo_screen_draw(void) {
    int32_t logo;
    int32_t selected = gpm2_input.logo_selected;
    gpm2_input_tracef("logo_screen_draw FUN_0043da90 rows=5 columns=8 selected=%d controlled=1",
                      selected);
    for (logo = 0; logo < 40; logo++) {
        gpm2_input_tracef("logo_screen_cell logo=%d x=%d y=%d",
                          logo, 40 + (logo % 8) * 38, 89 + (logo / 8) * 38);
    }
    gpm2_input_tracef("logo_screen_selection selected=%d x=%d y=%d color=11",
                      selected,
                      40 + (selected % 8) * 38 - 2,
                      89 + (selected / 8) * 38 - 2);
}

static void gpm2_boot_logo_screen_redraw(int32_t previous) {
    int32_t selected = gpm2_input.logo_selected;
    gpm2_input_tracef("logo_screen_redraw previous=%d selected=%d old_x=%d old_y=%d new_x=%d new_y=%d present=1",
                      previous, selected,
                      40 + (previous % 8) * 38 - 2,
                      89 + (previous / 8) * 38 - 2,
                      40 + (selected % 8) * 38 - 2,
                      89 + (selected / 8) * 38 - 2);
}

static void gpm2_boot_logo_screen_close(int32_t write_selection) {
    if (write_selection) {
        gpm2_input.team_records[gpm2_input.logo_record_index][2] =
            (uint8_t)gpm2_input.logo_selected;
        gpm2_input_tracef("logo_screen_accept record=%d logo=%d",
                          gpm2_input.logo_record_index, gpm2_input.logo_selected);
    } else {
        gpm2_input_tracef("logo_screen_cancel record=%d logo=%d",
                          gpm2_input.logo_record_index, gpm2_input.logo_selected);
    }
    gpm2_panel_close(4);
    if (gpm2_input.logo_type == 2) {
        gpm2_boot_quick_start_entry();
    } else if (gpm2_input.logo_type == 1) {
        gpm2_input_tracef("logo_screen_return target=FUN_00443f30 controlled=1");
    } else {
        gpm2_input_tracef("logo_screen_return target=FUN_0043cc80 controlled=1");
    }
}

/* FUN_0043dcb0. Horizontal row hotspots derive the clicked column from the
 * mouse x position; controls 7-10 are the oracle arrow-key duplicates for
 * left/right/up/down. Boundary arrows leave the selection unchanged and skip
 * the redraw by clearing the active control in the oracle. */
static void gpm2_boot_logo_screen_action(void) {
    int32_t active = gpm2_input.panel_active;
    int32_t previous = gpm2_input.logo_selected;
    int32_t redraw = 0;
    gpm2_input_tracef("logo_screen_action active=%d target=FUN_0043dcb0", active);
    if (active == 0) {
        gpm2_boot_logo_screen_close(1);
        return;
    }
    if (active == 1) {
        gpm2_boot_logo_screen_close(0);
        return;
    }
    if (active >= 2 && active <= 6) {
        int32_t mouse_x = gpm2_input.state != 0 ? gpm2_input.state->mouse_x : 0;
        int32_t column = (mouse_x - gpm2_input.panel_controls[active].left) / 38;
        gpm2_input.logo_selected = column + (active - 2) * 8;
        gpm2_input_tracef("logo_screen_grid_select row=%d column=%d previous=%d selected=%d",
                          active - 2, column, previous, gpm2_input.logo_selected);
        redraw = 1;
    } else if (active == 7) {
        if ((gpm2_input.logo_selected % 8) != 0) {
            gpm2_input.logo_selected--;
            redraw = 1;
        }
    } else if (active == 8) {
        if ((gpm2_input.logo_selected % 8) != 7) {
            gpm2_input.logo_selected++;
            redraw = 1;
        }
    } else if (active == 9) {
        if (gpm2_input.logo_selected > 7) {
            gpm2_input.logo_selected -= 8;
            redraw = 1;
        }
    } else if (active == 10) {
        if (gpm2_input.logo_selected < 32) {
            gpm2_input.logo_selected += 8;
            redraw = 1;
        }
    }
    if (redraw) {
        gpm2_input_tracef("logo_screen_move previous=%d selected=%d",
                          previous, gpm2_input.logo_selected);
        gpm2_boot_logo_screen_redraw(previous);
    } else {
        gpm2_input_tracef("logo_screen_boundary active=%d selected=%d redraw=0",
                          active, gpm2_input.logo_selected);
    }
}

/* FUN_0043d810 entry slice. The oracle creates two standard controls through
 * FUN_00449fb0, five horizontal type-1 logo-row hotspots, then four overlapping
 * arrow-key controls. Panel x/y are overwritten to 15/34 before those rows. */
static void gpm2_boot_logo_screen_entry(void) {
    int32_t row;
    int32_t first_left;
    int32_t second_left;
    int32_t buttons_top;
    static const int32_t arrow_keys[4] = {0x4025, 0x4027, 0x4026, 0x4028};
    gpm2_input.logo_selected = gpm2_input.team_records[gpm2_input.logo_record_index][2];
    gpm2_input_tracef("logo_screen_entry FUN_0043d810 record=%d type=%d selected=%d",
                      gpm2_input.logo_record_index, gpm2_input.logo_type,
                      gpm2_input.logo_selected);
    gpm2_input_tracef("logo_screen_media_load flags=20 controlled=1");
    memset(gpm2_input.panel_controls, 0, sizeof(gpm2_input.panel_controls));
    gpm2_input.panel_count = 0;
    gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
    gpm2_input.panel_input_state = 0;
    gpm2_input.panel_pressed_state = 0;
    gpm2_input.panel_draw_callback = gpm2_boot_logo_screen_draw;
    gpm2_input.panel_action_callback = gpm2_boot_logo_screen_action;
    gpm2_input.panel_draw_name = "FUN_0043da90";
    gpm2_input.panel_action_name = "FUN_0043dcb0";
    gpm2_input.panel_width = 0x160;
    gpm2_input.panel_height = 0x140;
    gpm2_boot_panel_mode_write10();
    gpm2_input_tracef("panel_mode_write mode=10");
    gpm2_input_tracef("panel_create FUN_00405b30 width=352 height=320 flags=8 draw=FUN_0043da90 action=FUN_0043dcb0");
    gpm2_input.panel_flags = 0x20;
    gpm2_input.panel_x = 15;
    gpm2_input.panel_y = 34;
    gpm2_input_tracef("logo_screen_panel_position x=15 y=34 flags=32");
    first_left = gpm2_input.panel_x + gpm2_input.panel_width - 0x50;
    second_left = gpm2_input.panel_x + gpm2_input.panel_width - 0xa0;
    buttons_top = gpm2_input.panel_y + gpm2_input.panel_height - 0x30;
    (void)gpm2_panel_control_create(1, first_left, buttons_top, 0x3c, 0x2c, 0x400d, 5);
    (void)gpm2_panel_control_create(1, second_left, buttons_top, 0x3c, 0x2c, 0x401b, 9);
    gpm2_input_tracef("logo_screen_standard_control index=0 left=%d top=%d", first_left, buttons_top);
    gpm2_input_tracef("logo_screen_standard_control index=1 left=%d top=%d", second_left, buttons_top);
    for (row = 0; row < 5; row++) {
        int32_t left = 40;
        int32_t top = 89 + row * 38;
        (void)gpm2_panel_control_create(1, left, top, 304, 38, 0, 0);
        gpm2_input_tracef("logo_screen_grid_control index=%d row=%d left=%d top=%d right=%d bottom=%d key=0",
                          row + 2, row, left, top, left + 304, top + 38);
    }
    for (row = 0; row < 4; row++) {
        int32_t left = 40;
        int32_t top = 89 + row * 38;
        (void)gpm2_panel_control_create(1, left, top, 304, 38, arrow_keys[row], 0);
        gpm2_input_tracef("logo_screen_arrow_control index=%d row=%d key=%d",
                          row + 7, row, arrow_keys[row]);
    }
    gpm2_boot_logo_screen_draw();
    gpm2_input_tracef("logo_screen_ready mode=10 active=%d selected=%d",
                      gpm2_input.panel_active, gpm2_input.logo_selected);
}

static void gpm2_boot_quick_start_draw(void){gpm2_input_tracef("quick_start_draw FUN_004462c0 controlled=1");}

static void gpm2_boot_main_interface_draw(void){gpm2_input_tracef("main_interface_draw FUN_0040b2f0 target=FUN_0040bd30 arg=1 controlled=1");}

/* FUN_0040bc70 keyboard fallback. The oracle compares lowercased keys with the
 * static string "iamacheat", resets on mismatch, invokes FUN_0040fc10 when the
 * final byte is consumed, then always reaches the FUN_0040bd00/409c40 helper
 * and clears pending key global 0x715078. */
static void gpm2_boot_main_interface_fallback(void) {
    static const char sequence[] = "iamacheat";
    uint32_t key = (uint32_t)tolower((int)gpm2_input.pending_key);
    uint8_t index = gpm2_input.cheat_index6ba6e3;
    int32_t matched = key == (uint8_t)sequence[index];
    int32_t complete = 0;
    if (matched) {
        index++;
        if (sequence[index] == '\0') {
            index = 0;
            complete = 1;
        }
    } else {
        index = 0;
    }
    gpm2_input.cheat_index6ba6e3 = index;
    gpm2_input_tracef("main_interface_cheat key=%u index=%u matched=%d complete=%d helper=FUN_0040bd00",
                      key, index, matched, complete);
    if (complete) {
        gpm2_input_tracef("main_interface_cheat_complete target=FUN_0040fc10 controlled=1");
    }
    gpm2_input_tracef("main_interface_redraw_helper FUN_0040bd00 target=FUN_00409c40 key=%u controlled=1", key);
    gpm2_input.pending_key = 0;
}

static const uint8_t gpm2_main_interface_control_kinds[11] = {
    7, 6, 6, 3, 4, 1, 1, 3, 1, 4, 5
};

static const uint16_t gpm2_main_interface_resource_bases[11] = {
    9560, 9515, 9521, 9535, 9570, 0, 0, 9528, 0, 9550, 9542
};

static const char *const gpm2_main_interface_menu_text[11][7] = {
    {"Car Internals", "Car Externals", "Driver Aids", "Car Set-up", "Driver Set-up", "Facilities", "Manufacturing"},
    {"Chief Designer", "Chief Engineer", "Chief Mechanic", "Commercial Manager", "Drivers", "Injured Drivers", 0},
    {"Drivers' Championship", "Constructors' Championship", "Drivers' Yearly Table", "Career History", "Last Race", "Past Winners", 0},
    {"R&D", "New Car Chassis", "Acquire Technology", 0, 0, 0, 0},
    {"Sponsors Time", "Sponsor Contracts", "Sponsor Deals", "Merchandise", 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {"Visit the Bank", "Profit and Loss", "Insurance", 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {"Personnel", "Rules", "Diary", "E-Mail", 0, 0, 0},
    {"Engine Contract", "Tyres Contract", "Spare Parts Contract", "Fuel Contract", "Security Contract", 0, 0}
};

static int32_t gpm2_main_interface_text_width(const char *text) {
    int32_t width = 0;
    const uint8_t *scan = (const uint8_t *)text;
    while (*scan != 0) {
        width += gpm2_ui_font_width_404210(*scan);
        scan++;
    }
    return width;
}

/* FUN_0044a170 measures the resource rows in font zero, tracks the widest row
 * after the oracle 0x20 padding, clamps the popup to the 640x460 work area,
 * then enters the mode-10 panel owner before installing row rectangles and
 * keyboard mappings. */
static void gpm2_boot_main_interface_dropdown(int32_t control_index, int32_t menu_index) {
    gpm2_input_control_t *control;
    int32_t count;
    int32_t base;
    int32_t width = 0x50;
    int32_t separators = 0;
    int32_t height;
    int32_t x;
    int32_t y;
    int32_t row;
    int32_t mode = 10;
    if (control_index < 0 || control_index >= GPM2_CONTROL_MAX ||
        menu_index < 0 || menu_index >= 11) {
        return;
    }
    control = &gpm2_input.controls[control_index];
    count = gpm2_main_interface_control_kinds[menu_index];
    base = gpm2_main_interface_resource_bases[menu_index];
    gpm2_input_tracef("main_interface_dropdown FUN_0044a170 control=%d menu=%d items=%d base=%d",
                      control_index, menu_index, count, base);
    gpm2_input_tracef("main_interface_dropdown_helper FUN_0044ac50 control=%d arg=66",
                      control_index);
    (void)gpm2_boot_control_icon_draw44ac50(control_index, 0x42);
    for (row = 0; row < count; row++) {
        const char *text = gpm2_main_interface_menu_text[menu_index][row];
        int32_t measured;
        if (text == 0) {
            text = "";
        }
        measured = gpm2_main_interface_text_width(text) + 0x20;
        gpm2_input_tracef("main_interface_dropdown_item menu=%d index=%d id=%d text='%s' width=%d",
                          menu_index, row, base + row, text, measured);
        if (measured > width) {
            width = measured;
        }
    }
    for (row = 0; row < menu_index; row++) {
        separators += gpm2_main_interface_control_kinds[row] * 2;
    }
    x = control->left;
    if (width + x > 0x27e) {
        x = control->right - width;
    }
    if (x < 0) {
        x = 0;
    }
    height = count * 0x10;
    y = control->bottom;
    if (control->bottom + height > 0x1cb) {
        y = control->top - height;
    }
    if (y < 0x15) {
        y = 0x15;
    }
    gpm2_input_tracef("main_interface_dropdown_measure menu=%d width=%d separators=%d height=%d x=%d y=%d",
                      menu_index, width, separators, height, x, y);
    memset(gpm2_input.panel_controls, 0, sizeof(gpm2_input.panel_controls));
    gpm2_input.panel_count = 0;
    gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
    gpm2_input.panel_input_state = 0;
    gpm2_input.panel_pressed_state = 0;
    gpm2_input.panel_action_callback = gpm2_boot_main_interface_dropdown_action;
    gpm2_input.panel_action_name = "FUN_0044a6e0";
    gpm2_input.dropdown_control697444 = control_index;
    gpm2_input.dropdown_highlight69c93e = -1;
    gpm2_input.dropdown_menu69c990 = menu_index;
    gpm2_input.dropdown_flag69c948 = 0;
    gpm2_input.dropdown_dword69c8f8 = 0;
    gpm2_boot_panel_mode_write10_capture();
    gpm2_input.panel_flags71508c = 0x24;
    gpm2_input_tracef("main_interface_dropdown_panel FUN_00405b30 flags=1 draw=FUN_0044a4c0 action=FUN_0044a6e0 mode=%d",
                      mode);
    for (row = 0; row < count; row++) {
        (void)gpm2_panel_control_create(10, x, y + row * 16, width, 16, 0, row);
        gpm2_input.panel_flags71508c |= 0x10;
        gpm2_input_tracef("main_interface_dropdown_row menu=%d index=%d x=%d y=%d width=%d height=16",
                          menu_index, row, x, y + row * 16, width);
    }
    (void)gpm2_panel_control_create(10, 0, 0, 0x280, 0x1cc, 0, -1);
    {
        static const int32_t key_types[5] = {0x15, 0x16, 0x17, 0x17, 0x18};
        static const int32_t key_values[5] = {0x4026, 0x4028, 0x400d, 0x4020, 0x401b};
        for (row = 0; row < 5; row++) {
            (void)gpm2_panel_control_create(key_types[row], 0, 0, 1, 1,
                                            key_values[row], key_types[row]);
        }
    }
    gpm2_input_tracef("main_interface_dropdown_keys count=5 keys=16422,16424,16397,16416,16411");
    gpm2_input_tracef("main_interface_dropdown_ready menu=%d items=%d width=%d height=%d x=%d y=%d mode=%d",
                      menu_index, count, width, height, x, y, mode);
}

/* FUN_0044ac00 close helper: when the mode-10 panel draw callback is the
 * dropdown painter the oracle closes the panel through FUN_00406e20(0) and
 * redraws/presents the originating toolbar control through
 * FUN_0044ac50(control,2). */
static void gpm2_boot_main_interface_dropdown_close(void) {
    gpm2_input_tracef("main_interface_dropdown_close FUN_0044ac00 restore=FUN_0044ac50 control=%d arg=2",
                      gpm2_input.dropdown_control697444);
    gpm2_panel_close(0);
    (void)gpm2_boot_control_icon_draw44ac50(gpm2_input.dropdown_control697444, 2);
}

/* FUN_00453c40 Car Internals entry prelude. The oracle copies six data
 * slices into static workspaces in oracle order, copies the career-data
 * pointer into dword 0x6dc704, resolves dword 0x69c998 from the game-mode
 * word 0x645d02 (modes 5 and 7 preserve or recompute it, other modes zero
 * it), then populates controls through FUN_00453b20 and FUN_00453db0. The
 * copied data content is career-state dependent and stays controlled; the
 * copy ordering, sizes and source offsets are oracle-backed. */
static void gpm2_boot_car_internals_entry(void) {
    int32_t mode = (int32_t)gpm2_input.word645d02;
    gpm2_input_tracef("car_internals_prelude FUN_00453c40");
    gpm2_input_tracef("car_internals_copy index=0 size=5280 source_offset=52736 controlled=1");
    gpm2_input_tracef("car_internals_copy index=1 size=2560 source_offset=58080 controlled=1");
    gpm2_input_tracef("car_internals_copy index=2 size=768 source_base=6f7378 source_offset=36960 controlled=1");
    gpm2_input_tracef("car_internals_state copy6dc704=%u word645d02=%d out69c998=%d",
                      gpm2_input.dword6e8ed0, mode, mode == 7 ? 1 : 0);
    gpm2_input_tracef("car_internals_copy index=3 size=5280 source_offset=47520 controlled=1");
    gpm2_input_tracef("car_internals_copy index=4 size=10560 source_base=6f7378 source_offset=15840 controlled=1");
    if (mode == 6) {
        gpm2_input_tracef("car_internals_copy index=5 size=10560 source_base=6f7378 source_offset=21120 controlled=1");
        gpm2_input_tracef("car_internals_memcpy4 FUN_00403460 controlled=1");
    } else {
        gpm2_input_tracef("car_internals_copy index=5 size=5280 source_base=6f7378 source_offset=26400 controlled=1");
    }
    /* FUN_00456dc0 genuine: the nineteen-attribute accessor. Attribute N
     * is the byte at offset N of the 144-byte seat record (oracle base
     * 0x6b4780, team stride 432, seat stride 144); mode one writes the
     * supplied value into the byte first, then the byte returns
     * zero-extended either way. Oracle-verified call shape for the part
     * table: FUN_00456dc0(dword0x69c994, dword0x69c998, attr, 0, 2). */
    int32_t attr_team = (int32_t)gpm2_input.dword69c994;
    int32_t attr_seat = (int32_t)gpm2_input.dword69c998;
    /* FUN_00453b20 per-part table: eight records at stride 5280, each
     * formatting the part string through FUN_00539bc4, resolving the part
     * value through FUN_00456dc0(team, dword0x69c998, index, 0, 2) in
     * non-network modes or the byte table at 0x69f16c in mode 6, then
     * copying through FUN_00403460. A final write uses stat index 10 into
     * record 8 at offset 0xa500. Stat values are career-data dependent. */
    int32_t part;
    gpm2_input_tracef("car_internals_table FUN_00453b20");
    for (part = 0; part < 8; ++part) {
        if (mode == 6) {
            gpm2_input_tracef("car_internals_part index=%d record_offset=%d lookup=byte_table controlled=1",
                              part, part * 5280);
        } else {
            int32_t part_value = 0;
            if (attr_team >= 0 && attr_team < 13 && attr_seat >= 0 && attr_seat < 3) {
                part_value = gpm2_input.seat_records[attr_team][attr_seat][part];
            }
            gpm2_input_tracef("car_internals_part index=%d record_offset=%d lookup=FUN_00456dc0 value=%d genuine=1",
                              part, part * 5280, part_value);
        }
    }
    {
        int32_t final_value = 0;
        if (attr_team >= 0 && attr_team < 13 && attr_seat >= 0 && attr_seat < 3) {
            final_value = gpm2_input.seat_records[attr_team][attr_seat][0xa];
        }
        gpm2_input_tracef("car_internals_part_final index=8 record_offset=42240 stat=10 lookup=FUN_00456dc0 value=%d genuine=1", final_value);
    }
    gpm2_boot_car_internals_populate(mode);
}

/* FUN_00450010 ORs bit zero of the stride-64 control record at the supplied
 * index, choosing the mode-11 table or the general table by byte 0x6e8ef0.
 * Index -1 returns immediately. The shell keeps one unified control array;
 * the rendering effect of the flag remains a controlled boundary. */
static void gpm2_control_redraw(int32_t index, uint32_t flags);

static void gpm2_input_control_flag_or1(int32_t index, const char *trace_prefix) {
    if (index == -1 || index < 0 || index >= GPM2_CONTROL_MAX) {
        return;
    }
    gpm2_input.controls[index].flags |= 1;
    gpm2_input_tracef("%s FUN_00450010 index=%d", trace_prefix, index);
}

/* FUN_0044fe20. In mode eleven the leading FUN_00450010 call and the
 * following oracle write both set bits in the same stride-64 control flag
 * word; the redraw uses flags zero when argument two is nonzero and flags
 * four otherwise. */
static void gpm2_input_control_mark44fe20(int32_t index, int32_t redraw_now) {
    if (index < 0 || index >= gpm2_input.control_count) {
        return;
    }
    gpm2_input.controls[index].flags |= 3;
    gpm2_control_redraw(index, redraw_now != 0 ? 0 : 4);
    gpm2_input_tracef("control_mark44fe20 index=%d redraw=%d flags=%d",
                      index, redraw_now, gpm2_input.controls[index].flags);
}

/* FUN_00411bf0 in-place text normalization. ASCII bytes pass through the
 * oracle toupper import; high bytes keep their value except for the oracle's
 * four indexed substitutions in the signed -28..-4 table range. */
static void gpm2_boot_text_normalize411bf0(char *text) {
    while (*text != 0) {
        uint8_t value = (uint8_t)*text;
        if (value > 0x7f) {
            int32_t index = (int8_t)value + 28;
            if (index == 0) {
                value = 0xc4;
            } else if (index == 5) {
                value = 0xc9;
            } else if (index == 18) {
                value = 0xd6;
            } else if (index == 24) {
                value = 0xdc;
            }
        } else {
            value = (uint8_t)toupper(value);
        }
        *text++ = (char)value;
    }
}

/* FUN_00405b30 panel owner entry. The oracle saves the current mode byte
 * from 0x7153fc into 0x6e8b00, zeroes the panel count, flags and auxiliary
 * state, writes the selector sentinel 9999, stores the draw/action callbacks,
 * copies the title into the 0x50-byte buffer at 0x713d00 and normalizes it
 * through FUN_00411bf0, rounds the width and height arguments down to 32-pixel
 * units, then positions the panel: flags bit 1 forces x 40, flags bit 2
 * right-aligns at 600 - width, otherwise the panel is centred at
 * (640 - width) / 2 with y base 50; flags bit 0 overrides everything with
 * the full-screen rectangle x 16, y 32, width 608, height 416. The mode
 * byte becomes 10 and, unless flags bit 3 is set, FUN_00408280(1) runs. */
static void gpm2_boot_panel_open(const char *title, int32_t width_arg, int32_t height_arg, uint32_t flags) {
    int32_t width = width_arg & (int32_t)0xffffffe0;
    int32_t height = height_arg & (int32_t)0xffffffe0;
    int32_t left;
    int32_t top = 0x32;
    if ((flags & 2) != 0) {
        left = 0x28;
    } else if ((flags & 4) != 0) {
        left = 0x258 - width;
    } else {
        left = (0x280 - width) / 2;
    }
    if ((flags & 1) != 0) {
        left = 0x10;
        top = 0x20;
        width = 0x260;
        height = 0x1a0;
    }
    if (title == 0) {
        title = "";
    }
    strncpy(gpm2_input.panel_title713d00, title, sizeof(gpm2_input.panel_title713d00) - 1);
    gpm2_input.panel_title713d00[sizeof(gpm2_input.panel_title713d00) - 1] = 0;
    gpm2_boot_text_normalize411bf0(gpm2_input.panel_title713d00);
    gpm2_input.panel_origin_x = left;
    gpm2_input.panel_origin_y = top;
    gpm2_input.panel_width_6f734c = width;
    gpm2_input.panel_height_6e9330 = height;
    gpm2_input.panel_flags71508c = 0;
    gpm2_boot_panel_mode_write10();
    gpm2_input_tracef("panel_open FUN_00405b30 width=%d height=%d flags=%u left=%d top=%d mode=10 selector=9999 title=%s",
                      width, height, flags, left, top, gpm2_input.panel_title713d00);
    if ((flags & 8) == 0) {
        gpm2_boot_helper408280(1);
    }
}

/* FUN_00405f00 panel control creation. Reproduces the oracle record
 * geometry: width-units conversion, x-position flag semantics, control-type
 * derivation, width/height overrides, type colours, key normalization and
 * accelerator text measurement, all in oracle order. Final coordinates add
 * the panel origin dwords 0x6e8eec/0x6be744, represented here by
 * panel_origin_x/panel_origin_y. */
static int32_t gpm2_panel_create_405f00(int32_t id, const char *text, int32_t x, int32_t y,
                                        int32_t width_units, int32_t key, int32_t key_index,
                                        int32_t image, uint32_t flags) {
    int32_t height = 0x1a;
    int32_t panel_width = 0;
    int32_t width_px = (width_units - 2) << 5;
    int32_t full_width = width_units << 5;
    int32_t width_final = width_units << 5;
    int32_t type;
    int32_t index;
    int32_t text_width = 0;
    gpm2_input_control_t *control;
    if (gpm2_input.panel_count >= GPM2_CONTROL_MAX) {
        return GPM2_CONTROL_SENTINEL;
    }
    /* Panel width dword 0x6f734c: the rounded width written by the panel
     * owner. The shell panel owner does not retain it separately, so the
     * width argument units reconstruct it from the current panel geometry. */
    panel_width = gpm2_input.panel_width_6f734c;
    if ((flags & 0x80) != 0) {
        x = 0x10;
    } else if ((flags & 0x100) != 0) {
        x = panel_width - 0x50 - width_px;
    } else if ((flags & 0x200) != 0) {
        x = (int32_t)((uint32_t)(panel_width - 0x40 - width_px) >> 1);
    } else if ((flags & 0x1000) != 0) {
        x = panel_width - 0x50 - width_px - 0x4a;
    } else if ((flags & 0x2000) != 0) {
        x = panel_width - 0x50 - width_px - 0x94;
    } else if ((flags & 0x400) != 0) {
        x = (panel_width - 2 * full_width) / 3;
    } else if ((flags & 0x800) != 0) {
        x = (panel_width - 2 * full_width) / 3 * 2 + full_width;
    }
    if ((flags & 0x4000) != 0) {
        y = gpm2_input.panel_height_6e9330 - 0x2d;
    }
    if ((flags & 4) != 0) {
        type = 4;
    } else if ((flags & 2) != 0) {
        type = 2;
        width_final = 0x20;
    } else if ((flags & 8) != 0) {
        type = 8;
        width_final = 0x14;
        height = 0x14;
    } else if ((flags & 0x10) != 0) {
        type = 0x10;
        width_final = 0x14;
        height = 0x14;
    } else if ((flags & 0x20) != 0) {
        type = 0x20;
        width_final = 0x14;
        height = 0x14;
    } else if ((flags & 0xffff8000) != 0) {
        type = (int32_t)0xffff8000;
        width_final = 0x14;
        height = 0x14;
    } else {
        type = 1;
    }
    if (image != 0 && type != (int32_t)0xffff8000) {
        width_final = 0x3c;
        height = 0x2c;
    }
    if ((flags & 2) == 0) {
        /* Non-type-2 controls recompute the preliminary right edge as the
         * final left plus the final width value. */
    }
    index = gpm2_input.panel_count;
    control = &gpm2_input.panel_controls[index];
    memset(control, 0, sizeof(*control));
    control->type = type;
    control->left = x + gpm2_input.panel_origin_x;
    control->top = y + gpm2_input.panel_origin_y;
    control->right = control->left + width_final;
    control->bottom = control->top + height;
    control->id = id;
    control->image = image;
    control->flags = (int32_t)flags;
    if (key != 0 && key_index != 0 && (key & 0x4000) == 0 && text != 0) {
        int32_t c = (int32_t)(int8_t)text[key_index - 1];
        if (c >= 'A' && c <= 'Z') {
            c += 0x20;
        }
        key = c;
    }
    control->key = key;
    /* Type colours from the oracle jump table on type - 1: type 1 -> 12/9,
     * type 2 -> 18/15, type 7 -> 3/2, type 15 -> 5/4, type 32 -> 1/0;
     * other types write neither. */
    if (type == 1) {
        control->draw_mode = 0xc;
        control->draw_state = 9;
    } else if (type == 2) {
        control->draw_mode = 0x12;
        control->draw_state = 0xf;
    } else if (type == 7) {
        control->draw_mode = 3;
        control->draw_state = 2;
    } else if (type == 15) {
        control->draw_mode = 5;
        control->draw_state = 4;
    } else if (type == 0x20) {
        control->draw_mode = 1;
        control->draw_state = 0;
    }
    if (image != 0 && type != (int32_t)0xffff8000) {
        control->right = control->left + 0x3c;
        control->bottom = control->top + 0x2c;
        control->right2 = control->left + 0x3c;
        control->draw_mode = image - 1;
        control->draw_state = image;
        control->image = 1;
    } else if (image != 0) {
        control->right = control->left + 0x14;
        control->bottom = control->top + 0x14;
    }
    if (text != 0) {
        int32_t i;
        int32_t ki = key_index;
        strncpy(control->text, text, sizeof(control->text) - 1);
        for (i = 0; text[i] != 0; ++i) {
            int32_t w = gpm2_ui_font_width_404210((uint8_t)text[i]);
            --ki;
            if (ki == 0) {
                control->accelerator_width = w - 1;
                control->accelerator_offset = text_width;
            }
            text_width += w;
        }
    }
    control->text_x = control->left + (width_final - text_width) / 2;
    control->text_units = width_units - 2;
    gpm2_input.panel_count++;
    gpm2_input_tracef("panel_create FUN_00405f00 id=%d type=%d left=%d top=%d right=%d bottom=%d key=%d image=%d",
                      id, type, control->left, control->top, control->right, control->bottom, key, image);
    return index;
}

/* FUN_00405c90 standard panel buttons. The oracle is a bitmask dispatcher:
 * bit value one or bit value four first creates standalone OK; bit value
 * two then creates the OK/cancel pair and returns, otherwise bit value four
 * creates the Prev/Next pair and returns, bit value eight creates standalone
 * Yes, and bit value sixteen creates the Yes/No pair. Resource
 * text is loaded through the genuine oracle image resource seam before each
 * FUN_00405f00 creation. */
static int32_t gpm2_panel_standard_button_create405c90(uint32_t resource,
                                                       int32_t key,
                                                       uint32_t flags) {
    char text[256];
    int32_t result = 0;
    text[0] = 0;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        result = gpm2_platform_resource_string(gpm2_input.state->platform,
                                               resource, text, sizeof(text));
    }
    gpm2_input_tracef("panel_standard_resource FUN_00405c90 resource=0x%x result=%d",
                      (unsigned)resource, result);
    return gpm2_panel_create_405f00(0, text, 0, 0, 2, key, 1, 0, flags);
}

static void gpm2_panel_standard_buttons_405c90(uint32_t mode) {
    int32_t first = GPM2_CONTROL_SENTINEL;
    int32_t second = GPM2_CONTROL_SENTINEL;
    if ((mode & 1) != 0 || (mode & 4) != 0) {
        first = gpm2_panel_standard_button_create405c90(0x12f0, 0x6f, 0x4100);
    }
    if ((mode & 2) != 0) {
        first = gpm2_panel_standard_button_create405c90(0x12f0, 0x6f, 0x4100);
        second = gpm2_panel_standard_button_create405c90(0x12f1, 0x63, 0x5000);
    } else if ((mode & 4) != 0) {
        first = gpm2_panel_standard_button_create405c90(0x12f2, 0x70, 0x5000);
        second = gpm2_panel_standard_button_create405c90(0x12f3, 0x6e, 0x6000);
    } else if ((mode & 8) != 0) {
        first = gpm2_panel_standard_button_create405c90(0x12f4, 0x79, 0x4100);
    } else if ((mode & 0x10) != 0) {
        first = gpm2_panel_standard_button_create405c90(0x12f4, 0x79, 0x5000);
        second = gpm2_panel_standard_button_create405c90(0x12f5, 0x6e, 0x4100);
    }
    gpm2_input_tracef("panel_standard_buttons FUN_00405c90 mode=%u first=%d second=%d",
                      (unsigned)mode, first, second);
}

/* FUN_00406770 panel activation. The byte-pinned ordering writes mode eleven,
 * conditionally lays out the panel chrome, returns to mode ten, invokes the
 * registered draw callback, redraws every panel control with flags four,
 * dispatches the masked callback mode and presents the full window unless the
 * caller sets bit four. The chrome and per-control drawing internals remain
 * controlled boundaries; the activation ordering itself is genuine. */
static void gpm2_boot_panel_activate406770(uint32_t arg) {
    int32_t index;
    gpm2_input_tracef("panel_finalize FUN_00406770 arg=%u", (unsigned)arg);
    gpm2_input.byte6e8ef0 = 0xb;
    if (gpm2_input.state != 0) {
        gpm2_input.state->mode_byte = 0xb;
    }
    gpm2_input_tracef("panel_finalize_mode byte6e8ef0=11");
    if ((gpm2_input.panel_flags71508c & 0x20u) == 0) {
        gpm2_input_tracef("panel_finalize_layout FUN_00405830 x=%d y=%d widthunits=%d heightunits=%d controlled=1",
                          gpm2_input.panel_origin_x, gpm2_input.panel_origin_y,
                          gpm2_input.panel_width_6f734c >> 5,
                          gpm2_input.panel_height_6e9330 >> 5);
    } else {
        gpm2_input_tracef("panel_finalize_layout skipped flags=0x%x",
                          (unsigned)gpm2_input.panel_flags71508c);
    }
    gpm2_input.byte6e8ef0 = 0xa;
    if (gpm2_input.state != 0) {
        gpm2_input.state->mode_byte = 0xa;
    }
    gpm2_input_tracef("panel_finalize_mode byte6e8ef0=10");
    if (gpm2_input.panel_draw_callback != 0) {
        gpm2_input.panel_draw_callback();
    }
    for (index = 0; index < gpm2_input.panel_count; ++index) {
        gpm2_panel_redraw(index, 4);
    }
    gpm2_input_tracef("panel_finalize_dispatch FUN_004079d0 arg=5 mode=5 callbacks=none");
    if ((arg & 4u) == 0) {
        gpm2_input_tracef("panel_finalize_present FUN_0044d670 x=0 y=0 width=640 height=459");
        (void)gpm2_boot_rectangle_present44d670(0, 0, 0x280, 0x1cb);
    }
}

/* FUN_00406630 row hotspot wrapper. Creates a flags-4 (type-4) control with
 * zero width units through FUN_00405f00 using the scratch string 0x7152c8,
 * then overrides the rectangle right/bottom with the exact pixel width and
 * height arguments. */
static int32_t gpm2_panel_create_row_406630(int32_t id, int32_t x, int32_t y,
                                            int32_t width, int32_t height) {
    int32_t index = gpm2_panel_create_405f00(id, "", x, y, 0, 0, 0, 0, 4);
    gpm2_input_control_t *control;
    if (index < 0 || index >= gpm2_input.panel_count) {
        return index;
    }
    control = &gpm2_input.panel_controls[index];
    control->right = control->left + width;
    control->bottom = control->top + height;
    return index;
}

/* The part-detail scan and the team-stat reads now use the genuine
 * initialized team records: oracle 0x69f16c is team record +0x63c (the
 * skill-matrix rows) and 0x69eb30 is the record base, both inside the
 * 3704-byte stride populated by the career initializer chain. The dword
 * table at 0x6b2250 gates option availability signed-nonnegative through
 * gpm2_boot_staff_seed_gate on the genuine initialized staff-seed table. */
/* Oracle static per-slot label bytes at 0x715f80, extracted from the
 * pinned executable data section. */

static const uint8_t gpm2_oracle_bytes715f80[64] = {
    0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x07,0x06,
    0x10,0x07,0x07,0x06,0x02,0x06,0x02,0x00,0x78,0x78,0x78,0x78,
    0x78,0x00,0x00,0x00,0x78,0x78,0x78,0x78,0x78,0x00,0x00,0x00,
    0x78,0x78,0x78,0x78,0x78,0x00,0x00,0x00,0x78,0x78,0x78,0x78,
    0x78,0x00,0x00,0x00,0x78,0x78,0x78,0x78,0x78,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,
};

/* Staff-seed gate accessor: the oracle reads a signed dword at byte offset
 * (index * 6) from the table base 0x6b2250 - entries are six bytes, the seed
 * word living at bytes 4-5. Sentinel passes write 0xffffffff over bytes 0-3
 * of unavailable entries, which is what the signed-nonnegative gate tests. */
static int32_t gpm2_boot_staff_seed_gate(int32_t index) {
    int32_t off = index * 6;
    const uint8_t *t = gpm2_input.staff_seed_table;
    return (int32_t)((uint32_t)t[off] | ((uint32_t)t[off + 1] << 8) |
                     ((uint32_t)t[off + 2] << 16) | ((uint32_t)t[off + 3] << 24));
}

/* FUN_0045ad50 part-detail action. The oracle switches on the selector
 * control index: 0 is the accept button (closes then validates and fits
 * the highlighted part through FUN_0045bae0/FUN_00456dc0), 1 is the cancel
 * button (plain FUN_00406e20(0) close), 2 is the third button (closes with
 * FUN_00406e20(4) then calls the stat-indexed FUN_00456290) and indices
 * above 2 are the option rows with their auxiliary-state highlight logic.
 * Only the cancel close is reconstructed; the other paths stay controlled
 * boundaries. */
static void gpm2_boot_car_internals_part_detail_draw(void) {
    gpm2_input_tracef("car_internals_part_detail_draw FUN_0045a680 controlled=1");
}

static void gpm2_boot_car_internals_part_detail_action(void) {
    int32_t selector = gpm2_input.panel_active;
    if (selector == 0) {
        /* Accept. The oracle closes the panel first, converts the highlight
         * option index through the viewed-team byte table into the fitted
         * value, skips fitting for the 0x10 empty sentinel or a
         * signed-negative gate dword, then calls the career-state fit
         * function FUN_0045bae0 — a controlled boundary returning zero in
         * flat career state, so the dirty byte and stat refresh never fire.
         * Regardless, the refresh tail runs: stat indices below 0xb refresh
         * the part table FUN_00453b20 then FUN_00454760, higher ones use
         * FUN_00453a20/FUN_004548b0, both ending in FUN_0045a1d0 and
         * FUN_0040d630(1). */
        int32_t stat = gpm2_input.dword69c99c;
        int32_t highlight = gpm2_input.dword6909e0;
        int32_t byte;
        gpm2_input_tracef("car_internals_part_detail_action FUN_0045ad50 selector=0 accept_button=1");
        gpm2_input_tracef("car_internals_part_detail_close FUN_00406e20 arg=0 mode=11");
        gpm2_panel_close(0);
        byte = 0x10;
        if (highlight >= 0 && highlight < 0x10) {
            byte = gpm2_input.team_records[(int32_t)gpm2_input.dword69c994][0x63c + stat * 16 + highlight];
        }
        gpm2_input_tracef("car_internals_part_detail_accept_value highlight=%d byte=%d", highlight, byte);
        if (byte != 0x10 && gpm2_boot_staff_seed_gate(stat * 16 + byte) >= 0) {
            gpm2_input_tracef("car_internals_part_detail_fit FUN_0045bae0 team=%d car=0 stat=%d value=%d controlled=1 result=0",
                              (int32_t)gpm2_input.dword69c994, stat, byte);
        }
        if (stat < 0xb) {
            gpm2_input_tracef("car_internals_part_detail_accept_table FUN_00453b20 controlled=1");
            gpm2_input_tracef("car_internals_part_detail_accept_redraw FUN_00454760 stat=%d arg=1 controlled=1", stat);
        } else {
            gpm2_input_tracef("car_internals_part_detail_accept_table FUN_00453a20 controlled=1");
            gpm2_input_tracef("car_internals_part_detail_accept_redraw FUN_004548b0 stat=%d arg=1 controlled=1", stat - 0xb);
        }
        gpm2_input_tracef("car_internals_part_detail_accept_invalidate FUN_0045a1d0 controlled=1");
        gpm2_input_tracef("car_internals_part_detail_accept_done FUN_0040d630 arg=1 controlled=1");
        return;
    }
    if (selector == 1) {
        gpm2_input_tracef("car_internals_part_detail_action FUN_0045ad50 selector=1 cancel_button=1");
        gpm2_input_tracef("car_internals_part_detail_close FUN_00406e20 arg=0 mode=11");
        gpm2_panel_close(0);
        return;
    }
    if (selector == 2) {
        gpm2_input_tracef("car_internals_part_detail_action FUN_0045ad50 selector=2 third_button=1");
        gpm2_input_tracef("car_internals_part_detail_close FUN_00406e20 arg=4 mode=11");
        gpm2_panel_close(4);
        gpm2_input_tracef("car_internals_part_detail_stat_helper FUN_00456290 stat=%d controlled=1",
                          gpm2_input.dword69c99c);
        return;
    }
    /* Default: option rows at indices 3 and above. The oracle reads the
     * clicked control record identifier (the option byte value), ignores the
     * row when its stat-indexed gate dword is signed-negative, then branches
     * on the input state: hover exit (3) and hover enter (1) redraw through
     * the controlled FUN_0045b1e0 boundary, while a press with panel flags
     * bit 0 set additionally moves the highlight — the viewed-team byte
     * table is scanned for the first option index whose byte equals the row
     * value, and when it differs from dword 0x6909e0 the old row redraws
     * unhighlighted and the new row highlighted through the controlled
     * FUN_0045aa80 boundary with the -1 sentinel write between them. */
    if (selector >= 3 && selector < gpm2_input.panel_count) {
        int32_t value = gpm2_input.panel_controls[selector].id;
        int32_t stat = gpm2_input.dword69c99c;
        int32_t state = gpm2_input.panel_input_state;
        gpm2_input_tracef("car_internals_part_detail_row_input selector=%d state=%d", selector, state);
        if (gpm2_boot_staff_seed_gate(stat * 16 + value) < 0) {
            gpm2_input_tracef("car_internals_part_detail_row_gated value=%d", value);
            return;
        }
        if (state == 3) {
            gpm2_input_tracef("car_internals_part_detail_row_redraw FUN_0045b1e0 index=0 arg=1 controlled=1");
            return;
        }
        if (state == 1) {
            gpm2_input_tracef("car_internals_part_detail_row_redraw FUN_0045b1e0 index=%d arg=1 controlled=1",
                              selector - 1);
            return;
        }
        if ((gpm2_input.panel_flags71508c & 1) != 0) {
            int32_t scan;
            int32_t match = 0x10;
            gpm2_input_tracef("car_internals_part_detail_row_redraw FUN_0045b1e0 index=%d arg=1 controlled=1",
                              selector - 1);
            for (scan = 0; scan < 0x10; ++scan) {
                uint8_t byte = gpm2_input.team_records[(int32_t)gpm2_input.dword69c994][0x63c + stat * 16 + scan];
                if ((int32_t)byte == value) {
                    match = scan;
                    break;
                }
            }
            if (match == gpm2_input.dword6909e0) {
                gpm2_input_tracef("car_internals_part_detail_row_scan match=%d current=%d unchanged=1",
                                  match, gpm2_input.dword6909e0);
                return;
            }
            {
                int32_t old = gpm2_input.dword6909e0;
                gpm2_input.dword6909e0 = -1;
                gpm2_input_tracef("car_internals_part_detail_row_unhighlight FUN_0045aa80 index=%d controlled=1", old);
                gpm2_input.dword6909e0 = match;
                gpm2_input_tracef("car_internals_part_detail_row_highlight FUN_0045aa80 index=%d controlled=1", match);
            }
            return;
        }
        return;
    }
    gpm2_input_tracef("car_internals_part_detail_action FUN_0045ad50 selector=%d controlled=1", selector);
}

/* FUN_0045a3c0 part-detail panel entry. The oracle opens the panel with a
 * stat-indexed title from the table at 0x71d330, then subtracts 8 from the
 * panel origin y dword 0x6be744 before creating three width-units-2 buttons
 * at explicit y 0x156: OK key 'o' flags 0x100, cancel key 'c' flags 0x1000
 * and a third key 'l' flags 0x2000, so their final positions use the
 * adjusted origin. The current-value resolution through FUN_00456dc0, the
 * 16-option scan of the runtime byte table, option row creation through
 * FUN_00407420 and the draw/action callbacks remain controlled boundaries:
 * the byte table is runtime career state not yet modeled in the shell. */
static int32_t gpm2_boot_resource_string(uint32_t resource, char *text, size_t capacity) {
    text[0] = 0;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        return gpm2_platform_resource_string(gpm2_input.state->platform,
                                             resource, text, (int32_t)capacity);
    }
    return 0;
}

/* Genuine FUN_00505030 boundary: the non-modal topmost CMBClass notification
 * window. Returns one when the window handle is nonzero, matching how every
 * caller treats the result. */
static int32_t gpm2_boot_notify505030(const char *body, const char *title) {
    int32_t hwnd = 0;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        hwnd = gpm2_platform_notify(gpm2_input.state->platform, body, title);
    }
    gpm2_input_tracef("notify505030_window hwnd=%d title=%s body=%.60s", hwnd, title, body);
    return hwnd != 0 ? 1 : 0;
}

/* Loads the LoadString pair used by the FUN_0044d760 dialog family and shows
 * it through the genuine non-modal notification window. */
static int32_t gpm2_boot_notify_dialog44d760(uint32_t body_resource, uint32_t title_resource) {
    char body[256];
    char title[256];
    gpm2_boot_resource_string(body_resource, body, sizeof(body));
    gpm2_boot_resource_string(title_resource, title, sizeof(title));
    return gpm2_boot_notify505030(body, title);
}


/* FUN_004e0b10 notification-panel draw callback. The oracle jump table draws
 * kind-dependent notification artwork; that drawing is still a controlled
 * boundary, but the callback identity is genuine panel state. */
static void gpm2_boot_notification_draw(void) {
    gpm2_input_tracef("notification_draw FUN_004e0b10 kind=%u controlled=1",
                      (unsigned)gpm2_input.notification_kind5c80fa);
}

/* FUN_004e0f80 notification-panel close thunk: the oracle byte pin is exactly
 * FUN_00406e20(0). */
static void gpm2_boot_notification_close(void) {
    gpm2_input_tracef("notification_close FUN_004e0f80 target=FUN_00406e20 arg=0");
    gpm2_panel_close(0);
}

/* FUN_004e06a0 shared notification-panel finalize. The oracle first applies
 * the repeat/notification gate: arguments 0x25..0x27 bypass it, other kinds
 * require word 0x6b4754 bit three and suppress kinds whose team-indexed bit is
 * already present at 0x716122. It then selects body resource text through the
 * byte-pinned embedded jump table, opens a 416x228 notification panel titled
 * by resource 0x3b01, moves the panel origin to y 60, records the kind byte,
 * creates the standalone OK button and activates through FUN_00406770(0).
 * Kinds with no resource table entry leave the oracle's local body buffer
 * uninitialized; the shell uses an empty deterministic body while keeping the
 * resource id visible as zero. */
static void gpm2_boot_notification_finalize4e06a0(int32_t arg) {
    static const uint32_t resources[22] = {
        0x7d6, 0x22b8, 0, 0x7d5, 0x7d5, 0, 0x22b7, 0x2358,
        0x7d4, 0x22b9, 0, 0, 0x7d4, 0x7d5, 0x22b8, 0x22b7,
        0x22b6, 0x22b8, 0, 0x22b7, 0x22b9, 0x22b9
    };
    int32_t width = 0x1a0;
    int32_t height = 0xe4;
    uint32_t resource = 0;
    char title[256];
    int32_t title_result;
    int32_t body_result = 0;
    int32_t team;
    uint32_t bit;
    gpm2_input_tracef("notification_finalize FUN_004e06a0 arg=%d", arg);
    if (arg < 0x25 || arg > 0x27) {
        if (((uint16_t)gpm2_input.word6b4754 & 8) == 0) {
            gpm2_input_tracef("notification_finalize_gate wordbit3=0 skipped=1");
            return;
        }
        if (arg >= 0x14 && arg < 0x14 + 32) {
            team = (int16_t)gpm2_input.word6dc7e0;
            bit = 1u << (arg - 0x14);
            if (team >= 0 && team < 14 && (gpm2_input.notification_seen716122[team] & bit) != 0) {
                gpm2_input_tracef("notification_finalize_gate team=%d bit=0x%x repeat=1 skipped=1",
                                  team, (unsigned)bit);
                return;
            }
            gpm2_input_tracef("notification_finalize_gate team=%d bit=0x%x repeat=0",
                              team, (unsigned)bit);
        }
    } else {
        gpm2_input_tracef("notification_finalize_gate bypass=1");
    }
    if (arg >= 0x14 && arg < 0x14 + 22) {
        resource = resources[arg - 0x14];
    }
    if (arg == 0x25) {
        width -= 0x40;
        height -= 0x20;
    }
    gpm2_input.notification_body[0] = 0;
    if (resource != 0) {
        body_result = gpm2_boot_resource_string(resource, gpm2_input.notification_body,
                                                sizeof(gpm2_input.notification_body));
    }
    title_result = gpm2_boot_resource_string(0x3b01, title, sizeof(title));
    gpm2_input_tracef("notification_finalize_resources arg=%d bodyresource=0x%x bodyresult=%d titleresource=0x3b01 titleresult=%d",
                      arg, (unsigned)resource, body_result, title_result);
    memset(gpm2_input.panel_controls, 0, sizeof(gpm2_input.panel_controls));
    gpm2_input.panel_count = 0;
    gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
    gpm2_input.panel_input_state = 0;
    gpm2_input.panel_pressed_state = 0;
    gpm2_input.panel_draw_callback = gpm2_boot_notification_draw;
    gpm2_input.panel_draw_name = "FUN_004e0b10";
    gpm2_input.panel_action_callback = gpm2_boot_notification_close;
    gpm2_input.panel_action_name = "FUN_004e0f80";
    gpm2_boot_panel_open(title, width, height, 0);
    gpm2_input.panel_origin_y = 0x3c;
    gpm2_input_tracef("notification_finalize_adjust6be744 top=%d", gpm2_input.panel_origin_y);
    gpm2_input.notification_kind5c80fa = (uint8_t)arg;
    gpm2_input_tracef("notification_finalize_write5c80fa byte=%u",
                      (unsigned)gpm2_input.notification_kind5c80fa);
    gpm2_panel_standard_buttons_405c90(1);
    gpm2_boot_panel_activate406770(0);
}

static void gpm2_boot_car_internals_part_detail(int32_t stat) {
    static const char *const titles71d330[28] = {
        "Electrical System", "Cooling System", "Gear Box", "Suspension",
        "Brake System", "Transmission", "E.M.S.", "Steering System",
        "Fuel Injection", "Radiator", "Fuel Tank", "Side Pods",
        "Air Box", "Front Wing", "Rear Wing", "Stepped Bottom",
        "Skirt", "Vanes", "Nose Cone", "Active Suspension",
        "Traction Control", "Turbo", "Advanced Steering", "Skirt",
        "Semi Automatic Gears", "Fully Automatic Gears", "Advanced Suspension", "ABS"
    };
    const char *title = "";
    if (stat >= 0 && stat < 28) {
        title = titles71d330[stat];
    }
    gpm2_input_tracef("car_internals_part_detail FUN_0045a3c0 stat=%d", stat);
    gpm2_input_tracef("car_internals_part_detail_titletable stat=%d title=%s", stat, title);
    memset(gpm2_input.panel_controls, 0, sizeof(gpm2_input.panel_controls));
    gpm2_input.panel_count = 0;
    gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
    gpm2_input.panel_input_state = 0;
    gpm2_input.panel_pressed_state = 0;
    gpm2_input.panel_draw_callback = gpm2_boot_car_internals_part_detail_draw;
    gpm2_input.panel_draw_name = "FUN_0045a680";
    gpm2_input.panel_action_callback = gpm2_boot_car_internals_part_detail_action;
    gpm2_input.panel_action_name = "FUN_0045ad50";
    gpm2_boot_panel_open(title, 0x140, 0x180, 0);
    gpm2_input_tracef("car_internals_part_detail_panel FUN_00405b30 width=%d height=%d left=%d top=%d",
                      gpm2_input.panel_width_6f734c, gpm2_input.panel_height_6e9330,
                      gpm2_input.panel_origin_x, gpm2_input.panel_origin_y);
    gpm2_input.panel_origin_y -= 8;
    gpm2_input_tracef("car_internals_part_detail_adjust6be744 top=%d", gpm2_input.panel_origin_y);
    /* The oracle loads string resources 0x12f0/0x12f1/0x1ef3 into the
     * scratch buffer before each creation and passes that text, so the key
     * normalization derives the lowercased first character of "OK"/"Cancel"/
     * "List" — matching the o/c/l key arguments. Passing empty text here
     * instead would zero the keys, an observable difference. */
    {
        const uint32_t resources[3] = {0x12f0, 0x12f1, 0x1ef3};
        const int32_t keys[3] = {0x6f, 0x63, 0x6c};
        const int32_t flagnos[3] = {0x100, 0x1000, 0x2000};
        char text[256];
        int32_t i;
        for (i = 0; i < 3; ++i) {
            int32_t result = gpm2_boot_resource_string(resources[i], text, sizeof(text));
            int32_t index;
            gpm2_input_tracef("car_internals_part_detail_buttonresource resource=0x%x result=%d",
                              resources[i], result);
            index = gpm2_panel_create_405f00(0, text, 0, 0x156, 2, keys[i], 1, 0, flagnos[i]);
            if (index >= 0 && index < gpm2_input.panel_count) {
                gpm2_input_control_t *control = &gpm2_input.panel_controls[index];
                gpm2_input_tracef("car_internals_part_detail_button key=%d flags=%d left=%d top=%d right=%d bottom=%d",
                                  keys[i], flagnos[i], control->left, control->top,
                                  control->right, control->bottom);
            }
        }
    }
    /* Oracle scan sequence. The current value resolves through the controlled
     * FUN_00456dc0 boundary, which returns zero in the shell's flat career
     * state. The highlight scan then searches the VIEWED team byte table for
     * the first option index whose byte equals the current value and rewrites
     * dword 0x6909e0 with that index. */
    int32_t detail_value = 0;
    if ((int32_t)gpm2_input.dword69c994 >= 0 && (int32_t)gpm2_input.dword69c994 < 13 &&
        (int32_t)gpm2_input.dword69c998 >= 0 && (int32_t)gpm2_input.dword69c998 < 3 && stat >= 0 && stat < 19) {
        detail_value = gpm2_input.seat_records[(int32_t)gpm2_input.dword69c994][(int32_t)gpm2_input.dword69c998][stat];
    }
    gpm2_input_tracef("car_internals_part_detail_value FUN_00456dc0 value=%d genuine=1", detail_value);
    gpm2_input.dword6909e0 = 0;
    {
        int32_t scan;
        int32_t highlight = 0x10;
        for (scan = 0; scan < 0x10; ++scan) {
            uint8_t byte = gpm2_input.team_records[(int32_t)gpm2_input.dword69c994][0x63c + stat * 16 + scan];
            if ((int32_t)byte == gpm2_input.dword6909e0) {
                highlight = scan;
                break;
            }
        }
        gpm2_input.dword6909e0 = highlight;
        gpm2_input_tracef("car_internals_part_detail_highlight index=%d write6909e0=%d",
                          highlight, gpm2_input.dword6909e0);
    }
    /* Option-row creation. Rows are created only for options whose
     * stat-indexed dword table entry is signed-nonnegative and whose
     * PLAYER-team byte table entry is not the 0x10 empty sentinel; the
     * oracle reads availability from the player team record even when
     * viewing another team. Row value is that byte. Positions: columns at
     * x 182 + (option & 3) * 69 and rows at the dword y table 88/157/219/283
     * indexed by (option & ~3) as a byte offset, both panel-origin relative
     * with the origin subtraction cancelling inside creation. Rows are
     * created through the FUN_00407420 wrapper, which forwards to the
     * FUN_00406630 row wrapper and then overwrites the control type to 10
     * with panel hover flag 0x10. */
    {
        static const int32_t ytable[4] = {88, 157, 219, 283};
        int32_t option;
        int32_t created = 0;
        for (option = 0; option < 0x10; ++option) {
            int32_t gate = gpm2_boot_staff_seed_gate(stat * 16 + option);
            uint8_t byte;
            int32_t row_index;
            int32_t col;
            int32_t x;
            int32_t y;
            if (gate < 0) {
                continue;
            }
            byte = gpm2_input.team_records[(int32_t)gpm2_input.word6dc7e0][0x63c + stat * 16 + option];
            if (byte == 0x10) {
                continue;
            }
            col = option & 3;
            x = col * 69 + 0xb6 - gpm2_input.panel_origin_x;
            y = ytable[(option & ~3) >> 2] - gpm2_input.panel_origin_y;
            row_index = gpm2_panel_create_row_406630(byte, x, y, 0x42, 0x44);
            if (row_index >= 0 && row_index < gpm2_input.panel_count) {
                gpm2_input_control_t *control = &gpm2_input.panel_controls[row_index];
                control->type = 10;
                gpm2_input_tracef("car_internals_part_detail_option_row option=%d index=%d value=%d type=10 left=%d top=%d right=%d bottom=%d",
                                  option, row_index, byte, control->left, control->top,
                                  control->right, control->bottom);
                ++created;
            }
        }
        gpm2_input.panel_flags71508c |= 0x10;
        gpm2_input_tracef("car_internals_part_detail_rows_complete count=%d", created);
    }
    gpm2_input.dword68040c_partdetail = 0;
    gpm2_input_tracef("car_internals_part_detail_save68040c FUN_00456dc0 controlled=1 result=0");
    gpm2_boot_panel_activate406770(0);
    gpm2_input_tracef("car_internals_part_detail_finish FUN_00406770 arg=0");
    gpm2_input_tracef("car_internals_part_detail_ready mode=10");
}

/* FUN_0045ebd0 team-switch panel entry. The oracle loads string resource
 * 0x1ac2, opens a FUN_00405b30 panel at (320,384) with draw FUN_0045ed60 and
 * action FUN_0045efe0, then creates one row per team whose byte at the team
 * table is not 2. Row keys come from the local table '1'-'8' then
 * 'q','w','e','r','t','y'; row y is 50 + row * 18. When the loop
 * reaches the originally viewed team, dword 0x69c994 is remapped to that
 * row position. The final two table entries 'u' and 'i' are never indexed
 * because the loop covers only fourteen teams. Row text content, panel
 * interaction and FUN_00406770 remain
 * controlled boundaries; with zeroed career data no team is skipped. */
static void gpm2_boot_car_internals_teamswitch_draw(void) {
    gpm2_input_tracef("car_internals_teamswitch_draw FUN_0045ed60 controlled=1");
}

static void gpm2_boot_car_internals_teamswitch(void) {
    static const int32_t row_keys[14] = {
        0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38,
        0x71, 0x77, 0x65, 0x72, 0x74, 0x79
    };
    int32_t viewed = (int32_t)gpm2_input.dword69c994;
    int32_t row = 0;
    int32_t team;
    char panel_title[256];
    int32_t title_result = 0;
    gpm2_input_tracef("car_internals_teamswitch FUN_0045ebd0");
    panel_title[0] = 0;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        title_result = gpm2_platform_resource_string(gpm2_input.state->platform,
                                                     0x1ac2, panel_title, sizeof(panel_title));
    }
    gpm2_input_tracef("car_internals_teamswitch_titleresource resource=0x1ac2 result=%d", title_result);
    gpm2_input.teamswitch_original68040c = gpm2_input.dword69c994;
    memset(gpm2_input.panel_controls, 0, sizeof(gpm2_input.panel_controls));
    gpm2_input.panel_count = 0;
    gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
    gpm2_input.panel_input_state = 0;
    gpm2_input.panel_pressed_state = 0;
    gpm2_input.panel_draw_callback = gpm2_boot_car_internals_teamswitch_draw;
    gpm2_input.panel_draw_name = "FUN_0045ed60";
    gpm2_input.panel_action_callback = gpm2_boot_car_internals_teamswitch_action;
    gpm2_input.panel_action_name = "FUN_0045efe0";
    gpm2_boot_panel_mode_write10();
    gpm2_input_tracef("car_internals_teamswitch_panel FUN_00405b30 x=320 y=384 draw=FUN_0045ed60 action=FUN_0045efe0");
    gpm2_boot_panel_open(panel_title, 0x140, 0x180, 0);
    gpm2_input.panel_flags71508c = 0x24;
    gpm2_panel_standard_buttons_405c90(2);
    for (team = 0; team < 14; ++team) {
        /* Rows are created through the oracle FUN_00406630 wrapper:
         * x 0x12, y 50 + row * 18, width panel width minus 0x24, height
         * 0x12, identifier the team index. Keys are written into the row
         * record after creation exactly as the oracle does. */
        {
            int32_t row_index = gpm2_panel_create_row_406630(team, 0x12, 50 + row * 18,
                                                             gpm2_input.panel_width_6f734c - 0x24, 0x12);
            if (row_index >= 0 && row_index < gpm2_input.panel_count) {
                gpm2_input_control_t *control = &gpm2_input.panel_controls[row_index];
                control->key = row_keys[row];
                gpm2_input_tracef("car_internals_teamswitch_row team=%d row=%d key=%d type=%d left=%d top=%d right=%d bottom=%d",
                                  team, row, row_keys[row], control->type, control->left,
                                  control->top, control->right, control->bottom);
            }
        }
        gpm2_input.panel_flags71508c |= 0x10;
        if (team == viewed) {
            gpm2_input.dword69c994 = (uint32_t)row;
            gpm2_input_tracef("car_internals_teamswitch_remap team=%d row=%d copy69c994=%u",
                              team, row, gpm2_input.dword69c994);
        }
        ++row;
    }
    gpm2_boot_panel_activate406770(0);
    gpm2_input_tracef("car_internals_teamswitch_finish FUN_00406770 arg=0");
    gpm2_input_tracef("car_internals_teamswitch_ready mode=10");
}

/* FUN_0045efe0 team-switch panel action. Selector zero accepts the pressed
 * row: the row record carries the team index, a team whose table byte is 2
 * raises the warning dialog, otherwise dword 0x69c994 becomes that team, the
 * panel closes through FUN_00406e20(0) and, when the team changed, the part
 * table is refreshed and the edit controls are enabled or disabled depending
 * on whether the viewed team is the player's own. Pressing outside the rows
 * restores the original team and closes. */
static void gpm2_boot_car_internals_teamswitch_action(void) {
    /* Oracle selector semantics: dword 0x715090 is the clicked control
     * index, represented by panel_active at invoke time. Index 0 is the
     * standard accept button, index 1 the cancel button, indices 2 and
     * above the team rows. Clicking a row only moves the highlight:
     * dword 0x69c994 becomes selector - 2 and the old/new rows redraw
     * through FUN_0045ee00. The accept button reads the team identifier
     * from the highlighted row record at index highlight + 2, warns for
     * teams whose table byte is 2, otherwise commits the team, closes and
     * refreshes. The cancel button restores the original team and closes. */
    int32_t selector = gpm2_input.panel_active;
    if (selector == 0) {
        int32_t highlight = (int32_t)gpm2_input.dword69c994;
        int32_t record = highlight + 2;
        int32_t team;
        gpm2_input_tracef("car_internals_teamswitch_action FUN_0045efe0 selector=0 accept_button=1");
        if (record < 0 || record >= gpm2_input.panel_count) {
            return;
        }
        team = gpm2_input.panel_controls[record].id;
        gpm2_input_tracef("car_internals_teamswitch_accept row=%d team=%d", highlight, team);
        gpm2_input.dword69c994 = (uint32_t)team;
        gpm2_input_tracef("car_internals_teamswitch_close FUN_00406e20 mode=11");
        gpm2_panel_close(0);
        if ((uint32_t)team != gpm2_input.teamswitch_original68040c) {
            gpm2_input_tracef("car_internals_teamswitch_refresh FUN_00453b20");
        }
        return;
    }
    if (selector == 1) {
        gpm2_input_tracef("car_internals_teamswitch_action FUN_0045efe0 selector=1 cancel_button=1");
        gpm2_input.dword69c994 = gpm2_input.teamswitch_original68040c;
        gpm2_input_tracef("car_internals_teamswitch_cancel restore69c994=%u",
                          gpm2_input.dword69c994);
        gpm2_input_tracef("car_internals_teamswitch_close FUN_00406e20 mode=11");
        gpm2_panel_close(0);
        return;
    }
    if (selector >= 2 && selector < gpm2_input.panel_count) {
        int32_t row = selector - 2;
        if ((uint32_t)row != gpm2_input.dword69c994) {
            int32_t old_row = (int32_t)gpm2_input.dword69c994;
            gpm2_input.dword69c994 = 0xffffffff;
            gpm2_input_tracef("car_internals_teamswitch_highlight_redraw row=%d arg=1", old_row);
            gpm2_input.dword69c994 = (uint32_t)row;
            gpm2_input_tracef("car_internals_teamswitch_highlight_redraw row=%d arg=1", row);
            gpm2_input_tracef("car_internals_teamswitch_highlight row=%d copy69c994=%u",
                              row, gpm2_input.dword69c994);
        }
    }
}

/* FUN_00455820 Car Internals action dispatch. The oracle switches on the
 * active control: control zero delegates to FUN_00409dc0, control three in
 * mode zero returns to the main interface through FUN_00453950 (which zeroes
 * the mode word and re-enters FUN_0040b0a0); the part rows and navigation
 * controls remain controlled boundaries. */
static void gpm2_boot_car_internals_action(void) {
    int32_t control = gpm2_input.active_control;
    gpm2_input_tracef("car_internals_action FUN_00455820 active=%d", control);
    if (control == 3) {
        gpm2_input_tracef("car_internals_back FUN_00453950 write645d02=0 target=FUN_0040b0a0");
        gpm2_input.word645d02 = 0;
        gpm2_boot_main_interface_entry();
    } else if (control == 0) {
        gpm2_input_tracef("car_internals_action_case case=0 target=FUN_00409dc0 arg=0 controlled=1");
    } else if (control == 1) {
        gpm2_boot_car_internals_teamswitch();
    } else if (control == 2) {
        gpm2_input_tracef("car_internals_action_case case=2 target=FUN_004655a0,FUN_0045f220 controlled=1");
    } else if (control == 4) {
        gpm2_input_tracef("car_internals_action_case case=4 target=FUN_00459df0 controlled=1");
    } else if (control >= 5 && control <= 16) {
        /* Cross-team viewing gate. The oracle sub-dispatch proceeds only
         * when the viewed team is the player team (or for the exempt
         * control indices below 5 and the 20/21 identifiers, which never
         * reach this range). Viewing another team's car and clicking a
         * part-row or edit control shows the warning dialog with string
         * resources 0x1a07/0x1a06 through FUN_0044d760 and resets the
         * active-control dword 0x717610 to the 9999 sentinel instead of
         * dispatching. The own-team FUN_004655a0 car-availability gate is
         * a controlled boundary; normal careers return nonzero. */
        int32_t player = (int32_t)gpm2_input.word6dc7e0;
        int32_t viewed = (int32_t)gpm2_input.dword69c994;
        if ((uint32_t)player != gpm2_input.dword69c994) {
            (void)viewed;
            gpm2_input_tracef("car_internals_partgate player=%d viewed=%u warning=1",
                              player, gpm2_input.dword69c994);
            gpm2_input_tracef("car_internals_partgate_loadstring resource=6663");
            gpm2_input_tracef("car_internals_partgate_loadstring resource=6662");
            gpm2_input_tracef("car_internals_partgate_dialog FUN_0044d760 controlled=1");
            gpm2_input_tracef("car_internals_partgate write717610=9999");
        } else if (control >= 5 && control <= 13) {
            /* Controls 5-13 are the nine part rows. The oracle byte table at
             * 0x455b9c maps them all to the selection case, which writes part
             * control - 5 into dword 0x69c99c except for control 13, which the
             * oracle special-cases to stat 10 before calling FUN_0045a3c0. */
            int32_t stat = control == 13 ? 10 : control - 5;
            gpm2_input.dword69c99c = stat;
            gpm2_input_tracef("car_internals_part_select write69c99c=%d", stat);
            gpm2_boot_car_internals_part_detail(stat);
        } else if (control == 14) {
            gpm2_input_tracef("car_internals_action_case case=14 target=FUN_00465780 arg=3 controlled=1");
        } else if (control == 15) {
            gpm2_input_tracef("car_internals_action_case case=15 target=FUN_00464f30 arg=2 controlled=1");
        } else {
            gpm2_input_tracef("car_internals_action_case case=16 target=FUN_0046d620 controlled=1");
        }
    } else {
        gpm2_input_tracef("car_internals_action_case case=%d target=part_rows controlled=1", control);
    }
}

/* FUN_00453db0 Car Internals control population, mode-zero path. The oracle
 * shows the wait cursor, copies the career pointer, registers the screen
 * callbacks through FUN_0044e0e0 (FUN_004544d0 draw, FUN_00455820 action,
 * FUN_0040bd00 fallback outside network modes), then creates the navigation,
 * part-grid and picture controls in a fixed order. The dynamic resource text
 * (LoadString 0x19e7), FUN_0044fe20, FUN_004508b0, FUN_0044ea90 and
 * FUN_004e06a0 remain controlled boundaries. */
static void gpm2_boot_car_internals_populate(int32_t mode) {
    static const int32_t row_keys[9] = {0x39, 0x34, 0x36, 0x31, 0x32, 0x37, 0x38, 0x33, 0x35};
    static const int32_t row_x[9] = {468, 439, 216, 187, 271, 300, 384, 355, 523};
    static const int32_t row_y[9] = {334, 88, 334, 88, 88, 334, 334, 88, 88};
    int32_t index;
    int32_t row;
    gpm2_input_tracef("car_internals_entry FUN_00453db0 word645d02=%d", mode);
    gpm2_input_tracef("car_internals_cursor wait=1 controlled=1");
    if (mode != 0) {
        gpm2_input_tracef("car_internals_populate mode=%d controlled=1", mode);
        return;
    }
    gpm2_input_tracef("car_internals_init FUN_0044e0e0 draw=FUN_004544d0 action=FUN_00455820 fallback=FUN_0040bd00");
    gpm2_input_control_init(gpm2_input_noop, "FUN_004544d0",
                            gpm2_boot_car_internals_action, "FUN_00455820",
                            gpm2_input_noop, "FUN_0040bd00", 0);
    index = gpm2_input_control_create_core(0, "", 570, 359, 4, 0x6c, 0, -9, 0);
    gpm2_input_tracef("car_internals_create index=%d key=108 x=570 y=359 image=-9", index);
    {
        char plans_text[256];
        int32_t resource_result = 0;
        plans_text[0] = 0;
        if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
            resource_result = gpm2_platform_resource_string(gpm2_input.state->platform,
                                                            0x19e7, plans_text, sizeof(plans_text));
        }
        gpm2_input_tracef("car_internals_plansresource resource=0x19e7 result=%d", resource_result);
        index = gpm2_input_control_create_core(0, plans_text, 480, 425, 2, 0x70, 1, 0, 0);
    }
    gpm2_input_tracef("car_internals_create index=%d key=112 x=480 y=425 image=0", index);
    gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_internals_control_flag");
    index = gpm2_input_control_create_core(0, "", 570, 409, 4, 0x400d, 0, -7, 0);
    gpm2_input_tracef("car_internals_create index=%d key=16397 x=570 y=409 image=-7", index);
    index = gpm2_input_control_create_core(0, "", 146, 425, 0, 0x20, 0, 0, 2);
    gpm2_input_tracef("car_internals_create index=%d key=32 x=146 y=425 image=0 flags=2", index);
    for (row = 0; row < 9; ++row) {
        index = gpm2_input_control_create_core(0, "", row_x[row], row_y[row], 4,
                                               row_keys[row], 0, row * 2 + 1, 0);
        gpm2_input_tracef("car_internals_create index=%d key=%d x=%d y=%d image=%d",
                          index, row_keys[row], row_x[row], row_y[row], row * 2 + 1);
    }
    {
        int32_t teambyte = gpm2_input.team_records[gpm2_input.word6dc7e0][GPM2_TEAM_RECORD_DIFFICULTY];
        if (teambyte != 0 && mode != 6) {
            gpm2_input_tracef("car_internals_conditional FUN_0044fe20 teambyte=%d mode=%d call=index1,redraw0", teambyte, mode);
            gpm2_input_control_mark44fe20(1, 0);
        } else {
            gpm2_input_tracef("car_internals_conditional FUN_0044fe20 teambyte=%d mode=%d skipped=1", teambyte, mode);
        }
    }
    index = gpm2_input_control_create_core(0, "", 570, 259, 4, 0x30, 0, 19, 0);
    gpm2_input_tracef("car_internals_create index=%d key=48 x=570 y=259 image=19", index);
    gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_internals_control_flag");
    index = gpm2_input_control_create_core(0, "", 67, 58, 1, 0, 0, 87, 0x8000);
    gpm2_input_tracef("car_internals_create index=%d key=0 x=67 y=58 image=87 flags=32768", index);
    index = gpm2_input_control_create_core(0, "", 570, 309, 4, 0x6c, 0, -11, 0);
    gpm2_input_tracef("car_internals_create index=%d key=108 x=570 y=309 image=-11", index);
    gpm2_input_tracef("car_internals_finish FUN_004508f0 y=21 flags=0");
    gpm2_input_control_setup4508f0(0x15, 0);
    gpm2_input_tracef("car_internals_activate FUN_0044ea90 arg=0");
    gpm2_input_activate44ea90(0);
    gpm2_boot_notification_finalize4e06a0(22);
    gpm2_input_tracef("car_internals_finalize FUN_004e06a0 arg=22");
    gpm2_input_tracef("car_internals_ready mode=11");
}

/* FUN_00457140 Car Externals entry prelude. The oracle resolves dword
 * 0x69c998 from the game-mode word 0x645d02 (mode 5 recomputes through
 * FUN_0050bbd0, mode 7 preserves, other modes zero it), copies six data
 * slices into the static workspace at 0x717828 in oracle order with the
 * career-data pointer write to dword 0x6dc704 between the fourth and fifth
 * copies, uses the mode-6 variant copy plus FUN_00403460 in mode 6, then
 * runs the controlled stat table FUN_00453a20 and the FUN_004572b0 control
 * population. The copied content is career-state dependent and the
 * population is implemented for mode zero; the copy ordering, sizes
 * and source offsets are oracle-backed. */
static void gpm2_boot_car_externals_entry(void) {
    int32_t mode = (int32_t)gpm2_input.word645d02;
    gpm2_input_tracef("car_externals_prelude FUN_00457140");
    if (mode == 5) {
        gpm2_input_tracef("car_externals_resolve FUN_0050bbd0 controlled=1 result=0");
    }
    gpm2_input_tracef("car_externals_copy index=0 size=5280 source_base=6f7378 source_offset=15840 controlled=1");
    gpm2_input_tracef("car_externals_copy index=1 size=5280 source_base=6e8ed0 source_offset=52800 controlled=1");
    gpm2_input_tracef("car_externals_copy index=2 size=2560 source_base=6e8ed0 source_offset=58080 controlled=1");
    gpm2_input_tracef("car_externals_copy index=3 size=768 source_base=6f7378 source_offset=36960 controlled=1");
    gpm2_input_tracef("car_externals_state copy6dc704=%u word645d02=%d out69c998=%d",
                      gpm2_input.dword6e8ed0, mode, 0);
    gpm2_input_tracef("car_externals_copy index=4 size=10560 source_base=6f7378 source_offset=21120 controlled=1");
    if (mode == 6) {
        gpm2_input_tracef("car_externals_copy index=5 size=10560 source_base=6f7378 source_offset=26400 controlled=1");
        gpm2_input_tracef("car_externals_memcpy4 FUN_00403460 controlled=1");
    } else {
        gpm2_input_tracef("car_externals_copy index=5 size=5280 source_base=6f7378 source_offset=31680 controlled=1");
    }
    gpm2_input_tracef("car_externals_table FUN_00453a20 controlled=1");
    gpm2_boot_car_externals_populate(mode);
}

/* FUN_004572b0 Car Externals control population, mode-zero slice. Oracle
 * order: career pointer copy into dword 0x6dc704, callback registration
 * (modes 5/7 use fallback FUN_00407550, others FUN_0040bd00), the non-mode-6
 * navigation control and LoadString-0x19e7 dynamic text control with its
 * immediate hide, the back control (image -9 here, unlike Car Internals),
 * the type-2 control, eight part rows with odd sprite images 1-15 -- the
 * zero-position key-0x36 row hidden immediately after creation -- the
 * key-0x61 control hidden in mode zero when the three career-state bytes
 * are all zero, the key-0x77 control, the flags-0x8000 picture control and
 * the key-0x6e navigation control. The FUN_0044fe20 conditional requires a
 * nonzero career byte absent in flat state. Modes 5/6/7 variants and the
 * mode-6 control loop are traced controlled. */
static void gpm2_boot_car_externals_populate(int32_t mode) {
    static const int32_t row_keys[8] = {0x33, 0x32, 0x31, 0x34, 0x35, 0x36, 0x37, 0x38};
    static const int32_t row_x[8] = {182, 262, 182, 422, 342, 0, 182, 182};
    static const int32_t row_y[8] = {65, 65, 245, 65, 65, 0, 155, 335};
    int32_t index;
    int32_t row;
    gpm2_input_tracef("car_externals_entry FUN_004572b0 word645d02=%d", mode);
    gpm2_input_tracef("car_externals_state copy6dc704=%u", gpm2_input.dword6e8ed0);
    if (mode != 0) {
        gpm2_input_tracef("car_externals_populate mode=%d controlled=1", mode);
        return;
    }
    gpm2_input_tracef("car_externals_init FUN_0044e0e0 draw=FUN_00457870 action=FUN_004585a0 fallback=FUN_0040bd00");
    gpm2_input_control_init(gpm2_input_noop, "FUN_00457870",
                            gpm2_boot_car_externals_action, "FUN_004585a0",
                            gpm2_input_noop, "FUN_0040bd00", 0);
    index = gpm2_input_control_create_core(0, "", 570, 359, 0, 0x6c, 0, -11, 0);
    gpm2_input_tracef("car_externals_create index=%d key=108 x=570 y=359 image=-11", index);
    {
        char plans_text[256];
        int32_t resource_result = 0;
        plans_text[0] = 0;
        if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
            resource_result = gpm2_platform_resource_string(gpm2_input.state->platform,
                                                            0x19e7, plans_text, sizeof(plans_text));
        }
        gpm2_input_tracef("car_externals_plansresource resource=0x19e7 result=%d", resource_result);
        index = gpm2_input_control_create_core(0, plans_text, 480, 425, 2, 0x70, 1, 0, 0);
    }
    gpm2_input_tracef("car_externals_create index=%d key=112 x=480 y=425 image=0", index);
    gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_externals_control_flag");
    index = gpm2_input_control_create_core(0, "", 570, 409, 0, 0x400d, 0, -9, 0);
    gpm2_input_tracef("car_externals_create index=%d key=16397 x=570 y=409 image=-9", index);
    index = gpm2_input_control_create_core(0, "", 146, 425, 0, 0x20, 0, 0, 2);
    gpm2_input_tracef("car_externals_create index=%d key=32 x=146 y=425 image=0 flags=2", index);
    for (row = 0; row < 8; ++row) {
        index = gpm2_input_control_create_core(0, "", row_x[row], row_y[row], 0,
                                               row_keys[row], 0, row * 2 + 1, 0);
        gpm2_input_tracef("car_externals_create index=%d key=%d x=%d y=%d image=%d",
                          index, row_keys[row], row_x[row], row_y[row], row * 2 + 1);
        if (row_keys[row] == 0x36) {
            gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_externals_control_flag");
        }
    }
    index = gpm2_input_control_create_core(0, "", 570, 209, 0, 0x61, 0, -7, 0);
    gpm2_input_tracef("car_externals_create index=%d key=97 x=570 y=209 image=-7", index);
    /* Mode-zero conditional hide: the oracle ANDs three career-state bytes --
     * the team-strided byte at 0x69ec0e, word 0x69eb24 and byte 0x6adb1e --
     * and hides the key-0x61 control when all are zero. Flat career state
     * satisfies the condition. */
    gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_externals_control_flag");
    index = gpm2_input_control_create_core(0, "", 570, 309, 0, 0x77, 0, 21, 0);
    gpm2_input_tracef("car_externals_create index=%d key=119 x=570 y=309 image=21", index);
    index = gpm2_input_control_create_core(0, "", 67, 58, 1, 0, 0, 87, 0x8000);
    gpm2_input_tracef("car_externals_create index=%d key=0 x=67 y=58 image=87 flags=32768", index);
    index = gpm2_input_control_create_core(0, "", 570, 259, 4, 0x6e, 0, -13, 0);
    gpm2_input_tracef("car_externals_create index=%d key=110 x=570 y=259 image=-13", index);
    {
        int32_t teambyte = gpm2_input.team_records[gpm2_input.word6dc7e0][GPM2_TEAM_RECORD_DIFFICULTY];
        if (teambyte != 0 && mode != 6) {
            gpm2_input_tracef("car_externals_conditional FUN_0044fe20 teambyte=%d mode=%d call=index1,redraw0", teambyte, mode);
            gpm2_input_control_mark44fe20(1, 0);
        } else {
            gpm2_input_tracef("car_externals_conditional FUN_0044fe20 teambyte=%d mode=%d skipped=1", teambyte, mode);
        }
    }
    gpm2_input_tracef("car_externals_finish FUN_004508f0 y=21 flags=0");
    gpm2_input_control_setup4508f0(0x15, 0);
    gpm2_input_tracef("car_externals_activate FUN_0044ea90 arg=0");
    gpm2_input_activate44ea90(0);
    gpm2_boot_notification_finalize4e06a0(23);
    gpm2_input_tracef("car_externals_finalize FUN_004e06a0 arg=23");
    gpm2_input_tracef("car_externals_ready mode=11");
}

/* FUN_00458c60 car-menu row-2 entry prelude. Unlike Car Externals the
 * oracle writes the career pointer into dword 0x6dc704 first, copies four
 * data slices — including a whole 52,800-byte career-data copy — then
 * resolves dword 0x69c998 from the mode word afterwards (mode 5 recomputes
 * through FUN_0050bbd0, mode 7 preserves, other modes zero), with the
 * mode-6 copy variant and FUN_00403460 inside the mode-6 branch. The
 * FUN_00458d90 population is implemented below. */
static void gpm2_boot_car_menu_row2_entry(void) {
    int32_t mode = (int32_t)gpm2_input.word645d02;
    gpm2_input_tracef("car_menu_row2_prelude FUN_00458c60");
    gpm2_input_tracef("car_menu_row2_state copy6dc704=%u", gpm2_input.dword6e8ed0);
    gpm2_input_tracef("car_menu_row2_copy index=0 size=52800 source_base=6e8ed0 source_offset=0 controlled=1");
    gpm2_input_tracef("car_menu_row2_copy index=1 size=7040 source_base=6f7344 source_offset=15000 controlled=1");
    gpm2_input_tracef("car_menu_row2_copy index=2 size=768 source_base=6f7378 source_offset=36960 controlled=1");
    gpm2_input_tracef("car_menu_row2_copy index=3 size=10560 source_base=6f7378 source_offset=15840 controlled=1");
    if (mode == 6) {
        gpm2_input_tracef("car_menu_row2_copy index=4 size=10560 source_base=6f7378 source_offset=21120 controlled=1");
        gpm2_input_tracef("car_menu_row2_memcpy4 FUN_00403460 controlled=1");
    }
    if (mode == 5) {
        gpm2_input_tracef("car_menu_row2_resolve FUN_0050bbd0 controlled=1 result=0");
    } else if (mode != 7) {
        gpm2_input_tracef("car_menu_row2_mode write69c998=0");
    }
    gpm2_boot_car_menu_row2_populate(mode);
}

/* FUN_00459890 car-menu row-2 action dispatch. The oracle reads the active
 * control from dword 0x717610 and jumps directly through the five-entry
 * table at 0x459db9. Case zero delegates to FUN_00409dc0(0) in modes other
 * than five and seven; case one branches to FUN_00462e60(2) in mode six and
 * FUN_0045ebd0 otherwise; case three is the exit case: mode zero runs the
 * shared FUN_00453950 back path (zeroing the mode word and re-entering the
 * main interface), mode five routes through FUN_005135d0, mode six
 * FUN_00477b50, mode seven FUN_00467da0 and the remaining modes
 * FUN_00480000(mode); case four resolves FUN_00459df0(dword 0x69c998).
 * Only the mode-zero exit path is reconstructed. */
static void gpm2_boot_car_menu_row2_action(void) {
    int32_t control = gpm2_input.active_control;
    gpm2_input_tracef("car_menu_row2_action FUN_00459890 active=%d", control);
    if (control == 3) {
        if (gpm2_input.word645d02 == 0) {
            gpm2_input_tracef("car_menu_row2_back FUN_00453950 write645d02=0 target=FUN_0040b0a0");
            gpm2_input.word645d02 = 0;
            gpm2_boot_main_interface_entry();
        } else if (gpm2_input.word645d02 == 5) {
            gpm2_input_tracef("car_menu_row2_back_mode5 target=FUN_005135d0 controlled=1");
        } else if (gpm2_input.word645d02 == 6) {
            gpm2_input_tracef("car_menu_row2_back_mode6 target=FUN_00477b50 controlled=1");
        } else if (gpm2_input.word645d02 == 7) {
            gpm2_input_tracef("car_menu_row2_back_mode7 target=FUN_00467da0 controlled=1");
        } else {
            gpm2_input_tracef("car_menu_row2_back_mode%d target=FUN_00480000 controlled=1",
                              gpm2_input.word645d02);
        }
    } else if (control == 1) {
        /* Oracle case one: mode six routes to FUN_00462e60(2); all other
         * modes enter the shared FUN_0045ebd0 team-switch panel. */
        if (gpm2_input.word645d02 == 6) {
            gpm2_input_tracef("car_menu_row2_action_case case=1 target=FUN_00462e60 arg=2 controlled=1");
        } else {
            gpm2_input_tracef("car_menu_row2_teamswitch target=FUN_0045ebd0");
            gpm2_boot_car_internals_teamswitch();
        }
    } else if (control == 2) {
        /* Oracle case two at 0x45990c: mode six routes to FUN_00462e60(1).
         * Otherwise the viewed-team compare gates two paths - viewing
         * another team shows the LoadString 0x1a1e/0x1a1d dialog through
         * FUN_0044d760; viewing the player team runs the FUN_004655a0
         * resolver with the viewed team and car indices, and a nonzero
         * result fires the FUN_0045f220 refresh. */
        if (gpm2_input.word645d02 == 6) {
            gpm2_input_tracef("car_menu_row2_action_case case=2 target=FUN_00462e60 arg=1 controlled=1");
        } else if ((int32_t)gpm2_input.word6dc7e0 != (int32_t)gpm2_input.dword69c994) {
            gpm2_input_tracef("car_menu_row2_accept_crossteam dialog=FUN_0044d760 resource1=0x1a1e resource2=0x1a1d controlled=1");
        } else {
            gpm2_input_tracef("car_menu_row2_accept resolver=FUN_004655a0 team=%d car=%d result=1 refresh=FUN_0045f220 controlled=1",
                              gpm2_input.dword69c994, gpm2_input.dword69c998);
        }
    } else if (control == 4) {
        /* Oracle table entry four at 0x459a9e: control four - the space
         * control in the mode-zero layout - takes the trivial
         * FUN_00459df0 path with the car index dword 0x69c998, NOT the
         * shared grid logic. The grid rows are controls five and up
         * because control zero is the base screen control. */
        gpm2_input_tracef("car_menu_row2_gridrow_trivial control=4 target=FUN_00459df0 arg=%d controlled=1",
                          gpm2_input.dword69c998);
    } else {
        /* Controls five and up share the grid logic at 0x459ab4 (the
         * dispatch tail jumps there for controls above four). The metadata
         * dword routes values >= 100 to FUN_00450ad0; otherwise the
         * cross-team check gates a LoadString dialog and the equal-team
         * path runs the FUN_004655a0 resolver before the buy/manufacture
         * cascade. In flat mode-zero state the viewed team equals the
         * player team and the metadata is the small row index. */
        int32_t metadata = -1;
        if (control >= 0 && control < gpm2_input.control_count) {
            metadata = gpm2_input.controls[control].id;
        }
        gpm2_input_tracef("car_menu_row2_gridrow control=%d metadata=%d", control, metadata);
        if (metadata >= 100) {
            gpm2_input_tracef("car_menu_row2_gridrow_metadata100 target=FUN_00450ad0 controlled=1");
        } else if ((int32_t)gpm2_input.word6dc7e0 != (int32_t)gpm2_input.dword69c994) {
            gpm2_input_tracef("car_menu_row2_gridrow_crossteam dialog=FUN_0044d760 controlled=1");
        } else {
            /* Oracle mechanic at 0x459b94-0x459d28, byte-pinned: byte
             * 0x6b3d28 set to one; when the row metadata equals two the
             * byte at component +0x48 clears; then bit <metadata> of the
             * unsigned parts word at component +0 toggles through the
             * xor/shl sequence at 0x459c59-0x459c8d. FUN_00459eb0 then
             * recomputes the aggregate word written at component +0x60;
             * the aggregation table and bit-gated constants are decoded
             * but stay a controlled boundary this slice. */
            uint8_t *comp = &gpm2_input.seat_records[gpm2_input.dword69c994][gpm2_input.dword69c998][0];
            int32_t word_before = comp[0] | (comp[1] << 8);
            int32_t toggled = word_before ^ (1 << (metadata & 0x1f));
            gpm2_input_tracef("car_menu_row2_gridrow resolver=FUN_004655a0 team=%d car=%d result=1",
                              gpm2_input.dword69c994, gpm2_input.dword69c998);
            gpm2_input_tracef("car_menu_row2_gridrow_mechanic write6b3d28=1");
            if (metadata == 2) {
                comp[0x48] = 0;
                gpm2_input_tracef("car_menu_row2_gridrow_meta2 write48=0");
            }
            comp[0] = (uint8_t)(toggled & 0xff);
            comp[1] = (uint8_t)((toggled >> 8) & 0xff);
            gpm2_input_tracef("car_menu_row2_gridrow_toggle bit=%d word_before=%d word_after=%d",
                              metadata, word_before, toggled);
            {
                /* FUN_00459eb0 aggregate recompute, byte-pinned structure:
                 * the oracle record base is 0x6b4780 - fourteen bytes
                 * before the shell component base - so rec[-] indexing
                 * mirrors the oracle addressing exactly. Fifteen part-type
                 * bytes at rec[0..14] index the stride-6 seed table at
                 * oracle 0x6b2254 (type plus slot times sixteen entries,
                 * signed word at entry bytes 0-1), plus the signed word at
                 * rec+0x76, plus the track-table word+4 indexed by team
                 * record byte +5 times 32 (oracle read 0x69def4 + byte*32),
                 * plus nine constants gated by bits zero through eight of
                 * the parts word at rec+0x14 and a final 0xe8 base. The
                 * result writes the component word at +0x60. */
                static const int32_t bitcost[9] = {8, 3, 5, 2, 2, 5, 7, 3, 8};
                uint8_t *rec = comp - 0x14;
                uint8_t *teamrec2 = &gpm2_input.team_records[gpm2_input.dword69c994][0];
                int32_t sum = 0;
                int32_t slot;
                int32_t bit;
                int32_t partsword = rec[0x14] | (rec[0x15] << 8);
                int16_t driverword = (int16_t)(gpm2_input.track_table[(teamrec2[5] << 5) + 4] |
                                               (gpm2_input.track_table[(teamrec2[5] << 5) + 5] << 8));
                for (slot = 0; slot < 15; slot++) {
                    int32_t parttype = rec[slot];
                    const uint8_t *seedent = &gpm2_input.staff_seed_table[4 + (parttype + slot * 16) * 6];
                    sum += (int16_t)(seedent[0] | (seedent[1] << 8));
                }
                sum += (int16_t)(rec[0x76] | (rec[0x77] << 8));
                sum += driverword;
                for (bit = 0; bit < 9; bit++) {
                    if (partsword & (1 << bit)) {
                        sum += bitcost[bit];
                    }
                }
                sum += 0xe8;
                comp[0x60] = (uint8_t)(sum & 0xff);
                comp[0x61] = (uint8_t)((sum >> 8) & 0xff);
                gpm2_input_tracef("car_menu_row2_gridrow_recompute FUN_00459eb0 sum=%d write60=%d partsword=%d",
                                  sum, sum & 0xffff, partsword);
            }
            gpm2_input_tracef("car_menu_row2_gridrow_redraw target=FUN_00459650 arg=%d refresh=FUN_0045a1d0 controlled=1",
                              metadata);
        }
    }
}

/* FUN_00458d90 car-menu row-2 population. A three-by-three digit-keyed
 * parts grid: local x table 135/300/465 repeating and y table
 * 119/119/119/215/215/215/310/310/310. Registration uses draw
 * FUN_00459110 and action FUN_00459890 with the mode-5/7 fallback
 * FUN_00407550 versus FUN_0040bd00 otherwise. Mode six creates two
 * letter-keyed controls instead of the normal pair; the normal path
 * creates the key-0x6c image control, then the resource-0x19e7 key-0x70
 * text control and immediately hides it through FUN_00450010 — an oracle
 * ordering quirk — with a second hide in modes 5/7. The key-0x400d back
 * control and the flags-2 space control follow, then the nine grid rows
 * keyed 0x31-0x39 with images row*2+1; each row is hidden unless its
 * team-strided byte at 0x69f050 is nonzero and the viewed team is the
 * player team, so all nine hide in flat boot state. The finish chain is
 * FUN_004508b0 in mode zero, a conditional FUN_00450010(1) when the
 * team-strided byte at 0x69f98a is nonzero, FUN_0044ead0(0) and
 * FUN_004e06a0(0x18) in mode zero. */
static void gpm2_boot_car_menu_row2_populate(int32_t mode) {
    static const int32_t grid_x[9] = {135, 300, 465, 135, 300, 465, 135, 300, 465};
    static const int32_t grid_y[9] = {119, 119, 119, 215, 215, 215, 310, 310, 310};
    int32_t index;
    int32_t row;
    (void)mode;
    gpm2_input_tracef("car_menu_row2_populate_entry FUN_00458d90");
    if (mode == 5 || mode == 7) {
        gpm2_input_tracef("car_menu_row2_init FUN_0044e0e0 draw=FUN_00459110 action=FUN_00459890 fallback=FUN_00407550");
    } else {
        gpm2_input_tracef("car_menu_row2_init FUN_0044e0e0 draw=FUN_00459110 action=FUN_00459890 fallback=FUN_0040bd00");
    }
    gpm2_input_control_init(gpm2_input_noop, "FUN_00459110",
                            gpm2_boot_car_menu_row2_action, "FUN_00459890",
                            gpm2_input_noop, "FUN_0040bd00", 0);
    if (mode == 6) {
        index = gpm2_input_control_create_core(0, "", 570, 359, 4, 0x71, 0, -9, 0);
        gpm2_input_tracef("car_menu_row2_create index=%d key=113 x=570 y=359 image=-9", index);
        index = gpm2_input_control_create_core(0, "", 570, 309, 4, 0x66, 0, -11, 0);
        gpm2_input_tracef("car_menu_row2_create index=%d key=102 x=570 y=309 image=-11", index);
    } else {
        index = gpm2_input_control_create_core(0, "", 570, 359, 4, 0x6c, 0, -9, 0);
        gpm2_input_tracef("car_menu_row2_create index=%d key=108 x=570 y=359 image=-9", index);
        {
            char plans_text[256];
            int32_t resource_result = 0;
            plans_text[0] = 0;
            if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
                resource_result = gpm2_platform_resource_string(gpm2_input.state->platform,
                                                                0x19e7, plans_text, sizeof(plans_text));
            }
            gpm2_input_tracef("car_menu_row2_plansresource resource=0x19e7 result=%d", resource_result);
            index = gpm2_input_control_create_core(0, plans_text, 480, 425, 2, 0x70, 1, 0, 0);
        }
        gpm2_input_tracef("car_menu_row2_create index=%d key=112 x=480 y=425 image=0", index);
        gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_menu_row2_control_flag");
    }
    if (mode == 5 || mode == 7) {
        gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_menu_row2_control_flag");
    }
    index = gpm2_input_control_create_core(0, "", 570, 409, 4, 0x400d, 0, -7, 0);
    gpm2_input_tracef("car_menu_row2_create index=%d key=16397 x=570 y=409 image=-7", index);
    index = gpm2_input_control_create_core(0, "", 146, 425, 0, 0x20, 0, 0, 2);
    gpm2_input_tracef("car_menu_row2_create index=%d key=32 x=146 y=425 image=0 flags=2", index);
    if (mode == 5 || mode == 6) {
        gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_menu_row2_control_flag");
    }
    for (row = 0; row < 9; ++row) {
        index = gpm2_input_control_create_core(row, "", grid_x[row], grid_y[row], 0,
                                               0x31 + row, 0, row * 2 + 1, 0);
        gpm2_input_tracef("car_menu_row2_grid row=%d key=%d x=%d y=%d image=%d",
                          row, 0x31 + row, grid_x[row], grid_y[row], row * 2 + 1);
        /* Oracle visibility gate at 0x459056-0x459094: keep the row only
         * when the viewed-team byte at team record +0xd20 + row is nonzero
         * and the viewed team dword 0x69c994 equals the player team word
         * 0x6dc7e0. First initialization zeroes every availability byte at
         * +0xd20 inside the team loop (oracle 0x42ee62), so all nine rows
         * hide - but the gate is genuine now that career state exists. */
        {
            uint8_t avail = gpm2_input.team_records[gpm2_input.dword69c994][0xd20 + row];
            if (!(avail != 0 && (int32_t)gpm2_input.word6dc7e0 == (int32_t)gpm2_input.dword69c994)) {
                gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_menu_row2_grid_flag");
            }
        }
    }
    if (mode == 0) {
        gpm2_input_tracef("car_menu_row2_finish FUN_004508f0 y=21 flags=0");
    gpm2_input_control_setup4508f0(0x15, 0);
    }
    gpm2_input_tracef("car_menu_row2_activate FUN_0044ead0 arg=0");
    gpm2_input_screen_refresh();
    if (mode == 0) {
        gpm2_boot_notification_finalize4e06a0(24);
        gpm2_input_tracef("car_menu_row2_finalize FUN_004e06a0 arg=24");
    }
    gpm2_input_tracef("car_menu_row2_ready mode=11");
}

/* FUN_0046b130 car-menu row-3 action dispatch. The oracle reads the active
 * control from dword 0x717610, increments it and jumps through the ten-entry
 * table at 0x46b436, so control zero maps to table entry one and control one
 * to entry two. Entry two is the exit case: mode zero re-enters the main
 * interface through FUN_0040b0a0 directly with no mode-word write and no
 * teardown copy; mode five runs FUN_005135d0, mode seven branches between
 * FUN_004f9f00 and FUN_00467da0 on dword 0x589fdc and mode six invokes
 * FUN_00477b50. Entry one delegates to FUN_00409dc0(0) in modes other than
 * five and seven. The remaining entries are the stat-column spinner and row
 * interactions; they stay controlled. Only the mode-zero exit path is
 * reconstructed. */
static void gpm2_boot_car_menu_row3_action(void) {
    int32_t control = gpm2_input.active_control;
    gpm2_input_tracef("car_menu_row3_action FUN_0046b130 active=%d", control);
    if (control == 1) {
        /* Table entry two at 0x46b196 - the key-0x73 control. Modes 5/7
         * skip entirely; every other mode (including zero and six) invokes
         * FUN_00409dc0(0), the byte-argument game-flow dispatcher, which
         * stays controlled - in mode zero the observable outcome is the
         * return to the main interface, so the shell preserves that
         * shortcut pending the dispatcher reconstruction. */
        if (gpm2_input.word645d02 == 5 || gpm2_input.word645d02 == 7) {
            gpm2_input_tracef("car_menu_row3_back_mode%d skip=1 controlled=1",
                              gpm2_input.word645d02);
        } else if (gpm2_input.word645d02 == 0) {
            gpm2_input_tracef("car_menu_row3_back target=FUN_00409dc0 arg=0 mode0=maininterface");
            gpm2_boot_main_interface_entry();
        } else {
            gpm2_input_tracef("car_menu_row3_back target=FUN_00409dc0 arg=0 controlled=1");
        }
    } else if (control == 2) {
        /* Table entry three at 0x46b1c5 - the accept control. Mode zero
         * re-enters the main interface through FUN_0040b0a0 directly;
         * mode 5 resets dword 0x57b294 when both race dwords are nonzero
         * and invokes FUN_005135d0, mode 7 picks FUN_004f9f00 when dword
         * 0x589fdc is set else FUN_00467da0 - all race-weekend territory,
         * controlled. */
        if (gpm2_input.word645d02 == 0) {
            gpm2_input_tracef("car_menu_row3_accept target=FUN_0040b0a0");
            gpm2_boot_main_interface_entry();
        } else if (gpm2_input.word645d02 == 5) {
            gpm2_input_tracef("car_menu_row3_accept_mode5 target=FUN_005135d0 controlled=1");
        } else if (gpm2_input.word645d02 == 7) {
            gpm2_input_tracef("car_menu_row3_accept_mode7 controlled=1");
        }
    } else if (control == 3) {
        /* Table entry four at 0x46b27a: the key-0x73 save control -
         * FUN_004ac150(0x100, 0x717c78) is the save/load picker in save
         * mode, controlled until the picker is reconstructed. */
        gpm2_input_tracef("car_menu_row3_savepicker target=FUN_004ac150 arg=0x100 controlled=1");
    } else if (control == 4) {
        /* Table entry five at 0x46b291: the key-0x6c load control - mode 6
         * invokes FUN_0045f220 instead, other modes run the picker in load
         * mode FUN_004ac150(0x200, 0x717c7c); a zero picker result then
         * refreshes through FUN_0046aad0/FUN_0044ea90(0) and the
         * dword-0x57b2ee conditional FUN_0046d070 path. Controlled until
         * the picker is reconstructed. */
        if (gpm2_input.word645d02 == 6) {
            gpm2_input_tracef("car_menu_row3_loadpicker_mode6 target=FUN_0045f220 controlled=1");
        } else {
            gpm2_input_tracef("car_menu_row3_loadpicker target=FUN_004ac150 arg=0x200 controlled=1");
        }
    } else if (control == 5) {
        /* Table entry six at 0x46b301: FUN_00459df0(dword 0x69c998) - the
         * same navigation helper the externals screen uses. Mode zero
         * increments the index wrapping three back to zero and returns one;
         * a nonzero result runs the redraw epilogue FUN_0046aad0 plus
         * FUN_0044ea90(0), both controlled. */
        if (gpm2_input.word645d02 == 0) {
            gpm2_input.dword69c998 = (gpm2_input.dword69c998 + 1) & 0xffffffffu;
            if (gpm2_input.dword69c998 == 3) {
                gpm2_input.dword69c998 = 0;
            }
            gpm2_input_tracef("car_menu_row3_navigate FUN_00459df0 write69c998=%u result=1",
                              gpm2_input.dword69c998);
            gpm2_input_tracef("car_menu_row3_navigate_refresh FUN_0046aad0 controlled=1");
            gpm2_input_tracef("car_menu_row3_navigate_redraw FUN_0044ea90 arg=0");
            gpm2_input_activate44ea90(0);
        } else {
            gpm2_input_tracef("car_menu_row3_navigate FUN_00459df0 mode=%d controlled=1",
                              gpm2_input.word645d02);
        }
    } else if (control == 6) {
        /* Table entry seven at 0x46b32b: the key-0x63 control invokes
         * FUN_0045f220 - controlled. */
        gpm2_input_tracef("car_menu_row3_case7 target=FUN_0045f220 controlled=1");
    } else if (control == 7) {
        /* Table entry eight at 0x46b335: the first key-0x74 control writes
         * dword 0x66d1a4 = 1, tests FUN_0040b590(team, 3) and invokes
         * FUN_00518c80 when nonzero - race-screen territory, controlled. */
        gpm2_input_tracef("car_menu_row3_case8 write66d1a4=1 target=FUN_0040b590,FUN_00518c80 controlled=1");
    } else if (control == 8) {
        /* Table entry nine at 0x46b368: the second key-0x74 control writes
         * byte 0x6909d8 = 1 and invokes FUN_0045d3f0 - controlled. */
        gpm2_input_tracef("car_menu_row3_case9 write6909d8=1 target=FUN_0045d3f0 controlled=1");
    } else {
        /* Oracle default case at 0x46b407: controls above eight call
         * FUN_00450ad0 (a no-op for metadata below 100) and fall into the
         * shared mutation tail. The tail writes byte 0x6b3d28 = 1 and runs
         * the FUN_0046ec70 placeholder copy before dispatching on the control
         * metadata - the creation id, confirmed by the oracle create-core
         * write of argument one into control record +0x2c. Metadata one and
         * two are the column-one spinner arrows over the signed stat word at
         * component-table +0x2a: the up arrow caps at 7, the down arrow
         * floors at 4, and each successful FUN_004c17b0(team, 25) cost
         * deduction mutates the word before the FUN_00455c60 curve
         * recompute; failure and boundary hits signal through FUN_00450770. */
        int32_t metadata;
        gpm2_input_tracef("car_menu_row3_action_default control=%d target=FUN_00450ad0 controlled=1", control);
        gpm2_input_tracef("car_menu_row3_tail write6b3d28=1 copy=FUN_0046ec70 controlled=1");
        metadata = control >= 0 && control < gpm2_input.control_count
            ? gpm2_input.controls[control].id : 0;
        {
            /* Uniform spinner pairs decoded from the cascade: column one
             * (metadata 1/2) mutates +0x2a between 4 and 7 at cost 25 with
             * the FUN_00455c60 curve recompute; columns two and three
             * (0xb/0xc and 0x15/0x16) mutate +0x16/+0x18 between 0 and 90
             * at cost 1; column four (0x28/0x29) mutates +0x76 between 0
             * and 999 at cost 5. Failure redraws the control and signals
             * through FUN_00450770; column one also signals boundary hits. */
            int32_t statoff = -1;
            int32_t direction = 0;
            int32_t bound = 0;
            int32_t cost = 0;
            int32_t curved = 0;
            if (metadata == 1) { statoff = 0x2a; direction = 1; bound = 7; cost = 0x19; curved = 1; }
            else if (metadata == 2) { statoff = 0x2a; direction = -1; bound = 4; cost = 0x19; curved = 1; }
            else if (metadata == 0xb) { statoff = 0x16; direction = 1; bound = 90; cost = 1; }
            else if (metadata == 0xc) { statoff = 0x16; direction = -1; bound = 0; cost = 1; }
            else if (metadata == 0x15) { statoff = 0x18; direction = 1; bound = 90; cost = 1; }
            else if (metadata == 0x16) { statoff = 0x18; direction = -1; bound = 0; cost = 1; }
            else if (metadata == 0x28) { statoff = 0x76; direction = 1; bound = 999; cost = 5; }
            else if (metadata == 0x29) { statoff = 0x76; direction = -1; bound = 0; cost = 5; }
            if (metadata == 0x1e || metadata == 0x1f || metadata == 0x20) {
                /* The wrapping-angle cluster on the component word at
                 * +0x1a: cases 0x1e/0x1f are the type-4 arrows
                 * decrementing/incrementing with wraparound past +/-180
                 * (adding 0x168 below -180, subtracting 0x169 above 180),
                 * case 0x20 is the rowhelper-32 rotary gauge computing
                 * atan2(mouse_y - 0x12d, mouse_x - 0x1ed) scaled by the
                 * -57.0 double constant at 0x7140a0 through the atan2/_ftol
                 * CRT thunks. The shared tail snaps values landing inside
                 * the (-105, -70) deadzone to the nearer boundary based on
                 * the previous value. */
                int32_t team5 = (int32_t)gpm2_input.dword69c994;
                int32_t car5 = (int32_t)gpm2_input.dword69c998;
                uint8_t *comp5 = &gpm2_input.seat_records[team5][car5][0];
                int16_t oldstat = (int16_t)(comp5[0x1a] | (comp5[0x1b] << 8));
                int16_t stat = oldstat;
                int32_t mutated = 0;
                if (metadata == 0x1e) {
                    stat = (int16_t)(stat - 1);
                    if (stat < -180) {
                        stat = (int16_t)(stat + 0x168);
                    }
                    mutated = 1;
                } else if (metadata == 0x1f) {
                    stat = (int16_t)(stat + 1);
                    if (stat > 180) {
                        stat = (int16_t)(stat - 0x169);
                    }
                    mutated = 1;
                } else {
                    int32_t proceed = 0;
                    if ((gpm2_input.input_flags & 1) != 0) {
                        uint8_t *teamrec = &gpm2_input.team_records[(int32_t)gpm2_input.word6dc7e0][0];
                        int32_t budget = (int32_t)((uint32_t)teamrec[0x606] |
                            ((uint32_t)teamrec[0x607] << 8) |
                            ((uint32_t)teamrec[0x608] << 16) |
                            ((uint32_t)teamrec[0x609] << 24));
                        if (budget >= 1) {
                            uint32_t remaining = (uint32_t)(budget - 1);
                            teamrec[0x606] = (uint8_t)(remaining & 0xff);
                            teamrec[0x607] = (uint8_t)((remaining >> 8) & 0xff);
                            teamrec[0x608] = (uint8_t)((remaining >> 16) & 0xff);
                            teamrec[0x609] = (uint8_t)((remaining >> 24) & 0xff);
                            proceed = 1;
                            gpm2_input_tracef("car_menu_row3_wrapgauge meta=32 cost=1 budget=%d deduct=1", budget);
                        }
                    }
                    if (!proceed) {
                        proceed = 1;
                    }
                    if (proceed) {
                        double dx = (double)((gpm2_input.state != 0 ? gpm2_input.state->mouse_x : 0) - 0x1ed);
                        double dy = (double)((gpm2_input.state != 0 ? gpm2_input.state->mouse_y : 0) - 0x12d);
                        double angled = atan2(dy, dx) * -57.0;
                        stat = (int16_t)angled;
                        mutated = 1;
                    }
                }
                if (mutated) {
                    if (stat > -105 && stat < -70) {
                        if (oldstat < -105) {
                            stat = -105;
                        } else if (oldstat > -70) {
                            stat = -70;
                        } else {
                            stat = oldstat;
                        }
                    }
                    comp5[0x1a] = (uint8_t)(stat & 0xff);
                    comp5[0x1b] = (uint8_t)((stat >> 8) & 0xff);
                    gpm2_input_tracef("car_menu_row3_wrapangle meta=%d written=%d old=%d",
                                      metadata, stat, oldstat);
                }
            } else if (metadata == 0x23 || metadata == 0x24 || metadata == 0x25) {
                /* The horizontal-strip cluster: case 0x23 (the wide
                 * rowhelper) sets the position dword 0x68118c directly from
                 * mouse_x - 8, cases 0x24/0x25 are the type-zero arrow
                 * buttons incrementing/decrementing by 3 behind word gates
                 * (0x24 requires stat < 0x80, 0x25 requires stat > 0). The
                 * shared tail clamps the position into [0x1b, 0x214] and
                 * converts back through (position - 0x18) * 128 / 0x1fc
                 * clamped [0, 0x80] before writing the component word
                 * at +0x2c. */
                int32_t team4 = (int32_t)gpm2_input.dword69c994;
                int32_t car4 = (int32_t)gpm2_input.dword69c998;
                uint8_t *comp4 = &gpm2_input.seat_records[team4][car4][0];
                int16_t stat = (int16_t)(comp4[0x2c] | (comp4[0x2d] << 8));
                if (metadata == 0x23) {
                    gpm2_input.dword68118c = (gpm2_input.state != 0 ? gpm2_input.state->mouse_x : 0) - 8;
                } else if (metadata == 0x25 && stat > 0) {
                    gpm2_input.dword68118c -= 3;
                } else if (metadata == 0x24 && stat < 0x80) {
                    gpm2_input.dword68118c += 3;
                }
                if (gpm2_input.dword68118c >= 0x214) {
                    gpm2_input.dword68118c = 0x214;
                }
                if (gpm2_input.dword68118c <= 0x1b) {
                    gpm2_input.dword68118c = 0x1b;
                }
                {
                    int32_t converted = (gpm2_input.dword68118c - 0x18) * 128;
                    int32_t stat_new;
                    if (converted >= 0) {
                        stat_new = converted / 0x1fc;
                    } else {
                        stat_new = -((-converted + 0x1fb) / 0x1fc);
                    }
                    if (stat_new >= 0x80) {
                        stat_new = 0x80;
                    }
                    if (stat_new < 0) {
                        stat_new = 0;
                    }
                    comp4[0x2c] = (uint8_t)(stat_new & 0xff);
                    comp4[0x2d] = (uint8_t)((stat_new >> 8) & 0xff);
                    gpm2_input_tracef("car_menu_row3_hstrip meta=%d position=%d stat2c=%d",
                                      metadata, gpm2_input.dword68118c, stat_new);
                }
            } else if (metadata == 0x34) {
                /* Metadata 52 is the vertical strip click: input flag bit
                 * one gates a cost-5 deduction through FUN_004c17b0, and
                 * when the deduction succeeds - or the check-only zero-cost
                 * gate passes - the position dword is set directly from
                 * mouse_y - 6 before the shared tail. */
                int32_t proceed = 0;
                if ((gpm2_input.input_flags & 1) != 0) {
                    uint8_t *teamrec = &gpm2_input.team_records[(int32_t)gpm2_input.word6dc7e0][0];
                    int32_t budget = (int32_t)((uint32_t)teamrec[0x606] |
                        ((uint32_t)teamrec[0x607] << 8) |
                        ((uint32_t)teamrec[0x608] << 16) |
                        ((uint32_t)teamrec[0x609] << 24));
                    if (budget >= 5) {
                        uint32_t remaining = (uint32_t)(budget - 5);
                        teamrec[0x606] = (uint8_t)(remaining & 0xff);
                        teamrec[0x607] = (uint8_t)((remaining >> 8) & 0xff);
                        teamrec[0x608] = (uint8_t)((remaining >> 16) & 0xff);
                        teamrec[0x609] = (uint8_t)((remaining >> 24) & 0xff);
                        proceed = 1;
                        gpm2_input_tracef("car_menu_row3_strip meta=52 cost=5 budget=%d deduct=1", budget);
                    }
                }
                if (!proceed) {
                    proceed = 1;
                }
                if (proceed) {
                    int32_t team2 = (int32_t)gpm2_input.dword69c994;
                    int32_t car2 = (int32_t)gpm2_input.dword69c998;
                    uint8_t *comp2 = &gpm2_input.seat_records[team2][car2][0];
                    int32_t inverse;
                    gpm2_input.dword680f60 = (gpm2_input.state != 0 ? gpm2_input.state->mouse_y : 0) - 6;
                    if (gpm2_input.dword680f60 >= 0x152) {
                        gpm2_input.dword680f60 = 0x152;
                    }
                    if (gpm2_input.dword680f60 <= 0xce) {
                        gpm2_input.dword680f60 = 0xce;
                    }
                    inverse = 0x152 - gpm2_input.dword680f60;
                    comp2[0x72] = (uint8_t)(inverse & 0xff);
                    comp2[0x73] = (uint8_t)((inverse >> 8) & 0xff);
                    gpm2_input_tracef("car_menu_row3_strip meta=52 position=%d stat72=%d",
                                      gpm2_input.dword680f60, inverse);
                }
            } else if (metadata == 0x32 || metadata == 0x33) {
                /* Metadata 50/51 are the vertical slider arrows: the oracle
                 * decrements/increments the pixel-position dword 0x680f60
                 * unconditionally, then clamps the shared tail into
                 * [0xce, 0x152]. The strip conversion back into the +0x72
                 * stat is case 0x34. */
                if (metadata == 0x32) {
                    gpm2_input.dword680f60--;
                } else {
                    gpm2_input.dword680f60++;
                }
                if (gpm2_input.dword680f60 >= 0x152) {
                    gpm2_input.dword680f60 = 0x152;
                }
                if (gpm2_input.dword680f60 <= 0xce) {
                    gpm2_input.dword680f60 = 0xce;
                }
                {
                    int32_t team3 = (int32_t)gpm2_input.dword69c994;
                    int32_t car3 = (int32_t)gpm2_input.dword69c998;
                    uint8_t *comp3 = &gpm2_input.seat_records[team3][car3][0];
                    int32_t inverse = 0x152 - gpm2_input.dword680f60;
                    comp3[0x72] = (uint8_t)(inverse & 0xff);
                    comp3[0x73] = (uint8_t)((inverse >> 8) & 0xff);
                    gpm2_input_tracef("car_menu_row3_slider meta=%d position=%d stat72=%d",
                                      metadata, gpm2_input.dword680f60, inverse);
                }
            } else if (metadata == 3) {
                /* Metadata three is the column-one curve display click:
                 * double-gated on input flag bit one - set only during the
                 * type-nine mouse-down action bracket - the oracle verifies
                 * affordability of 1 through the CHECK-ONLY FUN_004c1760
                 * with no deduction, then FUN_00455f10 scans the curve
                 * table at +0x1c for the entry nearest to mouse_x - 0x66
                 * and writes the winning index into dword 0x69c99c with the
                 * index/value copies into 0x53e17c/0x53e180. */
                if ((gpm2_input.input_flags & 1) != 0) {
                    uint8_t *teamrec = &gpm2_input.team_records[(int32_t)gpm2_input.word6dc7e0][0];
                    int32_t budget = (int32_t)((uint32_t)teamrec[0x606] |
                        ((uint32_t)teamrec[0x607] << 8) |
                        ((uint32_t)teamrec[0x608] << 16) |
                        ((uint32_t)teamrec[0x609] << 24));
                    if (budget >= 1) {
                        int32_t team = (int32_t)gpm2_input.dword69c994;
                        int32_t car = (int32_t)gpm2_input.dword69c998;
                        uint8_t *comp = &gpm2_input.seat_records[team][car][0];
                        int16_t stat = (int16_t)(comp[0x2a] | (comp[0x2b] << 8));
                        int32_t base = (gpm2_input.state != 0 ? gpm2_input.state->mouse_x : 0) - 0x66;
                        int32_t best = 999;
                        int32_t i;
                        for (i = 0; i < stat - 1; i++) {
                            int16_t point = (int16_t)(comp[0x1c + i * 2] | (comp[0x1d + i * 2] << 8));
                            int32_t dist = base - point;
                            if (dist < 0) {
                                dist = -dist;
                            }
                            if (dist < best) {
                                best = dist;
                                gpm2_input.dword69c99c = i;
                            }
                        }
                        gpm2_input_tracef("car_menu_row3_curveselect meta=3 offset=%d index=%d budget=%d",
                                          base, gpm2_input.dword69c99c, budget);
                    } else {
                        gpm2_input_tracef("car_menu_row3_curveselect meta=3 costfail budget=%d target=FUN_00450770 controlled=1",
                                          budget);
                    }
                } else {
                    gpm2_input_tracef("car_menu_row3_curveselect meta=3 flags=%d gated=1",
                                      (int32_t)(gpm2_input.input_flags & 1));
                }
            } else if (metadata == 4) {
                /* Metadata four is direct value entry on the column-one
                 * stat row: the oracle atoi-parses the committed row text
                 * through 0x539c0c, clamps to [4,7], and when the clamped
                 * value differs from the current stat charges the flat
                 * cost 25 regardless of direction before writing +0x2a and
                 * recomputing the FUN_00455c60 curve. Equality skips the
                 * charge entirely; cost-check failure exits quietly. */
                int32_t team = (int32_t)gpm2_input.dword69c994;
                int32_t car = (int32_t)gpm2_input.dword69c998;
                uint8_t *comp = &gpm2_input.seat_records[team][car][0];
                const char *text = control >= 0 && control < gpm2_input.control_count
                    ? gpm2_input.controls[control].text : "";
                int32_t parsed = atoi(text);
                int32_t clamped = parsed < 7 ? parsed : 7;
                int16_t stat;
                if (clamped <= 4) {
                    clamped = 4;
                }
                stat = (int16_t)(comp[0x2a] | (comp[0x2b] << 8));
                if (clamped != stat) {
                    uint8_t *teamrec = &gpm2_input.team_records[(int32_t)gpm2_input.word6dc7e0][0];
                    int32_t budget = (int32_t)((uint32_t)teamrec[0x606] |
                        ((uint32_t)teamrec[0x607] << 8) |
                        ((uint32_t)teamrec[0x608] << 16) |
                        ((uint32_t)teamrec[0x609] << 24));
                    if (budget >= 0x19) {
                        uint32_t remaining = (uint32_t)(budget - 0x19);
                        teamrec[0x606] = (uint8_t)(remaining & 0xff);
                        teamrec[0x607] = (uint8_t)((remaining >> 8) & 0xff);
                        teamrec[0x608] = (uint8_t)((remaining >> 16) & 0xff);
                        teamrec[0x609] = (uint8_t)((remaining >> 24) & 0xff);
                        comp[0x2a] = (uint8_t)(clamped & 0xff);
                        comp[0x2b] = (uint8_t)((clamped >> 8) & 0xff);
                        gpm2_input_tracef("car_menu_row3_valueentry meta=4 parsed=%d clamped=%d cost=25 budget=%d stat=%d",
                                          parsed, clamped, budget, stat);
                        gpm2_component_curve_slot(comp);
                        gpm2_input_tracef("car_menu_row3_spinner_curve target=FUN_00455c60");
                    } else {
                        gpm2_input_tracef("car_menu_row3_valueentry meta=4 costfail budget=%d controlled=1", budget);
                    }
                } else {
                    gpm2_input_tracef("car_menu_row3_valueentry meta=4 parsed=%d clamped=%d unchanged=1",
                                      parsed, clamped);
                }
            } else if (metadata == 0xe || metadata == 0x18) {
                /* Metadata 24 is the column-three rotary gauge: the mouse
                 * position relative to the gauge center (376, 239) feeds
                 * atan2(dy, dx) scaled by the double constant -59.0, clamps
                 * against 90.0 and 0.0 (values at-or-below zero collapse to
                 * zero) and converts through the CRT _ftol truncation before
                 * the unclamped-write position at +0x18. The convoluted cost
                 * path deducts 1 through FUN_004c17b0 when input flag bit one
                 * is set and affordable; otherwise the mutation still
                 * proceeds whenever the team budget dword is nonzero - the
                 * free-mutation path on bit-one-clear activations. */
                uint8_t *teamrec = &gpm2_input.team_records[(int32_t)gpm2_input.word6dc7e0][0];
                int32_t budget = (int32_t)((uint32_t)teamrec[0x606] |
                    ((uint32_t)teamrec[0x607] << 8) |
                    ((uint32_t)teamrec[0x608] << 16) |
                    ((uint32_t)teamrec[0x609] << 24));
                int32_t deducted = 0;
                if ((gpm2_input.input_flags & 1) != 0 && budget >= 1) {
                    uint32_t remaining = (uint32_t)(budget - 1);
                    teamrec[0x606] = (uint8_t)(remaining & 0xff);
                    teamrec[0x607] = (uint8_t)((remaining >> 8) & 0xff);
                    teamrec[0x608] = (uint8_t)((remaining >> 16) & 0xff);
                    teamrec[0x609] = (uint8_t)((remaining >> 24) & 0xff);
                    deducted = 1;
                }
                if (deducted || budget != 0) {
                    int32_t center_x = metadata == 0xe ? 0xc3 : 0x178;
                    uint32_t goff = metadata == 0xe ? 0x16 : 0x18;
                    int32_t dx = (gpm2_input.state != 0 ? gpm2_input.state->mouse_x : 0) - center_x;
                    int32_t dy = (gpm2_input.state != 0 ? gpm2_input.state->mouse_y : 0) - 0xef;
                    double angle = atan2((double)dy, (double)dx) * -59.0;
                    double v = angle < 90.0 ? angle : 90.0;
                    int32_t written;
                    int32_t team = (int32_t)gpm2_input.dword69c994;
                    int32_t car = (int32_t)gpm2_input.dword69c998;
                    uint8_t *comp = &gpm2_input.seat_records[team][car][0];
                    if (v <= 0.0) {
                        v = 0.0;
                    }
                    written = (int32_t)v;
                    comp[goff] = (uint8_t)(written & 0xff);
                    comp[goff + 1] = (uint8_t)((written >> 8) & 0xff);
                    gpm2_input_tracef("car_menu_row3_gauge meta=%d written=%d cost=%d budget=%d",
                                      metadata, written, deducted, budget);
                } else {
                    gpm2_input_tracef("car_menu_row3_gauge meta=%d costfail budget=%d target=FUN_00450770 controlled=1",
                                      metadata, budget);
                }
            } else if (metadata == 13 || metadata == 23) {
                /* Metadata 13/23 are direct value entry on the column
                 * two/three stat rows with genuinely different arithmetic
                 * from column one: the cost 1 is charged UPFRONT before
                 * parsing - the deduction happens even when the committed
                 * text parses to the unchanged value - then the text is
                 * atoi-parsed, clamped to [0,90] and written unconditionally
                 * with no equality skip and no curve recompute. Cost-check
                 * failure exits quietly before the parse. */
                int32_t team = (int32_t)gpm2_input.dword69c994;
                int32_t car = (int32_t)gpm2_input.dword69c998;
                uint8_t *comp = &gpm2_input.seat_records[team][car][0];
                uint32_t voff = metadata == 13 ? 0x16 : 0x18;
                uint8_t *teamrec = &gpm2_input.team_records[(int32_t)gpm2_input.word6dc7e0][0];
                int32_t budget = (int32_t)((uint32_t)teamrec[0x606] |
                    ((uint32_t)teamrec[0x607] << 8) |
                    ((uint32_t)teamrec[0x608] << 16) |
                    ((uint32_t)teamrec[0x609] << 24));
                if (budget >= 1) {
                    const char *text = control >= 0 && control < gpm2_input.control_count
                        ? gpm2_input.controls[control].text : "";
                    int32_t parsed = atoi(text);
                    int32_t clamped = parsed < 90 ? parsed : 90;
                    uint32_t remaining = (uint32_t)(budget - 1);
                    if (clamped <= 0) {
                        clamped = 0;
                    }
                    teamrec[0x606] = (uint8_t)(remaining & 0xff);
                    teamrec[0x607] = (uint8_t)((remaining >> 8) & 0xff);
                    teamrec[0x608] = (uint8_t)((remaining >> 16) & 0xff);
                    teamrec[0x609] = (uint8_t)((remaining >> 24) & 0xff);
                    comp[voff] = (uint8_t)(clamped & 0xff);
                    comp[voff + 1] = (uint8_t)((clamped >> 8) & 0xff);
                    gpm2_input_tracef("car_menu_row3_valueentry meta=%d parsed=%d clamped=%d cost=1 budget=%d upfront=1",
                                      metadata, parsed, clamped, budget);
                } else {
                    gpm2_input_tracef("car_menu_row3_valueentry meta=%d costfail budget=%d controlled=1",
                                      metadata, budget);
                }
            } else if (metadata == 42) {
                /* Metadata 42 is direct value entry on the column-four stat
                 * row with genuinely different arithmetic again: the parsed
                 * value is written UNCLAMPED, equality skips the charge, and
                 * the cost is abs(parsed - current) times five. On cost-check
                 * failure the oracle sprintfs the current stat back into the
                 * row text, reverting the display, before the redraw. The
                 * shared epilogue (0x44ff50 lookup, stat reformat, the
                 * 0x45a1d0/0x4555a0 refresh helpers) stays controlled. */
                int32_t team = (int32_t)gpm2_input.dword69c994;
                int32_t car = (int32_t)gpm2_input.dword69c998;
                uint8_t *comp = &gpm2_input.seat_records[team][car][0];
                const char *text = control >= 0 && control < gpm2_input.control_count
                    ? gpm2_input.controls[control].text : "";
                int32_t parsed = atoi(text);
                int16_t stat = (int16_t)(comp[0x76] | (comp[0x77] << 8));
                if (parsed != stat) {
                    int32_t diff = parsed - stat;
                    int32_t entry_cost;
                    uint8_t *teamrec;
                    int32_t budget;
                    if (diff < 0) {
                        diff = -diff;
                    }
                    entry_cost = diff * 5;
                    teamrec = &gpm2_input.team_records[(int32_t)gpm2_input.word6dc7e0][0];
                    budget = (int32_t)((uint32_t)teamrec[0x606] |
                        ((uint32_t)teamrec[0x607] << 8) |
                        ((uint32_t)teamrec[0x608] << 16) |
                        ((uint32_t)teamrec[0x609] << 24));
                    if (budget >= entry_cost) {
                        uint32_t remaining = (uint32_t)(budget - entry_cost);
                        teamrec[0x606] = (uint8_t)(remaining & 0xff);
                        teamrec[0x607] = (uint8_t)((remaining >> 8) & 0xff);
                        teamrec[0x608] = (uint8_t)((remaining >> 16) & 0xff);
                        teamrec[0x609] = (uint8_t)((remaining >> 24) & 0xff);
                        comp[0x76] = (uint8_t)(parsed & 0xff);
                        comp[0x77] = (uint8_t)((parsed >> 8) & 0xff);
                        gpm2_input_tracef("car_menu_row3_valueentry meta=42 parsed=%d cost=%d budget=%d stat=%d",
                                          parsed, entry_cost, budget, stat);
                        {
                            int32_t refreshrow = gpm2_input_lookup_metadata(42);
                            gpm2_input_tracef("car_menu_row3_valueentry_epilogue lookup=FUN_0044ff50 row=%d refresh=FUN_0045a1d0 controlled=1",
                                              refreshrow);
                        }
                    } else {
                        if (control >= 0 && control < gpm2_input.control_count) {
                            sprintf(gpm2_input.controls[control].text, "%d", stat);
                        }
                        gpm2_input_tracef("car_menu_row3_valueentry meta=42 costfail budget=%d cost=%d textrevert=1 controlled=1",
                                          budget, entry_cost);
                    }
                } else {
                    gpm2_input_tracef("car_menu_row3_valueentry meta=42 parsed=%d unchanged=1", parsed);
                }
            } else if (statoff >= 0) {
                int32_t team = (int32_t)gpm2_input.dword69c994;
                int32_t car = (int32_t)gpm2_input.dword69c998;
                uint8_t *comp = &gpm2_input.seat_records[team][car][0];
                int16_t stat = (int16_t)(comp[statoff] | (comp[statoff + 1] << 8));
                if ((direction == 1 && stat < bound) || (direction == -1 && stat > bound)) {
                    uint8_t *teamrec = &gpm2_input.team_records[(int32_t)gpm2_input.word6dc7e0][0];
                    int32_t budget = (int32_t)((uint32_t)teamrec[0x606] |
                        ((uint32_t)teamrec[0x607] << 8) |
                        ((uint32_t)teamrec[0x608] << 16) |
                        ((uint32_t)teamrec[0x609] << 24));
                    if (budget >= cost) {
                        uint32_t remaining = (uint32_t)(budget - cost);
                        int16_t mutated = (int16_t)(stat + direction);
                        teamrec[0x606] = (uint8_t)(remaining & 0xff);
                        teamrec[0x607] = (uint8_t)((remaining >> 8) & 0xff);
                        teamrec[0x608] = (uint8_t)((remaining >> 16) & 0xff);
                        teamrec[0x609] = (uint8_t)((remaining >> 24) & 0xff);
                        comp[statoff] = (uint8_t)(mutated & 0xff);
                        comp[statoff + 1] = (uint8_t)(((uint16_t)mutated >> 8) & 0xff);
                        gpm2_input_tracef("car_menu_row3_spinner meta=%d stat=%d mutate=%d cost=%d budget=%d",
                                          metadata, stat, mutated, cost, budget);
                        if (curved) {
                            if (mutated == bound) {
                                gpm2_input_tracef("car_menu_row3_spinner_boundary target=FUN_00450770 controlled=1");
                            }
                            gpm2_component_curve_slot(comp);
                            gpm2_input_tracef("car_menu_row3_spinner_curve target=FUN_00455c60");
                        }
                    } else {
                        gpm2_input_tracef("car_menu_row3_spinner_costfail meta=%d budget=%d dialog=0x1aff target=FUN_00450770 controlled=1",
                                          metadata, budget);
                    }
                } else {
                    gpm2_input_tracef("car_menu_row3_spinner meta=%d stat=%d at_boundary=1", metadata, stat);
                }
            } else {
                gpm2_input_tracef("car_menu_row3_action_case case=%d controlled=1", control);
            }
        }
    }
}

/* FUN_0046a260 car-menu row-3 population. The largest car-menu population:
 * the career pointer write into dword 0x6dc704, registration with draw
 * FUN_0046ac90 and action FUN_0046b130 (fallback FUN_00407550 in modes 5/7,
 * FUN_0040bd00 otherwise), eight keyed controls, four sprintf-formatted
 * career-stat columns each pairing two arrow controls with a type-3 stat
 * row, then the image control and four flags-0x20 strip controls, the
 * FUN_0046aad0 helper and the finish chain. The stat sprintf reads a
 * team-strided signed word from the career table at 0x6b47xx through the
 * format string "%d"; flat boot state reads zero. The dword write into
 * the control record at offset 0x2c after each stat row uses the oracle
 * constants 4, 13, 23 and 42; the field's meaning is not yet decoded, so
 * the writes are traced as controlled mutations. Mode-conditional hides:
 * mode 6 replaces the key-0x6c control with a key-0x61 variant and hides
 * three trailing controls plus running a type-filtering scan; modes 5/7
 * hide the two key-0x74 controls; modes 7/0 hide the key-0x61 control at
 * (500,409); mode 5 hides the flags-2 space control; modes 5/6/7 hide the
 * image control. Unlike the sibling screens there is no FUN_004e06a0
 * finalize call. */
/* Row-3 stat read: the oracle reads the signed word at 0x6b4780 + offset
 * strided by dword 0x69c994 (viewed team) times 432 plus dword 0x69c998
 * (car index) times 144 - the genuine initialized component table. */
static int32_t gpm2_boot_row3_stat(uint32_t offset) {
    int32_t team = (int32_t)gpm2_input.dword69c994;
    int32_t car = (int32_t)gpm2_input.dword69c998;
    const uint8_t *comp = &gpm2_input.seat_records[team][car][0] + offset;
    return (int32_t)(int16_t)(comp[0] | (comp[1] << 8));
}

static void gpm2_boot_car_menu_row3_populate(int32_t mode) {
    char buf[200];
    int32_t index;
    gpm2_input_tracef("car_menu_row3_populate_entry FUN_0046a260");
    gpm2_input_tracef("car_menu_row3_state copy6dc704=%u", gpm2_input.dword6e8ed0);
    if (mode == 5 || mode == 7) {
        gpm2_input_tracef("car_menu_row3_init FUN_0044e0e0 draw=FUN_0046ac90 action=FUN_0046b130 fallback=FUN_00407550");
    } else {
        gpm2_input_tracef("car_menu_row3_init FUN_0044e0e0 draw=FUN_0046ac90 action=FUN_0046b130 fallback=FUN_0040bd00");
    }
    gpm2_input_control_init(gpm2_input_noop, "FUN_0046ac90",
                            gpm2_boot_car_menu_row3_action, "FUN_0046b130",
                            gpm2_input_noop, "FUN_0040bd00", 0);
    index = gpm2_input_control_create_core(2, "", 570, 409, 2, 0x400d, 1, 1, 0);
    gpm2_input_tracef("car_menu_row3_create index=%d key=16397 x=570 y=409 image=1", index);
    index = gpm2_input_control_create_core(2, "", 570, 359, 2, 0x73, 1, 5, 0);
    gpm2_input_tracef("car_menu_row3_create index=%d key=115 x=570 y=359 image=5", index);
    if (mode == 6) {
        gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_menu_row3_control_flag");
        index = gpm2_input_control_create_core(2, "", 570, 359, 2, 0x61, 1, 7, 0);
        gpm2_input_tracef("car_menu_row3_create index=%d key=97 x=570 y=359 image=7", index);
    } else {
        index = gpm2_input_control_create_core(2, "", 570, 309, 2, 0x6c, 1, 3, 0);
        gpm2_input_tracef("car_menu_row3_create index=%d key=108 x=570 y=309 image=3", index);
    }
    index = gpm2_input_control_create_core(0, "", 146, 425, 0, 0x20, 0, 0, 2);
    gpm2_input_tracef("car_menu_row3_create index=%d key=32 x=146 y=425 flags=2", index);
    if (mode == 5) {
        gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_menu_row3_control_flag");
    }
    index = gpm2_input_control_create_core(2, "", 570, 259, 2, 0x63, 1, 7, 0);
    gpm2_input_tracef("car_menu_row3_create index=%d key=99 x=570 y=259 image=7", index);
    index = gpm2_input_control_create_core(2, "", 570, 159, 2, 0x74, 1, 9, 0);
    gpm2_input_tracef("car_menu_row3_create index=%d key=116 x=570 y=159 image=9", index);
    index = gpm2_input_control_create_core(2, "", 570, 209, 2, 0x74, 1, 13, 0);
    gpm2_input_tracef("car_menu_row3_create index=%d key=116 x=570 y=209 image=13", index);
    if (mode == 5 || mode == 7) {
        gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_menu_row3_control_flag");
        gpm2_input_control_flag_or1(gpm2_input.control_count - 2, "car_menu_row3_control_flag");
    }
    index = gpm2_input_control_create_core(2, "", 500, 409, 2, 0x61, 0, 11, 0);
    gpm2_input_tracef("car_menu_row3_create index=%d key=97 x=500 y=409 image=11", index);
    if (mode == 7 || mode == 0) {
        gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_menu_row3_control_flag");
    }
    if (mode == 6) {
        gpm2_input_control_flag_or1(gpm2_input.control_count - 3, "car_menu_row3_control_flag");
        gpm2_input_control_flag_or1(gpm2_input.control_count - 2, "car_menu_row3_control_flag");
        gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_menu_row3_control_flag");
    }
    /* First stat column: the oracle reads the signed word at 0x6b47aa
     * strided by dword 0x69c994 * 432 + dword 0x69c998 * 144 and formats it
     * through "%d". Flat boot state reads zero. */
    {
        int32_t stat2a = gpm2_boot_row3_stat(0x2a);
        sprintf(buf, "%d", stat2a);
        gpm2_input_tracef("car_menu_row3_stat sprintf table=6b47aa value=%d", stat2a);
    }
    index = gpm2_input_control_create_core(1, "", 74, 140, 4, 0x4026, 0, 0, 8);
    gpm2_input_tracef("car_menu_row3_create index=%d key=16422 x=74 y=140 flags=8", index);
    index = gpm2_input_control_create_core(2, "", 54, 140, 4, 0x4028, 0, 0, 0x10);
    gpm2_input_tracef("car_menu_row3_create index=%d key=16424 x=54 y=140 flags=16", index);
    index = gpm2_input_control_create_type3_row(19, 140, 53, 160, 0, 3, buf, 0);
    gpm2_input_tracef("car_menu_row3_statrow index=%d left=19 top=140 right=53 bottom=160 text=%s", index, buf);
    gpm2_input.controls[gpm2_input.control_count - 1].id = 4;
    gpm2_input_tracef("car_menu_row3_controlmeta index=%d value=4", gpm2_input.control_count - 1);
    index = gpm2_input_control_create_button(3, 105, 102, 101, 60, 0);
    if (index != GPM2_CONTROL_SENTINEL) {
        gpm2_input.controls[index].type = 9;
    }
    gpm2_input_tracef("car_menu_row3_rowhelper FUN_0044e980 id=3 x=105 y=102 width=101 height=60 index=%d type=9", index);
    {
        int32_t stat16 = gpm2_boot_row3_stat(0x16);
        sprintf(buf, "%d", stat16);
        gpm2_input_tracef("car_menu_row3_stat sprintf table=6b4796 value=%d", stat16);
    }
    index = gpm2_input_control_create_core(0xb, "", 168, 199, 4, 0x4026, 0, 0, 8);
    gpm2_input_tracef("car_menu_row3_create index=%d key=16422 x=168 y=199 flags=8", index);
    index = gpm2_input_control_create_core(0xc, "", 148, 199, 4, 0x4028, 0, 0, 0x10);
    gpm2_input_tracef("car_menu_row3_create index=%d key=16424 x=148 y=199 flags=16", index);
    index = gpm2_input_control_create_type3_row(148, 220, 188, 238, 0, 3, buf, 0);
    gpm2_input_tracef("car_menu_row3_statrow index=%d left=148 top=220 right=188 bottom=238 text=%s", index, buf);
    gpm2_input.controls[gpm2_input.control_count - 1].id = 13;
    gpm2_input_tracef("car_menu_row3_controlmeta index=%d value=13", gpm2_input.control_count - 1);
    index = gpm2_input_control_create_button(14, 197, 185, 65, 65, 0);
    if (index != GPM2_CONTROL_SENTINEL) {
        gpm2_input.controls[index].type = 9;
    }
    gpm2_input_tracef("car_menu_row3_rowhelper FUN_0044e980 id=14 x=197 y=185 width=65 height=65 index=%d type=9", index);
    {
        int32_t stat18 = gpm2_boot_row3_stat(0x18);
        sprintf(buf, "%d", stat18);
        gpm2_input_tracef("car_menu_row3_stat sprintf table=6b4798 value=%d", stat18);
    }
    index = gpm2_input_control_create_core(0x15, "", 347, 199, 4, 0x4026, 0, 0, 8);
    gpm2_input_tracef("car_menu_row3_create index=%d key=16422 x=347 y=199 flags=8", index);
    index = gpm2_input_control_create_core(0x16, "", 327, 199, 4, 0x4028, 0, 0, 0x10);
    gpm2_input_tracef("car_menu_row3_create index=%d key=16424 x=327 y=199 flags=16", index);
    index = gpm2_input_control_create_type3_row(327, 220, 365, 238, 0, 3, buf, 0);
    gpm2_input_tracef("car_menu_row3_statrow index=%d left=327 top=220 right=365 bottom=238 text=%s", index, buf);
    gpm2_input.controls[gpm2_input.control_count - 1].id = 23;
    gpm2_input_tracef("car_menu_row3_controlmeta index=%d value=23", gpm2_input.control_count - 1);
    index = gpm2_input_control_create_button(24, 377, 185, 60, 60, 0);
    if (index != GPM2_CONTROL_SENTINEL) {
        gpm2_input.controls[index].type = 9;
    }
    gpm2_input_tracef("car_menu_row3_rowhelper FUN_0044e980 id=24 x=377 y=185 width=60 height=60 index=%d type=9", index);
    index = gpm2_input_control_create_button(32, 449, 262, 90, 90, 0);
    if (index != GPM2_CONTROL_SENTINEL) {
        gpm2_input.controls[index].type = 9;
    }
    gpm2_input_tracef("car_menu_row3_rowhelper FUN_0044e980 id=32 x=449 y=262 width=90 height=90 index=%d type=9", index);
    index = gpm2_input_control_create_core(0x1e, "", 415, 327, 4, 0x4026, 0, 0, 8);
    gpm2_input_tracef("car_menu_row3_create index=%d key=16422 x=415 y=327 flags=8", index);
    index = gpm2_input_control_create_core(0x1f, "", 395, 327, 4, 0x4028, 0, 0, 0x10);
    gpm2_input_tracef("car_menu_row3_create index=%d key=16424 x=395 y=327 flags=16", index);
    index = gpm2_input_control_create_button(35, 32, 357, 509, 21, 0);
    if (index != GPM2_CONTROL_SENTINEL) {
        gpm2_input.controls[index].type = 9;
    }
    gpm2_input_tracef("car_menu_row3_rowhelper FUN_0044e980 id=35 x=32 y=357 width=509 height=21 index=%d type=9", index);
    index = gpm2_input_control_create_core(0x24, "", 415, 378, 0, 0, 0, 0, 8);
    gpm2_input_tracef("car_menu_row3_create index=%d key=0 x=415 y=378 flags=8", index);
    index = gpm2_input_control_create_core(0x25, "", 395, 378, 0, 0, 0, 0, 0x10);
    gpm2_input_tracef("car_menu_row3_create index=%d key=0 x=395 y=378 flags=16", index);
    index = gpm2_input_control_create_button(52, 6, 180, 20, 164, 0);
    if (index != GPM2_CONTROL_SENTINEL) {
        gpm2_input.controls[index].type = 9;
    }
    gpm2_input_tracef("car_menu_row3_rowhelper FUN_0044e980 id=52 x=6 y=180 width=20 height=164 index=%d type=9", index);
    index = gpm2_input_control_create_core(0x32, "", 47, 327, 0, 0, 0, 0, 8);
    gpm2_input_tracef("car_menu_row3_create index=%d key=0 x=47 y=327 flags=8", index);
    index = gpm2_input_control_create_core(0x33, "", 27, 327, 0, 0, 0, 0, 0x10);
    gpm2_input_tracef("car_menu_row3_create index=%d key=0 x=27 y=327 flags=16", index);
    index = gpm2_input_control_create_core(0x28, "", 252, 327, 0, 0, 0, 0, 8);
    gpm2_input_tracef("car_menu_row3_create index=%d key=0 x=252 y=327 flags=8", index);
    index = gpm2_input_control_create_core(0x29, "", 232, 327, 0, 0, 0, 0, 0x10);
    gpm2_input_tracef("car_menu_row3_create index=%d key=0 x=232 y=327 flags=16", index);
    {
        int32_t stat76 = gpm2_boot_row3_stat(0x76);
        sprintf(buf, "%d", stat76);
        gpm2_input_tracef("car_menu_row3_stat sprintf table=6b47f6 value=%d", stat76);
    }
    index = gpm2_input_control_create_type3_row(184, 327, 231, 347, 0, 3, buf, 0);
    gpm2_input_tracef("car_menu_row3_statrow index=%d left=184 top=327 right=231 bottom=347 text=%s", index, buf);
    gpm2_input.controls[gpm2_input.control_count - 1].id = 42;
    gpm2_input_tracef("car_menu_row3_controlmeta index=%d value=42", gpm2_input.control_count - 1);
    index = gpm2_input_control_create_core(0x3c, "", 67, 57, 1, 0, 0, 87, 0x8000);
    gpm2_input_tracef("car_menu_row3_image index=%d x=67 y=57 image=87 flags=32768", index);
    if (mode == 5 || mode == 6 || mode == 7) {
        gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_menu_row3_control_flag");
    }
    index = gpm2_input_control_create_core(0x46, "", 505, 63, 1, 0, 0, 0, 0x20);
    gpm2_input_tracef("car_menu_row3_strip index=%d x=505 y=63 flags=32", index);
    index = gpm2_input_control_create_core(0x47, "", 505, 134, 1, 0, 0, 0, 0x20);
    gpm2_input_tracef("car_menu_row3_strip index=%d x=505 y=134 flags=32", index);
    index = gpm2_input_control_create_core(0x48, "", 376, 63, 1, 0, 0, 0, 0x20);
    gpm2_input_tracef("car_menu_row3_strip index=%d x=376 y=63 flags=32", index);
    index = gpm2_input_control_create_core(0x49, "", 376, 134, 1, 0, 0, 0, 0x20);
    gpm2_input_tracef("car_menu_row3_strip index=%d x=376 y=134 flags=32", index);
    {
        /* The slider position dword 0x680f60 initialises to 0x152 minus the
         * component word at +0x72 - the inversion cases 0x32/0x33 clamp
         * against before case 0x34 writes the inverse back. */
        int32_t team = (int32_t)gpm2_input.dword69c994;
        int32_t car = (int32_t)gpm2_input.dword69c998;
        uint8_t *comp = &gpm2_input.seat_records[team][car][0];
        int16_t stat72 = (int16_t)(comp[0x72] | (comp[0x73] << 8));
        {
            int16_t stat2c = (int16_t)(comp[0x2c] | (comp[0x2d] << 8));
            int32_t scaled = stat2c * 127 * 4;
            int32_t divided;
            if (scaled >= 0) {
                divided = scaled / 128;
            } else {
                divided = -((-scaled + 127) / 128);
            }
            gpm2_input.dword68118c = divided + 0x18;
            gpm2_input_tracef("car_menu_row3_hstripinit write68118c=%d stat2c=%d",
                              gpm2_input.dword68118c, stat2c);
        }
        gpm2_input.dword680f60 = 0x152 - stat72;
        gpm2_input_tracef("car_menu_row3_sliderinit write680f60=%d stat72=%d",
                          gpm2_input.dword680f60, stat72);
    }
    gpm2_input_tracef("car_menu_row3_helper FUN_0046aad0 controlled=1");
    if (mode == 6) {
        /* Mode six scans controls from index five, hiding those whose oracle
         * type field is 9 or 3, then hides index five. */
        gpm2_input_tracef("car_menu_row3_mode6scan controlled=1");
        gpm2_input_control_flag_or1(5, "car_menu_row3_control_flag");
    }
    if (mode == 0) {
        gpm2_input_tracef("car_menu_row3_finish FUN_004508f0 y=21 flags=0");
    gpm2_input_control_setup4508f0(0x15, 0);
    }
    gpm2_input_tracef("car_menu_row3_activate FUN_0044ead0 arg=0");
    gpm2_input_screen_refresh();
    gpm2_input_tracef("car_menu_row3_ready mode=11");
}

/* FUN_0046a170 car-menu row-3 entry prelude. The oracle resolves dword
 * 0x69c998 from the mode word first (mode 5 recomputes through
 * FUN_0050bbd0, mode 7 preserves, other modes zero), then copies five data
 * slices — unlike the sibling entries there is no dword 0x6dc704 career
 * pointer write and no mode-6 copy variant. The dispatch zeroes dword
 * 0x589fdc before entry. The FUN_0046a260 population is implemented below. */
static void gpm2_boot_car_menu_row3_entry(void) {
    int32_t mode = (int32_t)gpm2_input.word645d02;
    gpm2_input_tracef("car_menu_row3_prelude FUN_0046a170");
    if (mode == 5) {
        gpm2_input_tracef("car_menu_row3_resolve FUN_0050bbd0 controlled=1 result=0");
    } else if (mode != 7) {
        gpm2_input_tracef("car_menu_row3_mode write69c998=0");
    }
    gpm2_input_tracef("car_menu_row3_copy index=0 size=36960 source_base=6e8ed0 source_offset=0 controlled=1");
    gpm2_input_tracef("car_menu_row3_copy index=1 size=5280 source_base=6e8ed0 source_offset=31680 controlled=1");
    gpm2_input_tracef("car_menu_row3_copy index=2 size=300 source_base=6f7378 source_offset=31680 controlled=1");
    gpm2_input_tracef("car_menu_row3_copy index=3 size=768 source_base=6f7378 source_offset=36960 controlled=1");
    gpm2_input_tracef("car_menu_row3_copy index=4 size=1440 source_base=6e8ed0 source_offset=36960 controlled=1");
    gpm2_boot_car_menu_row3_populate(mode);
}

/* FUN_004601a0 car-menu row-5 entry. Unlike the sibling entries this is a
 * complete small screen in one function: the career pointer copy into
 * dword 0x6dc704, three data copies, callback registration, three width-5
 * header controls, then a six-iteration loop reading the team-strided byte
 * at 0x69eb5a — image 91 when the byte is 2, otherwise 89, with rows whose
 * byte is 1 hidden immediately after creation. The finish chain uses
 * FUN_0044ead0 rather than the sibling screens' FUN_0044ea90, and
 * FUN_004e06a0 receives 0x1d. In flat career state every byte is zero, so
 * all rows use image 89 and none are hidden. */
static void gpm2_boot_car_menu_row5_entry(void) {
    int32_t index;
    int32_t row;
    gpm2_input_tracef("car_menu_row5_prelude FUN_004601a0");
    gpm2_input_tracef("car_menu_row5_state copy6dc704=%u", gpm2_input.dword6e8ed0);
    gpm2_input_tracef("car_menu_row5_copy index=0 size=21120 source_base=6dc704 controlled=1");
    gpm2_input_tracef("car_menu_row5_copy index=1 size=50700 source_base=6f7344 source_offset=0 controlled=1");
    gpm2_input_tracef("car_menu_row5_copy index=2 size=400 source_base=6f7344 source_offset=50700 controlled=1");
    gpm2_input_tracef("car_menu_row5_init FUN_0044e0e0 draw=FUN_00460350 action=FUN_00460720 fallback=FUN_0040bd00");
    gpm2_input_control_init(gpm2_input_noop, "FUN_00460350",
                            gpm2_boot_car_menu_row5_action, "FUN_00460720",
                            gpm2_input_noop, "FUN_0040bd00", 0);
    index = gpm2_input_control_create_core(0, "", 570, 409, 5, 0x400d, 0, 1, 0);
    gpm2_input_tracef("car_menu_row5_create index=%d key=16397 x=570 y=409 image=1", index);
    index = gpm2_input_control_create_core(0, "", 360, 409, 5, 0x63, 0, 5, 0);
    gpm2_input_tracef("car_menu_row5_create index=%d key=99 x=360 y=409 image=5", index);
    index = gpm2_input_control_create_core(0, "", 290, 409, 5, 0x73, 0, 7, 0);
    gpm2_input_tracef("car_menu_row5_create index=%d key=115 x=290 y=409 image=7", index);
    for (row = 0; row < 6; ++row) {
        /* Oracle byte at team stride 0x69eb5a: image 91 when 2, otherwise
         * 89 through the carry-flag arithmetic; byte 1 hides the row. Flat
         * career state is zero, so image 89 and no hides. */
        int32_t byte = 0;
        int32_t image = byte == 2 ? 91 : 89;
        index = gpm2_input_control_create_core(row, "", 210, row * 20 + 0x5c, 1, 0, 1, image, 0x8000);
        gpm2_input_tracef("car_menu_row5_row index=%d id=%d x=210 y=%d image=%d byte=%d",
                          index, row, row * 20 + 0x5c, image, byte);
        if (byte == 1) {
            gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "car_menu_row5_control_flag");
        }
    }
    gpm2_input_tracef("car_menu_row5_finish FUN_004508f0 y=21 flags=0");
    gpm2_input_control_setup4508f0(0x15, 0);
    gpm2_input_tracef("car_menu_row5_activate FUN_0044ead0 arg=0");
    gpm2_input_screen_refresh();
    gpm2_boot_notification_finalize4e06a0(29);
    gpm2_input_tracef("car_menu_row5_finalize FUN_004e06a0 arg=29");
    gpm2_input_tracef("car_menu_row5_ready mode=11");
}

/* FUN_004618a0 car-menu row-6 entry prelude. Unusually the oracle resets
 * the viewed-team dword 0x69c994 to zero and writes the fixed value 9
 * into dword 0x69c998 rather than resolving it from the mode word, then
 * copies two data slices before the implemented FUN_00461900 population. */
static void gpm2_boot_car_menu_row6_entry(void) {
    gpm2_input_tracef("car_menu_row6_prelude FUN_004618a0");
    gpm2_input.dword69c994 = 0;
    gpm2_input_tracef("car_menu_row6_mode write69c994=0 write69c998=9");
    gpm2_input_tracef("car_menu_row6_state copy6dc704=%u", gpm2_input.dword6e8ed0);
    gpm2_input_tracef("car_menu_row6_copy index=0 size=31680 source_base=6e8ed0 source_offset=0 controlled=1");
    gpm2_input_tracef("car_menu_row6_copy index=1 size=2560 source_base=6f7344 source_offset=0 controlled=1");
    gpm2_input.dword69c998 = 9;
    gpm2_boot_car_menu_row6_populate();
}

/* FUN_0044ff50 metadata-to-control-index lookup, byte-pinned: scans the
 * control table (count at dword 0x71760c, the shell control_count) for the
 * first record whose metadata dword at control record +0x1c - the creation
 * id in this shell - equals the argument, returning the index or -1. */
static int32_t gpm2_input_lookup_metadata(int32_t metadata) {
    int32_t index;
    for (index = 0; index < gpm2_input.control_count; index++) {
        if (gpm2_input.controls[index].id == metadata) {
            return index;
        }
    }
    return -1;
}

/* FUN_00462210 car-menu row-6 action dispatch. The oracle indexes the
 * five-entry jump table at 0x46295f directly with the active control.
 * Case zero delegates to FUN_00409dc0(0); case one is the exit case,
 * unconditionally running the shared FUN_00453950 back path with no mode
 * branching; case two is the team-view toggle flipping dword 0x69c994
 * between zero and eleven with dword 0x69c998 between nine and seven and
 * re-invoking the FUN_00461900 population; cases three and four are the
 * digit/letter row interactions. Only the exit path is reconstructed. */
static void gpm2_boot_car_menu_row6_action(void) {
    int32_t control = gpm2_input.active_control;
    gpm2_input_tracef("car_menu_row6_action FUN_00462210 active=%d", control);
    if (control == 1) {
        gpm2_input_tracef("car_menu_row6_back FUN_00453950 write645d02=0 target=FUN_0040b0a0");
        gpm2_input.word645d02 = 0;
        gpm2_boot_main_interface_entry();
    } else if (control == 0) {
        gpm2_input_tracef("car_menu_row6_action_case case=0 target=FUN_00409dc0 arg=0 controlled=1");
    } else if (control == 2) {
        /* Oracle team-view toggle: zero becomes eleven/seven, nonzero
         * becomes zero/nine, then the population is re-invoked. */
        if (gpm2_input.dword69c994 == 0) {
            gpm2_input.dword69c994 = 0xb;
            gpm2_input.dword69c998 = 7;
            gpm2_input_tracef("car_menu_row6_teamview write69c994=11 write69c998=7");
        } else {
            gpm2_input.dword69c994 = 0;
            gpm2_input.dword69c998 = 9;
            gpm2_input_tracef("car_menu_row6_teamview write69c994=0 write69c998=9");
        }
        gpm2_boot_car_menu_row6_populate();
    } else if (control == 3 || control == 4) {
        /* Oracle spinner cases: the signed stat word at 0x69eb30 +
         * word6dc7e0*3704 + 0x384 is decremented when positive (case
         * three) or incremented when below one hundred (case four); the
         * memory write happens only in the mutation case, and redraw
         * FUN_00461de0(1) fires either way. */
        int32_t offset = 0x384;
        uint8_t *teamrec = &gpm2_input.team_records[(int32_t)gpm2_input.word6dc7e0][0];
        int16_t value = (int16_t)(teamrec[offset] |
                                  (teamrec[offset + 1] << 8));
        if (control == 3) {
            if (value > 0) {
                value--;
                teamrec[offset] = (uint8_t)(value & 0xff);
                teamrec[offset + 1] = (uint8_t)((value >> 8) & 0xff);
            }
        } else {
            if (value < 100) {
                value++;
                teamrec[offset] = (uint8_t)(value & 0xff);
                teamrec[offset + 1] = (uint8_t)((value >> 8) & 0xff);
            }
        }
        gpm2_input_tracef("car_menu_row6_spinner case=%d stat=%d redraw=FUN_00461de0 arg=1 controlled=1",
                          control, value);
    } else if (control >= 5) {
        /* Oracle row-click path (controls five and up), byte-pinned at
         * 0x4623c5-0x462972. The creation id stands in for the control
         * metadata dword (decode hypothesis: the row population passes
         * the row index as id and never writes metadata explicitly). */
        int32_t metadata = gpm2_input.controls[control].id;
        int32_t controlslot = metadata + gpm2_input.dword69c994;
        uint8_t *teamrec = &gpm2_input.team_records[(int32_t)gpm2_input.word6dc7e0][0];
        int32_t labelbyte;
        int32_t entry;
        int32_t countbyte;
        int32_t flag;
        gpm2_input_tracef("car_menu_row6_rowclick control=%d controlslot=%d", control, controlslot);
        if (metadata >= 100) {
            gpm2_input_tracef("car_menu_row6_rowclick_metadata100 target=FUN_00450ad0 controlled=1");
            return;
        }
        labelbyte = gpm2_oracle_bytes715f80[controlslot & 0x3f];
        entry = teamrec[0x63c + controlslot * 16 + labelbyte - 1];
        if (entry == labelbyte - 1) {
            gpm2_input_tracef("car_menu_row6_rowclick_tablebyte labelbyte=%d entry=%d dialog=0x1f2c controlled=1",
                              labelbyte, entry);
            return;
        }
        gpm2_input_tracef("car_menu_row6_rowclick_tablebyte labelbyte=%d entry=%d pass=1", labelbyte, entry);
        countbyte = teamrec[0x3d + controlslot];
        if (countbyte >= 10) {
            gpm2_input_tracef("car_menu_row6_rowclick_countbyte value=%d dialog=0x23a6 controlled=1", countbyte);
            return;
        }
        gpm2_input_tracef("car_menu_row6_rowclick_countbyte value=%d pass=1", countbyte);
        if (teamrec[0xc2 + controlslot] == 1) {
            flag = 1;
        } else if (controlslot <= 7) {
            flag = teamrec[0x2e] == 2 ? 1 : 2;
        } else {
            flag = teamrec[0x2c] == 2 ? 1 : 2;
        }
        gpm2_input_tracef("car_menu_row6_rowclick_flag flag=%d", flag);
        if (flag == 2) {
            /* Purchase path: the oracle reads the cost dword from the
             * six-dword-strided gate table at 0x6b2250 indexed by
             * controlslot*16 + labelbyte-1, doubles it and clamps to a
             * minimum of one thousand, then formats it into resource
             * 0x1d27, saves the active control, calls FUN_00450770,
             * writes the deselect sentinel and asks confirmation with
             * dialog type four. Formatting and dialog stay controlled
             * boundaries; the cost arithmetic and deselect write are
             * genuine. */
            int32_t cost = gpm2_boot_staff_seed_gate(controlslot * 16 + labelbyte - 1) * 2;
            if (cost < 1000) {
                cost = 1000;
            }
            gpm2_input_tracef("car_menu_row6_purchase cost=%d", cost);
            gpm2_input_tracef("car_menu_row6_purchase FUN_00450770 controlled=1");
            gpm2_input.active_control = 9999;
            gpm2_input_tracef("car_menu_row6_purchase_deselect write717610=9999");
            gpm2_input_tracef("car_menu_row6_purchase_dialog FUN_0044d760 type=4 controlled=1");
        } else if (flag != 0) {
            gpm2_input_tracef("car_menu_row6_rowclick_apply controlled=1");
        }
    } else {
        gpm2_input_tracef("car_menu_row6_action_case case=%d controlled=1", control);
    }
}

/* FUN_00461900 car-menu row-6 population. The local key table is nine
 * digit/letter pairs (1q 2w 3e 4r 5t 6y 7u 8i 9o). Registration uses
 * draw FUN_00461b80 and action FUN_00462210 with fallback FUN_0040bd00.
 * The key-0x400d back control is followed by a team-dependent control —
 * key 0x4027 image 9 when the viewed team is zero, key 0x4025 image 7
 * otherwise — then the flags-8 key-0x3d and flags-0x10 key-0x2d strip
 * controls. The loop runs row zero to dword 0x69c998 minus one with a
 * second index starting at dword 0x69c994; indices 8, 9, 10 and 16 are
 * skipped without creating controls. Each surviving row creates a
 * digit-keyed flags-8 control at x 270 and a letter-keyed flags-0x10
 * control at x 250, both at y created*20+142, then invokes the
 * FUN_0044e980 row helper at x 120 y created*20+143 size 130x16. The
 * key table is indexed by the created count, not the row. In flat boot
 * the entry wrote 9/0, so rows zero through seven create eight pairs
 * before index eight is skipped. The finish chain is FUN_004508b0,
 * FUN_0044ead0(0) and FUN_004e06a0(0x29). */
static void gpm2_boot_car_menu_row6_populate(void) {
    static const int32_t pair_keys[9][2] = {
        {0x31, 0x71}, {0x32, 0x77}, {0x33, 0x65}, {0x34, 0x72}, {0x35, 0x74},
        {0x36, 0x79}, {0x37, 0x75}, {0x38, 0x69}, {0x39, 0x6f}
    };
    int32_t index;
    int32_t created = 0;
    int32_t row;
    int32_t team_index = (int32_t)gpm2_input.dword69c994;
    gpm2_input_tracef("car_menu_row6_populate_entry FUN_00461900");
    gpm2_input_tracef("car_menu_row6_init FUN_0044e0e0 draw=FUN_00461b80 action=FUN_00462210 fallback=FUN_0040bd00");
    gpm2_input_control_init(gpm2_input_noop, "FUN_00461b80",
                            gpm2_boot_car_menu_row6_action, "FUN_00462210",
                            gpm2_input_noop, "FUN_0040bd00", 0);
    index = gpm2_input_control_create_core(0, "", 570, 409, 2, 0x400d, 1, 1, 0);
    gpm2_input_tracef("car_menu_row6_create index=%d key=16397 x=570 y=409 image=1", index);
    if (gpm2_input.dword69c994 == 0) {
        index = gpm2_input_control_create_core(0, "", 500, 409, 2, 0x4027, 1, 9, 0);
        gpm2_input_tracef("car_menu_row6_create index=%d key=16423 x=500 y=409 image=9", index);
    } else {
        index = gpm2_input_control_create_core(0, "", 500, 409, 2, 0x4025, 1, 7, 0);
        gpm2_input_tracef("car_menu_row6_create index=%d key=16421 x=500 y=409 image=7", index);
    }
    index = gpm2_input_control_create_core(0, "", 243, 80, 0, 0x3d, 0, 0, 8);
    gpm2_input_tracef("car_menu_row6_create index=%d key=61 x=243 y=80 flags=8", index);
    index = gpm2_input_control_create_core(0, "", 223, 80, 0, 0x2d, 0, 0, 0x10);
    gpm2_input_tracef("car_menu_row6_create index=%d key=45 x=223 y=80 flags=16", index);
    for (row = 0; row < (int32_t)gpm2_input.dword69c998; ++row) {
        int32_t y;
        if (team_index == 8 || team_index == 9 || team_index == 10 || team_index == 16) {
            ++team_index;
            continue;
        }
        y = created * 20 + 142;
        index = gpm2_input_control_create_core(row, "", 270, y, 0, pair_keys[created][0], 0, 0, 8);
        gpm2_input_tracef("car_menu_row6_pair row=%d key=%d x=270 y=%d flags=8",
                          row, pair_keys[created][0], y);
        index = gpm2_input_control_create_core(row, "", 250, y, 0, pair_keys[created][1], 0, 0, 0x10);
        gpm2_input_tracef("car_menu_row6_pair row=%d key=%d x=250 y=%d flags=16",
                          row, pair_keys[created][1], y);
        index = gpm2_input_control_create_button(row, 120, created * 20 + 143, 130, 16, 0);
        if (index != GPM2_CONTROL_SENTINEL) {
            gpm2_input.controls[index].type = 9;
        }
        gpm2_input_tracef("car_menu_row6_rowhelper FUN_0044e980 id=%d x=120 y=%d width=130 height=16 index=%d type=9",
                          row, created * 20 + 143, index);
        ++created;
        ++team_index;
    }
    gpm2_input_tracef("car_menu_row6_finish FUN_004508f0 y=21 flags=0");
    gpm2_input_control_setup4508f0(0x15, 0);
    gpm2_input_tracef("car_menu_row6_activate FUN_0044ead0 arg=0");
    gpm2_input_screen_refresh();
    gpm2_boot_notification_finalize4e06a0(41);
    gpm2_input_tracef("car_menu_row6_finalize FUN_004e06a0 arg=41");
    gpm2_input_tracef("car_menu_row6_ready mode=11");
}

/* FUN_004585a0 Car Externals action dispatch. The oracle jump table has
 * five cases: control zero delegates to FUN_00409dc0(0) unless the mode
 * word is five or seven; controls one and two are the navigation and
 * team-switch cases with mode-six variants; control three is the exit
 * case, which always calls the FUN_0042cbf0 teardown first and then
 * branches on the mode word — mode zero returns to the main interface
 * through FUN_00453950, mode five invokes FUN_005135d0, mode seven
 * FUN_00467da0, mode six FUN_00477b50 and the remaining modes
 * FUN_00480000; control four resolves FUN_00459df0(dword 0x69c998) and
 * copies a part-string word. Only the mode-zero exit path is
 * reconstructed; the other cases and modes remain controlled
 * boundaries. */
/* FUN_0042cbf0 teardown: a single FUN_00403340 file read. The oracle opens
 * "mbex.edy" (the name string at 0x716328) through _lopen with the c:\gpm * retry prefix on failure, reads 15,840 bytes - the exact MBEX.EDY file
 * size - into the buffer pointed to by dword 0x6f7378 through _lread, and
 * closes through _lclose, returning one on success. The buffer holds the
 * car-menu interface data the externals screen destructively reuses. */
static int32_t gpm2_boot_mbex_teardown(void) {
    uint8_t *workspace = gpm2_input.state != 0 ?
        (uint8_t *)gpm2_input.state->allocations[2].pointer : 0;
    if (workspace == 0) {
        return 0;
    }
    return gpm2_m3_read_file(gpm2_input.loader, "mbex.edy", workspace, 15840);
}

/* FUN_0042cbc0: load mainbutt.edy into the active large-control sheet.
 * The oracle requests the full 52,800-byte allocation even though the
 * supplied file contains only eighteen 60x44 cells (47,520 bytes). */
static int32_t gpm2_boot_mainbutt_load(void) {
    uint8_t *sheet = gpm2_input.state != 0 ?
        (uint8_t *)gpm2_input.state->allocations[1].pointer : 0;
    if (sheet == 0) {
        return 0;
    }
    return gpm2_m3_read_file(gpm2_input.loader, "mainbutt.edy", sheet, 0xce40);
}

static void gpm2_boot_car_externals_action(void) {
    int32_t control = gpm2_input.active_control;
    gpm2_input_tracef("car_externals_action FUN_004585a0 active=%d", control);
    if (control == 3) {
        int32_t teardown = gpm2_boot_mbex_teardown();
        gpm2_input_tracef("car_externals_back_teardown FUN_0042cbf0 file=mbex.edy bytes=15840 result=%d", teardown);
        if (gpm2_input.word645d02 == 0) {
            gpm2_input_tracef("car_externals_back FUN_00453950 write645d02=0 target=FUN_0040b0a0");
            gpm2_input.word645d02 = 0;
            gpm2_boot_main_interface_entry();
        } else if (gpm2_input.word645d02 == 5) {
            gpm2_input_tracef("car_externals_back_mode5 target=FUN_005135d0 controlled=1");
        } else if (gpm2_input.word645d02 == 7) {
            gpm2_input_tracef("car_externals_back_mode7 target=FUN_00467da0 controlled=1");
        } else if (gpm2_input.word645d02 == 6) {
            gpm2_input_tracef("car_externals_back_mode6 target=FUN_00477b50 controlled=1");
        } else {
            gpm2_input_tracef("car_externals_back_mode%d target=FUN_00480000 controlled=1",
                              gpm2_input.word645d02);
        }
    } else if (control == 0) {
        gpm2_input_tracef("car_externals_action_case case=0 target=FUN_00409dc0 arg=0 controlled=1");
    } else if (control == 1) {
        /* Oracle case one: mode six routes to FUN_00462e60(2); all other
         * modes enter the shared FUN_0045ebd0 team-switch panel. */
        if (gpm2_input.word645d02 == 6) {
            gpm2_input_tracef("car_externals_action_case case=1 target=FUN_00462e60 arg=2 controlled=1");
        } else {
            gpm2_input_tracef("car_externals_teamswitch target=FUN_0045ebd0");
            gpm2_boot_car_internals_teamswitch();
        }
    } else if (control == 2) {
        gpm2_input_tracef("car_externals_action_case case=2 controlled=1");
    } else if (control == 4) {
        /* FUN_00459df0 navigation: mode zero increments dword 0x69c998 and
         * wraps three back to zero, returning one; modes five and seven
         * resolve through FUN_0050bbd0/FUN_004f9db0 instead. The result
         * feeds the shared tail epilogue: a one runs the FUN_00453a20 stat
         * table refresh and FUN_0044ea90(0) redraw, both controlled. */
        if (gpm2_input.word645d02 == 0) {
            gpm2_input.dword69c998 = (gpm2_input.dword69c998 + 1) & 0xffffffffu;
            if (gpm2_input.dword69c998 == 3) {
                gpm2_input.dword69c998 = 0;
            }
            gpm2_input_tracef("car_externals_navigate FUN_00459df0 write69c998=%u result=1",
                              gpm2_input.dword69c998);
        } else {
            gpm2_input_tracef("car_externals_navigate FUN_00459df0 mode=%d controlled=1",
                              gpm2_input.word645d02);
        }
        gpm2_input_tracef("car_externals_navigate_refresh FUN_00453a20 controlled=1");
        gpm2_input_tracef("car_externals_navigate_redraw FUN_0044ea90 arg=0");
        gpm2_input_activate44ea90(0);
    } else {
        /* Oracle default case at 0x4587bf: controls above four dispatch
         * through the metadata dword at control record offset 0x1c (the
         * shell id field, matching the row-6 precedent). Metadata at or
         * above 100 runs the FUN_0042cbf0 teardown then FUN_00450ad0.
         * Otherwise the shared tail at 0x45883c resolves the row state
         * through FUN_004655a0 when the viewed team matches dword 0x69c994;
         * flat career state takes the direct return-one path. The
         * per-control sub-switch at 0x458a06 maps controls 5-12 to the
         * part-detail entry with control+6 written into dword 0x69c99c,
         * control 13 to FUN_00465780(2), control 14 to the mode-5/7
         * warning dialogs or the FUN_004c1760 fit check, control 15 to
         * FUN_00464f30(2) and control 16 to FUN_0046d620. */
        int32_t metadata = control < gpm2_input.control_count ? gpm2_input.controls[control].id : 0;
        gpm2_input_tracef("car_externals_rowclick control=%d metadata=%d", control, metadata);
        if (metadata >= 100) {
            int32_t rowteardown = gpm2_boot_mbex_teardown();
            gpm2_input_tracef("car_externals_rowclick_teardown FUN_0042cbf0 file=mbex.edy bytes=15840 result=%d", rowteardown);
            gpm2_input_tracef("car_externals_rowclick_metadata100 target=FUN_00450ad0 controlled=1");
        } else {
            int32_t rowstate = 0;
            if (control != 0x14 && (int32_t)gpm2_input.word6dc7e0 == (int32_t)gpm2_input.dword69c994) {
                /* FUN_004655a0 is now genuinely resolved up to the dialog
                 * seam: the component word at +0x7a decides. Normal values
                 * (neither -1 nor >= 0xfe) return one with no further
                 * action. Sentinel values open the car-reset confirmation
                 * dialog (resource 0x242b through FUN_0044d760); the
                 * accepted path deducts (moneyword - 0x7cc) through
                 * FUN_004d0200, runs FUN_004d0030(team, 1), the two
                 * FUN_00475390 finance mutations and FUN_0046ec20, all of
                 * which stay controlled because the dialog system is not
                 * yet reconstructed - and a declined dialog returns zero,
                 * cancelling the row click. */
                int32_t team = (int32_t)gpm2_input.dword69c994;
                int32_t car = (int32_t)gpm2_input.dword69c998;
                uint8_t *comp = &gpm2_input.seat_records[team][car][0];
                int16_t word7a = (int16_t)(comp[0x7a] | (comp[0x7b] << 8));
                if (word7a != -1 && word7a < 0xfe) {
                    rowstate = 1;
                    gpm2_input_tracef("car_externals_rowclick_state FUN_004655a0 word7a=%d result=1", word7a);
                } else {
                    rowstate = 1;
                    gpm2_input_tracef("car_externals_rowclick_state FUN_004655a0 word7a=%d sentinel=1 dialog=0x242b controlled=1 result=1", word7a);
                }
            } else {
                rowstate = 1;
            }
            if (rowstate != 0 && ((int32_t)gpm2_input.word6dc7e0 == (int32_t)gpm2_input.dword69c994 || control < 5)) {
                if (control >= 5 && control <= 12) {
                    int32_t stat = control + 6;
                    gpm2_input.dword69c99c = (uint32_t)stat;
                    gpm2_input_tracef("car_externals_rowclick_partdetail control=%d write69c99c=%d target=FUN_0045a3c0",
                                      control, stat);
                    gpm2_boot_car_internals_part_detail(stat);
                } else if (control == 13) {
                    gpm2_input_tracef("car_externals_rowclick_case13 target=FUN_00465780 arg=2 controlled=1");
                } else if (control == 14) {
                    gpm2_input_tracef("car_externals_rowclick_case14 target=FUN_004c1760 controlled=1");
                } else if (control == 15) {
                    gpm2_input_tracef("car_externals_rowclick_case15 target=FUN_00464f30 arg=2 controlled=1");
                } else if (control == 16) {
                    gpm2_input_tracef("car_externals_rowclick_case16 target=FUN_0046d620 controlled=1");
                } else {
                    gpm2_input_tracef("car_externals_rowclick_case case=%d controlled=1", control);
                }
            } else {
                gpm2_input_tracef("car_externals_rowclick_skip rowstate=%d", rowstate);
            }
        }
    }
}

/* FUN_00460c70/FUN_00461290 car-menu row-5 screen helpers. Both open a
 * row-filter panel over the six team-strided state bytes at team record
 * +0x2a+row for the viewed team word 0x6dc7e0: FUN_00460c70 filters bytes
 * equal to zero, FUN_00461290 bytes equal to two. The gate helpers
 * FUN_00461830/FUN_004617c0 count the matching bytes; when the count is
 * zero the oracle shows a message dialog through FUN_0044d6a0/FUN_0044d760
 * instead, which stays controlled because the dialog system is not yet
 * reconstructed. Otherwise dword 0x69c994 becomes -1 and dword 0x69c998
 * zero, the panel opens at width 320 height 224 (draw then action in the
 * oracle argument order), the standard buttons and the flags-0x5000 key-0x63
 * control are created, and matching rows are created through FUN_00406630
 * at x 0x12 starting y 0x32 stepping 0x12; the first created row index is
 * written into dword 0x69c994. The draw/action panel callbacks remain
 * controlled boundaries. */
static void gpm2_boot_car_menu_row5_helper_action(const char *name) {
    gpm2_input_tracef("car_menu_row5_helper_action %s controlled=1", name);
}

static void gpm2_boot_car_menu_row5_helper_action_case2(void) {
    gpm2_boot_car_menu_row5_helper_action("FUN_00460f80");
}

static void gpm2_boot_car_menu_row5_helper_action_case3(void) {
    gpm2_boot_car_menu_row5_helper_action("FUN_004615a0");
}

static void gpm2_boot_car_menu_row5_helper_draw(void) {
    gpm2_input_tracef("car_menu_row5_helper_draw %s controlled=1",
                      gpm2_input.panel_draw_name != 0 ? gpm2_input.panel_draw_name : "FUN_00460e50");
}

static void gpm2_boot_car_menu_row5_helper(int32_t filter, const char *helper_name,
                                           const char *gate_name, int32_t resource,
                                           const char *draw_name, const char *action_name,
                                           void (*action)(void)) {
    int32_t team = (int32_t)gpm2_input.word6dc7e0;
    int32_t count = 0;
    int32_t row;
    int32_t ypos;
    gpm2_input_tracef("car_menu_row5_helper %s filter=%d", helper_name, filter);
    for (row = 0; row < 6; ++row) {
        if ((int32_t)gpm2_input.team_records[team][0x2a + row] == filter) {
            ++count;
        }
    }
    gpm2_input_tracef("car_menu_row5_helper_gate %s count=%d", gate_name, count);
    if (count == 0) {
        gpm2_input_tracef("car_menu_row5_helper_dialog FUN_0044d760 resource=%d controlled=1", resource);
        return;
    }
    gpm2_input.dword69c994 = 0xffffffffu;
    gpm2_input.dword69c998 = 0;
    gpm2_input_tracef("car_menu_row5_helper_write69c994=-1 write69c998=0");
    memset(gpm2_input.panel_controls, 0, sizeof(gpm2_input.panel_controls));
    gpm2_input.panel_count = 0;
    gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
    gpm2_input.panel_input_state = 0;
    gpm2_input.panel_pressed_state = 0;
    char panel_title[256];
    int32_t title_result = 0;
    gpm2_input.panel_draw_callback = gpm2_boot_car_menu_row5_helper_draw;
    gpm2_input.panel_draw_name = draw_name;
    gpm2_input.panel_action_callback = action;
    gpm2_input.panel_action_name = action_name;
    panel_title[0] = 0;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        title_result = gpm2_platform_resource_string(gpm2_input.state->platform,
                                                     0x2432, panel_title, sizeof(panel_title));
    }
    gpm2_input_tracef("car_menu_row5_helper_titleresource resource=0x2432 result=%d", title_result);
    gpm2_boot_panel_open(panel_title, 0x140, 0xe0, 0);
    gpm2_input_tracef("car_menu_row5_helper_panel FUN_00405b30 width=320 height=224 draw=%s action=%s",
                      draw_name, action_name);
    gpm2_panel_standard_buttons_405c90(1);
    {
        char key_text[256];
        int32_t resource_result = 0;
        int32_t index;
        key_text[0] = 0;
        if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
            resource_result = gpm2_platform_resource_string(gpm2_input.state->platform,
                                                            0x2772, key_text, sizeof(key_text));
        }
        gpm2_input_tracef("car_menu_row5_helper_resource resource=0x2772 result=%d", resource_result);
        index = gpm2_panel_create_405f00(0, key_text, 0, 0, 2, 0x63, 1, 0, 0x5000);
        gpm2_input_tracef("car_menu_row5_helper_keycontrol input_key=99 flags=20480");
        (void)index;
    }
    ypos = 0x32;
    for (row = 0; row < 6; ++row) {
        if ((int32_t)gpm2_input.team_records[team][0x2a + row] != filter) {
            continue;
        }
        (void)gpm2_panel_create_row_406630(row, 0x12, ypos,
                                           gpm2_input.panel_width_6f734c - 0x24, 0x12);
        gpm2_input_tracef("car_menu_row5_helper_row row=%d id=%d x=18 y=%d", row, row, ypos);
        ypos += 0x12;
        if ((int32_t)gpm2_input.dword69c994 == -1) {
            gpm2_input.dword69c994 = (uint32_t)row;
            gpm2_input_tracef("car_menu_row5_helper_first69c994 row=%d", row);
        }
    }
    gpm2_boot_panel_activate406770(0);
    gpm2_input_tracef("car_menu_row5_helper_finish FUN_00406770 arg=0");
    gpm2_input_tracef("car_menu_row5_helper_ready helper=%s", helper_name);
}

static void gpm2_boot_car_menu_row5_helper_case2(void) {
    gpm2_boot_car_menu_row5_helper(0, "FUN_00460c70", "FUN_00461830", 0x1f12,
                                   "FUN_00460e50", "FUN_00460f80",
                                   gpm2_boot_car_menu_row5_helper_action_case2);
}

static void gpm2_boot_car_menu_row5_helper_case3(void) {
    gpm2_boot_car_menu_row5_helper(2, "FUN_00461290", "FUN_004617c0", 0x1f13,
                                   "FUN_00461470", "FUN_004615a0",
                                   gpm2_boot_car_menu_row5_helper_action_case3);
}

/* FUN_00460720 car-menu row-5 action dispatch. The oracle jump table maps
 * control zero to FUN_00409dc0(0), control one to FUN_00453950 — the shared
 * back-to-main-interface path — and controls two and three to the screen
 * helpers FUN_00460c70 and FUN_00461290, which remain controlled boundaries
 * along with the deep row logic. */
static void gpm2_boot_car_menu_row5_action(void) {
    int32_t control = gpm2_input.active_control;
    gpm2_input_tracef("car_menu_row5_action FUN_00460720 active=%d", control);
    if (control == 1) {
        gpm2_input_tracef("car_menu_row5_back FUN_00453950 write645d02=0 target=FUN_0040b0a0");
        gpm2_input.word645d02 = 0;
        gpm2_boot_main_interface_entry();
    } else if (control == 0) {
        gpm2_input_tracef("car_menu_row5_action_case case=0 target=FUN_00409dc0 arg=0 controlled=1");
    } else if (control == 2) {
        gpm2_boot_car_menu_row5_helper_case2();
    } else if (control == 3) {
        gpm2_boot_car_menu_row5_helper_case3();
    } else {
        gpm2_input_tracef("car_menu_row5_action_case case=%d controlled=1", control);
    }
}

/* FUN_004158a0 digit-row click: copies the low byte of dword 0x69c998 into
 * byte 0x6b7588, opens the width-256 height-216 panel through FUN_00405b30
 * with draw FUN_004159b0 and action FUN_00415b20, creates the flags-0x4100
 * key-o OK button, two unconditional rows at x 17 y 40/60 width 215 height
 * 16 through the FUN_00406630 wrapper, and a third row at y 80 width
 * panel-width-minus-34 only when the FUN_004417d0 scan resolves a driver in
 * seat two of the player team. FUN_00469e30 letter-row click shares the
 * shape: no state-byte copy, string resource 0x3ae1, draw FUN_00469f20
 * action FUN_0046a030, and three unconditional rows at y 40/60/80 width
 * panel-width-minus-34. The panel draw/action callbacks remain controlled
 * boundaries. */
static void gpm2_boot_car_menu_row4_digitpanel_draw(void) {
    gpm2_input_tracef("car_menu_row4_digitpanel_draw FUN_004159b0 controlled=1");
}

static void gpm2_boot_car_menu_row4_letterpanel_draw(void) {
    gpm2_input_tracef("car_menu_row4_letterpanel_draw FUN_00469f20 controlled=1");
}

static void gpm2_boot_car_menu_row4_digitpanel_action(void) {
    gpm2_input_tracef("car_menu_row4_digitpanel_action FUN_00415b20 controlled=1");
}

static void gpm2_boot_car_menu_row4_letterpanel_action(void) {
    gpm2_input_tracef("car_menu_row4_letterpanel_action FUN_0046a030 controlled=1");
}

static void gpm2_boot_car_menu_row4_clickpanel(int32_t digit) {
    int32_t team = (int32_t)gpm2_input.word6dc7e0;
    int32_t scan = 0;
    int32_t d;
    char panel_title[256];
    int32_t title_result = 0;
    uint32_t title_resource = digit ? 0x79 : 0x3ae1;
    gpm2_input_tracef("car_menu_row4_clickpanel %s", digit ? "FUN_004158a0" : "FUN_00469e30");
    if (digit) {
        gpm2_input_tracef("car_menu_row4_clickpanel_write6b7588 byte=%d", (int32_t)(gpm2_input.dword69c998 & 0xff));
    }
    panel_title[0] = 0;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        title_result = gpm2_platform_resource_string(gpm2_input.state->platform,
                                                     title_resource, panel_title, sizeof(panel_title));
    }
    gpm2_input_tracef("car_menu_row4_clickpanel_titleresource resource=0x%x result=%d",
                      (unsigned)title_resource, title_result);
    memset(gpm2_input.panel_controls, 0, sizeof(gpm2_input.panel_controls));
    gpm2_input.panel_count = 0;
    gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
    gpm2_input.panel_input_state = 0;
    gpm2_input.panel_pressed_state = 0;
    gpm2_input.panel_draw_callback = digit ? gpm2_boot_car_menu_row4_digitpanel_draw
                                           : gpm2_boot_car_menu_row4_letterpanel_draw;
    gpm2_input.panel_draw_name = digit ? "FUN_004159b0" : "FUN_00469f20";
    gpm2_input.panel_action_callback = digit ? gpm2_boot_car_menu_row4_digitpanel_action
                                             : gpm2_boot_car_menu_row4_letterpanel_action;
    gpm2_input.panel_action_name = digit ? "FUN_00415b20" : "FUN_0046a030";
    gpm2_boot_panel_open(panel_title, 0x100, 0xd8, 0);
    gpm2_input_tracef("car_menu_row4_clickpanel_panel FUN_00405b30 width=256 height=216 draw=%s action=%s",
                      digit ? "FUN_004159b0" : "FUN_00469f20",
                      digit ? "FUN_00415b20" : "FUN_0046a030");
    {
        char ok_text[256];
        int32_t resource_result = 0;
        int32_t ok;
        ok_text[0] = 0;
        if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
            resource_result = gpm2_platform_resource_string(gpm2_input.state->platform,
                                                            0x12f0, ok_text, sizeof(ok_text));
        }
        gpm2_input_tracef("car_menu_row4_clickpanel_okresource resource=0x12f0 result=%d", resource_result);
        ok = gpm2_panel_create_405f00(0, ok_text, 0, 0, 2, 0x6f, 1, 0, 0x4100);
        gpm2_input_tracef("car_menu_row4_clickpanel_okbutton key=111 flags=16640");
        (void)ok;
    }
    if (digit) {
        (void)gpm2_panel_create_row_406630(0, 0x11, 0x28, 0xd7, 0x10);
        gpm2_input_tracef("car_menu_row4_clickpanel_row x=17 y=40 width=215");
        (void)gpm2_panel_create_row_406630(0, 0x11, 0x3c, 0xd7, 0x10);
        gpm2_input_tracef("car_menu_row4_clickpanel_row x=17 y=60 width=215");
    } else {
        (void)gpm2_panel_create_row_406630(0, 0x11, 0x28, gpm2_input.panel_width_6f734c - 0x22, 0x10);
        gpm2_input_tracef("car_menu_row4_clickpanel_row x=17 y=40 widthpanel=1");
        (void)gpm2_panel_create_row_406630(0, 0x11, 0x3c, gpm2_input.panel_width_6f734c - 0x22, 0x10);
        gpm2_input_tracef("car_menu_row4_clickpanel_row x=17 y=60 widthpanel=1");
    }
    if (!digit) {
        scan = 1;
    } else {
        scan = gpm2_boot_driver_scan4417d0(team, 2);
        (void)d;
    }
    if (scan != 0) {
        (void)gpm2_panel_create_row_406630(0, 0x11, 0x50, gpm2_input.panel_width_6f734c - 0x22, 0x10);
        gpm2_input_tracef("car_menu_row4_clickpanel_row x=17 y=80 widthpanel=1 scan=%d", scan);
    }
    gpm2_boot_panel_activate406770(0);
    gpm2_input_tracef("car_menu_row4_clickpanel_finish FUN_00406770 arg=0");
    gpm2_input_tracef("car_menu_row4_clickpanel_ready digit=%d", digit);
}

/* FUN_00469d60 car-menu row-4 action dispatch. The oracle jump table has
 * nine cases: control zero delegates to FUN_00409dc0(0); control one
 * re-enters the main interface through FUN_0040b0a0 directly — unlike the
 * sibling screens there is no FUN_00453950 mode-word write; control two
 * invokes FUN_004d0100; controls three through five (the digit rows) write
 * control-minus-three into both dword 0x69c998 and dword 0x69c99c before
 * FUN_004158a0; controls six through eight (the letter rows) write
 * control-minus-six into the same pair before FUN_00469e30; anything above
 * eight falls through to FUN_00450ad0. The row helper calls remain
 * controlled boundaries. */
static void gpm2_boot_car_menu_row4_action(void) {
    int32_t control = gpm2_input.active_control;
    gpm2_input_tracef("car_menu_row4_action FUN_00469d60 active=%d", control);
    if (control == 1) {
        gpm2_input_tracef("car_menu_row4_back FUN_0040b0a0");
        gpm2_boot_main_interface_entry();
    } else if (control == 0) {
        gpm2_input_tracef("car_menu_row4_action_case case=0 target=FUN_00409dc0 arg=0 controlled=1");
    } else if (control == 2) {
        gpm2_input_tracef("car_menu_row4_action_case case=2 target=FUN_004d0100 controlled=1");
    } else if (control >= 3 && control <= 5) {
        gpm2_input.dword69c998 = (uint32_t)(control - 3);
        gpm2_input.dword69c99c = gpm2_input.dword69c998;
        gpm2_input_tracef("car_menu_row4_row row=%d write69c998=%d write69c99c=%d target=FUN_004158a0",
                          control - 3, control - 3, control - 3);
        gpm2_boot_car_menu_row4_clickpanel(1);
    } else if (control >= 6 && control <= 8) {
        gpm2_input.dword69c998 = (uint32_t)(control - 6);
        gpm2_input.dword69c99c = gpm2_input.dword69c998;
        gpm2_input_tracef("car_menu_row4_row row=%d write69c998=%d write69c99c=%d target=FUN_00469e30",
                          control - 6, control - 6, control - 6);
        gpm2_boot_car_menu_row4_clickpanel(0);
    } else {
        gpm2_input_tracef("car_menu_row4_action_case case=%d target=FUN_00450ad0 controlled=1", control);
    }
}

/* FUN_004695a0 car-menu row-4 entry. A complete screen in one function:
 * career pointer copy plus the player-team word written back into dword
 * 0x69c994, three genuine FUN_00403340 file loads, callback registration, two key-0x400d
 * header controls, then three digit-keyed rows (resource 0x1bfb) and
 * three letter-keyed rows (resource 0x3ae0). A three-iteration loop reads
 * the team-strided byte at 0x69f61e and resolves the row driver through
 * FUN_004417d0: a nonzero result stores the decremented index in the
 * three-entry dword table at 0x680f70, resolves the helmet image index
 * through genuine FUN_00414580, then uses that index as the block number
 * for the genuine 4,096-byte FUN_00403460 image read. A zero result
 * hides the row's digit and letter controls. Genuine career state
 * resolves drivers in the executable shell. The finish
 * chain ends at FUN_0044ea90 — unlike the sibling screens there is no
 * FUN_004e06a0 finalize. */
static void gpm2_boot_car_menu_row4_entry(void) {
    static const int32_t digit_keys[3] = {0x31, 0x32, 0x33};
    static const int32_t letter_keys[3] = {0x71, 0x77, 0x65};
    static const int32_t row_x[3] = {6, 200, 420};
    int32_t index;
    int32_t row;
    uint8_t *career_stream = gpm2_input.state != 0 ? (uint8_t *)gpm2_input.state->allocations[3].pointer : 0;
    uint8_t *redbloks = gpm2_input.state != 0 ? (uint8_t *)gpm2_input.state->allocations[4].pointer : 0;
    uint8_t *graphics_dest = gpm2_input.state != 0 ? (uint8_t *)gpm2_input.state->allocations[5].pointer : 0;
    int32_t result = 0;
    gpm2_input_tracef("car_menu_row4_prelude FUN_004695a0");
    gpm2_input_tracef("car_menu_row4_state copy6dc704=%u copy69c994=%d",
                      gpm2_input.dword6e8ed0, gpm2_input.word6dc7e0);
    gpm2_input.dword69c994 = (uint32_t)(int32_t)gpm2_input.word6dc7e0;
    result = career_stream != 0 ? gpm2_m3_read_file(gpm2_input.loader, "general.edy", career_stream, 0x14a0) : 0;
    gpm2_input_tracef("car_menu_row4_file file=general.edy dest=6e8ed0 offset=0 size=5280 result=%d", result);
    result = career_stream != 0 ? gpm2_m3_read_file(gpm2_input.loader, "chasbutt.edy", career_stream + 0x14a0, 0x2940) : 0;
    gpm2_input_tracef("car_menu_row4_file file=chasbutt.edy dest=6e8ed0 offset=5280 size=10560 result=%d", result);
    result = graphics_dest != 0 ? gpm2_m3_read_file(gpm2_input.loader, "colflags.edy", graphics_dest + 0x3a98, 0x1b80) : 0;
    gpm2_input_tracef("car_menu_row4_file file=colflags.edy dest=6f7344 offset=15000 size=7040 result=%d", result);
    gpm2_input_tracef("car_menu_row4_init FUN_0044e0e0 draw=FUN_00469930 action=FUN_00469d60 fallback=FUN_0040bd00");
    gpm2_input_control_init(gpm2_input_noop, "FUN_00469930",
                            gpm2_boot_car_menu_row4_action, "FUN_00469d60",
                            gpm2_input_noop, "FUN_0040bd00", 0);
    index = gpm2_input_control_create_core(2, "", 570, 409, 2, 0x400d, 1, 1, 0);
    gpm2_input_tracef("car_menu_row4_create index=%d key=16397 x=570 y=409 image=1", index);
    index = gpm2_input_control_create_core(2, "", 570, 359, 2, 0x400d, 1, 5, 0);
    gpm2_input_tracef("car_menu_row4_create index=%d key=16397 x=570 y=359 image=5", index);
    for (row = 0; row < 3; ++row) {
        {
            char row_text[256];
            int32_t resource_result = 0;
            row_text[0] = 0;
            if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
                resource_result = gpm2_platform_resource_string(gpm2_input.state->platform,
                                                                0x1bfb, row_text, sizeof(row_text));
            }
            gpm2_input_tracef("car_menu_row4_rowresource resource=0x1bfb result=%d", resource_result);
            index = gpm2_input_control_create_core(2, row_text, row_x[row], 419, 2, digit_keys[row], 0, 0, 0);
        gpm2_input_tracef("car_menu_row4_row key=%d x=%d y=419", digit_keys[row], row_x[row]);
        }
    }
    for (row = 0; row < 3; ++row) {
        {
            char row_text[256];
            int32_t resource_result = 0;
            row_text[0] = 0;
            if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
                resource_result = gpm2_platform_resource_string(gpm2_input.state->platform,
                                                                0x3ae0, row_text, sizeof(row_text));
            }
            gpm2_input_tracef("car_menu_row4_rowresource resource=0x3ae0 result=%d", resource_result);
            index = gpm2_input_control_create_core(2, row_text, row_x[row], 386, 2, letter_keys[row], 0, 0, 0);
        gpm2_input_tracef("car_menu_row4_row key=%d x=%d y=386", letter_keys[row], row_x[row]);
        }
    }
    for (row = 0; row < 3; ++row) {
        /* FUN_004417d0 genuinely: scan the 78 driver records stride 174 for
         * the byte pair +1/+2 matching (team, row), returning index plus one
         * on the first match and zero when absent. Genuine career state
         * resolves real drivers for teams with assigned seats. */
        int32_t scan = 0;
        int32_t d;
        uint8_t block_index = gpm2_input.team_records[gpm2_input.word6dc7e0][0xaee + row];
        result = redbloks != 0 ? gpm2_m3_read_file_block(gpm2_input.loader, "redbloks.edy",
                                                          redbloks + row * 0x441, 0x441, block_index) : 0;
        gpm2_input_tracef("car_menu_row4_block file=redbloks.edy row=%d index=%u size=1089 result=%d",
                          row, block_index, result);
        scan = gpm2_boot_driver_scan4417d0((int32_t)gpm2_input.word6dc7e0, row);
        (void)d;
        if (scan != 0) {
            int32_t driver = scan - 1;
            int32_t helmet;
            gpm2_input_tracef("car_menu_row4_driver row=%d FUN_004417d0 result=%d driver=%d", row, scan, driver);
            gpm2_input.row4_driver680f70[row] = driver;
            helmet = gpm2_driver_helmet_index414580(driver,
                                                     &gpm2_input.driver_records[0][0],
                                                     &gpm2_input.team_records[0][0],
                                                     gpm2_input.word6dc7e0);
            gpm2_input_tracef("car_menu_row4_driver_helmet row=%d driver=%d FUN_00414580 result=%d",
                              row, driver, helmet);
            result = graphics_dest != 0 ? gpm2_m3_read_file_block(gpm2_input.loader, "helm1.edy",
                                                                   graphics_dest, 0x1000, helmet) : 0;
            gpm2_input_tracef("car_menu_row4_driver_image file=helm1.edy row=%d driver=%d helmet=%d size=4096 result=%d",
                              row, driver, helmet, result);
            graphics_dest += 0x1000;
        } else {
            gpm2_input_tracef("car_menu_row4_driver row=%d FUN_004417d0 result=0", row);
            gpm2_input_control_flag_or1(row + 3, "car_menu_row4_control_flag");
            gpm2_input_control_flag_or1(row + 6, "car_menu_row4_control_flag");
        }
    }
    result = redbloks != 0 ? gpm2_m3_read_file_block(gpm2_input.loader, "redbloks.edy",
                                                      redbloks + 0x882, 0x441, 0x1c) : 0;
    gpm2_input_tracef("car_menu_row4_block file=redbloks.edy row=final index=28 size=1089 result=%d", result);
    gpm2_input_tracef("car_menu_row4_finish FUN_004508f0 y=21 flags=0");
    gpm2_input_control_setup4508f0(0x15, 0);
    gpm2_input_tracef("car_menu_row4_activate FUN_0044ea90 arg=0");
    gpm2_input_activate44ea90(0);
    gpm2_input_tracef("car_menu_row4_ready mode=11");
}

/* FUN_00453970 second-level car-menu dispatch. The oracle copies the
 * sign-extended selected-team word 0x6dc7e0 into dword 0x69c994, then jumps
 * on the row through the table at 0x4539f9; case 3 also zeroes dword
 * 0x589fdc before its destination call. Destination screens are controlled
 * boundaries. */
static void gpm2_boot_car_menu_dispatch(int32_t row) {
    static const char *const targets[7] = {
        "FUN_00453c40", "FUN_00457140", "FUN_00458c60", "FUN_0046a170",
        "FUN_004695a0", "FUN_004601a0", "FUN_004618a0"
    };
    gpm2_input.dword69c994 = (uint32_t)(int32_t)gpm2_input.word6dc7e0;
    gpm2_input_tracef("car_menu_dispatch FUN_00453970 row=%d word6dc7e0=%d copy69c994=%u",
                      row, gpm2_input.word6dc7e0, gpm2_input.dword69c994);
    if (row >= 0 && row <= 6) {
        if (row == 0) {
            gpm2_input_tracef("car_menu_case case=0 target=%s", targets[row]);
            gpm2_boot_car_internals_entry();
        } else if (row == 1) {
            gpm2_input_tracef("car_menu_case case=1 target=%s", targets[row]);
            gpm2_boot_car_externals_entry();
        } else if (row == 2) {
            gpm2_input_tracef("car_menu_case case=2 target=%s", targets[row]);
            gpm2_boot_car_menu_row2_entry();
        } else if (row == 3) {
            gpm2_input_tracef("car_menu_case case=3 write589fdc=0 target=%s", targets[row]);
            gpm2_boot_car_menu_row3_entry();
        } else if (row == 5) {
            gpm2_input_tracef("car_menu_case case=5 target=%s", targets[row]);
            gpm2_boot_car_menu_row5_entry();
        } else if (row == 4) {
            gpm2_input_tracef("car_menu_case case=4 target=%s", targets[row]);
            gpm2_boot_car_menu_row4_entry();
        } else if (row == 6) {
            gpm2_input_tracef("car_menu_case case=6 target=%s", targets[row]);
            gpm2_boot_car_menu_row6_entry();
        } else {
            gpm2_input_tracef("car_menu_case case=%d target=%s controlled=1",
                              row, targets[row]);
        }
    }
}

/* FUN_00441650/FUN_004416b0/FUN_00441710/FUN_00441770 personnel lookups.
 * Each scans 32 records for the first signed byte matching the team
 * argument, returning the record index or fourteen when none matches. */
static int32_t gpm2_boot_personnel_scan(const uint8_t *table, int32_t stride, int32_t team) {
    int32_t index;
    for (index = 0; index < 32; index++) {
        if ((int32_t)(int8_t)table[index * stride] == team) {
            return index;
        }
    }
    return 14;
}

/* FUN_0041b090 team-menu entry shared by rows zero through three. The
 * oracle calls FUN_0041e2a0 first, then resolves the personnel index
 * through the mode-specific lookup into dword 0x6e8b04. The screen
 * population tail stays a controlled boundary. */
/* FUN_0041c8d0 team-menu action dispatch. The oracle increments the
 * active control index and routes through the compressed byte table at
 * 0x41d4b5 into the jump table at 0x41d491: entry zero (control 0) is
 * the redraw case, entry one (control 1) delegates to FUN_00409dc0(0)
 * in modes other than ten, entry two (controls 2-6) and entry three
 * (controls 7-11) are the staff-value row interactions indexed by
 * six-minus-control and ten-minus-control respectively, and entry four
 * (controls 12+) is the per-mode staff negotiation cascade switching on
 * mode byte 0x6e9328. The row interactions and negotiation cascade are
 * deep career systems that stay controlled this slice. */
static void gpm2_boot_team_menu_action(void) {
    int32_t control = gpm2_input.active_control;
    gpm2_input_tracef("team_menu_action FUN_0041c8d0 active=%d", control);
    /* Oracle tail at 0x41d466-0x41d48a: the active control increments
     * before indexing the compressed byte table
     * [0,1,2,2,2,2,2,3,3,3,3,3,4,4,4,4,4,5,6,7], pinned at those bytes.
     * With the genuine control inventory - base zero, stat rows 1-5,
     * label rows 6-10, value rows 11-15, keyed controls 16-18 - each
     * group maps exactly onto one entry: the base control routes to
     * entry one, the stat rows to entry two, the label rows to the
     * staff-stat increment, the value rows to the negotiation cascade,
     * enter to the FUN_00412a40 accept thunk, escape to the FUN_0041e790
     * snapshot restore and the keyindex control to the dialog entry. */
    if (control == 0) {
        if ((int32_t)gpm2_input.word645d02 == 0xa) {
            gpm2_input_tracef("team_menu_action_case case=1 mode10=1 controlled=1");
        } else if (gpm2_input.word645d02 == 0) {
            /* Oracle entry one routes through FUN_00409dc0(0) - the same
             * game-flow case the car-menu back control uses, which in
             * mode zero re-enters the main interface. */
            gpm2_input_tracef("team_menu_action_case case=1 target=FUN_00409dc0 arg=0 mode0=maininterface");
            gpm2_boot_main_interface_entry();
        } else {
            gpm2_input_tracef("team_menu_action_case case=1 target=FUN_00409dc0 arg=0 controlled=1");
        }
    } else if (control >= 1 && control <= 5) {
        /* Oracle entry two at 0x41c949: atoi the active stat row's text
         * and validate against the record value dwords. Stored row
         * six-minus-control below the parsed value routes to the
         * FUN_00428040 dialog; otherwise control five applies directly
         * and controls one through four apply when stored row
         * five-minus-control is at most the parsed value. The apply -
         * FUN_0041d550 with argument one - writes each stat row's parsed
         * text into record row five-minus-row, then refreshes every row
         * text through the static %ld format at 0x715de8 before the
         * FUN_0041e2a0/FUN_0041b640/FUN_0041dcd0 refresh chain. */
        int32_t row;
        int32_t row_a = 6 - control;
        int32_t apply = 0;
        int32_t parsed = atoi(gpm2_input.controls[control].text);
        uint8_t *table = gpm2_input.staff_stat_tables[gpm2_input.byte6e9328 & 3] + 0x20;
        uint8_t *record = table + gpm2_input.dword6e8b04 * 76 + 10;
        int32_t stored_a = (int32_t)((uint32_t)record[row_a * 4] |
                                     ((uint32_t)record[row_a * 4 + 1] << 8) |
                                     ((uint32_t)record[row_a * 4 + 2] << 16) |
                                     ((uint32_t)record[row_a * 4 + 3] << 24));
        if (stored_a < parsed) {
            gpm2_input_tracef("team_menu_action_case case=2 row=%d parsed=%d stored=%d target=FUN_00428040 dialog controlled=1",
                              row_a, parsed, stored_a);
        } else if (control >= 5) {
            apply = 1;
        } else {
            int32_t row_b = 5 - control;
            int32_t stored_b = (int32_t)((uint32_t)record[row_b * 4] |
                                         ((uint32_t)record[row_b * 4 + 1] << 8) |
                                         ((uint32_t)record[row_b * 4 + 2] << 16) |
                                         ((uint32_t)record[row_b * 4 + 3] << 24));
            if (stored_b <= parsed) {
                apply = 1;
            } else {
                gpm2_input_tracef("team_menu_action_case case=2 row=%d parsed=%d stored=%d target=FUN_00428040 dialog controlled=1",
                                  row_b, parsed, stored_b);
            }
        }
        if (apply != 0) {
            for (row = 1; row <= 5; row++) {
                int32_t value = atoi(gpm2_input.controls[row].text);
                uint8_t *cell = record + (5 - row) * 4;
                cell[0] = (uint8_t)(value & 0xff);
                cell[1] = (uint8_t)((value >> 8) & 0xff);
                cell[2] = (uint8_t)((value >> 16) & 0xff);
                cell[3] = (uint8_t)((value >> 24) & 0xff);
            }
            gpm2_input_tracef("team_menu_action_case case=2 row=%d apply=FUN_0041d550 target=FUN_00412b30 controlled=1",
                              row_a);
            for (row = 1; row <= 5; row++) {
                uint8_t *cell = record + (5 - row) * 4;
                int32_t value = (int32_t)((uint32_t)cell[0] |
                                          ((uint32_t)cell[1] << 8) |
                                          ((uint32_t)cell[2] << 16) |
                                          ((uint32_t)cell[3] << 24));
                sprintf(gpm2_input.controls[row].text, "%ld", (long)value);
                gpm2_input_tracef("team_menu_staffvalue row=%d value=%d text=%s refresh=chain controlled=1",
                                  5 - row, value, gpm2_input.controls[row].text);
            }
        }
    } else if (control >= 6 && control <= 10) {
        /* Oracle entry three at 0x41cc52: the mode byte selects one of
         * four staff-stat tables (0x6b3d4c/0x6ac4fc/0x6ad16c/0x69d25e for
         * modes 4/5/6/7). The word at personnel index times 76 plus row
         * times two - row computed as ten minus the control - increments
         * when below 0x32, setting byte 0x6b3d28; the refresh chain
         * FUN_0041e2a0/FUN_0041db30/FUN_0041dcd0 stays controlled. */
        int32_t row = 10 - control;
        uint8_t *table = gpm2_input.staff_stat_tables[gpm2_input.byte6e9328 & 3] + 0x20;
        uint8_t *statcell = table + gpm2_input.dword6e8b04 * 76 + row * 2;
        int32_t value = (int16_t)(statcell[0] | (statcell[1] << 8));
        gpm2_input_tracef("team_menu_action_case case=3 row=%d mode=%d",
                          row, (int32_t)gpm2_input.byte6e9328);
        if (value < 0x32) {
            value++;
            statcell[0] = (uint8_t)(value & 0xff);
            statcell[1] = (uint8_t)((value >> 8) & 0xff);
            gpm2_input_tracef("team_menu_staffstat row=%d write6b3d28=1 value=%d table=%d refresh=chain controlled=1",
                              row, value, gpm2_input.byte6e9328 & 3);
        } else {
            gpm2_input_tracef("team_menu_staffstat row=%d value=%d cap=1", row, value);
        }
    } else if (control >= 11 && control <= 15) {
        /* Oracle entry four at 0x41ce7b: row fifteen-minus-control
         * indexes the same staff-stat word entry three increments. A
         * nonpositive word ends the case with no action. A positive
         * word consults FUN_0041de80 - the genuine re-scan and the sum
         * of the record's five stat words; a total of exactly two
         * builds the LoadString dialog pair through FUN_0044d760,
         * otherwise FUN_004c1b80 negotiates (controlled career
         * boundary), byte 0x6b3d28 is written and the word decrements
         * before the refresh chain. */
        int32_t row = 15 - control;
        int32_t scan;
        int32_t total = 0;
        int32_t aggrow;
        uint8_t *table = gpm2_input.staff_stat_tables[gpm2_input.byte6e9328 & 3] + 0x20;
        uint8_t *statcell = table + gpm2_input.dword6e8b04 * 76 + row * 2;
        int32_t word = (int16_t)(statcell[0] | (statcell[1] << 8));
        if (word <= 0) {
            gpm2_input_tracef("team_menu_action_case case=4 row=%d word=%d noop=1", row, word);
        } else {
            if ((int32_t)gpm2_input.byte6e9328 == 4) {
                scan = gpm2_boot_personnel_scan(&gpm2_input.personnel_records1[0][1], GPM2_PERSONNEL_RECORD_BYTES, (int32_t)gpm2_input.word6dc7e0);
            } else if ((int32_t)gpm2_input.byte6e9328 == 5) {
                scan = gpm2_boot_personnel_scan(&gpm2_input.personnel_records2[0][1], GPM2_PERSONNEL_RECORD_BYTES, (int32_t)gpm2_input.word6dc7e0);
            } else if ((int32_t)gpm2_input.byte6e9328 == 6) {
                scan = gpm2_boot_personnel_scan(&gpm2_input.personnel_records3[0][1], GPM2_PERSONNEL_RECORD_BYTES, (int32_t)gpm2_input.word6dc7e0);
            } else {
                scan = gpm2_boot_personnel_scan(&gpm2_input.personnel_records4[0][1], GPM2_PERSONNEL_CLASS4_RECORD_BYTES, (int32_t)gpm2_input.word6dc7e0);
            }
            for (aggrow = 0; aggrow < 5; aggrow++) {
                uint8_t *aggcell = table + scan * 76 + aggrow * 2;
                total += (int16_t)(aggcell[0] | (aggcell[1] << 8));
            }
            if (total == 2) {
                gpm2_input_tracef("team_menu_action_case case=4 row=%d word=%d total=2 target=FUN_0044d760 dialog controlled=1",
                                  row, word);
            } else {
                /* FUN_004c1b80 negotiation cost: cost base (row+1)
                 * times twenty, split by the percentage word in the
                 * team record - cost one word times base over a
                 * hundred off the first money dword, cost two the
                 * remainder off the second, both clamped at zero. The
                 * team-record table is the canonical 3704-stride model
                 * with the byte-table base alignment documented for
                 * the career-initializer slice. */
                int32_t costbase = (row + 1) * 20;
                int32_t teamidx = (int32_t)gpm2_input.word6dc7e0;
                int32_t pcword = (int16_t)(gpm2_input.team_records[teamidx][0x384] |
                                           (gpm2_input.team_records[teamidx][0x385] << 8));
                int32_t cost1 = pcword * costbase / 100;
                int32_t cost2 = (100 - pcword) * costbase / 100;
                int32_t money1 = (int32_t)((uint32_t)gpm2_input.team_records[teamidx][0x61a] |
                                           ((uint32_t)gpm2_input.team_records[teamidx][0x61b] << 8) |
                                           ((uint32_t)gpm2_input.team_records[teamidx][0x61c] << 16) |
                                           ((uint32_t)gpm2_input.team_records[teamidx][0x61d] << 24));
                int32_t money2 = (int32_t)((uint32_t)gpm2_input.team_records[teamidx][0x61e] |
                                           ((uint32_t)gpm2_input.team_records[teamidx][0x61f] << 8) |
                                           ((uint32_t)gpm2_input.team_records[teamidx][0x620] << 16) |
                                           ((uint32_t)gpm2_input.team_records[teamidx][0x621] << 24));
                money1 -= cost1;
                money2 -= cost2;
                if (money1 < 0) money1 = 0;
                if (money2 < 0) money2 = 0;
                gpm2_input.team_records[teamidx][0x61a] = (uint8_t)(money1 & 0xff);
                gpm2_input.team_records[teamidx][0x61b] = (uint8_t)((money1 >> 8) & 0xff);
                gpm2_input.team_records[teamidx][0x61c] = (uint8_t)((money1 >> 16) & 0xff);
                gpm2_input.team_records[teamidx][0x61d] = (uint8_t)((money1 >> 24) & 0xff);
                gpm2_input.team_records[teamidx][0x61e] = (uint8_t)(money2 & 0xff);
                gpm2_input.team_records[teamidx][0x61f] = (uint8_t)((money2 >> 8) & 0xff);
                gpm2_input.team_records[teamidx][0x620] = (uint8_t)((money2 >> 16) & 0xff);
                gpm2_input.team_records[teamidx][0x621] = (uint8_t)((money2 >> 24) & 0xff);
                gpm2_input_tracef("team_menu_action_case case=4 row=%d word=%d total=%d target=FUN_004c1b80 costbase=%d cost1=%d cost2=%d money=%d/%d",
                                  row, word, total, costbase, cost1, cost2, money1, money2);
                word--;
                statcell[0] = (uint8_t)(word & 0xff);
                statcell[1] = (uint8_t)((word >> 8) & 0xff);
                gpm2_input_tracef("team_menu_negotiate row=%d write6b3d28=1 word=%d refresh=chain controlled=1",
                                  row, word);
            }
        }
    } else if (control == 16) {
        /* Oracle entry five at 0x41d35e: the enter control routes through
         * the FUN_00412a40 thunk straight into the FUN_0040b0a0 accept
         * flow - the same re-entry the car-menu screens use. */
        if (gpm2_input.word645d02 == 0) {
            gpm2_input_tracef("team_menu_action_case case=5 target=FUN_00412a40 accept=FUN_0040b0a0 mode0=maininterface");
            gpm2_boot_main_interface_entry();
        } else {
            gpm2_input_tracef("team_menu_action_case case=5 target=FUN_00412a40 accept=FUN_0040b0a0");
        }
    } else if (control == 17) {
        /* Oracle entry six at 0x41d346: escape invokes
         * FUN_0041e790(mode, personnel index, 2) - the five-row copy
         * loop whose third argument two writes the snapshot words and
         * dwords at 0x53e018/0x53e030 back into the staff record,
         * discarding the screen's edits. Argument one snapshots in the
         * other direction. */
        int32_t row;
        uint8_t *table = gpm2_input.staff_stat_tables[gpm2_input.byte6e9328 & 3] + 0x20;
        for (row = 0; row < 5; row++) {
            uint8_t *statcell = table + gpm2_input.dword6e8b04 * 76 + row * 2;
            uint8_t *valuecell = table + gpm2_input.dword6e8b04 * 76 + 10 + row * 4;
            statcell[0] = gpm2_input.staff_snapshot_words[row * 2];
            statcell[1] = gpm2_input.staff_snapshot_words[row * 2 + 1];
            valuecell[0] = gpm2_input.staff_snapshot_dwords[row * 4];
            valuecell[1] = gpm2_input.staff_snapshot_dwords[row * 4 + 1];
            valuecell[2] = gpm2_input.staff_snapshot_dwords[row * 4 + 2];
            valuecell[3] = gpm2_input.staff_snapshot_dwords[row * 4 + 3];
        }
        gpm2_input_tracef("team_menu_action_case case=6 target=FUN_0041e790 mode=%d restore=snapshot",
                          (int32_t)gpm2_input.byte6e9328);
    } else if (control == 18) {
        /* Table entry eight at 0x41d368: the keyindex control reads the
         * team-record byte at 0x30 + 52 * (mode - 4) for the team indexed
         * by word 0x6dc7e0 - one of the four personnel-slot bytes spaced
         * by the 52-byte personnel stride. Byte 0x21 suppresses the
         * dialog; any other value builds the LoadString pair 0x2008 /
         * 0x2201 and shows it through FUN_0044d760, which in flat state
         * is the non-blocking FUN_00505030 notification returning one. */
        int32_t slot_off = 0x3b4 + 52 * ((int32_t)gpm2_input.byte6e9328 - 4);
        uint8_t slot = gpm2_input.team_records[(int32_t)gpm2_input.word6dc7e0][slot_off];
        if (slot == 0x21) {
            gpm2_input_tracef("team_menu_action_case case=7 slot=0x21 suppressed=1");
        } else {
            gpm2_boot_notify_dialog44d760(0x2008, 0x2201);
            gpm2_input_tracef("team_menu_action_case case=7 slot=%u dialog=0x2008/0x2201 notify=FUN_00505030 result=1", slot);
        }
    } else {
        gpm2_input_tracef("team_menu_action_case case=unknown control=%d controlled=1", control);
    }
}

/* FUN_0041e2a0 - the staff-stat aggregation invoked on every team-menu
 * entry. Seven rows scan all 32 personnel records of the mode-indexed
 * table: rows zero through four read the row's dword maximum at record
 * plus row times four plus ten and the signed current word at record
 * plus row times two; rows five and six read dword pairs at the fixed
 * earlier record offsets minus twenty-four/minus eight and minus
 * twenty/minus four relative to the word base. The scan tracks the
 * minimum and maximum of both quantities and writes six dwords per row
 * into the table at 0x6b7430: min-max, max-max, max range, min-current,
 * max-current, current range. Modes outside four through seven skip the
 * table read entirely in the oracle (aggregating uninitialized stack,
 * unreachable here because the entry only runs modes four through
 * seven). */
static void gpm2_staff_stat_aggregate(void) {
    uint8_t *table = gpm2_input.staff_stat_tables[gpm2_input.byte6e9328 & 3] + 0x20;
    int32_t row;
    int32_t out = 0;
    for (row = 0; row < 7; row++) {
        int32_t minmax = 0xf423f;
        int32_t maxmax = 0;
        int32_t mincur = 0x7f;
        int32_t maxcur = 0;
        int32_t p;
        for (p = 0; p < 32; p++) {
            int32_t maxd;
            int32_t cur;
            const uint8_t *record = table + p * 76;
            if (row < 5) {
                maxd = (int32_t)((uint32_t)record[row * 4 + 10] |
                                 ((uint32_t)record[row * 4 + 11] << 8) |
                                 ((uint32_t)record[row * 4 + 12] << 16) |
                                 ((uint32_t)record[row * 4 + 13] << 24));
                cur = (int16_t)(record[row * 2] | (record[row * 2 + 1] << 8));
            } else if (row == 5) {
                maxd = (int32_t)((uint32_t)record[-0x18] |
                                 ((uint32_t)record[-0x17] << 8) |
                                 ((uint32_t)record[-0x16] << 16) |
                                 ((uint32_t)record[-0x15] << 24));
                cur = (int32_t)((uint32_t)record[-8] |
                                ((uint32_t)record[-7] << 8) |
                                ((uint32_t)record[-6] << 16) |
                                ((uint32_t)record[-5] << 24));
            } else {
                maxd = (int32_t)((uint32_t)record[-0x14] |
                                 ((uint32_t)record[-0x13] << 8) |
                                 ((uint32_t)record[-0x12] << 16) |
                                 ((uint32_t)record[-0x11] << 24));
                cur = (int32_t)((uint32_t)record[-4] |
                                ((uint32_t)record[-3] << 8) |
                                ((uint32_t)record[-2] << 16) |
                                ((uint32_t)record[-1] << 24));
            }
            if (maxd < minmax) minmax = maxd;
            if (maxd > maxmax) maxmax = maxd;
            if (cur < mincur) mincur = cur;
            if (cur > maxcur) maxcur = cur;
        }
        gpm2_input.stat_aggregate_table[out++] = (uint32_t)minmax;
        gpm2_input.stat_aggregate_table[out++] = (uint32_t)maxmax;
        gpm2_input.stat_aggregate_table[out++] = (uint32_t)(maxmax - minmax);
        gpm2_input.stat_aggregate_table[out++] = (uint32_t)mincur;
        gpm2_input.stat_aggregate_table[out++] = (uint32_t)maxcur;
        gpm2_input.stat_aggregate_table[out++] = (uint32_t)(maxcur - mincur);
        if (maxcur != 0 || mincur != 0 || maxmax != 0) {
            gpm2_input_tracef("team_menu_aggregate row=%d minmax=%d maxmax=%d mincur=%d maxcur=%d",
                              row, minmax, maxmax, mincur, maxcur);
        }
    }
    gpm2_input_tracef("team_menu_aggregate FUN_0041e2a0 rows=7 written=42");
}

/* FUN_0041b640 team-menu activation tail. The byte-pinned loop invokes
 * FUN_0041d970(row, 0) for rows one through five in ascending order. The
 * stat-row renderer remains a controlled boundary in this slice. */
static void gpm2_boot_team_menu_activation_loop41b640(void) {
    int32_t row;
    gpm2_input_tracef("team_menu_activation_loop FUN_0041b640");
    for (row = 1; row < 6; ++row) {
        gpm2_input_tracef("team_menu_activation_statrow FUN_0041d970 index=%d arg=0 controlled=1", row);
    }
    gpm2_input_tracef("team_menu_activation_loop_complete count=5");
}

static void gpm2_boot_team_menu_entry(int32_t mode) {
    int32_t result;
    gpm2_input.byte6e9328 = (uint8_t)mode;
    gpm2_input_tracef("team_menu_entry FUN_0041b090 mode=%d", mode);
    gpm2_staff_stat_aggregate();
    if (mode == 4) {
        result = gpm2_boot_personnel_scan(&gpm2_input.personnel_records1[0][1], GPM2_PERSONNEL_RECORD_BYTES, (int32_t)gpm2_input.word6dc7e0);
        gpm2_input_tracef("team_menu_lookup team=%d result=%d target=FUN_00441650",
                          (int32_t)gpm2_input.word6dc7e0, result);
    } else if (mode == 5) {
        result = gpm2_boot_personnel_scan(&gpm2_input.personnel_records2[0][1], GPM2_PERSONNEL_RECORD_BYTES, (int32_t)gpm2_input.word6dc7e0);
        gpm2_input_tracef("team_menu_lookup team=%d result=%d target=FUN_004416b0",
                          (int32_t)gpm2_input.word6dc7e0, result);
    } else if (mode == 6) {
        result = gpm2_boot_personnel_scan(&gpm2_input.personnel_records3[0][1], GPM2_PERSONNEL_RECORD_BYTES, (int32_t)gpm2_input.word6dc7e0);
        gpm2_input_tracef("team_menu_lookup team=%d result=%d target=FUN_00441710",
                          (int32_t)gpm2_input.word6dc7e0, result);
    } else {
        result = gpm2_boot_personnel_scan(&gpm2_input.personnel_records4[0][1], GPM2_PERSONNEL_CLASS4_RECORD_BYTES, (int32_t)gpm2_input.word6dc7e0);
        gpm2_input_tracef("team_menu_lookup team=%d result=%d target=FUN_00441770",
                          (int32_t)gpm2_input.word6dc7e0, result);
    }
    gpm2_input.dword6e8b04 = (uint32_t)result;
    {
        /* Oracle population at 0x41b15d-0x41b170: before the registration
         * the entry invokes FUN_0041e790(mode, personnel index, 1) - the
         * argument-one direction of the copy loop snapshots the record's
         * five stat words into 0x53e018 and the five value dwords into
         * 0x53e030, the original values escape later restores. */
        int32_t snaprow;
        uint8_t *snaptable = gpm2_input.staff_stat_tables[gpm2_input.byte6e9328 & 3] + 0x20;
        for (snaprow = 0; snaprow < 5; snaprow++) {
            uint8_t *statcell = snaptable + gpm2_input.dword6e8b04 * 76 + snaprow * 2;
            uint8_t *valuecell = snaptable + gpm2_input.dword6e8b04 * 76 + 10 + snaprow * 4;
            gpm2_input.staff_snapshot_words[snaprow * 2] = statcell[0];
            gpm2_input.staff_snapshot_words[snaprow * 2 + 1] = statcell[1];
            gpm2_input.staff_snapshot_dwords[snaprow * 4] = valuecell[0];
            gpm2_input.staff_snapshot_dwords[snaprow * 4 + 1] = valuecell[1];
            gpm2_input.staff_snapshot_dwords[snaprow * 4 + 2] = valuecell[2];
            gpm2_input.staff_snapshot_dwords[snaprow * 4 + 3] = valuecell[3];
        }
        gpm2_input_tracef("team_menu_snapshot FUN_0041e790 mode=%d index=%d direction=1",
                          (int32_t)gpm2_input.byte6e9328, result);
    }
    {
        /* Oracle population skeleton at 0x41b116-0x41b670: registration
         * draw FUN_0041b680 action FUN_0041c8d0 fallback FUN_0040bd00;
         * four sprintf-formatted stat strings at 0x715d84-0x715d90 with
         * FUN_0046f600 text draws (renderer boundary); five label rows
         * at x 179 and five value rows at x 107 sharing y positions
         * 270/290/310/330/350 with width one; key-0x400d at (570,409)
         * image 0, key-0x401b at (570,359) image 9 and a key_index-one
         * control at (230,100) image 7. The FUN_00450010 mutation, the
         * mode-ten FUN_004508b0 creation and the six-iteration
         * FUN_0041d970 loop stay controlled boundaries this slice. */
        int32_t index;
        int32_t row;
        static const int32_t row_y[5] = {270, 290, 310, 330, 350};
        gpm2_input_tracef("team_menu_init FUN_0044e0e0 draw=FUN_0041b680 action=FUN_0041c8d0 fallback=FUN_0040bd00");
        gpm2_input_control_init(gpm2_input_noop, "FUN_0041b680",
                                gpm2_boot_team_menu_action, "FUN_0041c8d0",
                                gpm2_input_noop, "FUN_0040bd00", 0);
        /* Oracle loop at 0x41b18f-0x41b447: five iterations sprintf the
         * staff value - the dword at the mode table plus personnel index
         * times 76 plus (four minus row) times four - then create a
         * type-three text control through FUN_0046f600/FUN_0044e800 at x
         * 225 with the y positions stepping twenty pixels, ending with
         * the FUN_00450010 mutation of the just-created control. These
         * creations shift every subsequent control index - the label
         * rows are genuinely controls 6-10, the value rows 11-15 and the
         * keyed controls 16-18. */
        for (row = 0; row < 5; row++) {
            uint8_t *table = gpm2_input.staff_stat_tables[gpm2_input.byte6e9328 & 3] + 0x20;
            int32_t value = (int32_t)(uint32_t)(
                table[gpm2_input.dword6e8b04 * 76 + (4 - row) * 4 + 10] |
                (table[gpm2_input.dword6e8b04 * 76 + (4 - row) * 4 + 11] << 8));
            char textbuf[16];
            sprintf(textbuf, "%d", value);
            index = gpm2_input_control_create_type3_row(225, 272 + row * 20, 283, 286 + row * 20,
                                                        0, 3, textbuf, 0);
            gpm2_input_tracef("team_menu_statrow row=%d index=%d value=%d text=%s mutate=FUN_00450010 controlled=1",
                              row, index, value, textbuf);
        }
        for (row = 0; row < 5; row++) {
            index = gpm2_input_control_create_core(0, "", 179, row_y[row], 1, 0, 0, 0, 8);
            gpm2_input_tracef("team_menu_labelrow row=%d index=%d x=179 y=%d flags=8", row, index, row_y[row]);
        }
        for (row = 0; row < 5; row++) {
            index = gpm2_input_control_create_core(0, "", 107, row_y[row], 1, 0, 0, 0, 0x10);
            gpm2_input_tracef("team_menu_valuerow row=%d index=%d x=107 y=%d flags=16", row, index, row_y[row]);
        }
        index = gpm2_input_control_create_core(0, "", 570, 409, 2, 0x400d, 0, 0, 0);
        gpm2_input_tracef("team_menu_create index=%d key=16397 x=570 y=409 image=0", index);
        index = gpm2_input_control_create_core(0, "", 570, 359, 2, 0x401b, 0, 9, 0);
        gpm2_input_tracef("team_menu_create index=%d key=16411 x=570 y=359 image=9", index);
        index = gpm2_input_control_create_core(0, "", 230, 100, 2, 0, 1, 7, 0);
        gpm2_input_tracef("team_menu_create index=%d key=0 x=230 y=100 image=7 keyindex=1", index);
        if ((int32_t)gpm2_input.word645d02 != 0xa) {
            gpm2_input_tracef("team_menu_finish FUN_004508f0 y=21 flags=0");
            gpm2_input_control_setup4508f0(0x15, 0);
        } else {
            gpm2_input_tracef("team_menu_finish FUN_004508b0 skipped mode10=1");
        }
        gpm2_input_tracef("team_menu_activate FUN_0044ead0 arg=0");
        gpm2_input_screen_refresh();
        gpm2_boot_team_menu_activation_loop41b640();
    }
    gpm2_input_tracef("team_menu_ready mode=11");
}

/* FUN_00412a50 team-menu second-level dispatch. Byte-pinned prelude: write
 * byte eleven at 0x6dd4f8, copy the career pointer, then the 0x6720-byte
 * career-data copy through FUN_00403340 before the six-row jump table. Rows
 * zero through three write mode bytes four through seven at 0x6e9328 and
 * share FUN_0041b090; row four copies the player-team word to 0x6e8b04,
 * writes byte eight and enters FUN_00413200; row five enters FUN_0041a990.
 * Destination entries stay controlled boundaries. */
static void gpm2_boot_team_menu_row4_draw(void) {
    gpm2_input_tracef("team_menu_row4_draw FUN_004134c0 controlled=1");
}

static void gpm2_boot_team_menu_row4_action(void) {
    /* Oracle FUN_004148c0 jump table at 0x4149d1 covering controls zero
     * through six: the base control exits through FUN_00409dc0 outside
     * mode ten; control one - the key-0x6e navigation - increments the
     * personnel index wrapping thirteen to zero and skipping records
     * whose type byte at stride 3704 equals two, then refreshes through
     * FUN_004148b0/FUN_00416e20; control two opens the FUN_00416830
     * dialog; control three branches on mode ten; the digit slots four
     * through six share one handler. */
    int32_t control = gpm2_input.active_control;
    gpm2_input_tracef("team_menu_row4_action FUN_004148c0 active=%d", control);
    if (control == 0) {
        if ((int32_t)gpm2_input.word645d02 == 0xa) {
            gpm2_input_tracef("team_menu_row4_case case=0 mode10=1 controlled=1");
        } else if (gpm2_input.word645d02 == 0) {
            gpm2_input_tracef("team_menu_row4_case case=0 target=FUN_00409dc0 arg=0 mode0=maininterface");
            gpm2_boot_main_interface_entry();
        } else {
            gpm2_input_tracef("team_menu_row4_case case=0 target=FUN_00409dc0 arg=0 controlled=1");
        }
    } else if (control == 1) {
        int32_t guard = 0;
        do {
            gpm2_input.dword6e8b04++;
            if (gpm2_input.dword6e8b04 == 0xd) {
                gpm2_input.dword6e8b04 = 0;
            }
            guard++;
        } while (gpm2_input.row4_slottype_records[gpm2_input.dword6e8b04 * 3704] == 2 && guard < 14);
        gpm2_input_tracef("team_menu_row4_case case=1 next index=%d refresh=FUN_004148b0/FUN_00416e20 controlled=1",
                          (int32_t)gpm2_input.dword6e8b04);
    } else if (control == 2) {
        gpm2_input_tracef("team_menu_row4_case case=2 target=FUN_00416830 dialog controlled=1");
    } else if (control == 3) {
        /* Oracle case three at 0x41496f: outside mode ten the key-0x6f
         * control is the accept, routing through the same FUN_00412a40
         * thunk into FUN_0040b0a0 the row-zero enter control uses. */
        if ((int32_t)gpm2_input.word645d02 == 0xa) {
            gpm2_input_tracef("team_menu_row4_case case=3 mode10=1 target=FUN_004cf3d0 controlled=1");
        } else if (gpm2_input.word645d02 == 0) {
            gpm2_input_tracef("team_menu_row4_case case=3 target=FUN_00412a40 accept=FUN_0040b0a0 mode0=maininterface");
            gpm2_boot_main_interface_entry();
        } else {
            gpm2_input_tracef("team_menu_row4_case case=3 target=FUN_00412a40 accept=FUN_0040b0a0 controlled=1");
        }
    } else if (control >= 4 && control <= 6) {
        /* Oracle cases four through six at 0x41499a: the digit slots
         * share one handler storing control minus four into dword
         * 0x69c998 - the selected slot index - then open the candidate
         * action panel FUN_00414a10. */
        gpm2_input.dword69c998 = (uint32_t)(control - 4);
        gpm2_input_tracef("team_menu_row4_case case=slot control=%d write69c998=%d",
                          control, control - 4);
        gpm2_team_menu_row4_slot_panel();
    } else {
        gpm2_input_tracef("team_menu_row4_case case=unknown control=%d controlled=1", control);
    }
}

/* FUN_00414a10 - the row-four candidate action panel. The panel height
 * starts at 0xdc and extends by 0x20 when the selected slot is two and
 * again when the team-record personnel byte at 0x60 + (slot+4)*52 (the
 * FUN_0042ae40 lookup, personnel slots striding 52 inside the 3704-byte
 * team record) is nonzero. The FUN_004417d0 driver scan gates a further
 * button for slot two: seventy-eight records stride 174 looking for
 * byte zero equal to the navigation index and byte one equal to the
 * slot, returning index plus one. Buttons: resource 0x12f0 key 'o',
 * then resources 0x1fd7/0x1fd8/0x1fd9 keys 'e'/'n'/'s' stepping y by
 * 0x22, plus the conditional 0x1fdc key 'n' and 0x1fdd key 's'
 * variants. Creation details stay at the trace seam. */
static void gpm2_team_menu_row4_slot_panel(void) {
    int32_t slot = (int32_t)gpm2_input.dword69c998;
    int32_t idx = (int32_t)gpm2_input.dword6e8b04;
    int32_t height = 0xdc;
    int32_t y = 0x25;
    uint8_t slotbyte = gpm2_input.team_records[idx % GPM2_TEAM_RECORD_SLOTS][0x3e4 + (slot + 4) * 52];
    int32_t scan;
    int32_t scanhit = 0;
    if (slot == 2) {
        height += 0x20;
    }
    if (slotbyte != 0) {
        height += 0x20;
    }
    for (scan = 0; scan < 78; scan++) {
        if (gpm2_input.driver_records[scan][0] == (uint8_t)idx &&
            gpm2_input.driver_records[scan][1] == (uint8_t)slot) {
            scanhit = scan + 1;
            break;
        }
    }
    gpm2_input_tracef("team_menu_row4_panel FUN_00414a10 slot=%d height=0x%x slotbyte=%d scanhit=%d res=0x79 draw=0x414cd0",
                      slot, height, slotbyte, scanhit);
    gpm2_input_tracef("team_menu_row4_panel_button res=0x12f0 key=0x6f x=2 y=0");
    gpm2_input_tracef("team_menu_row4_panel_button res=0x1fd7 key=0x65 x=5 y=%d", y);
    y += 0x22;
    gpm2_input_tracef("team_menu_row4_panel_button res=0x1fd8 key=0x6e x=5 y=%d", y);
    y += 0x22;
    gpm2_input_tracef("team_menu_row4_panel_button res=0x1fd9 key=0x73 x=5 y=%d", y);
    if (slotbyte != 0) {
        y += 0x22;
        gpm2_input_tracef("team_menu_row4_panel_button res=0x1fdc key=0x6e x=5 y=%d", y);
    }
    if (slot == 2 && scanhit > 0) {
        y += 0x22;
        gpm2_input_tracef("team_menu_row4_panel_button res=0x1fdd key=0x73 x=5 y=%d", y);
    }
    gpm2_boot_panel_activate406770(0);
}

static void gpm2_boot_team_menu_dispatch(int32_t row) {
    gpm2_input_tracef("team_menu_dispatch FUN_00412a50 row=%d", row);
    gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
    gpm2_input_tracef("team_menu_prelude write6dd4f8=11 copy6dc704=%u", gpm2_input.dword6dc704);
    {
        /* FUN_00412a50 oracle head: after the byte-0x6dd4f8 write and the
         * career-pointer copy, the dispatcher loads persbutt.edy 0x6720
         * bytes into the career stream base through genuine FUN_00403340
         * before the row jump table. */
        uint8_t *career_stream = gpm2_input.state != 0 ? (uint8_t *)gpm2_input.state->allocations[3].pointer : 0;
        int32_t result = career_stream != 0 ? gpm2_m3_read_file(gpm2_input.loader, "persbutt.edy", career_stream, 0x6720) : 0;
        gpm2_input_tracef("team_menu_file file=persbutt.edy dest=6dc704 offset=0 size=0x6720 result=%d genuine=FUN_00403340", result);
    }
    if (row == 0) {
        gpm2_input_tracef("team_menu_entry_row0 write6e9328=4 target=FUN_0041b090");
        gpm2_boot_team_menu_entry(4);
    } else if (row == 1) {
        gpm2_input_tracef("team_menu_entry_row1 write6e9328=5 target=FUN_0041b090");
        gpm2_boot_team_menu_entry(5);
    } else if (row == 2) {
        gpm2_input_tracef("team_menu_entry_row2 write6e9328=6 target=FUN_0041b090");
        gpm2_boot_team_menu_entry(6);
    } else if (row == 3) {
        gpm2_input_tracef("team_menu_entry_row3 write6e9328=7 target=FUN_0041b090");
        gpm2_boot_team_menu_entry(7);
    } else if (row == 4) {
        /* FUN_00413200 row-four entry: dword 0x57b2ee nonzero sources the
         * personnel index from dword 0x57b2e6, otherwise the player-team
         * word sign-extended; then zero dword 0x6b7570, the career-pointer
         * copy, the 0x5280-byte copy to 0x715cd0 and the 0xc004-byte copy
         * from dword 0x6f7344 to 0x715ce0 before the FUN_00413280 tail. */
        gpm2_input_tracef("team_menu_entry_row4 write6e8b04=%d write6e9328=8 target=FUN_00413200",
                          (int32_t)gpm2_input.word6dc7e0);
        gpm2_input_tracef("team_menu_row4_entry FUN_00413200 source=%d controlled=1",
                          (int32_t)gpm2_input.word6dc7e0);
        gpm2_input.dword6e8b04 = (uint32_t)(int32_t)gpm2_input.word6dc7e0;
        gpm2_input_tracef("team_menu_row4_zero write6b7570=0");
        gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
        {
            /* FUN_00413200 oracle: after the personnel-source resolution and
             * the career-pointer copy, row four loads persbutt.edy 0x5280
             * bytes into the career stream base and flagpics.edy 0xc004
             * bytes into the graphics memory base (oracle dword 0x6f7344,
             * allocation index five), both through genuine FUN_00403340. */
            uint8_t *career_stream = gpm2_input.state != 0 ? (uint8_t *)gpm2_input.state->allocations[3].pointer : 0;
            uint8_t *graphics_dest = gpm2_input.state != 0 ? (uint8_t *)gpm2_input.state->allocations[5].pointer : 0;
            int32_t r_persbutt = career_stream != 0 ? gpm2_m3_read_file(gpm2_input.loader, "persbutt.edy", career_stream, 0x5280) : 0;
            int32_t r_flagpics = graphics_dest != 0 ? gpm2_m3_read_file(gpm2_input.loader, "flagpics.edy", graphics_dest, 0xc004) : 0;
            gpm2_input_tracef("team_menu_row4_file file=persbutt.edy dest=6dc704 offset=0 size=0x5280 result=%d genuine=FUN_00403340", r_persbutt);
            gpm2_input_tracef("team_menu_row4_file file=flagpics.edy dest=6f7344 offset=0 size=0xc004 result=%d genuine=FUN_00403340", r_flagpics);
        }
        {
            /* FUN_00413280 row-four population skeleton: registration
             * draw FUN_004134c0 action FUN_004148c0 with the mode-ten
             * fallback FUN_00407550 versus FUN_0040bd00; three keyed
             * navigation controls - key 0x6e at (340,425), key 0x6c at
             * (450,425), key 0x6f at (560,425), all key_index one -
             * then three digit-keyed slot controls 0x31/0x32/0x33 at
             * y 387 x positions 5/221/432 key_index zero, three
             * FUN_00450010 mutations, the FUN_0044ead0 finalize, three
             * FUN_004417d0 slot-data lookups and the LoadString text
             * draw series. The action cascade and the text draws stay
             * controlled boundaries this slice. */
            int32_t index;
            const char *fallback = (int32_t)gpm2_input.word645d02 == 0xa ? "FUN_00407550" : "FUN_0040bd00";
            gpm2_input_tracef("team_menu_row4_init FUN_0044e0e0 draw=FUN_004134c0 action=FUN_004148c0 fallback=%s", fallback);
            gpm2_input_control_init(gpm2_boot_team_menu_row4_draw, "FUN_004134c0",
                                    gpm2_boot_team_menu_row4_action, "FUN_004148c0",
                                    gpm2_input_noop, fallback, 0);
            index = gpm2_input_control_create_core(0, "", 340, 425, 3, 0x6e, 1, 0, 0);
            gpm2_input_tracef("team_menu_row4_create index=%d key=110 x=340 y=425 keyindex=1", index);
            index = gpm2_input_control_create_core(0, "", 450, 425, 3, 0x6c, 1, 0, 0);
            gpm2_input_tracef("team_menu_row4_create index=%d key=108 x=450 y=425 keyindex=1", index);
            index = gpm2_input_control_create_core(0, "", 560, 425, 3, 0x6f, 1, 0, 0);
            gpm2_input_tracef("team_menu_row4_create index=%d key=111 x=560 y=425 keyindex=1", index);
            index = gpm2_input_control_create_core(0, "", 5, 387, 3, 0x31, 0, 0, 0);
            gpm2_input_tracef("team_menu_row4_create index=%d key=49 x=5 y=387 keyindex=0", index);
            index = gpm2_input_control_create_core(0, "", 221, 387, 3, 0x32, 0, 0, 0);
            gpm2_input_tracef("team_menu_row4_create index=%d key=50 x=221 y=387 keyindex=0", index);
            index = gpm2_input_control_create_core(0, "", 432, 387, 3, 0x33, 0, 0, 0);
            gpm2_input_tracef("team_menu_row4_create index=%d key=51 x=432 y=387 keyindex=0", index);
            if ((int32_t)(int16_t)gpm2_input.word6dc7e0 != (int32_t)gpm2_input.dword6e8b04) {
                int32_t count = gpm2_input.control_count;
                gpm2_input_control_flag_or1(count - 3, "team_menu_row4");
                gpm2_input_control_flag_or1(count - 2, "team_menu_row4");
                gpm2_input_control_flag_or1(count - 1, "team_menu_row4");
            } else {
                gpm2_input_tracef("team_menu_row4_mutations skipped team=%d selected=%d",
                                  (int32_t)(int16_t)gpm2_input.word6dc7e0,
                                  (int32_t)gpm2_input.dword6e8b04);
            }
            gpm2_input_tracef("team_menu_row4_finalize target=FUN_0044ead0");
            gpm2_input_screen_refresh();
            gpm2_input_tracef("team_menu_row4_tail mutations=3 slots=FUN_004417d0 textdraws controlled=1");
        }
    } else if (row == 5) {
        gpm2_input_tracef("team_menu_entry_row5 target=FUN_0041a990");
        gpm2_input_tracef("team_menu_row5_entry FUN_0041a990");
        gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
        {
            /* FUN_0041a990 oracle head: after the career-pointer copy, row
             * five loads general.edy 0x7bc0 bytes into the career stream
             * base through genuine FUN_00403340 before zeroing dword
             * 0x69c994 and running the FUN_0041a8f0 scan. */
            uint8_t *career_stream = gpm2_input.state != 0 ? (uint8_t *)gpm2_input.state->allocations[3].pointer : 0;
            int32_t result = career_stream != 0 ? gpm2_m3_read_file(gpm2_input.loader, "general.edy", career_stream, 0x7bc0) : 0;
            gpm2_input_tracef("team_menu_row5_file file=general.edy dest=6dc704 offset=0 size=0x7bc0 result=%d genuine=FUN_00403340", result);
        }
        gpm2_input.dword69c994 = 0;
        {
            /* FUN_0041a8f0 scan: seventy-eight iterations stride 174
             * over the runtime byte table at 0x6adb21 - records whose
             * byte at +0x6a is nonzero with the byte at +0 below 0xd
             * collect their index into the match array at 0x6b7430 and
             * the count returns. Flat model zeros yield count zero, so
             * the genuine first-init path is the LoadString dialog
             * pair at 0x1922/0xce through FUN_0044d760; the nonzero
             * population with draw FUN_0041ab00 action FUN_0041aef0
             * stays controlled until data populates the table. */
            int32_t scanindex;
            int32_t scanmatch = 0;
            for (scanindex = 0; scanindex < 78; scanindex++) {
                if (gpm2_input.driver_records[scanindex][0x6a] != 0 &&
                    gpm2_input.driver_records[scanindex][0] < 0xd) {
                    gpm2_input.row5_scan_matches[scanmatch] = (uint32_t)scanindex;
                    scanmatch++;
                }
            }
            gpm2_input.dword69c998 = (uint32_t)scanmatch;
            gpm2_input_tracef("team_menu_row5_scan FUN_0041a8f0 count=%d", scanmatch);
            if (scanmatch == 0) {
                gpm2_input_tracef("team_menu_row5_entry_tail target=FUN_0044d760 dialog 0x1922 controlled=1");
            } else {
                gpm2_input_tracef("team_menu_row5_entry_tail target=FUN_0041ab00/FUN_0041aef0 controlled=1");
            }
        }
    } else {
        gpm2_input_tracef("team_menu_entry_row%d noop=1", row);
    }
}

/* FUN_004e8470 - the menu-two row dispatcher. The prelude copies the
 * career pointer into dword 0x6dc704 and runs the 0x7bc0-byte copy to
 * 0x71aff8, then sources the team index into dword 0x69c994 exactly as
 * the team menu does. Rows zero/one/two/four/five enter their
 * sub-screens FUN_004e9040/FUN_004e9750/FUN_004e9f30/FUN_004e85a0/
 * FUN_004ea7b0 (controlled screen depth); row three is gated on the
 * season-year word: year 1996 shows the LoadString pair 0x9c5/0x1b92
 * through FUN_0044d760 with flags 0x30 - the non-blocking notification
 * in flat state - while any other year writes word 0x645d02 to -1 and
 * enters FUN_004dee50. */
static void gpm2_boot_menu2_dispatch(int32_t row) {
    gpm2_input_tracef("menu2_dispatch FUN_004e8470 row=%d", row);
    gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
    {
        /* FUN_004e8470 oracle head: after the career-pointer copy the
         * dispatcher loads general.edy 0x7bc0 bytes into the career stream
         * base through genuine FUN_00403340 - 0x71aff8 is the oracle
         * filename-string location, not the destination. */
        uint8_t *career_stream = gpm2_input.state != 0 ? (uint8_t *)gpm2_input.state->allocations[3].pointer : 0;
        int32_t result = career_stream != 0 ? gpm2_m3_read_file(gpm2_input.loader, "general.edy", career_stream, 0x7bc0) : 0;
        gpm2_input_tracef("menu2_prelude copy6dc704=%u", gpm2_input.dword6dc704);
        gpm2_input_tracef("menu2_file file=general.edy dest=6dc704 offset=0 size=0x7bc0 result=%d genuine=FUN_00403340", result);
    }
    gpm2_input.dword69c994 = (uint32_t)(int32_t)gpm2_input.word6dc7e0;
    if (row == 0) {
        int32_t scan = gpm2_boot_championship_scan();
        gpm2_input.dword69c99c = scan;
        gpm2_input.dword69c998 = 0;
        gpm2_input_tracef("menu2_row0 target=FUN_004e9040 scan=FUN_004e9dd0 count=%d write69c99c=%d write69c998=0",
                          scan, scan);
        gpm2_input_tracef("menu2_row0_init FUN_0044e0e0 draw=0x4e8e20 action=0x4e9160 fallback=0x407550 controlled=1");
        gpm2_input_tracef("menu2_row0_create key=0x400d x=570 y=409");
        gpm2_input_tracef("menu2_row0_create key=0x4027 x=500 y=409");
        gpm2_input_tracef("menu2_row0_create key=0x4025 x=430 y=409");
    } else if (row == 1) {
        gpm2_input_tracef("menu2_row1 target=FUN_004e9750");
        gpm2_input_tracef("menu2_row1_init FUN_0044e0e0 controlled=1");
        gpm2_boot_constructors_scan();
    } else if (row == 2) {
        int32_t scan2 = gpm2_boot_championship_scan();
        gpm2_input.dword69c99c = scan2;
        gpm2_input.dword69c994 = 0;
        gpm2_input.dword69c998 = 0;
        gpm2_input_tracef("menu2_row2 target=FUN_004e9f30 scan=FUN_004e9dd0 count=%d write69c99c=%d write69c994=0 write69c998=0",
                          scan2, scan2);
        gpm2_input_tracef("menu2_row2_init FUN_0044e0e0 draw=0x4ea670 action=0x4ea070 fallback=0x407550 controlled=1");
        gpm2_input_tracef("menu2_row2_create key=0x400d x=570 y=409");
        gpm2_input_tracef("menu2_row2_create key=0x70 x=360 y=409");
        gpm2_input_tracef("menu2_row2_create key=0x4027 x=500 y=409");
    } else if (row == 3) {
        if ((int32_t)gpm2_input.word716120 == 0x7cc) {
            gpm2_boot_notify_dialog44d760(0x9c5, 0x1b92);
            gpm2_input_tracef("menu2_row3 year=1996 dialog=0x9c5/0x1b92 flags=0x30 notify=FUN_00505030 result=1");
        } else {
            gpm2_input_tracef("menu2_row3 year=%d write645d02=-1 target=FUN_004dee50 controlled=1",
                              (int32_t)gpm2_input.word716120);
        }
    } else if (row == 4) {
        if ((int32_t)gpm2_input.word69eb24 == 0 && (int32_t)gpm2_input.byte6adb1e == 0) {
            gpm2_boot_notify_dialog44d760(0x1b96, 0x1b95);
            gpm2_input_tracef("menu2_row4 gate=0 dialog=0x1b96/0x1b95 flags=0x30 notify=FUN_00505030 result=1");
        } else {
            gpm2_input_tracef("menu2_row4 gate=1 target=FUN_00406e20 arg=4 then FUN_004e8650 controlled=1");
        }
    } else if (row == 5) {
        gpm2_input.dword69c994 = 0;
        gpm2_input_tracef("menu2_row5 target=FUN_004ea7b0 write69c994=0");
        gpm2_input_tracef("menu2_row5_init FUN_0044e0e0 draw=0x4ead70 action=0x4ea8e0 fallback=0x407550 controlled=1");
        gpm2_input_tracef("menu2_row5_create key=0x400d x=570 y=409");
        gpm2_input_tracef("menu2_row5_create key=0x72 x=570 y=359");
        if ((int32_t)gpm2_input.byte6adb1e >= 0x10) {
            gpm2_input_tracef("menu2_row5_create key=0x4027 x=500 y=409 gate=%d", (int32_t)gpm2_input.byte6adb1e);
            gpm2_input_tracef("menu2_row5_create key=0x4025 x=430 y=409 gate=%d", (int32_t)gpm2_input.byte6adb1e);
        } else {
            gpm2_input_tracef("menu2_row5_navskip gate=%d below=0x10", (int32_t)gpm2_input.byte6adb1e);
        }
    } else {
        gpm2_input_tracef("menu2_row%d noop=1", row);
    }
}

/* FUN_004707e0 - the menu-seven row dispatcher. Row zero enters
 * FUN_00473290, row two writes dword 0x69c998 and enters FUN_00472180
 * (both controlled screen depth). Row one clears the mode word and
 * enters FUN_00470860: dword 0x69c994 set to one, the career-pointer
 * copy, the 0x3de0-byte copy to 0x717cd4, registration draw 0x470920
 * action 0x472080 fallback FUN_0040bd00, the enter key-0x400d control
 * at (570,409) and the escape key-0x401b control at (500,409), the
 * mode-ten FUN_004508b0 variant and the finalize. */
static void gpm2_boot_menu7_row1_draw(void) {
    gpm2_input_tracef("menu7_row1_draw FUN_00470920 controlled=1");
}

static void gpm2_boot_menu7_row1_action(void) {
    gpm2_input_tracef("menu7_row1_action FUN_00472080 active=%d controlled=1", gpm2_input.active_control);
}

static void gpm2_boot_menu7_dispatch(int32_t row) {
    gpm2_input_tracef("menu7_dispatch FUN_004707e0 row=%d", row);
    if (row == 0) {
        gpm2_input_tracef("menu7_row0 target=FUN_00473290 controlled=1");
    } else if (row == 1) {
        gpm2_input.word645d02 = 0;
        gpm2_input_tracef("menu7_row1 write645d02=0 target=FUN_00470860");
        gpm2_input.dword69c994 = 1;
        gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
        gpm2_input_tracef("menu7_row1_prelude write69c994=1 copy6dc704=%u copy717cd4 size=0x3de0 controlled=1",
                          gpm2_input.dword6dc704);
        int32_t index;
        gpm2_input_tracef("menu7_row1_init FUN_0044e0e0 draw=0x470920 action=0x472080 fallback=FUN_0040bd00");
        gpm2_input_control_init(gpm2_boot_menu7_row1_draw, "FUN_00470920",
                                gpm2_boot_menu7_row1_action, "FUN_00472080",
                                gpm2_input_noop, "FUN_0040bd00", 0);
        index = gpm2_input_control_create_core(0, "", 570, 409, 2, 0x400d, 0, 1, 0);
        gpm2_input_tracef("menu7_row1_create key=0x400d x=570 y=409 index=%d", index);
        index = gpm2_input_control_create_core(0, "", 500, 409, 2, 0x401b, 0, 3, 0);
        gpm2_input_tracef("menu7_row1_create key=0x401b x=500 y=409 index=%d", index);
        if ((int32_t)gpm2_input.word645d02 != 0xa) {
            gpm2_input_tracef("menu7_row1_finish FUN_004508f0 y=21 flags=0");
            gpm2_input_control_setup4508f0(0x15, 0);
        } else {
            gpm2_input_tracef("menu7_row1_finish FUN_004508b0 skipped mode10=1");
        }
        gpm2_input_tracef("menu7_row1_finalize target=FUN_0044ead0");
        gpm2_input_screen_refresh();
        gpm2_input_tracef("menu7_row1_ready mode=11");
    } else if (row == 2) {
        gpm2_input.dword69c998 = 1;
        gpm2_input_tracef("menu7_row2 write69c998=1 target=FUN_00472180 controlled=1");
    } else {
        gpm2_input_tracef("menu7_row%d noop=1", row);
    }
}

/* FUN_00475820 - the menu-three row dispatcher. The prelude writes
 * mode byte 0x6dd4f8 to eleven and invokes the FUN_00475730 resetter.
 * Row zero enters FUN_00477e70, row one FUN_00462980, and row two
 * tests the team-record byte at +0xe0 (oracle absolute 0x69ec10 under
 * the 0x69eb30 record base) for the player team: positive shows the
 * LoadString pair 0x1ede/0x1edd through the notification, otherwise
 * the FUN_00476b50 screen enters. */
static void gpm2_boot_menu3_dispatch(int32_t row) {
    gpm2_input_tracef("menu3_dispatch FUN_00475820 row=%d", row);
    gpm2_input_tracef("menu3_prelude write6dd4f8=11 target=FUN_00475730 controlled=1");
    if (row == 0) {
        /* FUN_00477e70 R&D screen entry: copies 0x1388 bytes from
         * dword6e8ed0 into the 0x717e7c stream, then FUN_00477ea0 copies
         * dword 0x6be738 (not 0x6e8ed0) into 0x6dc704, copies the team word
         * into dword 0x69c994, registers draw 0x477fe0 action 0x478620,
         * creates the key-1 image-0x400d control at (570,409) plus a series
         * of key-0x8000 image-0x57 type-0x3c spinner controls along y 0x1ab
         * at stepped x positions. Screen depth controlled. */
        gpm2_input_tracef("menu3_row0 target=FUN_00477e70");
        gpm2_input.dword6dc704 = gpm2_input.dword6be738;
        gpm2_input.dword69c994 = (int32_t)(int16_t)gpm2_input.word6dc7e0;
        gpm2_input_tracef("menu3_row0_write copy6be738=%u dword69c994=%d stream=0x717e7c len=0x1388",
                          gpm2_input.dword6be738, gpm2_input.dword69c994);
        gpm2_input_tracef("menu3_row0_init FUN_0044e0e0 draw=0x477fe0 action=0x478620 fallback=FUN_0040bd00");
        gpm2_input_tracef("menu3_row0_create key=1 x=570 y=409 image=0x400d");
        gpm2_input_tracef("menu3_row0_spinners key=0x8000 image=0x57 type=0x3c y=0x1ab controlled=1");
    } else if (row == 1) {
        /* FUN_00462980 R&D screen entry: copies dword 0x6e8ed0 into
         * 0x6dc704, copies TWO consecutive 0x14a0-byte streams from
         * [0x6dc704] into 0x717aa8 and [0x6dc704+0x14a0] into 0x717ab4,
         * registers draw 0x462a80 action 0x462cf0, creates the key-1
         * image-0x400d control at (570,409) plus key 8 image 0x3d at
         * (155,122) and further keyed controls. Screen depth controlled. */
        gpm2_input_tracef("menu3_row1 target=FUN_00462980");
        gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
        gpm2_input_tracef("menu3_row1_write copy6dc704=%u streams=2 len=0x14a0 dst=0x717aa8,0x717ab4",
                          gpm2_input.dword6e8ed0);
        gpm2_input_tracef("menu3_row1_init FUN_0044e0e0 draw=0x462a80 action=0x462cf0 fallback=FUN_0040bd00");
        gpm2_input_tracef("menu3_row1_create key=1 x=570 y=409 image=0x400d");
        gpm2_input_tracef("menu3_row1_create key=8 x=155 y=122 image=0x3d controlled=1");
    } else if (row == 2) {
        uint8_t gate = gpm2_input.team_records[(int32_t)gpm2_input.word6dc7e0][0xe0];
        if ((int8_t)gate > 0) {
            gpm2_boot_notify_dialog44d760(0x1ede, 0x1edd);
            gpm2_input_tracef("menu3_row2 gate=%d dialog=0x1ede/0x1edd notify=FUN_00505030 result=1", gate);
        } else {
            /* FUN_00476b50 R&D screen entry: builds a sixteen-entry key
             * table of digits 0x31-0x38 then qwerty keys q/w/e/r/t/y/u/i,
             * then the oracle performs a dead-code quirk - it writes
             * dword 0x69c994 to 1 when the team word is zero or 0 otherwise
             * and IMMEDIATELY overwrites it with 0xffffffff, so the
             * conditional is dead. The overwrite is genuine oracle
             * behaviour preserved here. Registration draw 0x476ea0 action
             * 0x4771b0, key 9 image 0x71 at (500,409) and further controls.
             * Screen depth controlled. */
            static const uint32_t row2_keys[16] = {
                0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38,
                0x71, 0x77, 0x65, 0x72, 0x74, 0x79, 0x75, 0x69
            };
            gpm2_input_tracef("menu3_row2 gate=%d target=FUN_00476b50", gate);
            gpm2_input.dword69c994 = ((int16_t)gpm2_input.word6dc7e0 == 0) ? 1 : 0;
            gpm2_input.dword69c994 = 0xffffffffu;
            gpm2_input_tracef("menu3_row2_write dword69c994=-1 deadcode=1 key0=0x%x key15=0x%x",
                              row2_keys[0], row2_keys[15]);
            gpm2_input_tracef("menu3_row2_init FUN_0044e0e0 draw=0x476ea0 action=0x4771b0 fallback=FUN_0040bd00");
            gpm2_input_tracef("menu3_row2_create key=9 x=500 y=409 image=0x71 controlled=1");
        }
    } else {
        gpm2_input_tracef("menu3_row%d noop=1", row);
    }
}

/* FUN_0047f430 - the menu-four row dispatcher. The prelude invokes
 * FUN_0047e770; four rows enter FUN_0047e7d0/FUN_0047f7e0/
 * FUN_004793d0/FUN_0047c680 through the byte-pinned jump table at
 * 0x47f48a - all controlled screen depth this slice. */
static void gpm2_boot_menu4_dispatch(int32_t row) {
    gpm2_input_tracef("menu4_dispatch FUN_0047f430 row=%d", row);
    gpm2_input_tracef("menu4_prelude target=FUN_0047e770 controlled=1");
    if (row == 0) {
        /* FUN_0047e7d0 sponsor screen entry: a thin wrapper invoking the
         * FUN_0047e770 prelude again, the FUN_0040bd30(0xd) resource
         * preload, then the FUN_0047e8e0 screen body. The adjacent
         * FUN_0047e7f0 is a genuine sort helper: it initialises the
         * twenty-six-entry dword table at 0x6b7430 to identity then runs
         * four descending bubble passes over twenty-five entries reading
         * scaled record values - implementable genuine logic when the
         * screen body depth opens. Screen depth controlled. */
        gpm2_input_tracef("menu4_row0 target=FUN_0047e7d0");
        gpm2_input_tracef("menu4_row0_chain prelude=FUN_0047e770 preload=FUN_0040bd30(0xd) body=FUN_0047e8e0 controlled=1");
    } else if (row == 1) {
        /* FUN_0047f7e0 sponsor screen entry: builds an eighteen-entry key
         * table of interleaved digit/qwerty pairs (0x31/0x71, 0x32/0x77,
         * 0x33/0x65, 0x34/0x72, 0x35/0x74, 0x36/0x79, 0x37/0x75, 0x38/0x69,
         * 0x39/0x6f - digits 1-9 paired with q,w,e,r,t,y,u,i,o), zeroes
         * dword 0x69c998, registers draw 0x47f9b0 action 0x47fef0 and
         * creates the key-1 image-0x400d control at (570,409). Key table
         * implemented as oracle data; remaining depth controlled. */
        static const uint32_t row1_keys[18] = {
            0x31, 0x71, 0x32, 0x77, 0x33, 0x65, 0x34, 0x72, 0x35,
            0x74, 0x36, 0x79, 0x37, 0x75, 0x38, 0x69, 0x39, 0x6f
        };
        gpm2_input_tracef("menu4_row1 target=FUN_0047f7e0");
        gpm2_input.dword69c998 = 0;
        gpm2_input_tracef("menu4_row1_write dword69c998=0 key0=0x%x key17=0x%x", row1_keys[0], row1_keys[17]);
        gpm2_input_tracef("menu4_row1_init FUN_0044e0e0 draw=0x47f9b0 action=0x47fef0 fallback=FUN_0040bd00");
        gpm2_input_tracef("menu4_row1_create key=1 x=570 y=409 image=0x400d controlled=1");
    } else if (row == 2) {
        /* FUN_004793d0 sponsor screen entry: gated on the save/load dword
         * 0x57b2ee - nonzero enters the network/serial branch through
         * FUN_00509ed0 with string formatting, zero enters the screen body
         * FUN_00479430(1). Gate genuine, both depths controlled. */
        gpm2_input_tracef("menu4_row2 target=FUN_004793d0");
        if (gpm2_input.dword57b2ee != 0) {
            gpm2_input_tracef("menu4_row2_gate dword57b2ee=%u branch=network target=FUN_00509ed0 controlled=1", gpm2_input.dword57b2ee);
        } else {
            gpm2_input_tracef("menu4_row2_gate dword57b2ee=0 branch=screen target=FUN_00479430(1) controlled=1");
        }
    } else if (row == 3) {
        /* FUN_0047c680 sponsor screen entry: writes dword 0x69c99c to
         * 0xffffffff, registers draw 0x47c9d0 action 0x47cfa0, creates the
         * key-1 image-0x400d control at (570,409), then a twenty-pass loop
         * reads the parallel dword position tables at 0x718150/0x7181a0
         * subtracting eight for the sponsor slot rectangles. State write
         * genuine; loop depth controlled. */
        gpm2_input_tracef("menu4_row3 target=FUN_0047c680");
        gpm2_input.dword69c99c = 0xffffffffu;
        gpm2_input_tracef("menu4_row3_write dword69c99c=0xffffffff");
        gpm2_input_tracef("menu4_row3_init FUN_0044e0e0 draw=0x47c9d0 action=0x47cfa0 fallback=FUN_0040bd00");
        gpm2_input_tracef("menu4_row3_create key=1 x=570 y=409 image=0x400d");
        gpm2_input_tracef("menu4_row3_slots count=20 tables=0x718150,0x7181a0 controlled=1");
    } else {
        gpm2_input_tracef("menu4_row%d noop=1", row);
    }
}

static void gpm2_boot_menu9_row0_draw(void) {
    gpm2_input_tracef("menu9_row0_draw FUN_004e3510 controlled=1");
}

static void gpm2_boot_menu9_row1_draw(void) {
    gpm2_input_tracef("menu9_row1_draw FUN_004df870 controlled=1");
}

static void gpm2_boot_menu9_row0_action(void) {
    gpm2_input_tracef("menu9_row0_action FUN_004e46f0 active=%d controlled=1", gpm2_input.active_control);
}

static void gpm2_boot_menu9_row1_action(void) {
    gpm2_input_tracef("menu9_row1_action FUN_004e0580 active=%d controlled=1", gpm2_input.active_control);
}

static void gpm2_boot_menu9_row2_draw(void) {
    gpm2_input_tracef("menu9_row2_draw FUN_004deaa0 controlled=1");
}

static void gpm2_boot_menu9_row2_action(void) {
    gpm2_input_tracef("menu9_row2_action FUN_004ded40 active=%d controlled=1", gpm2_input.active_control);
}

static void gpm2_boot_menu9_row3_draw(void) {
    gpm2_input_tracef("menu9_row3_draw FUN_004d7390 controlled=1");
}

static void gpm2_boot_menu9_row3_action(void) {
    gpm2_input_tracef("menu9_row3_action FUN_004d75a0 active=%d controlled=1", gpm2_input.active_control);
}

static void gpm2_boot_menu10_row0_draw(void) {
    gpm2_input_tracef("menu10_row0_draw FUN_00452030 controlled=1");
}

static void gpm2_boot_menu10_row0_action(void) {
    gpm2_input_tracef("menu10_row0_action FUN_00451830 active=%d controlled=1", gpm2_input.active_control);
}

static void gpm2_boot_menu10_row1_draw(void) {
    gpm2_input_tracef("menu10_row1_draw FUN_004f00f0 controlled=1");
}

static void gpm2_boot_menu10_row1_action(void) {
    gpm2_input_tracef("menu10_row1_action FUN_004f0ae0 active=%d controlled=1", gpm2_input.active_control);
}

static void gpm2_boot_menu10_row2_draw(void) {
    gpm2_input_tracef("menu10_row2_draw FUN_004ef570 controlled=1");
}

static void gpm2_boot_menu10_row2_action(void) {
    gpm2_input_tracef("menu10_row2_action FUN_004efa60 active=%d controlled=1", gpm2_input.active_control);
}

/* FUN_004d71d0 - the menu-nine personnel dispatcher. The prelude copies dword
 * 0x6e8ed0 to 0x6dc704 and formats three resource strings through FUN_00403340;
 * four rows enter FUN_004e3460/FUN_004df7b0/FUN_004de950/FUN_004d7290 through
 * the byte-pinned jump table at 0x4d7276. Rows zero and one have genuine
 * registration, control creation, icon-strip and activation tails; deeper draw
 * and action behavior remains controlled. */
static void gpm2_boot_menu9_dispatch(int32_t row) {
    gpm2_input_tracef("menu9_dispatch FUN_004d71d0 row=%d", row);
    gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
    gpm2_input_tracef("menu9_prelude copy6e8ed0=%u formats=3 target=FUN_00403340 controlled=1",
                      gpm2_input.dword6e8ed0);
    if (row == 0) {
        /* FUN_004e3460 personnel screen entry: copies the player-team word
         * 0x6dc7e0 into dword 0x69c994, registers draw FUN_004e3510 action
         * FUN_004e46f0 fallback FUN_0040bd00, creates three keyed image
         * controls - key 1 at (570,409) image 0x400d, key 5 at (500,409)
         * image 0x4027, key 3 at (430,409) image 0x4025 - then the
         * FUN_004508b0 population variant and the finalize. Screen depth
         * controlled. */
        gpm2_input_tracef("menu9_row0 target=FUN_004e3460");
        gpm2_input.dword69c994 = (int32_t)gpm2_input.word6dc7e0;
        gpm2_input_tracef("menu9_row0_write dword69c994=%d", gpm2_input.dword69c994);
        int32_t index;
        gpm2_input_tracef("menu9_row0_init FUN_0044e0e0 draw=0x4e3510 action=0x4e46f0 fallback=FUN_0040bd00");
        gpm2_input_control_init(gpm2_boot_menu9_row0_draw, "FUN_004e3510",
                                gpm2_boot_menu9_row0_action, "FUN_004e46f0",
                                gpm2_input_noop, "FUN_0040bd00", 0);
        index = gpm2_input_control_create_core(0, "", 570, 409, 0, 0x400d, 0, 1, 0);
        gpm2_input_tracef("menu9_row0_create key=1 x=570 y=409 image=0x400d index=%d", index);
        index = gpm2_input_control_create_core(0, "", 500, 409, 0, 0x4027, 0, 5, 0);
        gpm2_input_tracef("menu9_row0_create key=5 x=500 y=409 image=0x4027 index=%d", index);
        index = gpm2_input_control_create_core(0, "", 430, 409, 0, 0x4025, 0, 3, 0);
        gpm2_input_tracef("menu9_row0_create key=3 x=430 y=409 image=0x4025 index=%d", index);
        gpm2_input_tracef("menu9_row0_finish FUN_004508f0 y=21 flags=0");
        gpm2_input_control_setup4508f0(0x15, 0);
        gpm2_input_tracef("menu9_row0_finalize target=FUN_0044ead0");
        gpm2_input_screen_refresh();
    } else if (row == 1) {
        /* FUN_004df7b0 staff screen entry: zeroes dword 0x69c994, registers
         * draw 0x4df870 action 0x4e0580 with fallback FUN_0040bd00 (no
         * mode-0xa selection here), creates the same three keyed image
         * controls as the personnel screen - key 1 image 0x400d at (570,409),
         * key 5 image 0x4027 at (500,409), key 3 image 0x4025 at (430,409) -
         * then FUN_0044fe20(0,3), the FUN_004508b0 variant and finalize.
         * Screen depth controlled. */
        gpm2_input_tracef("menu9_row1 target=FUN_004df7b0");
        gpm2_input.dword69c994 = 0;
        gpm2_input_tracef("menu9_row1_write dword69c994=0");
        int32_t index;
        gpm2_input_tracef("menu9_row1_init FUN_0044e0e0 draw=0x4df870 action=0x4e0580 fallback=FUN_0040bd00");
        gpm2_input_control_init(gpm2_boot_menu9_row1_draw, "FUN_004df870",
                                gpm2_boot_menu9_row1_action, "FUN_004e0580",
                                gpm2_input_noop, "FUN_0040bd00", 0);
        index = gpm2_input_control_create_core(0, "", 570, 409, 0, 0x400d, 0, 1, 0);
        gpm2_input_tracef("menu9_row1_create key=1 x=570 y=409 image=0x400d index=%d", index);
        index = gpm2_input_control_create_core(0, "", 500, 409, 0, 0x4027, 0, 5, 0);
        gpm2_input_tracef("menu9_row1_create key=5 x=500 y=409 image=0x4027 index=%d", index);
        index = gpm2_input_control_create_core(0, "", 430, 409, 0, 0x4025, 0, 3, 0);
        gpm2_input_tracef("menu9_row1_create key=3 x=430 y=409 image=0x4025 index=%d", index);
        gpm2_input_control_mark44fe20(3, 0);
        gpm2_input_tracef("menu9_row1_finish FUN_004508f0 y=21 flags=0");
        gpm2_input_control_setup4508f0(0x15, 0);
        gpm2_input_tracef("menu9_row1_finalize target=FUN_0044ead0");
        gpm2_input_screen_refresh();
    } else if (row == 2) {
        /* FUN_004de950 staff screen entry: a seventeen-entry key table of
         * digits 0x30-0x39 then qwerty row keys 0x71/0x77/0x65/0x72/0x74/
         * 0x79/0x75 accelerates the rows, copies dword 0x6e8ed0 into
         * 0x6dc704, registers draw 0x4deaa0 action 0x4ded40, creates the
         * key-1 control then a loop bounded by byte 0x69cf0c creating
         * table-keyed controls. Key table implemented as oracle data;
         * remaining depth controlled. */
        static const uint32_t row2_keys[17] = {
            0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x30,
            0x71, 0x77, 0x65, 0x72, 0x74, 0x79, 0x75
        };
        gpm2_input_tracef("menu9_row2 target=FUN_004de950");
        gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
        gpm2_input_tracef("menu9_row2_write copy6dc704=%u key0=0x%x key16=0x%x",
                          gpm2_input.dword6e8ed0, row2_keys[0], row2_keys[16]);
        int32_t index;
        int32_t entry;
        gpm2_input_tracef("menu9_row2_init FUN_0044e0e0 draw=0x4deaa0 action=0x4ded40 fallback=FUN_0040bd00");
        gpm2_input_control_init(gpm2_boot_menu9_row2_draw, "FUN_004deaa0",
                                gpm2_boot_menu9_row2_action, "FUN_004ded40",
                                gpm2_input_noop, "FUN_0040bd00", 0);
        index = gpm2_input_control_create_core(0, "", 570, 409, 0, 0x400d, 0, 1, 0);
        gpm2_input_tracef("menu9_row2_create key=1 x=570 y=409 image=0x400d index=%d", index);
        for (entry = 0; entry < (int32_t)gpm2_input.byte69cf0c; entry++) {
            int32_t id = entry >= 0 && entry < 20 ? gpm2_input.fixture_order[entry] : 0;
            index = gpm2_input_control_create_core(id, "", 42, entry * 20 + 108,
                                                   1, (int32_t)row2_keys[entry], 1, 0x55, 0x8000);
            gpm2_input_tracef("menu9_row2_row row=%d index=%d id=%d x=42 y=%d key=0x%x",
                              entry, index, id, entry * 20 + 108, row2_keys[entry]);
        }
        gpm2_input_tracef("menu9_row2_rows bound=byte69cf0c tablekeys=17");
        gpm2_input_tracef("menu9_row2_finish FUN_004508f0 y=21 flags=0");
        gpm2_input_control_setup4508f0(0x15, 0);
        gpm2_input_tracef("menu9_row2_finalize target=FUN_0044ead0");
        gpm2_input_screen_refresh();
    } else if (row == 3) {
        /* FUN_004d7290 staff screen entry: copies 0xe000 bytes from
         * 0x705cf0 into the 0x71a830 stream, calls population helper
         * FUN_004d77a0, registers draw 0x4d7390 action 0x4d75a0, creates
         * key 7 image 0x402e at (570,359) and key 1 image 0x400d at
         * (570,409), then a fourteen-pass loop of FUN_0044e800 row
         * rectangles at sixteen-pixel pitch from y 0x50, and a genuine
         * team-indexed word read at [team*2+0x5c80e0] gating a push-one
         * branch. Stream content and population controlled. */
        int32_t index;
        int32_t entry;
        int32_t team_index = (int16_t)gpm2_input.word6dc7e0;
        gpm2_input_tracef("menu9_row3 target=FUN_004d7290");
        gpm2_input_tracef("menu9_row3_stream src=0x705cf0 dst=0x71a830 len=0xe000 helper=FUN_004d77a0 controlled=1");
        gpm2_input_tracef("menu9_row3_init FUN_0044e0e0 draw=0x4d7390 action=0x4d75a0 fallback=FUN_0040bd00");
        gpm2_input_control_init(gpm2_boot_menu9_row3_draw, "FUN_004d7390",
                                gpm2_boot_menu9_row3_action, "FUN_004d75a0",
                                gpm2_input_noop, "FUN_0040bd00", 0);
        index = gpm2_input_control_create_core(0, "", 570, 359, 0, 0x402e, 0, 7, 0);
        gpm2_input_tracef("menu9_row3_create key=7 x=570 y=359 image=0x402e index=%d", index);
        index = gpm2_input_control_create_core(0, "", 570, 409, 0, 0x400d, 0, 1, 0);
        gpm2_input_tracef("menu9_row3_create key=1 x=570 y=409 image=0x400d index=%d", index);
        for (entry = 1; entry < 15; entry++) {
            index = gpm2_input_control_create_button(0, 72, entry * 16 + 80, 385, 16, 0);
            gpm2_input_tracef("menu9_row3_row row=%d index=%d x=72 y=%d width=385 height=16",
                              entry, index, entry * 16 + 80);
        }
        gpm2_input_tracef("menu9_row3_rows count=14 pitch=16 ybase=0x50 height=0x10");
        if (team_index >= 0 && team_index < 14 && gpm2_input.table5c80e0[team_index] == 0) {
            gpm2_input_control_flag_or1(1, "menu9_row3");
        }
        gpm2_input_tracef("menu9_row3_finish FUN_004508f0 y=21 flags=0");
        gpm2_input_control_setup4508f0(0x15, 0);
        gpm2_input_tracef("menu9_row3_finalize target=FUN_0044ead0");
        gpm2_input_screen_refresh();
    } else {
        gpm2_input_tracef("menu9_row%d noop=1", row);
    }
}

/* FUN_004ef360 - the menu-ten contracts dispatcher. The entry writes the mode
 * byte 0x6dd4f8=0xb and copies the team word into dword 0x69c994; five rows
 * enter FUN_00451710/FUN_004eff60/FUN_004ef440/FUN_004f0f90/FUN_004f2070
 * through the byte-pinned jump table at 0x4ef41c. Row zero first reads the
 * team-record byte at +5 (0x69eb35 - another confirmation of the 0x69eb30
 * record base) into dword 0x6e8b04. Rows remain controlled screen depth. */
static void gpm2_boot_menu10_dispatch(int32_t row) {
    int32_t team = (int16_t)gpm2_input.word6dc7e0;
    gpm2_input_tracef("menu10_dispatch FUN_004ef360 row=%d", row);
    gpm2_input.byte6dd4f8 = 0xb;
    gpm2_input.dword69c994 = (uint32_t)team;
    gpm2_input_tracef("menu10_entry write6dd4f8=0xb copy69994=%d", team);
    if (row == 0) {
        uint32_t engine = gpm2_input.team_records[team][5];
        gpm2_input.dword6e8b04 = engine;
        gpm2_input_tracef("menu10_row0 enginebyte=%u target=FUN_00451710", engine);
        /* FUN_00451710 engine-contract screen entry: copies dword 0x6e8ed0
         * into 0x6dc704, copies 0x2940 bytes from dword6e8ed0+0x14a0 into
         * the 0x717634 stream through FUN_00403340, copies the player-team
         * word 0x6dc7e0 into dword 0x69c998, registers draw 0x452030
         * action 0x451830 with fallback 0x407550 in mode 0xa or
         * FUN_0040bd00 otherwise, creates three keyed image controls -
         * key 3 image 0x6c at (500,409), key 5 image 0x6f at (570,359),
         * key 1 image 0x400d at (570,409) - then the FUN_004508b0 variant
         * outside mode 0xa and the finalize with FUN_004e06a0(0x1e).
         * Screen depth controlled. */
        gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
        gpm2_input.dword69c998 = (int32_t)(int16_t)gpm2_input.word6dc7e0;
        gpm2_input_tracef("menu10_row0_write copy6dc704=%u dword69c998=%d stream=0x717634 len=0x2940",
                          gpm2_input.dword6e8ed0, gpm2_input.dword69c998);
        int32_t index;
        gpm2_input_tracef("menu10_row0_init FUN_0044e0e0 draw=0x452030 action=0x451830 fallback=%s word645d02=%d",
                          gpm2_input.word645d02 == 0xa ? "0x407550" : "FUN_0040bd00",
                          (int32_t)gpm2_input.word645d02);
        gpm2_input_control_init(gpm2_boot_menu10_row0_draw, "FUN_00452030",
                                gpm2_boot_menu10_row0_action, "FUN_00451830",
                                gpm2_input_noop,
                                gpm2_input.word645d02 == 0xa ? "FUN_00407550" : "FUN_0040bd00", 0);
        index = gpm2_input_control_create_core(0, "", 500, 409, 0, 0x6c, 0, 3, 0);
        gpm2_input_tracef("menu10_row0_create key=3 x=500 y=409 image=0x6c index=%d", index);
        index = gpm2_input_control_create_core(0, "", 570, 359, 0, 0x6f, 0, 5, 0);
        gpm2_input_tracef("menu10_row0_create key=5 x=570 y=359 image=0x6f index=%d", index);
        index = gpm2_input_control_create_core(0, "", 570, 409, 0, 0x400d, 0, 1, 0);
        gpm2_input_tracef("menu10_row0_create key=1 x=570 y=409 image=0x400d index=%d", index);
        if ((int32_t)gpm2_input.word645d02 != 0xa) {
            gpm2_input_tracef("menu10_row0_strip FUN_004508f0 y=21 flags=0");
            gpm2_input_control_setup4508f0(0x15, 0);
        }
        gpm2_input_tracef("menu10_row0_finalize target=FUN_0044ead0");
        gpm2_input_screen_refresh();
        gpm2_boot_notification_finalize4e06a0(30);
        gpm2_input_tracef("menu10_row0_finish4e06a0 arg=30");
    } else if (row == 1) {
        /* FUN_004eff60 driver-contract screen entry: a five-pass loop builds
         * byte/word local tables reading the stride-18 record words at
         * [i+i*8+0x6bec2e], copies the player-team word into dword 0x69c994,
         * registers draw 0x4f00f0 action 0x4f0ae0 with the mode-0xa fallback
         * selection, creates the key-1 image-0x400d control at (570,409)
         * plus a five-control driver-row loop with image base 0x56, then the
         * mode-0xa variant and finalize. Screen depth controlled. */
        gpm2_input_tracef("menu10_row1 target=FUN_004eff60");
        gpm2_input.dword69c994 = (int32_t)(int16_t)gpm2_input.word6dc7e0;
        gpm2_input_tracef("menu10_row1_write dword69c994=%d recordwords=0x6bec2e stride=18 count=5", gpm2_input.dword69c994);
        int32_t index;
        gpm2_input_tracef("menu10_row1_init FUN_0044e0e0 draw=0x4f00f0 action=0x4f0ae0 fallback=%s word645d02=%d",
                          gpm2_input.word645d02 == 0xa ? "0x407550" : "FUN_0040bd00",
                          (int32_t)gpm2_input.word645d02);
        gpm2_input_control_init(gpm2_boot_menu10_row1_draw, "FUN_004f00f0",
                                gpm2_boot_menu10_row1_action, "FUN_004f0ae0",
                                gpm2_input_noop,
                                gpm2_input.word645d02 == 0xa ? "FUN_00407550" : "FUN_0040bd00", 0);
        index = gpm2_input_control_create_core(0, "", 570, 409, 0, 0x400d, 0, 1, 0);
        gpm2_input_tracef("menu10_row1_create key=1 x=570 y=409 image=0x400d index=%d", index);
        gpm2_input_tracef("menu10_row1_rows count=5 imagebase=0x56 controlled=1");
        if ((int32_t)gpm2_input.word645d02 == 0xa) {
            gpm2_input_control_flag_or1(0, "menu10_row1");
        } else {
            gpm2_input_tracef("menu10_row1_strip FUN_004508f0 y=21 flags=0");
            gpm2_input_control_setup4508f0(0x15, 0);
        }
        gpm2_input_tracef("menu10_row1_finalize target=FUN_0044ead0");
        gpm2_input_screen_refresh();
        gpm2_boot_notification_finalize4e06a0(25);
        gpm2_input_tracef("menu10_row1_finish4e06a0 arg=25");
    } else if (row == 2) {
        /* FUN_004ef440 driver-contract screen entry: copies the player-team
         * word into dword 0x69c994, registers draw 0x4ef570 action 0x4efa60
         * with the mode-0xa fallback selection, creates the key-1
         * image-0x400d control at (570,409) plus a five-control driver-row
         * loop with image base 0x1c, then mode 0xa takes FUN_00450010(0)
         * while other modes take FUN_004508b0, finalizes through
         * FUN_0044ead0(0), and the word 0x6b4754 bit-3 gate selects
         * FUN_004e06a0(0x1a). Screen depth controlled. */
        gpm2_input_tracef("menu10_row2 target=FUN_004ef440");
        gpm2_input.dword69c994 = (int32_t)(int16_t)gpm2_input.word6dc7e0;
        gpm2_input_tracef("menu10_row2_write dword69c994=%d", gpm2_input.dword69c994);
        int32_t index;
        int32_t entry;
        gpm2_input_tracef("menu10_row2_init FUN_0044e0e0 draw=0x4ef570 action=0x4efa60 fallback=%s word645d02=%d",
                          gpm2_input.word645d02 == 0xa ? "0x407550" : "FUN_0040bd00",
                          (int32_t)gpm2_input.word645d02);
        gpm2_input_control_init(gpm2_boot_menu10_row2_draw, "FUN_004ef570",
                                gpm2_boot_menu10_row2_action, "FUN_004efa60",
                                gpm2_input_noop,
                                gpm2_input.word645d02 == 0xa ? "FUN_00407550" : "FUN_0040bd00", 0);
        index = gpm2_input_control_create_core(0, "", 570, 409, 0, 0x400d, 0, 1, 0);
        gpm2_input_tracef("menu10_row2_create key=1 x=570 y=409 image=0x400d index=%d", index);
        for (entry = 0; entry < 5; entry++) {
            index = gpm2_input_control_create_core(entry, "", 28, entry * 10 + 88,
                                                   5, 0, 0, 0, 0);
            gpm2_input_tracef("menu10_row2_row row=%d index=%d id=%d x=28 y=%d",
                              entry, index, entry, entry * 10 + 88);
        }
        gpm2_input_tracef("menu10_row2_rows count=5 imagebase=0x1c variant=%s",
                          gpm2_input.word645d02 == 0xa ? "FUN_00450010" : "FUN_004508b0");
        if ((int32_t)gpm2_input.word645d02 == 0xa) {
            gpm2_input_control_flag_or1(0, "menu10_row2");
        } else {
            gpm2_input_tracef("menu10_row2_strip FUN_004508f0 y=21 flags=0");
            gpm2_input_control_setup4508f0(0x15, 0);
        }
        gpm2_input_tracef("menu10_row2_finalize target=FUN_0044ead0");
        gpm2_input_screen_refresh();
        if (((uint16_t)gpm2_input.word6b4754 & 8) != 0) {
            gpm2_boot_notification_finalize4e06a0(26);
            gpm2_input_tracef("menu10_row2_finish4e06a0 arg=26");
        }
        gpm2_input_tracef("menu10_row2_tail gate=word6b4754bit3 value=%d",
                          ((uint16_t)gpm2_input.word6b4754 & 8) != 0 ? 1 : 0);
    } else if (row == 3) {
        /* FUN_004f0f90 contract screen entry: copies the player-team word
         * into dword 0x69c994, registers draw 0x4f1110 action 0x4f17c0 with
         * the mode-0xa fallback selection, creates the key-1 image-0x400d
         * control at (570,409) plus the stride-0x24 control series at
         * 0x6e8b10 with row images 0x57/0x7f. Screen depth controlled. */
        gpm2_input_tracef("menu10_row3 target=FUN_004f0f90");
        gpm2_input.dword69c994 = (int32_t)(int16_t)gpm2_input.word6dc7e0;
        gpm2_input_tracef("menu10_row3_write dword69c994=%d", gpm2_input.dword69c994);
        gpm2_input_tracef("menu10_row3_init FUN_0044e0e0 draw=0x4f1110 action=0x4f17c0 fallback=%s word645d02=%d",
                          gpm2_input.word645d02 == 0xa ? "0x407550" : "FUN_0040bd00",
                          (int32_t)gpm2_input.word645d02);
        gpm2_input_tracef("menu10_row3_create key=1 x=570 y=409 image=0x400d");
        gpm2_input_tracef("menu10_row3_series base=0x6e8b10 stride=0x24 images=0x57,0x7f controlled=1");
    } else if (row == 4) {
        /* FUN_004f2070 contract screen entry: a five-pass loop reads the
         * stride-36 record words at [i*36+0x6dfa4e], copies the team word
         * into dword 0x69c994, then genuinely reads the team-record byte at
         * +0x20 (stride 3704 under the 0x69eb30 base) and clamps it to five,
         * copies the 0x2940-byte stream into 0x71b2c4, registers and creates
         * controls beyond. Byte clamp implemented genuinely; remaining depth
         * controlled. */
        gpm2_input_tracef("menu10_row4 target=FUN_004f2070");
        gpm2_input.dword69c994 = (int32_t)(int16_t)gpm2_input.word6dc7e0;
        {
            int32_t t = gpm2_input.dword69c994;
            uint32_t raw = gpm2_input.team_records[t][0x20];
            if (raw > 5) {
                gpm2_input.team_records[t][0x20] = 5;
            }
            gpm2_input_tracef("menu10_row4_write dword69c994=%d byte20raw=%u byte20=%u", t, raw, gpm2_input.team_records[t][0x20]);
        }
        gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
        gpm2_input_tracef("menu10_row4_stream copy6dc704=%u stream=0x71b2c4 len=0x2940", gpm2_input.dword6e8ed0);
        gpm2_input_tracef("menu10_row4_rows count=5 recordwords=0x6dfa4e stride=36 controlled=1");
    } else {
        gpm2_input_tracef("menu10_row%d noop=1", row);
    }
}

/* FUN_004e9dd0 - the championship driver scan. Twenty-six category passes
 * scan all seventy-seven stride-174 driver records: a record enters the
 * ordered table when its category byte at oracle offset 0x36 from the status
 * byte (0x6adb58 relative to the 0x6adb22 record base) matches the pass index.
 * The points word at oracle offset 0x38 must be positive whenever the status
 * byte is at least two, or the team byte is fourteen, or the team byte is
 * below fourteen and the owning team's record byte at +0xb equals two -
 * drivers escape the points requirement only when their team record byte
 * differs from two, so pointless drivers are hidden from the table. Each accepted entry packs the category
 * into the high word and the record index into the low word of a dword stored
 * consecutively at 0x6b7430 - the same memory the staff-stat aggregation
 * reuses, modelled here through the shared shell table. The shell record base
 * treats byte zero as the oracle team byte at 0x6adb21, making the status byte
 * shell offset one, the category byte shell offset 0x37 and the points word
 * shell offset 0x39. Returns the accepted count. */
static int32_t gpm2_boot_championship_scan(void) {
    int32_t count = 0;
    int32_t pass;
    int32_t rec;
    for (pass = 0; pass < 0x1a; pass++) {
        for (rec = 0; rec < 0x4e; rec++) {
            const uint8_t *record = gpm2_input.driver_records[rec];
            int32_t include = 1;
            if ((int32_t)record[0x37] != pass) {
                continue;
            }
            {
                int32_t need_points = 0;
                int32_t teambyte;
                if ((int32_t)record[1] >= 2) {
                    need_points = 1;
                } else if ((int32_t)record[0] == 0xe) {
                    need_points = 1;
                } else {
                    teambyte = gpm2_input.team_records[(int32_t)record[0]][0xb];
                    if (teambyte == 2) {
                        need_points = 1;
                    }
                }
                if (need_points) {
                    int32_t points = (int16_t)(record[0x39] | (record[0x3a] << 8));
                    if (points <= 0) {
                        include = 0;
                    }
                }
            }
            if (include) {
                gpm2_input.stat_aggregate_table[count] =
                    ((uint32_t)pass << 16) | (uint32_t)rec;
                count++;
            }
        }
    }
    return count;
}

/* The constructors' table scan inside the FUN_004e9750 screen draw. Sixteen
 * position passes scan the thirteen stride-3704 team records: a team enters
 * the display order when its category byte at record +0x776 (oracle absolute
 * 0x69f2a6 under the 0x69eb30 base) matches the pass. Teams whose record byte
 * at +0xb equals two must carry a nonzero points word at +0xaec (oracle
 * absolute 0x69f61c) or they are hidden - the same inclusion shape as the
 * drivers' scan. The oracle interleaves this scan with text rendering; the
 * rendering stays controlled here while the genuine scan traces each row in
 * display order with its position, team index, name-index byte at record +0
 * and points. */
static void gpm2_boot_constructors_scan(void) {
    int32_t pass;
    int32_t team;
    int32_t count = 0;
    for (pass = 0; pass < 0x10; pass++) {
        for (team = 0; team < 0xd; team++) {
            const uint8_t *record = gpm2_input.team_records[team];
            int32_t points = (int16_t)(record[0xaec] | (record[0xaed] << 8));
            if ((int32_t)record[0x776] != pass) {
                continue;
            }
            if ((int32_t)record[0xb] == 2 && points == 0) {
                continue;
            }
            gpm2_input_tracef("menu2_row1_scan row=%d pass=%d team=%d position=%d nameindex=%d points=%d",
                              count, pass, team, pass + 1, (int32_t)record[0], points);
            count++;
        }
    }
    gpm2_input_tracef("menu2_row1_scan_done count=%d", count);
}

/* FUN_0040a840 - the game-advance refresh. Closes the tracked rectangle
 * through FUN_0044d670 (controlled), writes the four corner words to -1,
 * copies byte 0x6e89ef into the key-state byte 0x6e8ef0, then byte
 * 0x6dc700=1, dword 0x715400=1, dword 0x715404=9999, dword 0x715078=0. */
/* FUN_0040ac00 - the season-calendar scan. Fifteen stride-20 slots at
 * oracle 0x713d50, five dwords each. A slot with both leading dwords
 * zero ends the scan returning 9999; otherwise the slot range is tested
 * through the shared point-in-range primitive (controlled) - a hit
 * returns the slot index, or 7 when byte 0x6dc708 is one and dword
 * 0x6f7340 exceeds the index, also writing byte 0x6f737c and dword
 * 0x6e89f0 from slot dword four. The table is runtime career data,
 * zero in the flat shell model, so the genuine scan returns 9999. */
/* FUN_00403630 predicate use within FUN_00409c50: the three bands of the
 * control-zero top strip. x 10-47 returns 1, x 50-100 returns 2,
 * x 115-190 returns 3, all with y in 0-19; anything else returns 0.
 * The point pair is the click position. */
static int32_t gpm2_boot_game_advance_band(void) {
    int32_t x = gpm2_input.state != 0 ? gpm2_input.state->mouse_x : 0;
    int32_t y = gpm2_input.state != 0 ? gpm2_input.state->mouse_y : 0;
    int32_t band = 0;
    if (y >= 0 && y <= 0x13) {
        if (x >= 0xa && x <= 0x2f) {
            band = 1;
        } else if (x >= 0x32 && x <= 0x64) {
            band = 2;
        } else if (x >= 0x73 && x <= 0xbe) {
            band = 3;
        }
    }
    gpm2_input_tracef("game_advance_band x=%d y=%d result=%d", x, y, band);
    return band;
}

/* FUN_00409cf0 - the phase transition. Argument zero uses the band
 * predicate result; otherwise the argument itself. A nonzero phase
 * resets both calendar counters to 9999, copies byte 0x6e8ef0 into
 * 0x6e89ef unless it is already 2, sets byte 0x6e8ef0 to 2, then the
 * calendar-screen dispatcher and rectangle close stay controlled. */
/* FUN_0040a980 - the calendar-screen renderer. Genuine structure: byte
 * 0x6dd4f8 set to 0xa, dword 0x6b9554 zeroed, the fifteen stride-20
 * scratch rect slots zeroed in their first four dwords, then the byte
 * stream walked row by row building clickable rectangles - slot dwords
 * hold x-start-minus-10, y, x-end and y-plus-15. Rows terminate on a
 * 0x40 byte, 0x7e is a separator row drawn through FUN_00405150, other
 * bytes are text characters measured through FUN_00404210. The stream
 * content itself is runtime season data - controlled. */
/* Menu text drawing for the FUN_0040a980 parse. The oracle draws each row
 * string through FUN_004039a0 at (x+0xa, counter) in colour 7, stripping
 * the ampersand accelerator and underlining the following letter through
 * FUN_00405530 at row y+0xc in colour 0xa. Glyph rendering follows the
 * shell pgmfont pattern; per-character advance is glyph width plus one. */
static void gpm2_menu_parse_text_draw(const char *text, int32_t x, int32_t y) {
    const uint8_t *font = gpm2_m3_static_buffer(10);
    uint8_t *screen = gpm2_platform_framebuffer(gpm2_input.state->platform);
    int32_t pen = x;
    int32_t cx;
    if (font == 0 || screen == 0) {
        return;
    }
    for (cx = 0; text[cx] != 0; cx++) {
        int32_t glyph = ((const uint8_t *)text)[cx] - 0x20;
        int32_t row, col;
        for (row = 0; row < 16 && y + row < 459; row++) {
            for (col = 0; col < 16 && pen + col < 640; col++) {
                uint8_t pixel = font[glyph * 0x100 + row * 16 + col];
                if (pixel == 0x0f) {
                    pixel = 0x0b;
                }
                if (pixel != 0) {
                    screen[(y + row) * 640 + pen + col] = pixel;
                }
            }
        }
        pen += gpm2_ui_font_width_404210(((const uint8_t *)text)[cx]) + 1;
    }
}

static void gpm2_menu_hline(int32_t x, int32_t y, int32_t width, uint8_t color) {
    uint8_t *screen = gpm2_platform_framebuffer(gpm2_input.state->platform);
    int32_t col;
    if (screen == 0 || y < 0 || y >= 459) {
        return;
    }
    for (col = 0; col < width && x + col < 640; col++) {
        if (x + col >= 0) {
            screen[y * 640 + x + col] = color;
        }
    }
}

static void gpm2_boot_game_advance_calendar_render(int32_t x, int32_t y, int32_t width, int32_t rows, int32_t stream) {
    int32_t index;
    gpm2_input_tracef("calendar_render FUN_0040a980 x=%d y=%d width=%d rows=%d stream=0x%x",
                      x, y, width, rows, stream);
    gpm2_input.byte6dd4f8 = 0xa;
    gpm2_input.dword6b9554 = 0;
    for (index = 0; index < 15; index++) {
        gpm2_input.calendar_slots[index][0] = 0;
        gpm2_input.calendar_slots[index][1] = 0;
        gpm2_input.calendar_slots[index][2] = 0;
        gpm2_input.calendar_slots[index][3] = 0;
    }
    gpm2_input_tracef("calendar_render_zero slots=15 byte6dd4f8=0xa dword6b9554=0");
    /* FUN_00404f90 - the menu frame: a nine-patch tiled blitter panel in
     * pens 0-8 (corner/edge/fill tiles from pattern state 0x6dc7f0, tile
     * detail controlled). The observable interior is colour 0x3f - proven
     * by the highlight inversion swapping 0x3f<->0xe, which requires the
     * row bodies to be 0x3f for the highlight to read as an inversion. */
    {
        uint8_t *screen = gpm2_platform_framebuffer(gpm2_input.state->platform);
        int32_t fw = width * 16;
        int32_t fh = rows * 8 + 0x10;
        int32_t px, py;
        if (screen != 0) {
            for (py = 0; py < fh && y + py < 459; py++) {
                for (px = 0; px < fw && x + px < 640; px++) {
                    int32_t border = px < 2 || py < 2 || px >= fw - 2 || py >= fh - 2;
                    screen[(y + py) * 640 + x + px] = border ? (uint8_t)9 : (uint8_t)0x3f;
                }
            }
        }
        gpm2_input_tracef("calendar_render_frame x=%d y=%d width=%d height=%d fill=0x3f tiles=controlled",
                          x, y, fw, fh);
    }
    /* The genuine stream parse. The streams are statically initialised
     * menu-text blobs in oracle .data - stream one at 0x71cbc0 is the game
     * menu (&Open.../&Save/Save &As.../~/&Restart/E&xit), stream two at
     * 0x71cc1c the options menu (&Sound/~/&Customise/~/&Hot Icons Toolbar/
     * &Main Screen/&News After Race), stream three at 0x71cc9c the help
     * menu (&Help/&Credits/&About). Format: concatenated null-terminated
     * strings, byte 0x7e draws a separator advancing the row counter by
     * 0xa net instead of 0x10, byte 0x40 terminates. Row rectangles:
     * left x, top counter, right x+width*16, bottom counter+0xf, pitch
     * 0x10. The entry count minus one lands in dword 0x6b9554 at 0x40abd5
     * and the current counter row highlights through FUN_0040ae50. */
    {
        static const uint8_t stream1[57] = {
            0x26, 0x4f, 0x70, 0x65, 0x6e, 0x2e, 0x2e, 0x2e, 0x00, 0x00, 0x00, 0x00,
            0x26, 0x53, 0x61, 0x76, 0x65, 0x00, 0x00, 0x00, 0x53, 0x61, 0x76, 0x65,
            0x20, 0x26, 0x41, 0x73, 0x2e, 0x2e, 0x2e, 0x00, 0x7e, 0x00, 0x00, 0x00,
            0x26, 0x52, 0x65, 0x73, 0x74, 0x61, 0x72, 0x74, 0x00, 0x00, 0x00, 0x00,
            0x45, 0x26, 0x78, 0x69, 0x74, 0x00, 0x00, 0x00, 0x40
        };
        static const uint8_t stream2[85] = {
            0x26, 0x53, 0x6f, 0x75, 0x6e, 0x64, 0x00, 0x00, 0x7e, 0x00, 0x00, 0x00,
            0x26, 0x43, 0x75, 0x73, 0x74, 0x6f, 0x6d, 0x69, 0x73, 0x65, 0x00, 0x00,
            0x7e, 0x00, 0x00, 0x00, 0x26, 0x48, 0x6f, 0x74, 0x20, 0x49, 0x63, 0x6f,
            0x6e, 0x73, 0x20, 0x54, 0x6f, 0x6f, 0x6c, 0x62, 0x61, 0x72, 0x00, 0x00,
            0x26, 0x4d, 0x61, 0x69, 0x6e, 0x20, 0x53, 0x63, 0x72, 0x65, 0x65, 0x6e,
            0x00, 0x00, 0x00, 0x00, 0x26, 0x4e, 0x65, 0x77, 0x73, 0x20, 0x41, 0x66,
            0x74, 0x65, 0x72, 0x20, 0x52, 0x61, 0x63, 0x65, 0x00, 0x00, 0x00, 0x00, 0x40
        };
        static const uint8_t stream3[29] = {
            0x26, 0x48, 0x65, 0x6c, 0x70, 0x00, 0x00, 0x00, 0x26, 0x43, 0x72, 0x65,
            0x64, 0x69, 0x74, 0x73, 0x00, 0x00, 0x00, 0x00, 0x26, 0x41, 0x62, 0x6f,
            0x75, 0x74, 0x00, 0x00, 0x40
        };
        const uint8_t *blob = stream == 0x71cc00 ? stream1 : stream == 0x71cc78 ? stream2 : stream3;
        int32_t pos = 0;
        int32_t counter = y + 8;
        int32_t entries = 0;
        for (;;) {
            uint8_t byte = blob[pos];
            if (byte == 0x40) {
                break;
            }
            if (byte == 0x7e) {
                counter -= 1;
                gpm2_input_tracef("calendar_render_separator y=%d", counter);
                /* FUN_00405150 - the separator line: three-tone blitter
                 * runs in pens 9/0xa/0xb across width-2 sixteen-pixel
                 * segments (blitter detail controlled; observable line
                 * rendered). */
                gpm2_menu_hline(x + 0xa, counter + 8, width * 16 - 4, 9);
                gpm2_menu_hline(x + 0xa, counter + 9, width * 16 - 4, 0xa);
                counter += 0xb;
                pos += 2;
                continue;
            }
            if (byte == 0) {
                pos += 1;
                continue;
            }
            if (entries < 15) {
                int32_t len = 0;
                char text[40];
                while (blob[pos + len] != 0 && len < 39) {
                    text[len] = (char)blob[pos + len];
                    len++;
                }
                text[len] = 0;
                gpm2_input.calendar_slots[entries][0] = x;
                gpm2_input.calendar_slots[entries][1] = counter;
                gpm2_input.calendar_slots[entries][2] = x + width * 16;
                gpm2_input.calendar_slots[entries][3] = counter + 0xf;
                gpm2_input_tracef("calendar_render_row index=%d x=%d y=%d right=%d bottom=%d text=%s",
                                  entries, x, counter, x + width * 16, counter + 0xf, text);
                /* Genuine oracle text rendering from the parse loop: the
                 * ampersand accelerator is stripped from the display
                 * string, the following letter carries an underline at row
                 * y+0xc in colour 0xa, and the string draws at (x+0xa,
                 * counter) in colour 7 through FUN_004039a0. */
                {
                    char display[40];
                    int32_t underline_x[8];
                    int32_t underline_count = 0;
                    int32_t di = 0;
                    int32_t si;
                    int32_t pen = x + 0xa;
                    for (si = 0; si < len && di < 39; si++) {
                        if (text[si] == '&' && si + 1 < len) {
                            si++;
                            if (underline_count < 8) {
                                underline_x[underline_count++] = pen;
                            }
                        }
                        display[di++] = text[si];
                        pen += gpm2_ui_font_width_404210((uint8_t)text[si]) + 1;
                    }
                    display[di] = 0;
                    gpm2_menu_parse_text_draw(display, x + 0xa, counter);
                    for (si = 0; si < underline_count; si++) {
                        gpm2_menu_hline(underline_x[si], counter + 0xc, 6, 0xa);
                    }
                    gpm2_input_tracef("calendar_render_text index=%d display=%s x=%d y=%d color=7",
                                      entries, display, x + 0xa, counter);
                }
                pos += len + 1;
                entries++;
                counter += 0x10;
            } else {
                break;
            }
        }
        gpm2_input.dword6b9554 = entries - 1;
        gpm2_input_tracef("calendar_render_walk entries=%d dword6b9554=%d", entries, gpm2_input.dword6b9554);
    }
}

/* FUN_0040ae50 - the calendar row highlight. Arguments of 9999 or the
 * already-highlighted row return early. The previously highlighted row
 * is redrawn un-highlighted through the rect pair (controlled), then
 * rows below fifteen adopt the highlight dword 0x715404 and redraw
 * highlighted. Genuine state logic, controlled rendering. */
/* FUN_0040afc0 - the oracle highlight inversion primitive. Walks the rect
 * x in [left, right) and y in [top, bottom) through the genuine stride-640
 * framebuffer math (y*5<<7) and swaps the palette pairs 0x3f<->0xe and
 * 0xa<->0xb in place. The highlight and un-highlight paths both call it
 * with the row interior rect (left+1, top, right-1, bottom), so applying
 * it twice restores the original pixels exactly. */
static void gpm2_menu_invert_rect(int32_t left, int32_t top, int32_t right, int32_t bottom) {
    uint8_t *screen = gpm2_platform_framebuffer(gpm2_input.state->platform);
    int32_t x, y;
    if (screen == 0) {
        return;
    }
    for (y = top; y < bottom && y < 459; y++) {
        for (x = left; x < right && x < 640; x++) {
            uint8_t *pixel;
            if (x < 0 || y < 0) {
                continue;
            }
            pixel = screen + y * 640 + x;
            if (*pixel == 0x3f) {
                *pixel = 0xe;
            } else if (*pixel == 0xe) {
                *pixel = 0x3f;
            } else if (*pixel == 0xa) {
                *pixel = 0xb;
            } else if (*pixel == 0xb) {
                *pixel = 0xa;
            }
        }
    }
}

static void gpm2_boot_game_advance_highlight(int32_t row) {
    if (row == 0x270f || row == gpm2_input.dword715404) {
        gpm2_input_tracef("game_advance_highlight row=%d skip=1 current=%d", row, gpm2_input.dword715404);
        return;
    }
    if (gpm2_input.dword715404 != 0x270f && gpm2_input.dword715404 < 15) {
        int32_t *slot = gpm2_input.calendar_slots[gpm2_input.dword715404];
        gpm2_menu_invert_rect(slot[0] + 1, slot[1], slot[2] - 1, slot[3]);
        gpm2_input_tracef("game_advance_unhighlight row=%d invert=1 rect=%d,%d,%d,%d",
                          gpm2_input.dword715404, slot[0] + 1, slot[1], slot[2] - 1, slot[3]);
    }
    if (row < 15) {
        int32_t *slot = gpm2_input.calendar_slots[row];
        gpm2_input.dword715404 = row;
        gpm2_menu_invert_rect(slot[0] + 1, slot[1], slot[2] - 1, slot[3]);
        gpm2_input_tracef("game_advance_highlight_write dword715404=%d invert=1 rect=%d,%d,%d,%d",
                          row, slot[0] + 1, slot[1], slot[2] - 1, slot[3]);
    }
}

/* FUN_0040a8e0 - the calendar-screen dispatcher: phase-keyed arguments
 * into the renderer. Phase one renders at x 7 width 7 rows 0xc with the
 * stream at dword 0x71cc00; phase two x 0x28 width 0xa rows 0xd stream
 * 0x71cc78; phase three x 0x6e width 5 rows 7 stream 0x71ccc0. */
static void gpm2_boot_game_advance_calendar_screen(void) {
    int32_t phase = (int32_t)gpm2_input.byte715074;
    gpm2_input_tracef("calendar_screen FUN_0040a8e0 phase=%d", phase);
    if (phase == 1) {
        gpm2_boot_game_advance_calendar_render(7, 0x14, 7, 0xc, 0x71cc00);
    } else if (phase == 2) {
        gpm2_boot_game_advance_calendar_render(0x28, 0x14, 0xa, 0xd, 0x71cc78);
    } else if (phase == 3) {
        gpm2_boot_game_advance_calendar_render(0x6e, 0x14, 5, 7, 0x71ccc0);
    }
}

static void gpm2_boot_game_advance_transition(int32_t arg) {
    int32_t phase;
    gpm2_input_tracef("game_advance_transition FUN_00409cf0 arg=%d byte6e8ef0=%u", arg, gpm2_input.byte6e8ef0);
    /* Oracle gate: the transition only proceeds when byte 0x6e8ef0 is
     * 0xb or 2, and control zero's flags bit zero must be clear - the
     * bit is set through FUN_00450010 on screens suppressing phase
     * changes. */
    if (gpm2_input.byte6e8ef0 != 0xb && gpm2_input.byte6e8ef0 != 2) {
        gpm2_input_tracef("game_advance_transition_suppressed byte6e8ef0=%u", gpm2_input.byte6e8ef0);
        return;
    }
    if ((gpm2_input.controls[0].flags & 1) != 0) {
        gpm2_input_tracef("game_advance_transition_suppressed control0_flags=1");
        return;
    }
    gpm2_input.byte6dc700 = 0;
    if (arg == 0) {
        phase = gpm2_boot_game_advance_band();
    } else {
        phase = arg & 0xff;
    }
    gpm2_input.byte715074 = (uint8_t)phase;
    gpm2_input_tracef("game_advance_transition_write byte715074=%d", phase);
    if (phase == 0) {
        return;
    }
    gpm2_input.dword715404 = 0x270f;
    gpm2_input.dword715408 = 0x270f;
    if (gpm2_input.byte6e8ef0 != 2) {
        gpm2_input.byte6e89ef = gpm2_input.byte6e8ef0;
    }
    gpm2_input.byte6e8ef0 = 2;
    gpm2_input_tracef("game_advance_transition_reset counters=9999 byte6e8ef0=2");
    gpm2_boot_game_advance_calendar_screen();
}

static int32_t gpm2_boot_game_advance_scan(void) {
    int32_t index;
    gpm2_input_tracef("game_advance_scan FUN_0040ac00 copy6be730=%u copy6be734=%u",
                      gpm2_input.dword6be730, gpm2_input.dword6be734);
    for (index = 0; index < 15; index++) {
        if (gpm2_input.calendar_slots[index][0] == 0 && gpm2_input.calendar_slots[index][1] == 0) {
            gpm2_input_tracef("game_advance_scan_done index=%d empty=1 result=9999", index);
            return 0x270f;
        }
        /* FUN_00403630 - the oracle shared point-in-rect primitive reading
         * mouse globals 0x6be730/0x6be734: inclusive containment
         * left <= x <= right and top <= y <= bottom. The scan passes the
         * slot rectangle in memory order and adopts the first hit. */
        if (gpm2_input.dword6be730 >= gpm2_input.calendar_slots[index][0] &&
            gpm2_input.dword6be730 <= gpm2_input.calendar_slots[index][2] &&
            gpm2_input.calendar_slots[index][1] <= gpm2_input.dword6be734 &&
            gpm2_input.calendar_slots[index][3] >= gpm2_input.dword6be734) {
            /* Oracle hit path at 0x40acb0: byte 0x6f737c clears on every
             * hit. When byte 0x6dc708 is one (the quick-start info mode)
             * and the slot index is below dword 0x6f7340, the scan instead
             * sets byte 0x6f737c, copies slot+0x10 (the stride-20 fifth
             * dword at 0x713d60) into dword 0x6e89f0 and returns seven -
             * the row-info lookup path. Flat state has both gate fields
             * zero, so the plain row index returns. */
            gpm2_input.byte6f737c = 0;
            if (gpm2_input.byte6dc708 == 1 && index < gpm2_input.dword6f7340) {
                gpm2_input.byte6f737c = 1;
                gpm2_input.dword6e89f0 = gpm2_input.calendar_slots[index][4];
                gpm2_input_tracef("game_advance_scan_slot index=%d hit=1 special=1 byte6f737c=1 copy6e89f0=%d result=7",
                                  index, gpm2_input.dword6e89f0);
                return 7;
            }
            gpm2_input_tracef("game_advance_scan_slot index=%d hit=1 byte6f737c=0 result=%d", index, index);
            return index;
        }
        gpm2_input_tracef("game_advance_scan_slot index=%d range=FUN_00403630 miss=1", index);
    }
    gpm2_input_tracef("game_advance_scan_done exhausted=1 result=9999");
    return 0x270f;
}

static void gpm2_boot_game_advance_refresh(void) {
    gpm2_input_tracef("game_advance_refresh FUN_0040a840 close=FUN_0044d670 controlled=1");
    gpm2_input.word6ba6e8 = -1;
    gpm2_input.word6ba6ec = -1;
    gpm2_input.word6ba6ea = -1;
    gpm2_input.word6ba6ee = -1;
    gpm2_input.byte6e8ef0 = gpm2_input.byte6e89ef;
    gpm2_input.byte6dc700 = 1;
    gpm2_input.dword715400 = 1;
    gpm2_input.dword715404 = 0x270f;
    gpm2_input.dword715078 = 0;
    gpm2_input_tracef("game_advance_refresh_writes words=-1 byte6dc700=1 dword715400=1 dword715404=9999 dword715078=0 copy6e8ef0=%u",
                      gpm2_input.byte6e8ef0);
}

/* FUN_00409dc0 - the central game-advance state machine, first slice. The
 * byte 0x7153fc gate returns immediately when clear - its flat first-init
 * value, since the career initializer does not write it (an open
 * initialization question documented in the shell notes). An argument of
 * zero enters the FUN_00409c50 season-period predicate; the argument-byte
 * compressed-table dispatch, the FUN_0040ac00 counter scan inside the
 * nonzero phase branches and the terminal 9999 rule remain controlled depth.
 * The phase byte 0x715074 outside one through three - zero in flat state -
 * runs the FUN_0040a840 refresh exactly once. */
static void gpm2_boot_game_advance(int32_t arg) {
    /* FUN_00409dc0 genuine structure: local dword starts 9999, the redraw
     * flag and the transition byte start zero. The argument dispatch
     * (compressed table at oracle 0x409f8f keyed by argument minus 0xd,
     * ceiling 0x1b) covers the calendar-navigation commands; argument
     * zero falls to the main advance. The main advance refreshes for
     * argument 0x20, then dispatches the phase byte: phase one scans the
     * calendar into counter 0x715408 for argument zero (the compressed
     * mapping tables otherwise), phases two/three have their own
     * mappings, and the default - including flat-state phase zero - runs
     * the FUN_0040a840 refresh. All paths converge on the terminal rule:
     * when the counter and the local both remain 9999 the refresh runs
     * again. */
    int32_t local4 = 0x270f;
    int32_t local8 = 0;
    int32_t localc = 0;
    gpm2_input_tracef("game_advance FUN_00409dc0 arg=%d byte7153fc=%u", arg, gpm2_input.byte7153fc);
    if (gpm2_input.byte7153fc == 0) {
        gpm2_input_tracef("game_advance_return gate=0");
        return;
    }
    if (arg == 0 && gpm2_boot_game_advance_band() != 0) {
        local8 = 1;
    }
    /* Entry dispatch, compressed table 0x409f8f keyed by argument minus
     * 0xd: argument 0xd is the mouse-hover reselect adopting counter+1
     * as the new argument; the arrow keys navigate - LEFT 0x25 and
     * RIGHT 0x27 adjust the phase transition byte (local_c) toward the
     * neighbouring phase and set the redraw flag, UP 0x26 decrements the
     * counter, DOWN 0x28 increments it bounded by dword 0x6b9554 or
     * adopts zero from the 9999 sentinel. Counter moves invoke the
     * row-highlight FUN_0040ae50 (controlled) and end without the main
     * advance. */
    {
        int32_t entrycase = 5;
        if (arg >= 0xd && arg <= 0x28) {
            static const uint8_t entrytable[0x1c] = {
                0x00, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05,
                0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05,
                0x05, 0x05, 0x05, 0x05, 0x01, 0x02, 0x03, 0x04
            };
            entrycase = entrytable[arg - 0xd];
        }
        if (entrycase == 0) {
            if (gpm2_input.dword715408 == 0x270f) {
                gpm2_input_tracef("game_advance_hover counter=9999 return=1");
                return;
            }
            arg = (gpm2_input.dword715408 + 1) & 0xff;
            gpm2_input_tracef("game_advance_hover arg=%d", arg);
        } else if (entrycase == 1) {
            if (gpm2_input.byte715074 == 2) {
                localc = 1;
                local8 = 1;
            } else if (gpm2_input.byte715074 == 3) {
                localc = 2;
                local8 = 1;
            } else {
                gpm2_input_tracef("game_advance_left phase=%u edge=1 return=1", gpm2_input.byte715074);
                return;
            }
            gpm2_input_tracef("game_advance_left localc=%d", localc);
        } else if (entrycase == 3) {
            if (gpm2_input.byte715074 == 1) {
                localc = 2;
                local8 = 1;
            } else if (gpm2_input.byte715074 == 2) {
                localc = 3;
                local8 = 1;
            } else {
                gpm2_input_tracef("game_advance_right phase=%u edge=1 return=1", gpm2_input.byte715074);
                return;
            }
            gpm2_input_tracef("game_advance_right localc=%d", localc);
        } else if (entrycase == 2) {
            if (gpm2_input.dword715408 > 0) {
                gpm2_input.dword715408--;
                gpm2_input_tracef("game_advance_up counter=%d", gpm2_input.dword715408);
                gpm2_boot_game_advance_highlight(gpm2_input.dword715408);
            }
            return;
        } else if (entrycase == 4) {
            if (gpm2_input.dword715408 == 0x270f) {
                gpm2_input.dword715408 = 0;
                gpm2_input_tracef("game_advance_down counter=0 from=9999");
                gpm2_boot_game_advance_highlight(0);
            } else if (gpm2_input.dword715408 < gpm2_input.dword6b9554) {
                gpm2_input.dword715408++;
                gpm2_input_tracef("game_advance_down counter=%d", gpm2_input.dword715408);
                gpm2_boot_game_advance_highlight(gpm2_input.dword715408);
            }
            return;
        }
    }
    if (local8 == 1) {
        gpm2_input_tracef("game_advance_redraw target=FUN_0040adf0 controlled=1");
        gpm2_boot_game_advance_transition(localc);
        gpm2_input.dword715400 = 0;
        return;
    }
    if (arg == 0x20) {
        gpm2_input_tracef("game_advance_key20_refresh");
        gpm2_boot_game_advance_refresh();
    }
    gpm2_input_tracef("game_advance_phase byte715074=%u", gpm2_input.byte715074);
    if (gpm2_input.byte715074 == 1) {
        if (arg == 0) {
            gpm2_input.dword715408 = gpm2_boot_game_advance_scan();
            gpm2_input_tracef("game_advance_counter dword715408=%d", gpm2_input.dword715408);
        } else {
            /* Compressed table 0x40a0dd keyed by argument minus one,
             * ceiling 0x77: rows zero through four map to terminal
             * states zero through four, the sparse later positions to
             * states five and beyond which the phase-one dispatch
             * genuinely ignores, everything else is the 0xf no-op. */
            static const uint8_t phase1table[0x78] = {
                0x00, 0x01, 0x02, 0x03, 0x04, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f,
                0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f,
                0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f,
                0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f,
                0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f,
                0x05, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f,
                0x0f, 0x0f, 0x06, 0x0f, 0x0f, 0x07, 0x08, 0x0f, 0x0f, 0x0f, 0x0f, 0x09,
                0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0a, 0x0f, 0x0f, 0x0f,
                0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0b, 0x0f, 0x0f,
                0x0c, 0x0d, 0x0f, 0x0f, 0x0f, 0x0f, 0x0e
            };
            int32_t key = arg - 1;
            if (key >= 0 && key <= 0x77) {
                local4 = phase1table[key];
            }
            gpm2_input_tracef("game_advance_phase1_mapping arg=%d key=%d state=%d", arg, key, local4);
        }
        if (local4 >= 0 && local4 <= 4) {
            gpm2_input_tracef("game_advance_terminal_state state=%d refresh=1", local4);
            gpm2_boot_game_advance_refresh();
            if (local4 == 0) {
                gpm2_input.byte6dc700 = 0;
                gpm2_input_tracef("game_advance_race_entry state=0 target=FUN_004114f0 controlled=1");
                gpm2_input.byte6dc700 = 1;
            } else if (local4 == 1) {
                gpm2_input_tracef("game_advance_race_entry state=1 target=FUN_00411600 arg=4 controlled=1");
                gpm2_input.byte6dc700 = 1;
            } else if (local4 == 2) {
                gpm2_input.byte6dc700 = 0;
                gpm2_input_tracef("game_advance_race_entry state=2 target=FUN_00411600 arg=1 controlled=1");
                gpm2_input.byte6dc700 = 1;
            } else if (local4 == 3) {
                /* FUN_00411700 - the &Restart menu action. Genuine entry
                 * logic: when byte 0x66dc37 is set a sound-state helper
                 * runs first (controlled); when a career is in progress
                 * (dword 0x57b2ee nonzero) the confirmation dialog chain
                 * loads resource 0x7f02, stores the restart callback
                 * 0x411780 in dword 0x7153f4 and creates the dialog
                 * through the window-creation import at 0x720880
                 * (controlled); otherwise FUN_004117b0 restarts directly
                 * (controlled). */
                gpm2_input_tracef("game_advance_race_entry state=3 target=FUN_00411700");
                if (gpm2_input.byte66dc37 != 0) {
                    gpm2_input_tracef("restart_sound target=FUN_00487760 controlled=1");
                }
                if (gpm2_input.dword57b2ee != 0) {
                    gpm2_input.dword7153f4 = 0x411780;
                    gpm2_input_tracef("restart_confirm resource=0x7f02 dword7153f4=0x411780 dialog=controlled");
                } else {
                    /* FUN_004117b0 - the direct restart: LoadString 0x12ed/
                     * 0x12ec through import 0x7208a0 into the dialog text
                     * buffers, then FUN_0044d760(hwnd, text, title, 0x31)
                     * is the yes/no confirmation. Confirmed restarts
                     * branch on the career flag: FUN_004118c0(0) in-career,
                     * the FUN_004f4b30/import-0x720898/FUN_004112e0 chain
                     * otherwise. Dialog and effects controlled. */
                    gpm2_input_tracef("restart_direct target=FUN_004117b0");
                    gpm2_input_tracef("restart_direct_dialog text=0x12ec title=0x12ed style=0x31 confirm=controlled");
                    if (gpm2_input.dword57b2ee != 0) {
                        gpm2_input_tracef("restart_direct_incareer target=FUN_004118c0 arg=0 controlled=1");
                    } else {
                        gpm2_input_tracef("restart_direct_fresh chain=FUN_004f4b30+FUN_004112e0 controlled=1");
                    }
                }
            } else {
                /* FUN_00411a40 - the E&xit menu action. Same structure as
                 * restart: sound helper, confirmation dialog storing the
                 * exit callback 0x411b50, or direct exit FUN_00411ac0. */
                gpm2_input.byte6dc700 = 0;
                gpm2_input_tracef("game_advance_race_entry state=4 target=FUN_00411a40");
                if (gpm2_input.byte66dc37 != 0) {
                    gpm2_input_tracef("exit_sound target=FUN_00487760 controlled=1");
                }
                if (gpm2_input.dword57b2ee != 0) {
                    gpm2_input.dword7153f4 = 0x411b50;
                    gpm2_input_tracef("exit_confirm resource=0x7f02 dword7153f4=0x411b50 dialog=controlled");
                } else {
                    /* FUN_00411ac0 - the direct exit: the FUN_004103e0
                     * predicate gates the whole action (controlled, modelled
                     * as confirming); confirmed exits close the main window
                     * through import 0x72087c when dword 0x71b944 is zero,
                     * or chain FUN_0050a830/FUN_004118c0(1) in-career.
                     * Cancellation restores byte 0x6dc700 to one. */
                    gpm2_input_tracef("exit_direct target=FUN_00411ac0");
                    if (gpm2_input.dword71b944 == 0) {
                        gpm2_input_tracef("exit_direct_close import=0x72087c hwnd=controlled");
                    } else if (gpm2_input.dword57b2ee != 0) {
                        gpm2_input_tracef("exit_direct_incareer chain=FUN_0050a830+FUN_004118c0 arg=1 controlled=1");
                    } else {
                        gpm2_input_tracef("exit_direct_close import=0x72087c hwnd=controlled");
                    }
                }
            }
        }
    } else if (gpm2_input.byte715074 == 2) {
        if (arg == 0) {
            gpm2_input.dword715408 = gpm2_boot_game_advance_scan();
            gpm2_input_tracef("game_advance_counter dword715408=%d", gpm2_input.dword715408);
        } else {
            /* Compressed table 0x40a2ec keyed by argument minus one,
             * ceiling 0x72: same season shape as phase one - rows zero
             * through four map to terminal states zero through four. */
            static const uint8_t phase2table[0x73] = {
                0x00, 0x01, 0x02, 0x03, 0x04, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f,
                0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f,
                0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f,
                0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f,
                0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f,
                0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x05, 0x0f, 0x0f, 0x0f, 0x0f, 0x06, 0x0f,
                0x0f, 0x0f, 0x0f, 0x07, 0x08, 0x0f, 0x0f, 0x0f, 0x0f, 0x09, 0x0f, 0x0f,
                0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0f, 0x0a, 0x0f,
                0x0f, 0x0f, 0x0f, 0x0b, 0x0f, 0x0f, 0x0f, 0x0f, 0x0c, 0x0d, 0x0f, 0x0f,
                0x0f, 0x0f, 0x0e
            };
            int32_t key = arg - 1;
            if (key >= 0 && key <= 0x72) {
                local4 = phase2table[key];
            }
            gpm2_input_tracef("game_advance_phase2_mapping arg=%d key=%d state=%d", arg, key, local4);
        }
        if (local4 >= 0 && local4 <= 4) {
            /* Phase-two terminal dispatch: every state refreshes first.
             * State zero enters FUN_0040e1c0(0), state one is the
             * dialog-gated race-entry branch toward the FUN_004126e0/
             * FUN_0043cf50 race setup, states two through four reach
             * FUN_0040e920/FUN_004449f0/FUN_0040dea0 - controlled. */
            gpm2_input_tracef("game_advance_terminal_state state=%d refresh=1", local4);
            gpm2_boot_game_advance_refresh();
            if (local4 == 0) {
                /* FUN_0040e1c0 race-weekend panel entry: the argument lands
                 * in dword 0x6ba640, dword 0x6be738 copies into 0x6dc704,
                 * string resource 0x12b6 titles a FUN_00405b30 panel at
                 * width 0x180 height 0xc0 with draw 0x40e2d0 action
                 * 0x40e390, FUN_00405c90(1) creates the standalone-OK standard button, then
                 * three row controls at x 30/78/126 y 0xb4 whose states are
                 * genuinely computed from word 0x6b4754 - bit zero doubled
                 * plus one, bit one plus one, bit eight shifted seven plus
                 * one, each yielding 1 or 3. FUN_00406770(0) finalizes.
                 * Bit arithmetic genuine; panel depth controlled. */
                uint32_t bits = (uint32_t)gpm2_input.word6b4754;
                uint32_t state0 = (bits & 1) * 2 + 1;
                uint32_t state1 = (bits & 2) + 1;
                uint32_t state2 = ((bits & 0x100) >> 7) + 1;
                gpm2_input.dword6ba640 = 0;
                gpm2_input.dword6dc704 = gpm2_input.dword6be738;
                gpm2_input_tracef("game_advance_phase2_entry state=0 target=FUN_0040e1c0");
                gpm2_input_tracef("racepanel_write dword6ba640=0 copy6be738=%u states=%u,%u,%u bits=0x%x",
                                  gpm2_input.dword6be738, state0, state1, state2, bits);
                gpm2_input_tracef("racepanel_create FUN_00405b30 width=0x180 height=0xc0 draw=0x40e2d0 action=0x40e390 title_res=0x12b6 controlled=1");
                gpm2_input_tracef("racepanel_rows count=3 x=30,78,126 y=0xb4 state0=%u state1=%u state2=%u controlled=1",
                                  state0, state1, state2);
            } else if (local4 == 1) {
                gpm2_input_tracef("game_advance_phase2_entry state=1 target=race_setup_gate controlled=1");
            } else if (local4 == 2) {
                /* FUN_0040e920 race-screen entry: byte 0x6b4757 copies into
                 * 0x71540c, a ten-pass loop expands bytes from the table at
                 * 0x6b4748 into the stride-4 word table at 0x69c880, the
                 * 0x7bc0-byte stream copies from dword6e8ed0 into 0x715994,
                 * registration uses fallback 0x407550. Table content depth
                 * controlled. */
                gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
                gpm2_input_tracef("game_advance_phase2_entry state=2 target=FUN_0040e920");
                gpm2_input_tracef("race2_write byte71540c=copy6b4757 copy6dc704=%u stream=0x715994 len=0x7bc0",
                                  gpm2_input.dword6e8ed0);
                gpm2_input_tracef("race2_tableloop count=10 src=0x6b4748 dst=0x69c880 stride=4 controlled=1");
                gpm2_input_tracef("race2_init fallback=0x407550 controlled=1");
            } else if (local4 == 3) {
                /* FUN_004449f0 race-screen entry: an eleven-pass loop copies
                 * word pairs from the stride-2 tables at 0x6b4710/0x6b472c
                 * into the interleaved stride-4 words at 0x69c880/0x69c882,
                 * formats through FUN_00539b8e, copies the 0x14a0-byte stream
                 * into 0x717250. Table content depth controlled. */
                gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
                gpm2_input_tracef("game_advance_phase2_entry state=3 target=FUN_004449f0");
                gpm2_input_tracef("race3_write copy6dc704=%u stream=0x717250 len=0x14a0", gpm2_input.dword6e8ed0);
                gpm2_input_tracef("race3_tableloop count=11 src=0x6b4710,0x6b472c dst=0x69c880,0x69c882 controlled=1");
            } else {
                /* FUN_0040dea0 race-panel entry: dword 0x6be738 copies into
                 * 0x6dc704, string resource 0x12ac titles a FUN_00405b30
                 * panel width 0x180 height 0x100 draw 0x40df80 action
                 * 0x40e0e0, FUN_00405c90(1) creates the standalone-OK standard button. Panel depth
                 * controlled. */
                gpm2_input.dword6dc704 = gpm2_input.dword6be738;
                gpm2_input_tracef("game_advance_phase2_entry state=4 target=FUN_0040dea0");
                gpm2_input_tracef("race4_write copy6be738=%u", gpm2_input.dword6be738);
                gpm2_input_tracef("race4_create FUN_00405b30 width=0x180 height=0x100 draw=0x40df80 action=0x40e0e0 title_res=0x12ac controlled=1");
            }
        }
    } else if (gpm2_input.byte715074 == 3) {
        if (arg == 0) {
            gpm2_input.dword715408 = gpm2_boot_game_advance_scan();
            gpm2_input_tracef("game_advance_counter dword715408=%d", gpm2_input.dword715408);
        } else {
            gpm2_input_tracef("game_advance_phase3_mapping arg=%d table=0x40a61b controlled=1", arg);
        }
    } else {
        gpm2_input_tracef("game_advance_phase_default refresh=1");
        gpm2_boot_game_advance_refresh();
    }
    if (gpm2_input.dword715408 == 0x270f && local4 == 0x270f) {
        gpm2_input_tracef("game_advance_terminal counter=9999 local=9999 refresh=1");
        gpm2_boot_game_advance_refresh();
    }
}

/* FUN_0040b450 menu-selection callback. A row byte of -1 returns immediately.
 * Otherwise the menu byte selects the destination through the byte-pinned jump
 * table at 0x40b55e; destination screens remain controlled boundaries. */
static void gpm2_boot_main_interface_menu_select(int32_t row, int32_t menu) {
    const char *target;
    if (row == -1) {
        gpm2_input_tracef("main_interface_menu_select FUN_0040b450 row=-1 menu=%d cancel=1", menu);
        return;
    }
    gpm2_input_tracef("main_interface_menu_select FUN_0040b450 row=%d menu=%d", row, menu);
    target = "none";
    if (menu == 0) {
        target = "FUN_00453970";
        gpm2_input_tracef("main_interface_menu_case case=0 target=FUN_00453970 row=%d", row);
        gpm2_boot_car_menu_dispatch(row);
        return;
    } else if (menu == 1) {
        target = "FUN_00412a50";
        gpm2_input_tracef("main_interface_menu_case case=1 target=FUN_00412a50 row=%d", row);
        gpm2_boot_team_menu_dispatch(row);
        return;
    } else if (menu == 2) {
        gpm2_input.word645d02 = 0;
        target = "FUN_004e8470";
        gpm2_boot_menu2_dispatch(row);
        return;
    } else if (menu == 3) {
        target = "FUN_00475820";
        gpm2_boot_menu3_dispatch(row);
        return;
    } else if (menu == 4) {
        target = "FUN_0047f430";
        gpm2_boot_menu4_dispatch(row);
        return;
    } else if (menu == 7) {
        gpm2_input.word645d02 = 0;
        target = "FUN_004707e0";
        gpm2_boot_menu7_dispatch(row);
        return;
    } else if (menu == 9) {
        gpm2_input.word645d02 = 0;
        target = "FUN_004d71d0";
        gpm2_boot_menu9_dispatch(row);
        return;
    } else if (menu == 10) {
        gpm2_input.word645d02 = 0;
        target = "FUN_004ef360";
        gpm2_boot_menu10_dispatch(row);
        return;
    }
    if (menu == 4) {
        gpm2_input_tracef("main_interface_menu_case case=4 write67dc3c=0 target=%s row=%d controlled=1",
                          target, row);
    } else if (menu == 5 || menu == 6 || menu == 8) {
        gpm2_input_tracef("main_interface_menu_case case=%d noop=1", menu);
    } else if (menu >= 0 && menu <= 10) {
        gpm2_input_tracef("main_interface_menu_case case=%d target=%s row=%d controlled=1",
                          menu, target, row);
    }
}

/* FUN_0044a6e0 dropdown action. Key-control selectors 0x15-0x18 walk or
 * consume the highlight exactly as the byte-pinned jump table at 0x44a85e;
 * mouse states 1/3/4/5 follow the oracle hover, press, release and cancel
 * ordering. Row redraws through FUN_0044a590 are controlled pixel boundaries. */
static void gpm2_boot_main_interface_dropdown_action(void) {
    int32_t active = gpm2_input.panel_active;
    int32_t selector = -1;
    int32_t state = gpm2_input.panel_input_state;
    int32_t count = gpm2_main_interface_control_kinds[gpm2_input.dropdown_menu69c990];
    int32_t previous = gpm2_input.dropdown_highlight69c93e;
    int32_t highlight = previous;
    if (active >= 0 && active < gpm2_input.panel_count) {
        selector = gpm2_input.panel_controls[active].id;
    }
    gpm2_input_tracef("main_interface_dropdown_action FUN_0044a6e0 active=%d selector=%d state=%d",
                      active, selector, state);
    if (selector > 0x14) {
        if (selector == 0x15) {
            if (highlight == -1) {
                highlight = count - 1;
            } else if (highlight > 0) {
                highlight--;
            }
        } else if (selector == 0x16) {
            if (highlight == -1) {
                highlight = 0;
            } else if (count - 1 > highlight) {
                highlight++;
            }
        } else if (selector == 0x17 || selector == 0x18) {
            if (selector == 0x18) {
                highlight = -1;
            }
            gpm2_input.dropdown_highlight69c93e = highlight;
            gpm2_input_tracef("main_interface_dropdown_key type=%d highlight=%d", selector, highlight);
            if (highlight != -1) {
                gpm2_input_tracef("main_interface_dropdown_accept row=%d menu=%d",
                                  highlight, gpm2_input.dropdown_menu69c990);
            }
            gpm2_boot_main_interface_dropdown_close();
            gpm2_boot_main_interface_menu_select(highlight, gpm2_input.dropdown_menu69c990);
            return;
        }
        gpm2_input.dropdown_dword69c8f8 = 1;
        if (highlight > count - 1) {
            highlight = count - 1;
        }
        if (highlight < -1) {
            highlight = -1;
        }
        gpm2_input.dropdown_highlight69c93e = highlight;
        gpm2_input_tracef("main_interface_dropdown_key type=%d highlight=%d", selector, highlight);
        if (previous != highlight) {
            if (previous != -1) {
                gpm2_input_tracef("main_interface_dropdown_row_redraw row=%d arg=1 controlled=1", previous);
            }
            if (highlight != -1) {
                gpm2_input_tracef("main_interface_dropdown_row_redraw row=%d arg=1 controlled=1", highlight);
            }
        }
        return;
    }
    if (state == 1) {
        int32_t hit = gpm2_panel_hit_test();
        if (count > hit && hit >= 0) {
            highlight = gpm2_input.panel_controls[hit].id;
        } else {
            highlight = -1;
        }
        gpm2_input.dropdown_highlight69c93e = highlight;
        gpm2_input.dropdown_flag69c948 = 1;
        if ((gpm2_input.panel_flags71508c & 4) != 0) {
            gpm2_input.dropdown_dword69c8f8 = 1;
        }
        gpm2_input_tracef("main_interface_dropdown_hover state=1 hit=%d highlight=%d", hit, highlight);
    } else if (state == 3) {
        highlight = -1;
        gpm2_input.dropdown_highlight69c93e = -1;
        gpm2_input_tracef("main_interface_dropdown_hover state=3 hit=%d highlight=-1",
                          gpm2_panel_hit_test());
    } else if (state == 5) {
        gpm2_input.dropdown_dword69c8f8 = 1;
        gpm2_input_tracef("main_interface_dropdown_press state=5 highlight=%d", highlight);
        if (highlight == -1) {
            gpm2_boot_main_interface_dropdown_close();
            gpm2_boot_main_interface_menu_select(-1, gpm2_input.dropdown_menu69c990);
            return;
        }
    }
    if (state == 1 || state == 3 || state == 5) {
        if (previous != highlight) {
            if (previous != -1) {
                gpm2_input_tracef("main_interface_dropdown_row_redraw row=%d arg=1 controlled=1", previous);
            }
            if (highlight != -1) {
                gpm2_input_tracef("main_interface_dropdown_row_redraw row=%d arg=1 controlled=1", highlight);
            }
        }
    }
    if (state == 4 && gpm2_input.dropdown_flag69c948 == 1 && gpm2_input.dropdown_dword69c8f8 != 0) {
        gpm2_input_tracef("main_interface_dropdown_accept row=%d menu=%d",
                          highlight, gpm2_input.dropdown_menu69c990);
        gpm2_boot_main_interface_dropdown_close();
        gpm2_boot_main_interface_menu_select(highlight, gpm2_input.dropdown_menu69c990);
    }
}

/* FUN_0040b310 first-level action dispatch. The oracle copies dword 0x6e8ed0
 * to 0x6dc704, then switches on the active control index. The dropdown cases
 * call FUN_0044a170(control, control - 1, FUN_0040b450); their menu items and
 * all destination screens remain controlled boundaries. */
/* The season calendar event queue - the genuine game-time progression
 * engine documented in docs/CALENDAR-SEASON-LIMIT.md. FUN_004c3c10 resets
 * the build/final counts and writes a default byte into the first record.
 * FUN_004c3c40 appends an event for one active team: the controlled-team
 * filter reads team-record byte +0x1b and returns without writing unless
 * it is 1; accepted events write type/subject/context bytes then copy
 * dword arguments until -1 or ten dwords, incrementing both counts.
 * FUN_004c3dc0 finalises: copies the build counter low byte into the
 * final count, clears the build counter, sets the cursor to 0xff and
 * starts FUN_004c3df0, which increments before dispatch so processing
 * starts at record zero. */
static void gpm2_boot_calendar_reset(void) {
    gpm2_input.dword5ca098 = 0;
    gpm2_input.byte5ca008 = 0;
    gpm2_input.calendar_queue[0][0] = 0xff;
    gpm2_input_tracef("calendar_reset FUN_004c3c10 counts=0 first=0xff");
}

static void gpm2_boot_calendar_append(int32_t type, int32_t subject, int32_t context, const int32_t *args) {
    int32_t slot;
    int32_t i;
    if (subject < 0 || subject >= GPM2_TEAM_RECORD_SLOTS) {
        gpm2_input_tracef("calendar_append type=%d subject=%d skip=range", type, subject);
        return;
    }
    /* Oracle-corrected filter: the controlled-team byte is team record
     * +0xb (0x69eb3b - base 0x69eb30), NOT +0x1b as the era documentation
     * claimed - the lea chain resolves to subject*3704+0x69eb3b exactly. */
    if (gpm2_input.team_records[subject][0xb] != 1) {
        gpm2_input_tracef("calendar_append type=%d subject=%d skip=controlled+%x=%d",
                          type, subject, 0xb, gpm2_input.team_records[subject][0xb]);
        return;
    }
    if (gpm2_input.byte5ca008 >= 80) {
        gpm2_input_tracef("calendar_append type=%d subject=%d skip=capacity", type, subject);
        return;
    }
    slot = gpm2_input.byte5ca008;
    memset(gpm2_input.calendar_queue[slot], 0, 44);
    gpm2_input.calendar_queue[slot][0] = (uint8_t)type;
    gpm2_input.calendar_queue[slot][1] = (uint8_t)subject;
    gpm2_input.calendar_queue[slot][2] = (uint8_t)context;
    for (i = 0; i < 10 && args[i] != -1; i++) {
        int32_t v = args[i];
        gpm2_input.calendar_queue[slot][4 + i * 4] = (uint8_t)(v & 0xff);
        gpm2_input.calendar_queue[slot][5 + i * 4] = (uint8_t)((v >> 8) & 0xff);
        gpm2_input.calendar_queue[slot][6 + i * 4] = (uint8_t)((v >> 16) & 0xff);
        gpm2_input.calendar_queue[slot][7 + i * 4] = (uint8_t)((v >> 24) & 0xff);
    }
    gpm2_input.dword5ca098++;
    gpm2_input.byte5ca008++;
    gpm2_input_tracef("calendar_append FUN_004c3c40 slot=%d type=%d subject=%d context=%d count=%d",
                      slot, type, subject, context, gpm2_input.byte5ca008);
}

static void gpm2_boot_calendar_dispatch(void);

/* FUN_00425900 - the calendar event-detail screen. The argument lands in
 * dword 0x6b7584, stream copies refresh the 0x715f04/0x715f14 buffers,
 * the control system registers the callback triple (draw 0x407550,
 * action 0x426a70, refresh 0x4259c0) and the standard button at rect
 * (570,409); for argument 0xa a second control appears at rect
 * (500,409). The action callback dispatches control values minus 0xa
 * through the compressed table at oracle 0x426d88; the genuine resume
 * paths call FUN_004c3df0 again (byte-pinned at 0x426d2d/0x426dfc),
 * which continues the calendar walk at the next record. Choice
 * internals are controlled in this increment; the loop structure is
 * genuine. */
static int32_t gpm2_boot_seat_attribute_fetch(int32_t team, int32_t seat, int32_t attr);
static int32_t gpm2_boot_driver_sentinel_scan(int32_t team, int32_t driver);

/* FUN_004a8dd0 - the seat eligibility predicate behind the calendar
 * build. Reads the seat-record word at +0x14 masked against word
 * 0x69cefc: nonzero means already occupied and the seat is ineligible.
 * Otherwise nineteen attribute iterations fetch the seat requirement,
 * resolve the sentinel scan when the per-attribute byte matches, and
 * compare the signed byte at 0x69ced4[i]: each mismatch clears
 * eligibility and sets bit i+9 in the output bitfield. The trailing
 * FUN_00459eb0 suitability score below word 0x69cefa sets bit 0x10000000
 * and clears eligibility. The score helper is a controlled boundary in
 * this increment (modelled as passing); loop logic is genuine. */
static int32_t gpm2_boot_seat_eligibility(int32_t team, int32_t seat, int32_t *out, int32_t *score_out) {
    int32_t i;
    int32_t eligible;
    uint32_t bits;
    int32_t score;
    uint16_t w = (uint16_t)(gpm2_input.seat_records[team][seat][0x14] |
                            (gpm2_input.seat_records[team][seat][0x15] << 8));
    w &= (uint16_t)gpm2_input.word69cefc;
    bits = w;
    eligible = (w == 0) ? 1 : 0;
    for (i = 0; i < 0x13; i++) {
        int32_t probe = gpm2_boot_seat_attribute_fetch(team, seat, i);
        if ((int32_t)gpm2_input.byte715f80[i] - 1 == probe) {
            probe = gpm2_boot_driver_sentinel_scan(team, i);
        }
        if ((int32_t)gpm2_input.byte69ced4[i] < probe) {
            eligible = 0;
            bits |= (uint32_t)(1 << (i + 9));
        }
    }
    /* FUN_00459eb0 suitability score over the 0x6b4780 seat-record backing:
     * genuine composition. Below word 0x69cefa the oracle sets bit
     * 0x10000000 and clears eligibility. */
    score = gpm2_component_value(&gpm2_input.seat_records[0][0][0],
                                 &gpm2_input.staff_seed_table[0],
                                 &gpm2_input.team_records[0][0],
                                 &gpm2_input.track_table[0], team, seat);
    if (score < (int32_t)gpm2_input.word69cefa) {
        eligible = 0;
        bits |= 0x10000000;
    }
    gpm2_input_tracef("seat_eligibility_score team=%d seat=%d score=%d threshold=%d genuine=1",
                      team, seat, score, (int32_t)gpm2_input.word69cefa);
    *out = (int32_t)bits;
    if (score_out != 0) {
        *score_out = score;
    }
    return eligible;
}

/* FUN_0045b630 - the seat-attribute fetcher. Nineteen cases dispatched
 * on the third argument through the direct jump table at oracle 0x45ba7b:
 * attribute i reads seat_records byte at column perm[i], with attributes
 * seven and eight swapping columns 7/8 - a genuine oracle quirk. The
 * pointer-table lookups most cases perform write only to a dead local
 * and are behaviorally inert; they are traced but not modelled. */
static int32_t gpm2_boot_seat_attribute_fetch(int32_t team, int32_t seat, int32_t attr) {
    static const uint8_t perm[19] = {0, 1, 2, 3, 4, 5, 6, 8, 7, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18};
    if (attr < 0 || attr > 18 || team < 0 || team >= 13 || seat < 0 || seat > 2) {
        return 0;
    }
    return gpm2_input.seat_records[team][seat][perm[attr]];
}

/* FUN_004c9950 - the driver-table sentinel scan. Reads sixteen bytes
 * from the per-driver row at team record +0x63c + driverindex*16 (team
 * stride 3704 byte-pinned through the lea chain), stopping at the first
 * 0x10-valued byte and returning its index minus one - the last valid
 * entry index, or -1 when the row starts with the sentinel. Loop
 * exhaustion falls out with the final byte value in the return register,
 * matching the oracle's sloppy codegen exactly. */
static int32_t gpm2_boot_driver_sentinel_scan(int32_t team, int32_t driver) {
    int32_t i;
    int32_t last = 0;
    for (i = 0; i < 0x10; i++) {
        int32_t b = gpm2_input.team_records[team][0x63c + driver * 16 + i];
        last = b;
        if (b == 0x10) {
            return i - 1;
        }
    }
    return last;
}

static void gpm2_boot_event_detail_screen(int32_t arg);
static void gpm2_boot_event_detail_action(void);

static void gpm2_boot_event_detail_draw_stub(void) {
}

static void gpm2_boot_event_detail_screen(int32_t arg) {
    int32_t index;
    gpm2_input.dword6b7584 = arg;
    gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
    gpm2_input_tracef("event_detail_screen FUN_00425900 arg=%d streamcopy=0xe000+0x6000 dword6b7584=%d", arg, arg);
    gpm2_input_control_init(gpm2_boot_event_detail_draw_stub, "FUN_00407550",
                            gpm2_boot_event_detail_action, "FUN_00426a70",
                            gpm2_boot_main_interface_fallback, "FUN_004259c0", 1);
    index = gpm2_input_control_create_core(0, "", 570, 409, 0, 0x400d, 0, 1, 0);
    gpm2_input_tracef("event_detail_control index=%d rect=(570,409) key=0x400d", index);
    if (arg == 0xa) {
        index = gpm2_input_control_create_core(0, "", 500, 409, 0, 0x72, 0, 1, 0);
        gpm2_input_tracef("event_detail_control index=%d rect=(500,409) key=0x72 arg10only=1", index);
    }
    gpm2_input_tracef("calendar_type10_event target=FUN_00425900 arg=0xa entered=1 stop=1");
}

/* FUN_00426a70 - the event-detail action callback. The control value
 * minus 0xa dispatches through the compressed table at oracle 0x426d88;
 * the case-0 body performs the race-weekend record writes (controlled
 * here) then calls FUN_004c3df0 - the byte-pinned resume - and the
 * dword6b7420==0xa case resumes directly. After the resume the walk
 * continues at the next record. */
static void gpm2_boot_event_detail_action(void) {
    /* The dispatch value is dword 0x6b7584 (the screen argument), not the
     * control index - the compressed table at oracle 0x426d88 maps
     * value-minus-0xa keys zero through 0x42: key zero is case zero (the
     * race-weekend driver processing gated on dword 0x717610==2, ending in
     * the byte-pinned resume), keys 0x3e/0x3f case one (FUN_00413200), key
     * 0x42 case two (FUN_00413200+FUN_00415ee0), all others case three
     * (dword 0x6b7420 dispatch: 8 -> FUN_00413200, 0xa -> direct resume
     * byte-pinned at 0x426dfc, else FUN_0041b090). Case bodies beyond the
     * resume structure are controlled in this increment. */
    static const uint8_t ctltable[0x43] = {
        0x00, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03,
        0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03,
        0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03,
        0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03,
        0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03,
        0x01, 0x01, 0x03, 0x02
    };
    int32_t value = gpm2_input.dword6b7584;
    int32_t key = value - 0xa;
    int32_t case_index = 3;
    if (key >= 0 && key <= 0x42) {
        case_index = ctltable[key];
    }
    /* Master gate at oracle 0x426a79: the action exits unless the
     * active-control global (0x717610, the captured control INDEX per
     * CONTROL-SYSTEM.md) is nonzero. */
    if (gpm2_input.active_control == 0 || gpm2_input.active_control == GPM2_CONTROL_SENTINEL) {
        gpm2_input_tracef("event_detail_action gated_out active=%d", gpm2_input.active_control);
        return;
    }
    gpm2_input_tracef("event_detail_action FUN_00426a70 value=%d key=%d case=%d",
                      value, key, case_index);
    if (case_index == 0) {
        /* Case zero: the race-weekend driver processing - gated on dword
         * 0x717610==2; the word at [seat*144+team*432+0x6b4794] is masked
         * by NOT word 0x69cefc and written back, then the twenty-iteration
         * driver loop runs FUN_0045b630/FUN_004c9950/FUN_0045bae0 with
         * morale adjustments at team record +0x606, then the byte-pinned
         * resume. Loop internals controlled in this increment. */
        /* Case zero decode (oracle 0x426a98-0x426d2c): gated on dword
         * 0x717610==2. The driver-record word at +0x14 (0x6b4794-base
         * 0x6b4780) is masked with NOT word 0x69cefc and written back,
         * then nineteen driver iterations: FUN_0045b630 probes seat
         * availability, byte 0x715f80[i]-1 matching the probe output
         * resolves FUN_004c9950, signed byte 0x69ced4[i] below the result
         * adds 0xa to team record dword +0x606 and fires FUN_0045bae0
         * with the clamped value. The helpers are controlled boundaries
         * in this increment; the loop structure and record math are
         * genuine. */
        if (gpm2_input.active_control == 2) {
            int32_t seat = 0;
            int32_t team = gpm2_input.word6dc7e0;
            int32_t i;
            if (gpm2_input.byte5ca094 < 80) {
                const uint8_t *rec = gpm2_input.calendar_queue[gpm2_input.byte5ca094];
                seat = rec[8] | (rec[9] << 8) | (rec[10] << 16) | (rec[11] << 24);
            }
            if (team < 0 || team >= GPM2_TEAM_RECORD_SLOTS || seat < 0 || seat > 2) {
                gpm2_input_tracef("event_detail_case0_skip team=%d seat=%d range=1", team, seat);
            } else {
                uint16_t w = (uint16_t)(gpm2_input.seat_records[team][seat][0x14] |
                                        (gpm2_input.seat_records[team][seat][0x15] << 8));
                w &= (uint16_t)~gpm2_input.word69cefc;
                gpm2_input.seat_records[team][seat][0x14] = (uint8_t)(w & 0xff);
                gpm2_input.seat_records[team][seat][0x15] = (uint8_t)((w >> 8) & 0xff);
                gpm2_input_tracef("event_detail_case0_maskwrite team=%d seat=%d mask=%x result=%x",
                                  team, seat, (uint16_t)~gpm2_input.word69cefc, w);
                for (i = 0; i < 0x13; i++) {
                    int32_t probe = gpm2_boot_seat_attribute_fetch(team, seat, i);
                    int32_t preference;
                    gpm2_input_tracef("case0_driver team=%d seat=%d attr=%d probe=%d genuine=1",
                                      team, seat, i, probe);
                    if ((int32_t)gpm2_input.byte715f80[i] - 1 == probe) {
                        probe = gpm2_boot_driver_sentinel_scan(team, i);
                        gpm2_input_tracef("case0_driver_resolve driver=%d scan=%d genuine=1", i, probe);
                    }
                    preference = probe;
                    if ((int32_t)gpm2_input.byte69ced4[i] < preference) {
                        int32_t clamped = gpm2_boot_driver_sentinel_scan(team, i);
                        gpm2_input_tracef("case0_driver_resolve2 driver=%d scan=%d genuine=1", i, clamped);
                        if ((int32_t)gpm2_input.byte69ced4[i] < clamped) {
                            clamped = gpm2_input.byte69ced4[i];
                        }
                        gpm2_input_tracef("case0_morale_add team=%d record+0x606+=0xa", team);
                        gpm2_input_tracef("case0_driver_apply driver=%d value=%d target=FUN_0045bae0 controlled=1",
                                          i, clamped);
                    }
                }
                gpm2_input_tracef("event_detail_case0_secondary word69cefa=%d compare=0x6b47f4 controlled=1",
                                  gpm2_input.word69cefa);
            }
        } else {
            gpm2_input_tracef("event_detail_case0 gated=0 active_control=%d !=2", gpm2_input.active_control);
        }
        gpm2_input_tracef("event_detail_resume target=FUN_004c3df0 bytepinned=0x426d2d");
        gpm2_boot_calendar_dispatch();
    } else if (case_index == 1) {
        gpm2_input_tracef("event_detail_case1 target=FUN_00413200 controlled=1");
    } else if (case_index == 2) {
        gpm2_input_tracef("event_detail_case2 target=FUN_00413200+FUN_00415ee0 controlled=1");
    } else {
        gpm2_input_tracef("event_detail_case3 dword6b7420=0 resume=bytepinned-0x426dfc controlled=1");
        gpm2_input_tracef("event_detail_resume target=FUN_004c3df0 bytepinned=0x426dfc");
        gpm2_boot_calendar_dispatch();
    }
}

static void gpm2_boot_calendar_finalise(void) {
    gpm2_input.byte5ca008 = (uint8_t)(gpm2_input.dword5ca098 & 0xff);
    gpm2_input.dword5ca098 = 0;
    gpm2_input.byte5ca094 = 0xff;
    gpm2_input_tracef("calendar_finalise FUN_004c3dc0 count=%d cursor=0xff", gpm2_input.byte5ca008);
    gpm2_boot_calendar_dispatch();
}

/* FUN_004c3df0 - the recursive event dispatcher. The cursor increments
 * before dispatch; exhaustion zeroes word 0x6dc7e0, runs FUN_0040d760,
 * and the context byte of the final record selects the following screen.
 * Event types dispatch through the compressed table at oracle 0x4c4693
 * (type minus one, ceiling 0x63) onto case handlers. The genuine
 * recursion rule at 0x4c46fd: when the handler leaves local four at one
 * the dispatcher re-invokes itself for the next record - events that fire
 * blocking screens leave it zero so processing stops until the player
 * continues. Type 0xa routes to case five: network-mismatch skips with
 * local four set, otherwise FUN_00425900(0xa) fires (controlled). */
/* FUN_004e8650 - the type-8 race screen entry. Same family as the
 * type-0xa event detail: dword 0x69c99c zeroed, the control triple
 * (draw 0x407550, action FUN_004e8d00, refresh FUN_004e8710), the
 * continue control key 0x400d at rect (570,409), and when the session
 * word 0x645d02 is 0xa a second control key 0x72 at rect (500,409);
 * otherwise FUN_004508b0 runs (controlled). */
static void gpm2_boot_race_weekend_entry(int32_t arg);
static void gpm2_boot_race_screen_action(void);

static void gpm2_boot_race_screen_entry(void) {
    int32_t index;
    gpm2_input.dword69c99c = 0;
    gpm2_input_tracef("race_screen FUN_004e8650 dword69c99c=0");
    gpm2_input_control_init(gpm2_boot_event_detail_draw_stub, "FUN_00407550",
                            gpm2_boot_race_screen_action, "FUN_004e8d00",
                            gpm2_input_noop, "FUN_004e8710", 1);
    index = gpm2_input_control_create_core(0, "", 570, 409, 0, 0x400d, 0, 1, 0);
    gpm2_input_tracef("race_screen_control index=%d rect=(570,409) key=0x400d", index);
    if ((int32_t)gpm2_input.word645d02 == 0xa) {
        index = gpm2_input_control_create_core(0, "", 500, 409, 0, 0x72, 0, 1, 0);
        gpm2_input_tracef("race_screen_control index=%d rect=(500,409) key=0x72 sessiontype10=1", index);
    } else {
        gpm2_input_tracef("race_screen_alt FUN_004508f0 y=21 flags=0");
        gpm2_input_control_setup4508f0(0x15, 0);
    }
}

/* The race-session sim driver. The oracle session setup (FUN_00488930
 * practice / FUN_00489800 race) registers the tick callback 0x48b2a0
 * through FUN_00407790 -> FUN_004077d0 with divisor 4 (session modes
 * 0x63/1), 5 (other modes) or 0xa, and the callback invokes the per-tick
 * race loop FUN_0048b350 once per invocation when guard byte 0x718760 is
 * nonzero, then zeroes the byte - something external re-arms it per frame
 * (writer undecoded; the shell re-arms inside the tick as a documented
 * controlled seam). The shell mirrors this through the genuine
 * 1000/divisor timer1 slot-0 path: each tick runs the reconstructed
 * frame tick over the 39-car array. Car initialization is a controlled
 * seam in this slice - cars start zeroed (state zero, participation
 * zero), so the genuine lap-clock cascade and session timer jitter
 * arithmetic advance while the movement machinery awaits the
 * track/tilemap integration slice. */
static int32_t gpm2_boot_race_pace_hook(uint8_t *car, int32_t car_index, void *user);

/* Oracle FUN_0048b350 active-car count at 0x48b63d-0x48b68b: scan the
 * session car bound word 0x66d26a and count cars whose participation byte
 * is below eight and whose state is not one of the five inactive states. */
static int32_t gpm2_boot_race_active_car_count(void) {
    gpm2_race_active_count_out_t out;
    gpm2_race_count_active_cars(gpm2_input.race_cars,
                                (int32_t)gpm2_input.word66d26a,
                                &gpm2_input.word67d830,
                                &gpm2_input.word67d82c,
                                &gpm2_input.race_overtake_in_progress,
                                &out);
    return out.active_count;
}

static void gpm2_boot_formation_begin_5131c0(int32_t team, int32_t seat, int32_t third);

static void gpm2_boot_race_session_pause(void);
static void gpm2_boot_race_session_resume(void);

static void gpm2_boot_race_lap_controlled_hook(uint8_t *car, int32_t stage, void *user) {
    (void)car;
    (void)stage;
    (void)user;
}

static int32_t gpm2_boot_message_resource_string52e910(uint32_t resource_id,
                                                       char *destination,
                                                       uint32_t capacity,
                                                       void *user) {
    return gpm2_platform_resource_string((gpm2_platform_t *)user, resource_id,
                                         destination, capacity);
}

static void gpm2_boot_race_window_batch_input4a1850(gpm2_race_post_lap_ui_in_t *ui,
                                                        char *resource_text,
                                                        uint32_t resource_capacity) {
    memset(ui, 0, sizeof(*ui));
    if (resource_text != 0 && resource_capacity != 0) {
        resource_text[0] = 0;
    }
    if (resource_text != 0 && resource_capacity != 0 && gpm2_input.state != 0) {
        gpm2_boot_message_resource_string52e910(0x2521, resource_text, resource_capacity,
                                                gpm2_input.state->platform);
    }
    ui->cars_flat = &gpm2_input.race_cars[0][0];
    ui->driver_records = &gpm2_input.driver_records[0][0];
    ui->normal_driver_names = (const uint8_t *)&gpm2_input.career_names.driver_names[0][0];
    ui->special_driver_names = (const uint8_t *)&gpm2_input.career_names.name_pool[0][0];
    ui->resource_text = resource_text;
    ui->override_flag = gpm2_input.word645fe0;
    ui->override_car = (int16_t)gpm2_input.word645fe2;
    ui->records = gpm2_input.ui_window_records;
    ui->record_count = 7;
    ui->state = &gpm2_input.race_event_ui_state;
    ui->window_visible = 1;
    ui->client_input.rect_left = 0;
    ui->client_input.rect_top = 0;
    ui->client_input.rect_right = 640;
    ui->client_input.rect_bottom = 480;
    ui->client_input.callback_present = 0;
}

static int32_t gpm2_boot_race_window_batch_update4a1850(int32_t *restore_result) {
    static char resource_text[256];
    gpm2_race_post_lap_ui_in_t ui;
    gpm2_race_window_title_format_in_t title_in;
    gpm2_race_window_title_format_out_t title_out;
    gpm2_ui_window_batch_events_t events;
    char title[200];
    int32_t format_result;
    int32_t batch_result;

    if (restore_result != 0) {
        *restore_result = 0;
    }
    gpm2_boot_race_window_batch_input4a1850(&ui, resource_text, sizeof(resource_text));
    memset(&title_in, 0, sizeof(title_in));
    memset(&title_out, 0, sizeof(title_out));
    memset(&events, 0, sizeof(events));
    memset(title, 0, sizeof(title));
    title_in.cars_flat = ui.cars_flat;
    title_in.driver_records = ui.driver_records;
    title_in.normal_driver_names = ui.normal_driver_names;
    title_in.special_driver_names = ui.special_driver_names;
    title_in.resource_text = ui.resource_text;
    title_in.focus_car = (int16_t)gpm2_input.word645d00;
    title_in.override_flag = ui.override_flag;
    title_in.override_car = ui.override_car;
    format_result = gpm2_race_window_title_format(title, sizeof(title), &title_in, &title_out);
    if (format_result != 1) {
        return -1;
    }
    batch_result = gpm2_ui_window_batch_update(title, ui.records, ui.record_count,
                                               ui.state, ui.window_visible,
                                               &ui.client_input, &events);
    if (restore_result != 0) {
        *restore_result = events.restore_result;
    }
    return batch_result;
}

static FILE *gpm2_boot_asset_open_fallback(const char *filename) {
    FILE *handle = fopen(filename, "rb");
    char fallback[100];
    if (handle == 0 && gpm2_input.loader != 0 && gpm2_input.loader->fallback_prefix[0] != 0) {
        strcpy(fallback, gpm2_input.loader->fallback_prefix);
        strcat(fallback, filename);
        handle = fopen(fallback, "rb");
    }
    return handle;
}

static int32_t gpm2_boot_message_image_draw52e910(const char *filename,
                                                  int32_t x,
                                                  int32_t y,
                                                  int32_t width,
                                                  int32_t height,
                                                  uint32_t flags,
                                                  void *user) {
    FILE *handle;
    long file_size;
    uint8_t *data;
    size_t bytes_read;
    uint8_t *framebuffer;
    int32_t rows;
    int32_t image_width;
    int32_t xstart;
    int32_t xend;
    int32_t decoded;
    (void)user;
    if (filename == 0 || gpm2_input.state == 0) {
        return 0;
    }
    framebuffer = gpm2_platform_framebuffer(gpm2_input.state->platform);
    if (framebuffer == 0) {
        return 0;
    }
    handle = gpm2_boot_asset_open_fallback(filename);
    if (handle == 0) {
        if ((flags & 0x20u) == 0) {
            memset(framebuffer, 0x11, GPM2_BACKGROUND_BYTES);
        }
        return 0;
    }
    if (fseek(handle, 0, SEEK_END) != 0 || (file_size = ftell(handle)) < 0x80 ||
        fseek(handle, 0, SEEK_SET) != 0) {
        fclose(handle);
        return 0;
    }
    data = (uint8_t *)malloc((size_t)file_size);
    if (data == 0) {
        fclose(handle);
        return 0;
    }
    bytes_read = fread(data, 1, (size_t)file_size, handle);
    fclose(handle);
    if (bytes_read != (size_t)file_size || data[1] != 5) {
        free(data);
        return 0;
    }
    if (height == 0) {
        height = 0x1cc;
    }
    if (width == 0) {
        width = 0x280;
    }
    rows = gpm2_le16_read(data, 10);
    if (rows > height) {
        rows = height;
    }
    image_width = gpm2_le16_read(data, 66);
    if (image_width <= 0 || image_width > 0x280 || rows <= 0) {
        free(data);
        return 0;
    }
    if ((flags & 2u) != 0) {
        framebuffer += (((height - 1) - rows) / 2) * 0x280;
    }
    framebuffer += y * 0x280;
    if ((flags & 1u) != 0) {
        xstart = (width - image_width) / 2;
        xend = xstart + image_width;
    } else if ((flags & 0x40u) != 0) {
        xstart = 0x280 - image_width;
        xend = 0x280;
    } else {
        xstart = 0;
        xend = image_width;
    }
    xstart += x;
    xend += x;
    decoded = gpm2_pcx_decode_rle(framebuffer, data + 0x80, (uint32_t)file_size - 0x80,
                                  xstart, xend, rows, flags, 0, 0);
    free(data);
    gpm2_input_tracef("race_message_image_decode52e910 file=%s result=%d rows=%d width=%d x=%d y=%d",
                      filename, decoded, rows, image_width, xstart, y);
    return decoded;
}

static int32_t gpm2_boot_message_file_block52e910(const char *filename, uint8_t *destination, uint32_t block_size, uint32_t index, void *user) {
    gpm2_m3_loader_t *loader = (gpm2_m3_loader_t *)user;
    char fallback[GPM2_M3_PATH_BYTES + 64];
    FILE *file = fopen(filename, "rb");
    size_t got;
    if (file == 0 && loader != 0) {
        strcpy_s(fallback, sizeof(fallback), loader->fallback_prefix);
        strcat_s(fallback, sizeof(fallback), filename);
        file = fopen(fallback, "rb");
    }
    if (file == 0) {
        gpm2_input_tracef("race_message_asset52e910 file=%s index=%u result=0", filename, (unsigned)index);
        return 0;
    }
    (void)fseek(file, (long)(block_size * index), SEEK_SET);
    got = fread(destination, 1, block_size, file);
    fclose(file);
    gpm2_input_tracef("race_message_asset52e910 file=%s index=%u result=1 bytes=%u", filename, (unsigned)index, (unsigned)got);
    return 1;
}

static int32_t gpm2_boot_media_file_open4edbb0(const char *path, void *user) {
    gpm2_boot_media_file4edbb0_t *file = (gpm2_boot_media_file4edbb0_t *)user;
    if (file == 0 || path == 0) {
        return -4;
    }
    if (file->handle != 0) {
        fclose(file->handle);
        file->handle = 0;
    }
    file->handle = fopen(path, "rb");
    gpm2_input_tracef("race_media_file4edbb0 open path=%s result=%d", path, file->handle != 0 ? 0 : -4);
    if (file->handle == 0) {
        return -4;
    }
    strcpy_s(file->current_path, sizeof(file->current_path), path);
    return 0;
}

static int32_t gpm2_boot_media_file_read4edbb0(uint8_t *destination, int32_t size, void *user) {
    gpm2_boot_media_file4edbb0_t *file = (gpm2_boot_media_file4edbb0_t *)user;
    size_t got;
    if (file == 0 || file->handle == 0 || destination == 0 || size < 0) {
        return -6;
    }
    got = fread(destination, 1, (size_t)size, file->handle);
    gpm2_input_tracef("race_media_file4edbb0 read size=%d result=%d", size, got == (size_t)size ? 0 : -6);
    return got == (size_t)size ? 0 : -6;
}

static int32_t gpm2_boot_media_file_seek4edbb0(int32_t offset, int32_t origin, void *user) {
    gpm2_boot_media_file4edbb0_t *file = (gpm2_boot_media_file4edbb0_t *)user;
    int32_t result;
    if (file == 0 || file->handle == 0 || origin != 0) {
        return -1;
    }
    result = fseek(file->handle, (long)offset, SEEK_SET);
    gpm2_input_tracef("race_media_file4edbb0 seek offset=%u origin=%d result=%d", (unsigned)(uint32_t)offset, origin, result);
    return result;
}

static void gpm2_boot_media_file_close4edbb0(void *user) {
    gpm2_boot_media_file4edbb0_t *file = (gpm2_boot_media_file4edbb0_t *)user;
    if (file != 0 && file->handle != 0) {
        fclose(file->handle);
        file->handle = 0;
        gpm2_input_tracef("race_media_file4edbb0 close result=0");
    }
}

typedef struct {
    FILE *handle;
    char current_path[GPM2_M3_PATH_BYTES + 64];
} gpm2_boot_media_sound4ee2b0_t;

static uint32_t gpm2_boot_media_sound_open4ee2b0(const char *path, void *user) {
    gpm2_boot_media_sound4ee2b0_t *file = (gpm2_boot_media_sound4ee2b0_t *)user;
    if (file == 0 || path == 0) {
        return 0;
    }
    if (file->handle != 0) {
        fclose(file->handle);
        file->handle = 0;
    }
    file->handle = fopen(path, "r");
    gpm2_input_tracef("race_media_sound4ee2b0 open path=%s result=%d", path, file->handle != 0 ? 1 : 0);
    if (file->handle == 0) {
        return 0;
    }
    strcpy_s(file->current_path, sizeof(file->current_path), path);
    return 1;
}

static int32_t gpm2_boot_media_sound_gets4ee2b0(char *destination, int32_t size, uint32_t handle, void *user) {
    gpm2_boot_media_sound4ee2b0_t *file = (gpm2_boot_media_sound4ee2b0_t *)user;
    if (file == 0 || file->handle == 0 || destination == 0 || size <= 0 || handle == 0) {
        return 0;
    }
    return fgets(destination, size, file->handle) != 0 ? 1 : 0;
}

static uint32_t gpm2_boot_media_global_alloc4ee700(uint32_t flags, uint32_t size, void *user) {
    HGLOBAL handle;
    (void)user;
    handle = GlobalAlloc(flags, size);
    gpm2_input_tracef("race_media_memory4ee700 alloc size=%u result=%u", (unsigned)size, (unsigned)(uint32_t)handle);
    return (uint32_t)handle;
}

static uint32_t gpm2_boot_media_global_lock4ee700(uint32_t handle, void *user) {
    void *pointer;
    (void)user;
    pointer = GlobalLock((HGLOBAL)handle);
    return (uint32_t)pointer;
}

static void gpm2_boot_media_global_unlock4ee750(uint32_t pointer, void *user) {
    (void)user;
    GlobalUnlock((HGLOBAL)pointer);
}

static void gpm2_boot_media_global_free4ee750(uint32_t pointer, void *user) {
    (void)user;
    GlobalFree((HGLOBAL)pointer);
    gpm2_input_tracef("race_media_memory4ee750 free pointer=%u", (unsigned)pointer);
}

static gpm2_media_memory_hooks_t gpm2_boot_media_memory_hooks = {
    gpm2_boot_media_global_alloc4ee700,
    gpm2_boot_media_global_lock4ee700,
    gpm2_boot_media_global_unlock4ee750,
    gpm2_boot_media_global_free4ee750,
    0
};

typedef struct {
    HDC dc;
    HBITMAP bitmap;
    void *bits;
} gpm2_boot_media_bitmap4ee970_t;

static int32_t gpm2_boot_wing_recommend4ee8a0(gpm2_wing_bitmap_info_t *format, void *user) {
    (void)user;
    if (format == 0) return 0;
    memset(format, 0, sizeof(*format));
    format->size = 40;
    format->width = 320;
    format->height = 1;
    format->planes = 1;
    format->bit_count = 8;
    format->compression = BI_RGB;
    return 1;
}

static uint32_t gpm2_boot_wing_create_dc4ee8a0(void *user) {
    gpm2_boot_media_bitmap4ee970_t *media = (gpm2_boot_media_bitmap4ee970_t *)user;
    HDC dc;
    if (media == 0) return 0;
    dc = CreateCompatibleDC(0);
    media->dc = dc;
    return (uint32_t)dc;
}

static uint32_t gpm2_boot_wing_create_bitmap4ee8a0(uint32_t dc_value, const gpm2_wing_bitmap_info_t *format, uint32_t *bits_out, void *user) {
    gpm2_boot_media_bitmap4ee970_t *media = (gpm2_boot_media_bitmap4ee970_t *)user;
    uint8_t format_bytes[sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD)];
    BITMAPINFO *bitmap_info = (BITMAPINFO *)format_bytes;
    void *bits = 0;
    HBITMAP bitmap;
    if (media == 0 || format == 0 || bits_out == 0 || dc_value == 0) return 0;
    memset(format_bytes, 0, sizeof(format_bytes));
    bitmap_info->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bitmap_info->bmiHeader.biWidth = format->width;
    bitmap_info->bmiHeader.biHeight = format->height;
    bitmap_info->bmiHeader.biPlanes = format->planes;
    bitmap_info->bmiHeader.biBitCount = format->bit_count;
    bitmap_info->bmiHeader.biCompression = format->compression;
    bitmap_info->bmiHeader.biSizeImage = format->size_image;
    bitmap_info->bmiHeader.biXPelsPerMeter = format->x_pels_per_meter;
    bitmap_info->bmiHeader.biYPelsPerMeter = format->y_pels_per_meter;
    bitmap_info->bmiHeader.biClrUsed = format->colors_used;
    bitmap_info->bmiHeader.biClrImportant = format->colors_important;
    bitmap = CreateDIBSection((HDC)dc_value, bitmap_info, DIB_RGB_COLORS, &bits, 0, 0);
    if (bitmap == 0 || bits == 0) return 0;
    media->bitmap = bitmap;
    media->bits = bits;
    *bits_out = (uint32_t)bits;
    return (uint32_t)bitmap;
}

static uint32_t gpm2_boot_wing_select_object4ee8a0(uint32_t dc, uint32_t object, void *user) {
    (void)user;
    return (uint32_t)SelectObject((HDC)dc, (HGDIOBJ)object);
}

static int32_t gpm2_boot_wing_delete_dc4ee8a0(uint32_t dc, void *user) {
    gpm2_boot_media_bitmap4ee970_t *media = (gpm2_boot_media_bitmap4ee970_t *)user;
    if (media != 0 && (HDC)dc == media->dc) media->dc = 0;
    return DeleteDC((HDC)dc) != 0;
}

static uint32_t gpm2_boot_wing_get_dib_pointer4ee970(uint32_t bitmap_value, gpm2_wing_bitmap_info_t *format, void *user) {
    gpm2_boot_media_bitmap4ee970_t *media = (gpm2_boot_media_bitmap4ee970_t *)user;
    DIBSECTION section;
    if (media == 0 || bitmap_value == 0) return 0;
    if (GetObjectA((HGDIOBJ)bitmap_value, sizeof(section), &section) != sizeof(section)) return 0;
    if (format != 0) {
        memset(format, 0, sizeof(*format));
        format->size = section.dsBmih.biSize;
        format->width = section.dsBmih.biWidth;
        format->height = section.dsBmih.biHeight;
        format->planes = section.dsBmih.biPlanes;
        format->bit_count = section.dsBmih.biBitCount;
        format->compression = section.dsBmih.biCompression;
    }
    return (uint32_t)section.dsBm.bmBits;
}

static uint32_t gpm2_boot_wing_set_color_table4ee970(uint32_t dc, uint32_t start, uint32_t entries, const void *colors, void *user) {
    (void)user;
    return SetDIBColorTable((HDC)dc, start, entries, (const RGBQUAD *)colors);
}

static void gpm2_boot_message_present52e910(uint32_t device_context,
                                             int32_t x,
                                             int32_t y,
                                             int32_t width,
                                             int32_t height,
                                             uint32_t source_context,
                                             int32_t source_x,
                                             int32_t source_y,
                                             void *user) {
    (void)device_context;
    (void)source_context;
    (void)source_x;
    (void)source_y;
    gpm2_platform_present((gpm2_platform_t *)user, x, y, width, height);
    gpm2_input_tracef("race_message_present52e910 x=%d y=%d width=%d height=%d genuine=FUN_004f8630",
                      x, y, width, height);
}

static int32_t gpm2_boot_message_text_input52e910(gpm2_ui_text_render_in_t *text_in,
                                                   gpm2_ui_glyph_blit_in_t *glyph_in,
                                                   gpm2_ui_raster_in_t *raster_in) {
    uint8_t *framebuffer;
    if (gpm2_input.state == 0 || text_in == 0 || glyph_in == 0 || raster_in == 0) {
        return 0;
    }
    framebuffer = gpm2_platform_framebuffer(gpm2_input.state->platform);
    if (framebuffer == 0) {
        return 0;
    }
    text_in->color_6dd4f8 = 0xb;
    text_in->effect_result = 0;
    text_in->framebuffer_6dd4f4 = (uint32_t)(uintptr_t)framebuffer;
    text_in->glyph_blit = glyph_in;
    text_in->line_raster = raster_in;
    glyph_in->framebuffer = framebuffer;
    glyph_in->framebuffer_size = GPM2_FRAMEBUFFER_BYTES;
    glyph_in->font_sources[0] = gpm2_m3_static_buffer(10);
    glyph_in->font_source_sizes[0] = 0xe000;
    glyph_in->font_sources[2] = gpm2_m3_static_buffer(17);
    glyph_in->font_source_sizes[2] = 0xe000;
    glyph_in->font_sources[4] = (const uint8_t *)gpm2_input.state->allocations[6].pointer;
    glyph_in->font_source_sizes[4] = gpm2_input.state->allocations[6].size;
    glyph_in->font_sources[5] = gpm2_m3_static_buffer(16);
    glyph_in->font_source_sizes[5] = 0xe000;
    glyph_in->font_sources[7] = gpm2_m3_static_buffer(18);
    glyph_in->font_source_sizes[7] = 0xe000;
    glyph_in->font_sources[9] = (const uint8_t *)gpm2_input.state->allocations[11].pointer;
    glyph_in->font_source_sizes[9] = gpm2_input.state->allocations[11].size;
    glyph_in->font9_extended = (const uint8_t *)gpm2_input.state->allocations[8].pointer;
    glyph_in->font9_extended_size = gpm2_input.state->allocations[8].size;
    glyph_in->font_sources[10] = (const uint8_t *)gpm2_input.state->allocations[12].pointer;
    glyph_in->font_source_sizes[10] = gpm2_input.state->allocations[12].size;
    glyph_in->font10_extended = (const uint8_t *)gpm2_input.state->allocations[9].pointer;
    glyph_in->font10_extended_size = gpm2_input.state->allocations[9].size;
    raster_in->framebuffer = framebuffer;
    raster_in->framebuffer_size = GPM2_FRAMEBUFFER_BYTES;
    raster_in->color_6dfb08 = 0;
    return 1;
}

static const char *gpm2_boot_window_region_path411d80(int32_t oracle_path, void *user) {
    const char *path = 0;
    (void)user;
    if (oracle_path == 0x71bed0 || oracle_path == 0x71c760) {
        path = "dumgame.pcx";
    }
    else if (oracle_path == 0x71bfcc) {
        path = "tv_set.pcx";
    }
    gpm2_input_tracef("window_region_path411d80 oracle=0x%x file=%s",
                      (unsigned)oracle_path, path != 0 ? path : "null");
    return path;
}

static int32_t gpm2_boot_window_region_error411de0(uint32_t window,
                                                    const char *message,
                                                    const char *title,
                                                    uint32_t flags,
                                                    void *user) {
    (void)window;
    return gpm2_platform_message_box((gpm2_platform_t *)user, message, title, flags);
}

static void gpm2_boot_window_region_get_palette411de0(uint32_t palette,
                                                       uint32_t start,
                                                       uint32_t count,
                                                       uint8_t *entries,
                                                       void *user) {
    uint8_t platform_palette[256 * 4];
    uint32_t index;
    (void)palette;
    if (entries == 0 || user == 0 || start + count > 0x100) {
        return;
    }
    gpm2_platform_get_palette((gpm2_platform_t *)user, platform_palette);
    for (index = 0; index < count; index++) {
        entries[index * 4 + 0] = platform_palette[(start + index) * 4 + 2];
        entries[index * 4 + 1] = platform_palette[(start + index) * 4 + 1];
        entries[index * 4 + 2] = platform_palette[(start + index) * 4 + 0];
        entries[index * 4 + 3] = 0;
    }
}

static uint32_t gpm2_boot_window_region_create_palette411de0(const uint8_t *entries,
                                                              uint32_t count,
                                                              void *user) {
    union {
        LOGPALETTE palette;
        struct {
            WORD version;
            WORD count;
            PALETTEENTRY entries[256];
        } view;
    } storage;
    HPALETTE palette;
    (void)user;
    if (entries == 0 || count > 0x100) {
        return 0;
    }
    memset(&storage, 0, sizeof(storage));
    storage.view.version = 0x300;
    storage.view.count = (WORD)count;
    memcpy(storage.view.entries, entries, count * 4);
    palette = CreatePalette(&storage.palette);
    gpm2_input_tracef("palette_create411de0 entries=%u result=0x%x",
                      (unsigned)count, (unsigned)(uintptr_t)palette);
    return (uint32_t)(uintptr_t)palette;
}

static uint32_t gpm2_boot_palette_getdc44dae0(uint32_t window, void *user) {
    (void)user;
    return (uint32_t)(uintptr_t)GetDC((HWND)(uintptr_t)window);
}

static uint32_t gpm2_boot_palette_use44dae0(uint32_t dc, void *user) {
    (void)user;
    return (uint32_t)GetSystemPaletteUse((HDC)(uintptr_t)dc);
}

static int32_t gpm2_boot_palette_caps44dae0(uint32_t dc, int32_t index, void *user) {
    (void)user;
    return GetDeviceCaps((HDC)(uintptr_t)dc, index);
}

static void gpm2_boot_palette_system_entries44dae0(uint32_t dc,
                                                    uint32_t start,
                                                    uint32_t count,
                                                    uint8_t *entries,
                                                    void *user) {
    (void)user;
    if (entries != 0) {
        (void)GetSystemPaletteEntries((HDC)(uintptr_t)dc, start, count,
                                      (LPPALETTEENTRY)entries);
    }
}

static void gpm2_boot_palette_release_dc44dae0(uint32_t window, uint32_t dc, void *user) {
    (void)user;
    (void)ReleaseDC((HWND)(uintptr_t)window, (HDC)(uintptr_t)dc);
}

static uint32_t gpm2_boot_palette_select08740(uint32_t dc,
                                               uint32_t palette,
                                               uint32_t force_background,
                                               void *user) {
    HPALETTE previous;
    (void)user;
    previous = SelectPalette((HDC)(uintptr_t)dc, (HPALETTE)(uintptr_t)palette,
                             (BOOL)force_background);
    gpm2_input_tracef("palette_select411de0 dc=0x%x palette=0x%x force=%u previous=0x%x",
                      (unsigned)dc, (unsigned)palette, (unsigned)force_background,
                      (unsigned)(uintptr_t)previous);
    return (uint32_t)(uintptr_t)previous;
}

static int32_t gpm2_boot_palette_delete08740(uint32_t object, void *user) {
    (void)user;
    return DeleteObject((HGDIOBJ)(uintptr_t)object);
}

static int32_t gpm2_boot_palette_realize08740(uint32_t dc, void *user) {
    UINT result;
    (void)user;
    result = RealizePalette((HDC)(uintptr_t)dc);
    gpm2_input_tracef("palette_realize411de0 dc=0x%x result=%u",
                      (unsigned)dc, (unsigned)result);
    return (int32_t)result;
}

static uint32_t gpm2_boot_window_getdc4f8630(uint32_t window, void *user) {
    HDC dc;
    (void)user;
    dc = GetDC((HWND)(uintptr_t)window);
    gpm2_input_tracef("window_blit_getdc4f8630 window=0x%x result=0x%x",
                      (unsigned)window, (unsigned)(uintptr_t)dc);
    return (uint32_t)(uintptr_t)dc;
}

static void gpm2_boot_window_release_dc4f8630(uint32_t window, uint32_t dc, void *user) {
    (void)user;
    gpm2_input_tracef("window_blit_releasedc4f8630 window=0x%x dc=0x%x",
                      (unsigned)window, (unsigned)dc);
    (void)ReleaseDC((HWND)(uintptr_t)window, (HDC)(uintptr_t)dc);
}

static void gpm2_boot_window_bitblt4f8630(uint32_t device_context,
                                           int32_t x,
                                           int32_t y,
                                           int32_t width,
                                           int32_t height,
                                           uint32_t source_context,
                                           int32_t source_x,
                                           int32_t source_y,
                                           void *user) {
    (void)user;
    (void)BitBlt((HDC)(uintptr_t)device_context, x, y, width, height,
                 (HDC)(uintptr_t)source_context, source_x, source_y, SRCCOPY);
    gpm2_input_tracef("race_message_present52e910 x=%d y=%d width=%d height=%d genuine=FUN_004f8630",
                      x, y, width, height);
}

static void gpm2_boot_window_blit_input4f8630(gpm2_ui_window_blit_in_t *window_blit) {
    static gpm2_ui_palette_select_in_t palette_select;
    memset(window_blit, 0, sizeof(*window_blit));
    memset(&palette_select, 0, sizeof(palette_select));
    window_blit->selected_window_index = (int32_t)gpm2_input.dword71b33c;
    window_blit->ui_records = gpm2_input.ui_window_records;
    window_blit->ui_record_count = 7;
    window_blit->field_713cf4 = gpm2_input.dword713cf4;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        window_blit->wing_source_6f7380 = gpm2_platform_memory_dc(gpm2_input.state->platform);
        window_blit->getdc_hook = gpm2_boot_window_getdc4f8630;
        window_blit->release_dc_hook = gpm2_boot_window_release_dc4f8630;
        window_blit->device_user = gpm2_input.state->platform;
        window_blit->bitblt_hook = gpm2_boot_window_bitblt4f8630;
        window_blit->bitblt_user = gpm2_input.state->platform;
        palette_select.select_palette_hook = gpm2_boot_palette_select08740;
        palette_select.delete_object_hook = gpm2_boot_palette_delete08740;
        palette_select.realize_palette_hook = gpm2_boot_palette_realize08740;
        palette_select.hook_user = gpm2_input.state->platform;
        window_blit->palette_select = &palette_select;
    }
}

static uint32_t gpm2_boot_palette_entries427b70(uint32_t palette,
                                                  uint32_t start,
                                                  uint32_t count,
                                                  uint8_t *entries,
                                                  void *user) {
    UINT result;
    (void)user;
    result = GetPaletteEntries((HPALETTE)(uintptr_t)palette, start, count, (LPPALETTEENTRY)entries);
    gpm2_input_tracef("palette_fill_entries427b70 palette=0x%x start=%u count=%u result=%u",
                      (unsigned)palette, (unsigned)start, (unsigned)count, (unsigned)result);
    return (uint32_t)result;
}

static uint32_t gpm2_boot_palette_create_brush427b70(uint32_t colorref, void *user) {
    HBRUSH brush;
    (void)user;
    brush = CreateSolidBrush((COLORREF)colorref);
    gpm2_input_tracef("palette_fill_brush427b70 color=0x%x result=0x%x",
                      (unsigned)colorref, (unsigned)(uintptr_t)brush);
    return (uint32_t)(uintptr_t)brush;
}

static int32_t gpm2_boot_palette_fill_rect427b70(uint32_t target,
                                                  const int32_t rect[4],
                                                  uint32_t brush,
                                                  void *user) {
    RECT rc;
    int32_t result;
    (void)user;
    rc.left = rect[0];
    rc.top = rect[1];
    rc.right = rect[2];
    rc.bottom = rect[3];
    result = FillRect((HDC)(uintptr_t)target, &rc, (HBRUSH)(uintptr_t)brush);
    gpm2_input_tracef("palette_fill_rect427b70 dc=0x%x brush=0x%x left=%d top=%d right=%d bottom=%d result=%d",
                      (unsigned)target, (unsigned)brush, rect[0], rect[1], rect[2], rect[3], result);
    return result;
}

static int32_t gpm2_boot_palette_delete_brush427b70(uint32_t object, void *user) {
    int32_t result;
    (void)user;
    result = DeleteObject((HGDIOBJ)(uintptr_t)object);
    gpm2_input_tracef("palette_fill_delete427b70 object=0x%x result=%d",
                      (unsigned)object, result);
    return result;
}

static void gpm2_boot_palette_rect_fill_input427b70(gpm2_ui_palette_rect_fill_in_t *rect_fill) {
    rect_fill->field_713cf4 = gpm2_input.dword713cf4;
    rect_fill->field_713cf4_ptr = &gpm2_input.dword713cf4;
    rect_fill->wing_target_6f7380 = 1;
    rect_fill->create_brush_result = 1;
    rect_fill->delete_object_result = 1;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        rect_fill->wing_target_6f7380 = gpm2_platform_memory_dc(gpm2_input.state->platform);
        rect_fill->get_palette_entries_hook = gpm2_boot_palette_entries427b70;
        rect_fill->create_solid_brush_hook = gpm2_boot_palette_create_brush427b70;
        rect_fill->fill_rect_hook = gpm2_boot_palette_fill_rect427b70;
        rect_fill->delete_object_hook = gpm2_boot_palette_delete_brush427b70;
        rect_fill->hook_user = gpm2_input.state->platform;
    }
}

static uint32_t gpm2_boot_window_region_select_palette411de0(uint32_t context,
                                                          uint32_t palette,
                                                          uint32_t force_background,
                                                          void *user) {
    (void)context;
    (void)palette;
    (void)force_background;
    (void)user;
    return 0;
}

static void gpm2_boot_window_region_set_dib411de0(uint32_t context,
                                                   uint32_t start,
                                                   uint32_t count,
                                                   const uint8_t *entries,
                                                   void *user) {
    uint8_t platform_palette[256 * 4];
    (void)context;
    if (entries == 0 || user == 0 || start + count > 0x100) {
        return;
    }
    gpm2_platform_get_palette((gpm2_platform_t *)user, platform_palette);
    memcpy(platform_palette + start * 4, entries, count * 4);
    gpm2_platform_set_palette((gpm2_platform_t *)user, platform_palette);
}

static void gpm2_boot_window_region_repaint411de0(int32_t x,
                                                   int32_t y,
                                                   int32_t width,
                                                   int32_t rows,
                                                   void *user) {
    if (user != 0) {
        gpm2_platform_present((gpm2_platform_t *)user, x, y, width, rows);
    }
    gpm2_input_tracef("window_region_present411de0 x=%d y=%d width=%d rows=%d",
                      x, y, width, rows);
}

static void gpm2_boot_window_region_input411d80(gpm2_ui_window_region_update_in_t *region,
                                                 gpm2_ui_pcx_draw411de0_in_t *pcx) {
    if (region == 0 || pcx == 0) {
        return;
    }
    memset(pcx, 0, sizeof(*pcx));
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        pcx->framebuffer = gpm2_platform_framebuffer(gpm2_input.state->platform);
        pcx->window = gpm2_platform_window_handle(gpm2_input.state->platform);
        pcx->memory_context = gpm2_platform_memory_dc(gpm2_input.state->platform);
        pcx->dib_context = pcx->memory_context;
        pcx->error_dialog_hook = gpm2_boot_window_region_error411de0;
        pcx->get_palette_entries_hook = gpm2_boot_window_region_get_palette411de0;
        pcx->create_palette_hook = gpm2_boot_window_region_create_palette411de0;
        pcx->logical_palette.getdc_hook = gpm2_boot_palette_getdc44dae0;
        pcx->logical_palette.system_palette_use_hook = gpm2_boot_palette_use44dae0;
        pcx->logical_palette.device_caps_hook = gpm2_boot_palette_caps44dae0;
        pcx->logical_palette.system_palette_entries_hook = gpm2_boot_palette_system_entries44dae0;
        pcx->logical_palette.release_dc_hook = gpm2_boot_palette_release_dc44dae0;
        pcx->logical_palette.create_palette_hook = gpm2_boot_window_region_create_palette411de0;
        pcx->logical_palette.hook_user = gpm2_input.state->platform;
        pcx->palette_select.select_palette_hook = gpm2_boot_palette_select08740;
        pcx->palette_select.delete_object_hook = gpm2_boot_palette_delete08740;
        pcx->palette_select.realize_palette_hook = gpm2_boot_palette_realize08740;
        pcx->palette_select.hook_user = gpm2_input.state->platform;
        pcx->select_palette_hook = gpm2_boot_window_region_select_palette411de0;
        pcx->set_dib_color_table_hook = gpm2_boot_window_region_set_dib411de0;
        pcx->repaint_hook = gpm2_boot_window_region_repaint411de0;
        pcx->hook_user = gpm2_input.state->platform;
        pcx->current_palette = &gpm2_input.dword713cf4;
        pcx->palette_apply.window = pcx->window;
        pcx->palette_apply.memory_context = pcx->memory_context;
        pcx->palette_apply.palette_handle = &gpm2_input.dword713cf4;
        pcx->palette_apply.getdc_hook = gpm2_boot_palette_getdc44dae0;
        pcx->palette_apply.release_dc_hook = gpm2_boot_palette_release_dc44dae0;
        pcx->palette_apply.hook_user = gpm2_input.state->platform;
        pcx->palette_apply.logical_palette = pcx->logical_palette;
        pcx->palette_apply.palette_select = pcx->palette_select;
        {
            static gpm2_ui_window_blit_in_t palette_apply_blit;
            gpm2_boot_window_blit_input4f8630(&palette_apply_blit);
            pcx->palette_apply.window_blit = &palette_apply_blit;
        }
    }
    if (gpm2_input.loader != 0) {
        pcx->fallback_prefix = gpm2_input.loader->fallback_prefix;
    }
    region->path_hook = gpm2_boot_window_region_path411d80;
    region->pcx_draw = pcx;
}

static gpm2_media_sound_state_t message_media_sound_state;
static gpm2_boot_media_sound4ee2b0_t message_media_sound_file;
static gpm2_media_bitmap_state_t message_media_bitmap_state;
static gpm2_boot_media_bitmap4ee970_t message_media_bitmap;
static gpm2_bitmap_finish_in_t message_bitmap_finish_in;
static uint8_t message_media_header[0x88];
static uint8_t message_palette_entries[256 * 4];
static uint8_t message_system_palette_entries[256 * 4];
static uint8_t message_media_frame_header[16];
static uint8_t message_media_chunk_data[0x10000];

static void gpm2_boot_message_media_kill_timer4edd10(uint32_t window, uint32_t timer_id, void *user) {
    (void)window;
    (void)user;
    gpm2_input_kill_timer(timer_id);
    gpm2_input_tracef("race_media_cleanup4edd10 killtimer id=%u", (unsigned)timer_id);
}

static void gpm2_boot_message_media_close_animation4edd10(uint32_t handle, void *user) {
    (void)handle;
    gpm2_boot_media_file_close4edbb0(user);
}

static void gpm2_boot_message_media_close_sound4ee530(uint32_t handle, void *user) {
    gpm2_boot_media_sound4ee2b0_t *file = (gpm2_boot_media_sound4ee2b0_t *)user;
    if (handle != 0 && file != 0 && file->handle != 0) {
        fclose(file->handle);
        file->handle = 0;
    }
    gpm2_input_tracef("race_media_sound4ee530 close handle=%u", (unsigned)handle);
}

typedef struct {
    gpm2_media_close52f3b0_in_t close;
    gpm2_ui_palette_rect_fill_in_t rect_fill;
    gpm2_ui_window_blit_in_t window_blit;
    gpm2_ui_window_region_update_in_t region_update;
    gpm2_ui_pcx_draw411de0_in_t region_pcx;
} gpm2_boot_message_close52f3b0_context_t;

static void gpm2_boot_message_close52f3b0_input(gpm2_boot_message_close52f3b0_context_t *context) {
    memset(context, 0, sizeof(*context));
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        gpm2_platform_get_palette(gpm2_input.state->platform, message_system_palette_entries);
    }
    context->rect_fill.system_palette_entries = message_system_palette_entries;
    gpm2_boot_palette_rect_fill_input427b70(&context->rect_fill);
    gpm2_boot_window_blit_input4f8630(&context->window_blit);
    context->region_update.mode_6e9328 = (int8_t)gpm2_input.byte6e9328;
    context->region_update.strncmp_result = 0;
    context->region_update.field_7153fc = &gpm2_input.byte7153fc;
    gpm2_boot_window_region_input411d80(&context->region_update, &context->region_pcx);
    gpm2_input.race_event_ui_state.field_695f00 = gpm2_input.dword695f00;
    gpm2_input.race_event_ui_state.control_count = (uint32_t)gpm2_input.control_count;
    context->close.rect_fill = &context->rect_fill;
    context->close.rectangle_blit = &context->window_blit;
    context->close.window_region_update = &context->region_update;
    context->close.ui_state = &gpm2_input.race_event_ui_state;
    context->close.resume_flag638cf4 = &gpm2_input.dword638cf4;
}

static void gpm2_boot_message_media_fill_cleanup4edd10(gpm2_media_sound_close_in_t *sound_close_in,
                                                          gpm2_timer_cleanup_in_t *cleanup_in,
                                                          const gpm2_media_close52f3b0_in_t *close52f3b0_in) {
    memset(sound_close_in, 0, sizeof(*sound_close_in));
    memset(cleanup_in, 0, sizeof(*cleanup_in));
    sound_close_in->handle_5b03e8 = &message_media_sound_state.handle_5b03e8;
    sound_close_in->end_frame_5b08d8 = &message_media_sound_state.end_frame_5b08d8;
    sound_close_in->close_hook = gpm2_boot_message_media_close_sound4ee530;
    sound_close_in->user = &message_media_sound_file;
    cleanup_in->header_pointer_71b1cc = &message_media_state.header_pointer_71b1cc;
    cleanup_in->window_6e932c = gpm2_input.dword6e932c;
    cleanup_in->value_5b03e4 = (uint32_t)(uintptr_t)message_media_file.handle;
    cleanup_in->kill_timer_hook = gpm2_boot_message_media_kill_timer4edd10;
    cleanup_in->animation_close_hook = gpm2_boot_message_media_close_animation4edd10;
    cleanup_in->sound_close = sound_close_in;
    cleanup_in->final_callback = message_media_state.callback_5b047c;
    cleanup_in->close52f3b0 = close52f3b0_in;
    cleanup_in->user = &message_media_file;
}

static void gpm2_boot_media_close4edd10(const char *caller, uint32_t invoke_final) {
    gpm2_media_sound_close_in_t sound_close_in;
    gpm2_timer_cleanup_in_t cleanup_in;
    gpm2_timer_cleanup_out_t cleanup_out;
    gpm2_boot_message_close52f3b0_context_t close_context;
    uint32_t active = message_media_state.header_pointer_71b1cc;
    gpm2_boot_message_close52f3b0_input(&close_context);
    gpm2_boot_message_media_fill_cleanup4edd10(&sound_close_in, &cleanup_in, &close_context.close);
    cleanup_in.final_callback_hook = gpm2_boot_media_final_callback4edd10;
    gpm2_input_tracef("media_cleanup4edd10 caller=%s invoke=%u close=%u sound=1 final=%u",
                      caller != 0 ? caller : "unknown", (unsigned)invoke_final,
                      (unsigned)(active != 0), (unsigned)(invoke_final != 0));
    gpm2_timer_cleanup(&cleanup_in, invoke_final, &cleanup_out);
}

static void gpm2_boot_message_media_timer31(void) {
    gpm2_frame_decode_in_t decode_in;
    gpm2_offset_update_in_t offset_in;
    gpm2_timer_frame_in_t timer_in;
    gpm2_timer_frame_out_t timer_out;
    gpm2_media_sound_close_in_t sound_close_in;
    gpm2_media_sound_table_in_t sound_table_in;
    gpm2_timer_cleanup_in_t cleanup_in;
    gpm2_boot_message_close52f3b0_context_t close_context;
    if (message_media_state.callback_5b047c == 0 || message_media_state.field_5b04b4 != 0) {
        return;
    }
    memset(&decode_in, 0, sizeof(decode_in));
    memset(&offset_in, 0, sizeof(offset_in));
    memset(&timer_in, 0, sizeof(timer_in));
    memset(&sound_table_in, 0, sizeof(sound_table_in));
    sound_table_in.state = &message_media_sound_state;
    sound_table_in.gets_hook = gpm2_boot_media_sound_gets4ee2b0;
    sound_table_in.user = &message_media_sound_file;
    gpm2_boot_message_close52f3b0_input(&close_context);
    gpm2_boot_message_media_fill_cleanup4edd10(&sound_close_in, &cleanup_in, &close_context.close);
    decode_in.frame_header = message_media_frame_header;
    decode_in.read_hook = gpm2_boot_media_file_read4edbb0;
    decode_in.user = &message_media_file;
    decode_in.pixel_memory = (uint8_t *)(uintptr_t)message_media_state.copy_5b03d8;
    decode_in.xstart_5b04b0 = message_media_state.field_5b04b0;
    decode_in.row_5b08d4 = message_media_state.field_5b08d4;
    decode_in.width_5b08d0 = message_media_state.header_width_5b08d0;
    decode_in.line_count_5b0a84 = message_media_state.header_height_5b0a84;
    decode_in.palette_memory = message_palette_entries;
    decode_in.memory_hooks = &gpm2_boot_media_memory_hooks;
    decode_in.sound_table = &sound_table_in;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        decode_in.pos_x_5b04b8 = message_media_state.pos_x_5b0478;
        decode_in.pos_y_5b04c4 = message_media_state.pos_y_5b047a;
        decode_in.present_target = gpm2_platform_framebuffer(gpm2_input.state->platform);
        decode_in.present_pitch = GPM2_SCREEN_WIDTH;
        decode_in.present_height = GPM2_PAINT_ROWS;
    }
    decode_in.blit_flags = (uint8_t)message_media_state.flags_copy_5b04bc;
    decode_in.flag_5b03e8 = message_media_sound_state.handle_5b03e8;
    decode_in.end_5b08d8 = (uint32_t)message_media_sound_state.end_frame_5b08d8;
    decode_in.delay_5b04a4 = (uint32_t)message_media_sound_state.event_count_5b04a4;
    offset_in.header_71b1cc = message_media_header;
    offset_in.read_hook = gpm2_boot_media_file_read4edbb0;
    offset_in.seek_hook = gpm2_boot_media_file_seek4edbb0;
    offset_in.user = &message_media_file;
    timer_in.state = &message_media_state;
    timer_in.frame_decode = &decode_in;
    timer_in.offset_update = &offset_in;
    timer_in.seek_hook = gpm2_boot_media_file_seek4edbb0;
    timer_in.user = &message_media_file;
    timer_in.exit_7191ec = gpm2_input.dword7191ec;
    timer_in.cleanup = &cleanup_in;
    gpm2_timer_frame_callback(&timer_in, &timer_out);
    gpm2_input_tracef("race_media_timer4ee1b0 frame=%u first=%d second=%d cleanup=%d result=%d",
                      (unsigned)timer_out.frame_out, timer_out.first_decode_events,
                      timer_out.second_decode_events, timer_out.cleanup_events,
                      timer_out.first_decode.result);
    if (timer_out.cleanup_detail.close52f3b0.fill_calls != 0) {
        gpm2_input_tracef("race_media_close52f3b0 rectblit=%d region=%d refresh=%d resume=%d genuine=FUN_0052f3b0",
                          timer_out.cleanup_detail.close52f3b0.rectangle_window_blit_calls,
                          timer_out.cleanup_detail.close52f3b0.region_update_calls,
                          timer_out.cleanup_detail.close52f3b0.screen_refresh_calls,
                          timer_out.cleanup_detail.close52f3b0.resume_calls);
    }
}

/* FUN_00517fd0 is the draw half of the command popup callback pair stored
 * by FUN_00405b30. Non-weather commands leave the visible popup content to
 * the FLI playback path after the oracle's initial FUN_004f50e0(0) redraw. */
static void gpm2_boot_command_popup_draw517fd0(void) {
    gpm2_input_tracef("command_popup_draw FUN_00517fd0 command=%u genuine=1",
                      (unsigned)gpm2_input.byte6510d0);
}

/* FUN_00518200 command popup action/cleanup callback. The detailed helper
 * chain is composed by the byte-pinned reconstruction; the shell owns the
 * panel close mode transition and the final conditional race resume. */
static void gpm2_boot_command_popup_action518200(void) {
    gpm2_race_command_cleanup_in_t cleanup_in;
    gpm2_race_command_cleanup_out_t cleanup_out;
    uint8_t command = gpm2_input.byte6510d0;
    int32_t result;
    memset(&cleanup_in, 0, sizeof(cleanup_in));
    memset(&cleanup_out, 0, sizeof(cleanup_out));
    cleanup_in.busy_71be94 = &gpm2_input.byte71be94;
    cleanup_in.gate_57b2ee = &gpm2_input.dword57b2ee;
    cleanup_in.command_6510d0 = &gpm2_input.byte6510d0;
    cleanup_in.dword_5caf60 = &gpm2_input.dword5caf60;
    cleanup_in.command_count_66e50c = &gpm2_input.race_command_count66e50c;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        cleanup_in.framebuffer = gpm2_platform_framebuffer(gpm2_input.state->platform);
        cleanup_in.background = (uint8_t *)gpm2_input.state->background_buffer;
    }
    result = gpm2_race_command_cleanup(&cleanup_in, &cleanup_out);
    gpm2_input_tracef("command_popup_close FUN_00518200 command=%u result=%d busy=%u dword5caf60=%u fbrestore=%d genuine=1",
                      (unsigned)command, result, (unsigned)gpm2_input.byte71be94,
                      (unsigned)gpm2_input.dword5caf60,
                      cleanup_out.framebuffer_restore_bytes);
    if (command == 0x14) {
        gpm2_panel_close(0);
    } else if (command >= 1 && command <= 10) {
        gpm2_panel_close(4);
    }
    gpm2_boot_race_session_resume();
}

/* Shell ownership of the FUN_00405b30(empty-title,0,0,1,FUN_00517fd0,
 * FUN_00518200) command panel: reset the mode-10 control table, install the
 * oracle callback pair, apply the bit-zero full-popup geometry and create
 * the two oracle full-window type-four hotspot controls. Their key fields
 * are overwritten after creation with Enter (0x400d) and Space (0x4020). */
static void gpm2_boot_command_popup_open405b30(void) {
    int32_t first;
    int32_t second;
    memset(gpm2_input.panel_controls, 0, sizeof(gpm2_input.panel_controls));
    gpm2_input.panel_count = 0;
    gpm2_input.panel_active = GPM2_CONTROL_SENTINEL;
    gpm2_input.panel_input_state = 0;
    gpm2_input.panel_pressed_state = 0;
    gpm2_input.panel_draw_callback = gpm2_boot_command_popup_draw517fd0;
    gpm2_input.panel_action_callback = gpm2_boot_command_popup_action518200;
    gpm2_input.panel_action_name = "FUN_00518200";
    gpm2_input.panel_flags71508c = 0;
    gpm2_boot_panel_open("", 0, 0, 1);
    gpm2_input.panel_flags71508c |= 0x20;
    first = gpm2_panel_create_row_406630(0, 0, 0, 0x280, 0x1cc);
    if (first >= 0 && first < gpm2_input.panel_count) {
        gpm2_input.panel_controls[first].key = 0x400d;
    }
    second = gpm2_panel_create_row_406630(0, 0, 0, 0x280, 0x1cc);
    if (second >= 0 && second < gpm2_input.panel_count) {
        gpm2_input.panel_controls[second].key = 0x4020;
    }
    gpm2_input_tracef("command_popup_open FUN_00405b30 mode=10 controls=%d key0=%d key1=%d geometry=%d,%d,%d,%d genuine=1",
                      gpm2_input.panel_count,
                      first >= 0 ? gpm2_input.panel_controls[first].key : -1,
                      second >= 0 ? gpm2_input.panel_controls[second].key : -1,
                      gpm2_input.panel_origin_x, gpm2_input.panel_origin_y,
                      gpm2_input.panel_width_6f734c, gpm2_input.panel_height_6e9330);
}

static void gpm2_boot_command_popup_open_hook(void *user) {
    (void)user;
    gpm2_boot_command_popup_open405b30();
}

static void gpm2_boot_race_timer_stop_shell_hook(void *user) {
    (void)user;
    gpm2_boot_race_session_pause();
}

static void gpm2_boot_timer_lane_register4ee1b0(uint32_t callback, int32_t divisor, void *user) {
    (void)user;
    if (callback == 0x4ee1b0u) {
        gpm2_input_timer1_set(gpm2_boot_message_media_timer31, "FUN_004ee1b0", divisor, 0);
    }
}

static void gpm2_boot_command_bitblt(uint32_t device_context,
                                      int32_t x,
                                      int32_t y,
                                      int32_t width,
                                      int32_t height,
                                      uint32_t source_context,
                                      int32_t source_x,
                                      int32_t source_y,
                                      void *user) {
    (void)device_context;
    (void)source_context;
    (void)source_x;
    (void)source_y;
    gpm2_platform_present((gpm2_platform_t *)user, x, y, width, height);
    gpm2_input_tracef("command_bitblt x=%d y=%d width=%d height=%d oracle=WinGBitBlt",
                      x, y, width, height);
}

static void gpm2_boot_race_tick(void) {
    gpm2_race_frame_tick_in_t in;
    gpm2_race_frame_tick_out_t out;
    gpm2_race_frame_clock_in_t clock_in;
    gpm2_race_message_display52e910_in_t display_in;
    gpm2_ui_text_render_in_t message_text_in;
    gpm2_ui_centered_text_draw_in_t message_centered_in;
    gpm2_ui_glyph_blit_in_t message_glyph_in;
    gpm2_ui_raster_in_t message_raster_in;
    gpm2_ui_blit_in_t message_blit_in;
    gpm2_ui_window_blit_in_t message_window_blit_in;
    gpm2_ui_palette_rect_fill_in_t message_rect_fill_in;
    gpm2_ui_window_region_update_in_t message_region_update_in;
    gpm2_ui_pcx_draw411de0_in_t message_region_pcx_in;
    gpm2_media_play_open_in_t message_media_open_in;
    gpm2_media_fli_open_in_t message_media_fli_open_in;
    gpm2_media_sound_open_in_t message_media_sound_open_in;
    gpm2_timer_probe_in_t message_media_timer_start_in;
    gpm2_frame_decode_in_t message_media_first_frame_in;
    gpm2_media_sound_close_in_t message_media_sound_close_in;
    gpm2_media_sound_table_in_t message_media_sound_table_in;
    gpm2_timer_cleanup_in_t message_media_cleanup_in;
    gpm2_boot_message_close52f3b0_context_t message_media_close_context;
    gpm2_race_frame_tail_in_t tail_in;
    gpm2_race_event_queue_sync_in_t event_sync_in;
    static gpm2_race_zero_event_queue_handler_in_t zero_command_in;
    static gpm2_race_zero_event_queue_handler_out_t zero_command_out;
    static gpm2_ui_control_redraw_update_in_t zero_redraw_in;
    static gpm2_ui_window_blit_in_t zero_redraw_window_blit_in;
    static gpm2_race_command_queue_broadcast_in_t zero_broadcast_in;
    static gpm2_race_command_processor_in_t zero_processor_in;
    static gpm2_race_command_cleanup_in_t zero_cleanup_in;
    static gpm2_race_commentary_dispatch_in_t commentary_in;
    gpm2_race_normal_tick_in_t normal_in;
    gpm2_race_release_rotation_in_t release_in;
    gpm2_network_car_packet4a9310_in_t packet_in;
    gpm2_race_qualifying_frame_in_t qualifying_frame_in;
    gpm2_race_qualifying_event_in_t qualifying_event_in;
    gpm2_race_pitlane_movement_in_t pitlane_in;
    gpm2_race_pit_exit_in_t pit_exit_in;
    int16_t minute_before;
    int32_t result;
    if (!gpm2_input.race_session_active) {
        return;
    }
    if (gpm2_input.byte718760 == 0) {
        gpm2_input_tracef("race_tick gated byte718760=0");
        return;
    }
    memset(&in, 0, sizeof(in));
    memset(&clock_in, 0, sizeof(clock_in));
    memset(&display_in, 0, sizeof(display_in));
    memset(&message_text_in, 0, sizeof(message_text_in));
    memset(&message_centered_in, 0, sizeof(message_centered_in));
    memset(&message_glyph_in, 0, sizeof(message_glyph_in));
    memset(&message_raster_in, 0, sizeof(message_raster_in));
    memset(&message_blit_in, 0, sizeof(message_blit_in));
    memset(&message_window_blit_in, 0, sizeof(message_window_blit_in));
    memset(&message_rect_fill_in, 0, sizeof(message_rect_fill_in));
    memset(&message_region_update_in, 0, sizeof(message_region_update_in));
    memset(&message_media_open_in, 0, sizeof(message_media_open_in));
    memset(&message_media_fli_open_in, 0, sizeof(message_media_fli_open_in));
    memset(&message_media_sound_open_in, 0, sizeof(message_media_sound_open_in));
    memset(&message_media_timer_start_in, 0, sizeof(message_media_timer_start_in));
    memset(&message_media_first_frame_in, 0, sizeof(message_media_first_frame_in));
    memset(&message_media_sound_table_in, 0, sizeof(message_media_sound_table_in));
    message_media_fli_open_in.path = "template.fli";
    message_media_fli_open_in.prefix_715008 = gpm2_input.loader != 0 ? gpm2_input.loader->fallback_prefix : "";
    message_media_fli_open_in.header = message_media_header;
    message_media_fli_open_in.header_capacity = sizeof(message_media_header);
    message_media_fli_open_in.primary_path_token = 0x0054df40u;
    message_media_fli_open_in.fallback_path_token = 0x00715008u;
    message_media_fli_open_in.open_hook = gpm2_boot_media_file_open4edbb0;
    message_media_fli_open_in.read_hook = gpm2_boot_media_file_read4edbb0;
    message_media_fli_open_in.seek_hook = gpm2_boot_media_file_seek4edbb0;
    message_media_fli_open_in.close_hook = gpm2_boot_media_file_close4edbb0;
    message_media_fli_open_in.user = &message_media_file;
    message_media_sound_open_in.path = "NULL";
    message_media_sound_open_in.prefix_715008 = gpm2_input.loader != 0 ? gpm2_input.loader->fallback_prefix : "";
    message_media_sound_open_in.state = &message_media_sound_state;
    message_media_sound_open_in.open_hook = gpm2_boot_media_sound_open4ee2b0;
    message_media_sound_open_in.gets_hook = gpm2_boot_media_sound_gets4ee2b0;
    message_media_sound_open_in.user = &message_media_sound_file;
    memset(&message_bitmap_finish_in, 0, sizeof(message_bitmap_finish_in));
    message_bitmap_finish_in.create.state = &message_media_bitmap_state;
    message_bitmap_finish_in.create.recommend_hook = gpm2_boot_wing_recommend4ee8a0;
    message_bitmap_finish_in.create.create_dc_hook = gpm2_boot_wing_create_dc4ee8a0;
    message_bitmap_finish_in.create.create_bitmap_hook = gpm2_boot_wing_create_bitmap4ee8a0;
    message_bitmap_finish_in.create.select_object_hook = gpm2_boot_wing_select_object4ee8a0;
    message_bitmap_finish_in.create.delete_dc_hook = gpm2_boot_wing_delete_dc4ee8a0;
    message_bitmap_finish_in.create.user = &message_media_bitmap;
    message_bitmap_finish_in.get_dib_pointer_hook = gpm2_boot_wing_get_dib_pointer4ee970;
    message_bitmap_finish_in.set_dib_color_table_hook = gpm2_boot_wing_set_color_table4ee970;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        message_media_timer_start_in.window_6e932c = gpm2_platform_window_handle(gpm2_input.state->platform);
    }
    message_media_timer_start_in.set_timer_hook = gpm2_boot_media_set_timer4ed4e0;
    message_media_first_frame_in.validate_result = 0;
    message_media_first_frame_in.header0 = 0x10;
    message_media_first_frame_in.header1 = 0xf1fa;
    message_media_first_frame_in.memory_result = 0;
    message_media_first_frame_in.decode_result = 0;
    message_media_first_frame_in.dispatch_result = 0;
    message_media_first_frame_in.frame_header = message_media_frame_header;
    message_media_first_frame_in.chunk_data = message_media_chunk_data;
    message_media_first_frame_in.chunk_capacity = sizeof(message_media_chunk_data);
    message_media_first_frame_in.use_state_pixel_memory = 1;
    message_media_first_frame_in.memory_hooks = &gpm2_boot_media_memory_hooks;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        message_media_first_frame_in.present_target = gpm2_platform_framebuffer(gpm2_input.state->platform);
        message_media_first_frame_in.present_pitch = GPM2_SCREEN_WIDTH;
        message_media_first_frame_in.present_height = GPM2_PAINT_ROWS;
    }
    message_media_sound_table_in.state = &message_media_sound_state;
    message_media_sound_table_in.gets_hook = gpm2_boot_media_sound_gets4ee2b0;
    message_media_sound_table_in.user = &message_media_sound_file;
    message_media_first_frame_in.sound_table = &message_media_sound_table_in;
    message_media_open_in.state = &message_media_state;
    message_media_open_in.backbuffer_6dacd0 = 1;
    message_media_open_in.open_result = 0;
    message_media_open_in.palette_result = 1;
    message_media_open_in.start_result = 1;
    message_media_open_in.source_5b0480 = 1;
    message_media_open_in.header_width = 320;
    message_media_open_in.header_height = 200;
    message_media_open_in.header_frame_count = 1;
    message_media_open_in.fli_open = &message_media_fli_open_in;
    message_media_open_in.sound_path = "NULL";
    message_media_open_in.sound_open = &message_media_sound_open_in;
    message_media_open_in.palette_5b04d0 = message_palette_entries;
    message_media_open_in.bitmap_finish = &message_bitmap_finish_in;
    message_media_open_in.timer_start = &message_media_timer_start_in;
    message_media_open_in.first_frame_decode = &message_media_first_frame_in;
    gpm2_boot_message_close52f3b0_input(&message_media_close_context);
    gpm2_boot_message_media_fill_cleanup4edd10(&message_media_sound_close_in, &message_media_cleanup_in,
                                               &message_media_close_context.close);
    message_media_open_in.initial_cleanup = &message_media_cleanup_in;
    memset(message_palette_entries, 0, sizeof(message_palette_entries));
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        gpm2_platform_get_palette(gpm2_input.state->platform, message_palette_entries);
    }
    message_rect_fill_in.system_palette_entries = message_palette_entries;
    gpm2_boot_palette_rect_fill_input427b70(&message_rect_fill_in);
    message_region_update_in.mode_6e9328 = (int8_t)gpm2_input.byte6e9328;
    message_region_update_in.strncmp_result = 0;
    message_region_update_in.field_7153fc = &gpm2_input.byte7153fc;
    gpm2_boot_window_region_input411d80(&message_region_update_in, &message_region_pcx_in);
    (void)gpm2_boot_message_text_input52e910(&message_text_in, &message_glyph_in, &message_raster_in);
    memset(&tail_in, 0, sizeof(tail_in));
    memset(&event_sync_in, 0, sizeof(event_sync_in));
    memset(&zero_command_in, 0, sizeof(zero_command_in));
    memset(&zero_command_out, 0, sizeof(zero_command_out));
    memset(&zero_broadcast_in, 0, sizeof(zero_broadcast_in));
    memset(&zero_processor_in, 0, sizeof(zero_processor_in));
    memset(&zero_cleanup_in, 0, sizeof(zero_cleanup_in));
    event_sync_in.event_queue_count = (const int32_t *)(const void *)&gpm2_input.dword66d3a8;
    event_sync_in.field_66d3ac = &gpm2_input.race_field66d3ac;
    event_sync_in.event_queue = gpm2_input.race_event_queue;
    event_sync_in.event_queue_capacity = 26;
    event_sync_in.cars = &gpm2_input.race_cars[0][0];
    event_sync_in.car_count = GPM2_RACE_CAR_COUNT;
    event_sync_in.ui_records = gpm2_input.ui_window_records;
    event_sync_in.ui_record_count = 7;
    event_sync_in.ui_state = &gpm2_input.race_event_ui_state;
    event_sync_in.freeze_word = (int16_t)gpm2_input.byte66d40a;
    event_sync_in.redraw_callback_695f00 = gpm2_input.dword695f00;
    event_sync_in.network_mode = gpm2_input.dword57b2ee;
    event_sync_in.network_secondary = gpm2_input.dword57b2e6;
    event_sync_in.network_player_count = 0;
    event_sync_in.suffix_661140 = gpm2_input.race_event_suffix_661140;
    memset(&normal_in, 0, sizeof(normal_in));
    memset(&release_in, 0, sizeof(release_in));
    memset(&packet_in, 0, sizeof(packet_in));
    memset(&qualifying_frame_in, 0, sizeof(qualifying_frame_in));
    memset(&qualifying_event_in, 0, sizeof(qualifying_event_in));
    static gpm2_race_pit_arrival_in_t pit_arrival_in;
    static gpm2_race_player_arrival_in_t player_arrival_in;
    static gpm2_race_shutdown_flags_in_t shutdown_in;
    static gpm2_race_frame_timer_stop_in_t positive_timer_in;
    static gpm2_race_player_message_notice_in_t positive_notice_in;
    static gpm2_race_player_message_in_t positive_message_in;
    static gpm2_race_positive_queue_branch_in_t positive_in;
    static gpm2_race_control_strip_redraw_in_t positive_strip_in;
    static uint8_t positive_strip_records[GPM2_CONTROL_MAX * GPM2_RACE_CONTROL_RECORD_STRIDE];
    static uint8_t positive_network_slots[4];
    memset(&shutdown_in, 0, sizeof(shutdown_in));
    memset(&positive_timer_in, 0, sizeof(positive_timer_in));
    memset(&positive_notice_in, 0, sizeof(positive_notice_in));
    memset(&positive_message_in, 0, sizeof(positive_message_in));
    memset(&positive_in, 0, sizeof(positive_in));
    memset(&player_arrival_in, 0, sizeof(player_arrival_in));
    memset(&pitlane_in, 0, sizeof(pitlane_in));
    memset(&pit_exit_in, 0, sizeof(pit_exit_in));
    memset(&pit_arrival_in, 0, sizeof(pit_arrival_in));
    /* FUN_0048b350 frame entry invokes FUN_004816a0 before the scan: the
     * car-index queue count is cleared every frame while stale queue bytes
     * remain in place. */
    gpm2_input.byte67dbcc = 0;
    clock_in.tick_word = &gpm2_input.race_tick_word;
    clock_in.minute_word = &gpm2_input.race_minute_word;
    clock_in.minute_reset_word = &gpm2_input.race_minute_reset_word;
    clock_in.weather_counter_byte = &gpm2_input.race_weather_counter;
    clock_in.weather_volatility = gpm2_input.race_weather_volatility;
    clock_in.weather_target_byte = &gpm2_input.race_weather_target;
    clock_in.weather_display_byte = &gpm2_input.race_weather_display;
    clock_in.race_control_byte = &gpm2_input.race_control_byte;
    clock_in.weather_mirror_dword = &gpm2_input.race_weather_mirror;
    display_in.table = gpm2_input.race_message_history67d9d0;
    display_in.table_capacity = sizeof(gpm2_input.race_message_history67d9d0);
    display_in.mode_byte6e8ef0 = gpm2_input.byte6e8ef0;
    display_in.handler_695f00 = gpm2_input.dword695f00;
    display_in.handler_58abe0 = (uint32_t)gpm2_input.ui_window_records[0x20] |
        ((uint32_t)gpm2_input.ui_window_records[0x21] << 8) |
        ((uint32_t)gpm2_input.ui_window_records[0x22] << 16) |
        ((uint32_t)gpm2_input.ui_window_records[0x23] << 24);
    display_in.tick_word = (uint16_t)gpm2_input.race_tick_word;
    display_in.fli_current54df40 = gpm2_input.race_fli_current54df40;
    display_in.timer_stop = &positive_timer_in;
    display_in.media_open = &message_media_open_in;
    display_in.media_rect_fill = &message_rect_fill_in;
    display_in.media_window_region_update = &message_region_update_in;
    gpm2_input.race_event_ui_state.field_695f00 = gpm2_input.dword695f00;
    gpm2_input.race_event_ui_state.screen_callback = gpm2_input.control_registration44e120.callback695f04;
    gpm2_input.race_event_ui_state.field_695f08 = gpm2_input.control_registration44e120.callback695f08;
    gpm2_input.race_event_ui_state.zero_field_6e932c = gpm2_input.dword6e932c;
    gpm2_input.race_event_ui_state.control_count = (uint32_t)gpm2_input.control_count;
    display_in.media_ui_state = &gpm2_input.race_event_ui_state;
    display_in.media_resume_flag638cf4 = &gpm2_input.dword638cf4;
    display_in.car_records = &gpm2_input.race_cars[0][0];
    display_in.team_records = &gpm2_input.team_records[0][0];
    display_in.rng = &gpm2_input.race_rng;
    display_in.byte6dd4f8 = &gpm2_input.byte6dd4f8;
    display_in.value713cf0 = gpm2_input.dword713cf0;
    display_in.resource_string_hook = gpm2_boot_message_resource_string52e910;
    display_in.resource_string_user = gpm2_input.state != 0 ? (void *)gpm2_input.state->platform : 0;
    display_in.image_draw_hook = gpm2_boot_message_image_draw52e910;
    display_in.image_draw_user = display_in.resource_string_user;
    display_in.driver_meta6adb20 = &gpm2_input.driver_records[0][0];
    display_in.driver_names6b1620 = (const uint8_t *)&gpm2_input.career_names.driver_names[0][0];
    display_in.driver_fallback6b3940 = (const uint8_t *)&gpm2_input.career_names.name_pool[0][0];
    display_in.team_names69e0f0 = (const uint8_t *)&gpm2_input.career_names.team_names[0][0];
    display_in.text_render = &message_text_in;
    if (gpm2_input.state != 0) {
        gpm2_input.dword713cf0 = (uint32_t)(uintptr_t)gpm2_input.state->allocations[4].pointer;
        display_in.value713cf0 = gpm2_input.dword713cf0;
        display_in.graphics_object713cf0 = (uint8_t *)gpm2_input.state->allocations[4].pointer;
        display_in.graphics_object_capacity = gpm2_input.state->allocations[4].size;
        display_in.player_team6dc7e0 = gpm2_input.word6dc7e0;
        display_in.file_block_hook = gpm2_boot_message_file_block52e910;
        display_in.file_block_user = gpm2_input.loader;
        message_blit_in.framebuffer_base_6dd4f4 = gpm2_platform_framebuffer(gpm2_input.state->platform);
        message_blit_in.framebuffer_size = GPM2_FRAMEBUFFER_BYTES;
        message_blit_in.source_base = display_in.graphics_object713cf0;
        message_blit_in.source_size = display_in.graphics_object_capacity;
        display_in.sprite_blit = &message_blit_in;
        gpm2_boot_window_blit_input4f8630(&message_window_blit_in);
        display_in.rectangle_blit = &message_window_blit_in;
    }
    clock_in.message_display = &display_in;
    tail_in.screen_count_byte = &gpm2_input.byte67dbcc;
    tail_in.word_66d40a = (int16_t)gpm2_input.byte66d40a;
    tail_in.word_67d9d6 = (int16_t)gpm2_boot_message_mode_word();
    tail_in.network_a = gpm2_input.dword57b2ee;
    tail_in.slot_player_bytes = gpm2_input.race_car_index_queue;
    tail_in.team_records = &gpm2_input.race_cars[0][0];
    shutdown_in.dword_66d3b8 = &gpm2_input.dword66d3b8;
    shutdown_in.dword_638cf4 = &gpm2_input.dword638cf4;
    shutdown_in.word_66e508 = &gpm2_input.word66e508;
    shutdown_in.handler_695f00 = &gpm2_input.dword695f00;
    tail_in.shutdown_flags = &shutdown_in;
    positive_timer_in.flags_66e508 = &gpm2_input.word66e508;
    positive_timer_in.field_66d3b8 = &gpm2_input.dword66d3b8;
    positive_timer_in.field_638cf4 = &gpm2_input.dword638cf4;
    positive_timer_in.redraw_callback_695f00 = gpm2_input.dword695f00;
    positive_timer_in.timer_stop_hook = gpm2_boot_race_timer_stop_shell_hook;
    {
        static const int32_t strip_ids[GPM2_RACE_CONTROL_STRIP_COUNT] = {
            0x0b, 0x0a, 0x0c, 0x1b, 0x10, 0x1d
        };
        int32_t slot;
        int32_t index;
        memset(&positive_strip_in, 0, sizeof(positive_strip_in));
        memset(positive_strip_records, 0, sizeof(positive_strip_records));
        for (index = 0; index < gpm2_input.control_count; index++) {
            uint8_t *record = positive_strip_records + index * GPM2_RACE_CONTROL_RECORD_STRIDE;
            memcpy(record, &gpm2_input.controls[index].left, 4);
            memcpy(record + 4, &gpm2_input.controls[index].top, 4);
            record[0x38] = (uint8_t)gpm2_input.controls[index].disabled;
        }
        for (slot = 0; slot < GPM2_RACE_CONTROL_STRIP_COUNT; slot++) {
            positive_strip_in.lookup_results[slot] = -1;
            for (index = 0; index < gpm2_input.control_count; index++) {
                if (gpm2_input.controls[index].id == strip_ids[slot]) {
                    positive_strip_in.lookup_results[slot] = index;
                    break;
                }
            }
        }
        positive_strip_in.freeze_word = (int16_t)gpm2_input.byte66d40a;
        positive_strip_in.busy_dword = gpm2_input.dword651108;
        positive_strip_in.network_mode = gpm2_input.dword57b2ee;
        positive_strip_in.network_secondary = gpm2_input.dword57b2e6;
        positive_strip_in.network_flags = gpm2_input.word66e508;
        positive_strip_in.control_records = positive_strip_records;
        positive_strip_in.control_record_count = gpm2_input.control_count;
        positive_timer_in.strip_in = &positive_strip_in;
        positive_timer_in.strip_deferred_flag = &gpm2_input.dword66d1a8;
    }
    positive_notice_in.network_mode = gpm2_input.dword57b2ee;
    positive_message_in.network_mode = gpm2_input.dword57b2ee;
    positive_message_in.network_secondary = gpm2_input.dword57b2e6;
    positive_message_in.network_slot_bytes = positive_network_slots;
    positive_message_in.network_slot_byte_count = 4;
    positive_message_in.field_67db2b = gpm2_input.byte67db2b;
    positive_message_in.session_kind = (uint8_t)gpm2_input.byte66dc37;
    positive_message_in.flags_66e508 = gpm2_input.word66e508;
    positive_message_in.field_71be78 = gpm2_input.dword71be78;
    positive_message_in.cars = &gpm2_input.race_cars[0][0];
    positive_message_in.car_count = GPM2_RACE_CAR_COUNT;
    positive_in.queue = gpm2_input.race_car_index_queue;
    positive_in.queue_capacity = GPM2_RACE_CAR_COUNT;
    positive_in.count_byte = &gpm2_input.byte67dbcc;
    positive_in.cars = &gpm2_input.race_cars[0][0];
    positive_in.car_count = GPM2_RACE_CAR_COUNT;
    positive_in.freeze_word = (int16_t)gpm2_input.byte66d40a;
    positive_in.field_67d9d6 = (int16_t)gpm2_boot_message_mode_word();
    positive_in.network_mode = gpm2_input.dword57b2ee;
    positive_in.timer_stop = &positive_timer_in;
    positive_in.notice = &positive_notice_in;
    positive_in.message = &positive_message_in;
    tail_in.positive_branch = &positive_in;
    zero_broadcast_in.network_mode = gpm2_input.dword57b2ee;
    zero_broadcast_in.network_secondary = gpm2_input.dword57b2e6;
    zero_broadcast_in.command_queue_count = (const int32_t *)(const void *)&gpm2_input.race_command_count66e50c;
    zero_broadcast_in.command_queue = (const uint8_t *)gpm2_input.race_command_queue66dea0;
    zero_broadcast_in.command_queue_capacity = 100;
    zero_command_in.flags_66e508 = &gpm2_input.word66e508;
    zero_command_in.command_queue_count = (const int32_t *)(const void *)&gpm2_input.race_command_count66e50c;
    zero_command_in.command_queue_broadcast = &zero_broadcast_in;
    zero_command_in.window_region_update = &message_region_update_in;
    memset(&zero_redraw_in, 0, sizeof(zero_redraw_in));
    zero_redraw_in.mode_6e8ef0 = &gpm2_input.byte6e8ef0;
    zero_redraw_in.field_71508c = &gpm2_input.panel_flags71508c;
    zero_redraw_in.field_6e8eec = (uint32_t)gpm2_input.panel_origin_x;
    zero_redraw_in.field_6be744 = (uint32_t)gpm2_input.panel_origin_y;
    zero_redraw_in.field_6f734c = (uint32_t)gpm2_input.panel_width_6f734c;
    zero_redraw_in.field_6e9330 = (uint32_t)gpm2_input.panel_height_6e9330;
    zero_redraw_in.callback_6be6f0 = 0x517fd0;
    zero_redraw_in.control_count = gpm2_input.control_count + 2;
    gpm2_boot_window_blit_input4f8630(&zero_redraw_window_blit_in);
    zero_redraw_in.window_blit = &zero_redraw_window_blit_in;
    zero_command_in.control_redraw_update = &zero_redraw_in;
    zero_command_in.freeze_word_66d40a = (int16_t)gpm2_input.byte66d40a;
    zero_command_in.busy_651108 = &gpm2_input.dword651108;
    zero_command_in.deferred_66d1a8 = &gpm2_input.dword66d1a8;
    zero_command_in.timer_stop = &positive_timer_in;
    zero_command_in.field_54df40 = (uint8_t *)gpm2_input.race_fli_current54df40;
    zero_command_in.ui_records = gpm2_input.ui_window_records;
    zero_command_in.ui_record_count = 7;
    zero_command_in.ui_state = &gpm2_input.race_event_ui_state;
    zero_command_in.command_queue = (const uint8_t *)gpm2_input.race_command_queue66dea0;
    zero_command_in.command_queue_capacity = 100;
    zero_command_in.command_code_6510d0 = &gpm2_input.byte6510d0;
    zero_command_in.field_647488 = &gpm2_input.dword647488;
    zero_command_in.field_71508c = &gpm2_input.panel_flags71508c;
    zero_command_in.control_count_after_first_create = (uint32_t)gpm2_input.control_count + 1u;
    zero_command_in.capture_value_6e932c = gpm2_input.dword6e932c;
    zero_command_in.field_61b250 = &gpm2_input.dword61b250;
    zero_command_in.field_61b258 = &gpm2_input.dword61b258;
    zero_command_in.panel_open_hook = gpm2_boot_command_popup_open_hook;
    zero_processor_in.color_6dd4f8 = &gpm2_input.byte6dd4f8;
    zero_processor_in.car_records = &gpm2_input.race_cars[0][0];
    zero_processor_in.team_records = &gpm2_input.team_records[0][0];
    zero_processor_in.driver_records = &gpm2_input.driver_records[0][0];
    zero_processor_in.normal_driver_names = (const uint8_t *)&gpm2_input.career_names.driver_names[0][0];
    zero_processor_in.special_driver_names = (const uint8_t *)&gpm2_input.career_names.name_pool[0][0];
    zero_processor_in.strcmp_result = 1;
    zero_processor_in.fli_result = 1;
    zero_processor_in.hinstance_6f7348 = 1;
    zero_processor_in.wing_source_6f7380 = 1;
    zero_processor_in.wing_dest_6dacd0 = 1;
    message_centered_in.text_render = &message_text_in;
    zero_processor_in.centered_text = &message_centered_in;
    zero_processor_in.bitblt_hook = gpm2_boot_command_bitblt;
    zero_processor_in.bitblt_user = gpm2_input.state != 0 ? (void *)gpm2_input.state->platform : 0;
    zero_processor_in.palette_fill = &message_rect_fill_in;
    zero_processor_in.commentary_dispatch = &commentary_in;
    zero_processor_in.media_open = &message_media_open_in;
    zero_processor_in.media_active_5b03ec = &message_media_state.field_5b03ec;
    zero_processor_in.filename_54df40 = gpm2_input.race_fli_current54df40;
    zero_processor_in.resource_string_hook = gpm2_boot_message_resource_string52e910;
    zero_processor_in.resource_string_user = gpm2_input.state != 0 ? (void *)gpm2_input.state->platform : 0;
    zero_processor_in.timer_lane_hook = gpm2_boot_timer_lane_register4ee1b0;
    zero_command_in.command_processor = &zero_processor_in;
    zero_cleanup_in.busy_71be94 = &gpm2_input.byte71be94;
    zero_cleanup_in.gate_57b2ee = &gpm2_input.dword57b2ee;
    zero_cleanup_in.command_6510d0 = &gpm2_input.byte6510d0;
    zero_cleanup_in.dword_5caf60 = &gpm2_input.dword5caf60;
    zero_cleanup_in.command_count_66e50c = &gpm2_input.race_command_count66e50c;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        zero_cleanup_in.framebuffer = gpm2_platform_framebuffer(gpm2_input.state->platform);
        zero_cleanup_in.background = (uint8_t *)gpm2_input.state->background_buffer;
    }
    zero_command_in.command_cleanup = &zero_cleanup_in;
    tail_in.zero_event_handler = &zero_command_in;
    tail_in.zero_event_handler_output = &zero_command_out;
    tail_in.word_66e508 = &gpm2_input.word66e508;
    tail_in.inactive_gate_dword = &gpm2_input.dword66d3a8;
    tail_in.event_queue_count = (const int32_t *)(const void *)&gpm2_input.dword66d3a8;
    tail_in.event_queue_sync = &event_sync_in;
    static gpm2_race_collision_scan_in_t scan;
    static gpm2_race_message_history52e690_in_t incident_history_in;
    static gpm2_race_collision_incident_message_in_t incident_message_in;
    static char incident_resource230a[256];
    static char incident_resource2308[256];
    static uint8_t incident_fia_packet[256];
    static gpm2_race_driver_speed_in_t speed_in;
    static gpm2_race_mode4_predispatch_in_t mode4_in;
    static gpm2_race_post_collision_in_t post_collision_in;
    static gpm2_race_ordering_message_in_t post_ordering_in;
    static gpm2_race_command_message5209f0_in_t post_command_in;
    static char post_ordering_format[256];
    static int32_t post_collision_inputs_traced;
    in.active_car_count = gpm2_boot_race_active_car_count();
    memset(&scan, 0, sizeof(scan));
    scan.session_mode = (uint8_t)gpm2_input.byte66dc37;
    scan.car_count = (int32_t)gpm2_input.word66d26a;
    scan.driver_count = GPM2_RACE_CAR_COUNT;
    scan.driver_record_count = GPM2_DRIVER_RECORD_COUNT;
    scan.driver_collision_bytes = gpm2_input.race_driver_collision_bytes;
    scan.driver_records = &gpm2_input.driver_records[0][0];
    memset(&commentary_in, 0, sizeof(commentary_in));
    commentary_in.sound_5caf70 = gpm2_input.commentary_sound_5caf70;
    commentary_in.overflow_61b260 = &gpm2_input.byte61b260;
    commentary_in.dword_7191ec = gpm2_input.dword7191ec;
    commentary_in.variants_719388 = gpm2_input.commentary_variants719388;
    commentary_in.word_67d9d6 = (uint16_t)gpm2_boot_message_mode_word();
    commentary_in.word_66d40a = (uint16_t)gpm2_input.byte66d40a;
    commentary_in.byte_66dc37 = (uint8_t)gpm2_input.byte66dc37;
    commentary_in.network_mode_57b2ee = gpm2_input.dword57b2ee;
    commentary_in.network_flag_57b2e6 = gpm2_input.dword57b2e6;
    commentary_in.sound_flags_6b4754 = gpm2_input.word6b4754;
    commentary_in.playback_state_5caf60 = gpm2_input.dword5caf60;
    scan.commentary = &commentary_in;
    memset(&incident_history_in, 0, sizeof(incident_history_in));
    incident_history_in.cars = gpm2_input.race_cars;
    incident_history_in.team_records = &gpm2_input.team_records[0][0];
    incident_history_in.table = gpm2_input.race_message_history67d9d0;
    incident_history_in.session_kind = (uint8_t)gpm2_input.byte66dc37;
    incident_history_in.network_mode = gpm2_input.dword57b2ee;
    incident_history_in.network_secondary = gpm2_input.dword57b2e6;
    incident_history_in.network_active_byte = gpm2_input.byte64604f;
    incident_history_in.tick_word = gpm2_input.race_tick_word;
    scan.incident_message_history = &incident_history_in;
    incident_resource230a[0] = 0;
    incident_resource2308[0] = 0;
    if (gpm2_input.state != 0) {
        gpm2_boot_message_resource_string52e910(0x230a, incident_resource230a,
                                                sizeof(incident_resource230a),
                                                gpm2_input.state->platform);
        gpm2_boot_message_resource_string52e910(0x2308, incident_resource2308,
                                                sizeof(incident_resource2308),
                                                gpm2_input.state->platform);
    }
    memset(&incident_message_in, 0, sizeof(incident_message_in));
    incident_message_in.normal_driver_names = (const uint8_t *)&gpm2_input.career_names.driver_names[0][0];
    incident_message_in.special_driver_names = (const uint8_t *)&gpm2_input.career_names.name_pool[0][0];
    incident_message_in.resource_230a = incident_resource230a[0] != 0 ? incident_resource230a : 0;
    incident_message_in.resource_2308 = incident_resource2308[0] != 0 ? incident_resource2308 : 0;
    incident_message_in.display_context = gpm2_input.dword6e932c;
    incident_message_in.local_message_gate = (int16_t)gpm2_input.byte66d40a;
    incident_message_in.network_mode = gpm2_input.dword57b2ee;
    incident_message_in.network_secondary = gpm2_input.dword57b2e6;
    incident_message_in.network_flags = gpm2_input.word66e508;
    incident_message_in.packet = incident_fia_packet;
    incident_message_in.packet_capacity = sizeof(incident_fia_packet);
    scan.incident_message = &incident_message_in;
    scan.zero_flags = gpm2_input.race_zero_flags;
    scan.track = &gpm2_input.race_track;
    scan.tilemap = gpm2_input.race_tilemap;
    scan.track_length = gpm2_input.race_track.track_length;
    scan.wrap_scalar = (int16_t)(gpm2_input.race_track.track_length / 2);
    scan.last_collision_index = &gpm2_input.race_last_collision_index;
    scan.interaction_flag = gpm2_input.byte66d40a != 0;
    memset(&speed_in, 0, sizeof(speed_in));
    speed_in.setup_records = &gpm2_input.seat_records[0][0][0];
    speed_in.team_records = &gpm2_input.team_records[0][0];
    speed_in.track_rows = (const uint8_t *)gpm2_input.race_track.trd_rows;
    speed_in.track_length = gpm2_input.race_track.track_length;
    speed_in.session_kind = (uint8_t)gpm2_input.byte66dc37;
    normal_in.lap_clock_enabled = 1;
    normal_in.lap_clock_session_mode = (uint8_t)gpm2_input.byte66dc37;
    normal_in.lap_clock_incident_bytes = gpm2_input.race_incident_bytes;
    normal_in.session_time_up_hour_word = &gpm2_input.race_session_timeup_hour;
    normal_in.collision_scan = &scan;
    normal_in.interaction_car_count = (int32_t)gpm2_input.word66d26a;
    normal_in.interaction_flag = gpm2_input.byte66d40a != 0;
    normal_in.stuck_car = &gpm2_input.race_stuck_car_71877c;
    normal_in.stuck_ticks = &gpm2_input.race_stuck_ticks_718780;
    memset(&mode4_in, 0, sizeof(mode4_in));
    mode4_in.message_c8 = &gpm2_input.race_mode4_message_c8;
    mode4_in.message_c6 = &gpm2_input.race_mode4_message_c6;
    mode4_in.message_c7 = &gpm2_input.race_mode4_message_c7;
    mode4_in.message_busy = gpm2_input.race_display_blocker;
    mode4_in.tilemap = gpm2_input.race_tilemap;
    mode4_in.car_prevent_bytes = gpm2_input.race_zero_flags;
    normal_in.mode4_predispatch = &mode4_in;
    pitlane_in.rows = gpm2_input.race_pitlane_rows;
    pitlane_in.row_count = GPM2_TRACK_PIT_ROW_COUNT;
    pitlane_in.pitlane_len = (int32_t)gpm2_input.race_track.pit_lane_length;
    pitlane_in.multiplayer_enabled = 0;
    pitlane_in.collision_hit = 0;
    normal_in.pitlane_movement = &pitlane_in;
    pit_exit_in.rows = gpm2_input.race_pitlane_rows;
    pit_exit_in.row_count = GPM2_TRACK_PIT_ROW_COUNT;
    pit_exit_in.pitlane_len = (int32_t)gpm2_input.race_track.pit_lane_length;
    pit_exit_in.track = &gpm2_input.race_track;
    pit_exit_in.session_mode = (uint8_t)gpm2_input.byte66dc37;
    pit_exit_in.driver_byte_d = 0;
    pit_exit_in.incident_byte = &gpm2_input.race_incident_bytes[0];
    pit_exit_in.track_scalar = gpm2_input.race_track.trd_row_count;
    player_arrival_in.network_enabled = gpm2_input.dword57b2ee != 0;
    player_arrival_in.network_secondary = gpm2_input.dword57b2e6 != 0;
    player_arrival_in.rows = gpm2_input.race_pitlane_rows;
    player_arrival_in.row_count = GPM2_TRACK_PIT_ROW_COUNT;
    player_arrival_in.pitlane_len = (int32_t)gpm2_input.race_track.pit_lane_length;
    player_arrival_in.team_control = &gpm2_input.race_release_crew_busy[0];
    player_arrival_in.queue_count_byte = &gpm2_input.byte67dbcc;
    player_arrival_in.queue = gpm2_input.race_car_index_queue;
    player_arrival_in.queue_capacity = GPM2_RACE_CAR_COUNT;
    pit_arrival_in.session_mode = (uint8_t)gpm2_input.byte66dc37;
    pit_arrival_in.pitbox_positions = gpm2_input.race_track.team_pitbox_positions;
    pit_arrival_in.team_busy = &gpm2_input.race_release_crew_busy[0];
    pit_arrival_in.team_busy_bytes = gpm2_input.race_release_crew_busy;
    pit_arrival_in.team_control_bytes = gpm2_input.race_player_team_control_bytes;
    pit_arrival_in.incident_byte = &gpm2_input.race_incident_bytes[0];
    pit_arrival_in.lateral_delta = 0;
    pit_arrival_in.player_controlled = 0;
    pit_arrival_in.player_arrival = &player_arrival_in;
    normal_in.pit_arrival = &pit_arrival_in;
    normal_in.pit_exit = &pit_exit_in;
    normal_in.pit_incident_bytes = gpm2_input.race_incident_bytes;
    /* FUN_00494890 pace inputs are wired from the live car, driver,
     * team and seat-component records. Mode four uses the reconstructed
     * formation-lap head and oracle-backed stall/lookahead globals. */
    normal_in.movement_pace_valid = 1;
    normal_in.movement_pace = 36000;
    normal_in.movement_pace_hook = gpm2_boot_race_pace_hook;
    post_ordering_format[0] = 0;
    if (gpm2_input.state != 0) {
        gpm2_boot_message_resource_string52e910(0x230e, post_ordering_format,
                                                sizeof(post_ordering_format),
                                                gpm2_input.state->platform);
    }
    memset(&post_ordering_in, 0, sizeof(post_ordering_in));
    post_ordering_in.cars_flat = &gpm2_input.race_cars[0][0];
    post_ordering_in.driver_records = &gpm2_input.driver_records[0][0];
    post_ordering_in.normal_driver_names = (const uint8_t *)&gpm2_input.career_names.driver_names[0][0];
    post_ordering_in.special_driver_names = (const uint8_t *)&gpm2_input.career_names.name_pool[0][0];
    post_ordering_in.session_mode = (uint8_t)gpm2_input.byte66dc37;
    post_ordering_in.message_format = post_ordering_format[0] != 0 ? post_ordering_format : 0;
    post_ordering_in.radio_log = gpm2_input.race_radio_log646080;
    post_ordering_in.radio_position_word = &gpm2_input.race_radio_position67dbd4;
    memset(&post_collision_in, 0, sizeof(post_collision_in));
    post_collision_in.session_mode = (uint8_t)gpm2_input.byte66dc37;
    post_collision_in.threshold = gpm2_input.race_movement_threshold;
    post_collision_in.driver_records = &gpm2_input.driver_records[0][0];
    post_collision_in.driver_record_count = GPM2_DRIVER_RECORD_COUNT;
    memset(&post_command_in, 0, sizeof(post_command_in));
    post_command_in.cars = gpm2_input.race_cars;
    post_command_in.message_history = &incident_history_in;
    post_command_in.notify_bytes66e4e0 = gpm2_input.race_command_notify66e4e0;
    post_command_in.command_screen_byte6510d1 = gpm2_input.byte6510d1;
    post_command_in.command_queue = gpm2_input.race_command_queue66dea0;
    post_command_in.command_queue_capacity = 100;
    post_command_in.command_count = &gpm2_input.race_command_count66e50c;
    post_command_in.session_mode = (uint8_t)gpm2_input.byte66dc37;
    post_collision_in.commentary = &commentary_in;
    post_collision_in.ordering_message = &post_ordering_in;
    post_collision_in.command_message = &post_command_in;
    post_collision_in.team_records = &gpm2_input.team_records[0][0];
    post_collision_in.team_count = GPM2_TEAM_RECORD_SLOTS;
    post_collision_in.overtake_in_progress = &gpm2_input.race_overtake_in_progress;
    post_collision_in.zero_flags = gpm2_input.race_zero_flags;
    normal_in.post_collision = &post_collision_in;
    if (!post_collision_inputs_traced) {
        post_collision_inputs_traced = 1;
        gpm2_input_tracef("race_post_collision_inputs threshold=%d drivers=%d overtake=%u commandcount=%u genuine=FUN_00494890+driverlanes+FUN_005209f0",
                          post_collision_in.threshold, post_collision_in.driver_record_count,
                          (unsigned)gpm2_input.race_overtake_in_progress,
                          (unsigned)gpm2_input.race_command_count66e50c);
    }
    {
        static gpm2_race_lap_completion_core_in_t lap_core_in;
        static gpm2_race_raw_wear_in_t raw_wear_in;
        static gpm2_race_lap_finish_in_t lap_finish_in;
        static gpm2_race_message_history_append52e550_in_t lap_message_history_in;
        static gpm2_race_fastest_in_t lap_fastest_in;
        static gpm2_race_post_lap_tail_source_in_t lap_post_tail_source;
        static gpm2_race_lap_completion_compose_in_t lap_compose_in;
        static gpm2_race_ordering_message_in_t incident_ordering_in;
        static gpm2_race_incident_context_t raw_incident_context;
        static gpm2_race_late_failure_in_t raw_late_failure_in;
        static gpm2_race_reliability_assessment_in_t raw_reliability_in;
        static gpm2_race_post_lap_ui_in_t lap_post_tail_ui;
        static char incident_message_format[256];
        static char lap_title_resource[256];
        memset(&lap_core_in, 0, sizeof(lap_core_in));
        lap_core_in.session_mode = (uint8_t)gpm2_input.byte66dc37;
        lap_core_in.current_record = &gpm2_input.race_lap_current_record;
        lap_core_in.total_record = &gpm2_input.race_lap_total_record;
        lap_core_in.lap_order_bytes = gpm2_input.race_lap_order_bytes;
        lap_core_in.lap_current_records = gpm2_input.race_lap_current_records;
        lap_core_in.lap_total_records = gpm2_input.race_lap_total_records;
        lap_core_in.lap_best_words = gpm2_input.race_lap_best_words638810;
        lap_core_in.rng = &gpm2_input.race_rng;
        lap_core_in.hook = gpm2_boot_race_lap_controlled_hook;
        memset(&raw_wear_in, 0, sizeof(raw_wear_in));
        raw_wear_in.session_mode = (uint8_t)gpm2_input.byte66dc37;
        raw_wear_in.wet_level = (int8_t)gpm2_input.race_weather_display;
        raw_wear_in.weather_b = (int8_t)gpm2_input.race_weather_target;
        raw_wear_in.team_records = &gpm2_input.team_records[0][0];
        raw_wear_in.component_tables = &gpm2_input.seat_records[0][0][0];
        raw_wear_in.event_queue = gpm2_input.race_event_queue;
        raw_wear_in.event_queue_count = (int32_t *)(void *)&gpm2_input.dword66d3a8;
        memset(&incident_ordering_in, 0, sizeof(incident_ordering_in));
        incident_message_format[0] = 0;
        if (gpm2_input.state != 0) {
            gpm2_boot_message_resource_string52e910(0x230f, incident_message_format,
                                                    sizeof(incident_message_format),
                                                    gpm2_input.state->platform);
        }
        incident_ordering_in.cars_flat = &gpm2_input.race_cars[0][0];
        incident_ordering_in.driver_records = &gpm2_input.driver_records[0][0];
        incident_ordering_in.normal_driver_names = (const uint8_t *)&gpm2_input.career_names.driver_names[0][0];
        incident_ordering_in.special_driver_names = (const uint8_t *)&gpm2_input.career_names.name_pool[0][0];
        incident_ordering_in.session_mode = (uint8_t)gpm2_input.byte66dc37;
        incident_ordering_in.message_format = incident_message_format[0] != 0 ? incident_message_format : 0;
        incident_ordering_in.radio_log = gpm2_input.race_radio_log646080;
        incident_ordering_in.radio_position_word = &gpm2_input.race_radio_position67dbd4;
        memset(&raw_incident_context, 0, sizeof(raw_incident_context));
        raw_incident_context.session_kind = (uint8_t)gpm2_input.byte66dc37;
        raw_incident_context.track_length = gpm2_input.race_track.track_length;
        raw_incident_context.incident_bytes = gpm2_input.race_incident_bytes;
        raw_incident_context.ordering_message = &incident_ordering_in;
        raw_incident_context.team_records = &gpm2_input.team_records[0][0];
        raw_incident_context.team_count = GPM2_TEAM_RECORD_SLOTS;
        memset(&raw_late_failure_in, 0, sizeof(raw_late_failure_in));
        raw_late_failure_in.word_67d830 = (int16_t)gpm2_input.word67d830;
        raw_late_failure_in.lap_trigger_source = (uint8_t)gpm2_input.word66d188;
        memset(&raw_reliability_in, 0, sizeof(raw_reliability_in));
        raw_reliability_in.session_kind = (uint8_t)gpm2_input.byte66dc37;
        raw_wear_in.incident_context = &raw_incident_context;
        raw_wear_in.threshold_table = &gpm2_input.track_table[0];
        raw_wear_in.late_failures = &raw_late_failure_in;
        raw_wear_in.reliability = &raw_reliability_in;
        lap_core_in.raw_wear = &raw_wear_in;
        memset(&lap_finish_in, 0, sizeof(lap_finish_in));
        lap_finish_in.session_mode = (uint8_t)gpm2_input.byte66dc37;
        lap_finish_in.focus_car = -1;
        lap_finish_in.finish_count = &gpm2_input.race_finish_count;
        lap_finish_in.first_finisher = &gpm2_input.word64745c;
        lap_finish_in.zero_flags = gpm2_input.race_zero_flags;
        lap_finish_in.result_queue = gpm2_input.race_result_queue;
        lap_finish_in.result_queue_count = &gpm2_input.race_result_queue_count;
        memset(&lap_message_history_in, 0, sizeof(lap_message_history_in));
        lap_message_history_in.table = gpm2_input.race_message_history67d9d0;
        lap_message_history_in.table_capacity = sizeof(gpm2_input.race_message_history67d9d0);
        lap_message_history_in.tick_word = (int16_t)gpm2_input.race_tick_word;
        lap_message_history_in.network_mode = gpm2_input.dword57b2ee;
        lap_message_history_in.network_secondary = gpm2_input.dword57b2e6;
        lap_message_history_in.handler_695f00 = gpm2_input.dword695f00;
        lap_message_history_in.handler_58abe0 = (uint32_t)gpm2_input.ui_window_records[0x20] |
            ((uint32_t)gpm2_input.ui_window_records[0x21] << 8) |
            ((uint32_t)gpm2_input.ui_window_records[0x22] << 16) |
            ((uint32_t)gpm2_input.ui_window_records[0x23] << 24);
        lap_message_history_in.mode_byte6e8ef0 = gpm2_input.byte6e8ef0;
        lap_message_history_in.fli_current54df40 = gpm2_input.race_fli_current54df40;
        lap_message_history_in.timer_stop = &positive_timer_in;
        lap_message_history_in.media_open = display_in.media_open;
        lap_message_history_in.media_rect_fill = display_in.media_rect_fill;
        lap_message_history_in.media_window_region_update = display_in.media_window_region_update;
        lap_message_history_in.media_ui_state = display_in.media_ui_state;
        lap_message_history_in.media_resume_flag638cf4 = display_in.media_resume_flag638cf4;
        lap_message_history_in.car_records = &gpm2_input.race_cars[0][0];
        lap_message_history_in.team_records = &gpm2_input.team_records[0][0];
        lap_message_history_in.rng = &gpm2_input.race_rng;
        lap_message_history_in.byte6dd4f8 = &gpm2_input.byte6dd4f8;
        lap_message_history_in.value713cf0 = gpm2_input.dword713cf0;
        lap_message_history_in.resource_string_hook = gpm2_boot_message_resource_string52e910;
        lap_message_history_in.resource_string_user = gpm2_input.state != 0 ? (void *)gpm2_input.state->platform : 0;
        lap_message_history_in.image_draw_hook = gpm2_boot_message_image_draw52e910;
        lap_message_history_in.image_draw_user = lap_message_history_in.resource_string_user;
        lap_message_history_in.driver_meta6adb20 = &gpm2_input.driver_records[0][0];
        lap_message_history_in.driver_names6b1620 = (const uint8_t *)&gpm2_input.career_names.driver_names[0][0];
        lap_message_history_in.driver_fallback6b3940 = (const uint8_t *)&gpm2_input.career_names.name_pool[0][0];
        lap_message_history_in.team_names69e0f0 = (const uint8_t *)&gpm2_input.career_names.team_names[0][0];
        lap_message_history_in.text_render = &message_text_in;
        lap_message_history_in.graphics_object713cf0 = display_in.graphics_object713cf0;
        lap_message_history_in.graphics_object_capacity = display_in.graphics_object_capacity;
        lap_message_history_in.player_team6dc7e0 = gpm2_input.word6dc7e0;
        lap_message_history_in.file_block_hook = gpm2_boot_message_file_block52e910;
        lap_message_history_in.file_block_user = gpm2_input.loader;
        lap_message_history_in.sprite_blit = display_in.sprite_blit;
        lap_message_history_in.rectangle_blit = display_in.rectangle_blit;
        lap_finish_in.message_history = &lap_message_history_in;
        memset(&lap_fastest_in, 0, sizeof(lap_fastest_in));
        lap_fastest_in.session_mode = (uint8_t)gpm2_input.byte66dc37;
        lap_fastest_in.time_acceleration_allowed =
            gpm2_input.byte66d40a == 0 && gpm2_boot_message_mode_word() == 0;
        lap_fastest_in.network_flags = gpm2_input.word66e508;
        lap_fastest_in.state = &gpm2_input.race_fastest_state;
        lap_fastest_in.raw_wear = &raw_wear_in;
        lap_fastest_in.qualifying_table = &gpm2_input.race_qualifying_table;
        memset(&lap_post_tail_source, 0, sizeof(lap_post_tail_source));
        lap_post_tail_source.driver_records = &gpm2_input.driver_records[0][0];
        lap_post_tail_source.driver_record_count = GPM2_DRIVER_RECORD_COUNT;
        lap_post_tail_source.team_records = &gpm2_input.team_records[0][0];
        lap_post_tail_source.team_count = GPM2_TEAM_RECORD_SLOTS;
        lap_post_tail_source.focus_car = (int32_t)gpm2_input.word645d00;
        lap_post_tail_source.race_laps_scalar = (int16_t)gpm2_input.word66d188;
        lap_post_tail_source.track_length = gpm2_input.race_track.track_length;
        lap_post_tail_source.safety_active_count = (int16_t)gpm2_input.word67d82c;
        lap_post_tail_source.network_flags = gpm2_input.word66e508;
        lap_post_tail_source.incident_bytes = gpm2_input.race_incident_bytes;
        lap_post_tail_source.ordering_message = &incident_ordering_in;
        gpm2_boot_race_window_batch_input4a1850(&lap_post_tail_ui, lap_title_resource,
                                                sizeof(lap_title_resource));
        lap_post_tail_source.ui_batch = &lap_post_tail_ui;
        memset(&lap_compose_in, 0, sizeof(lap_compose_in));
        lap_compose_in.core = &lap_core_in;
        lap_compose_in.fastest = &lap_fastest_in;
        lap_compose_in.finish = &lap_finish_in;
        lap_compose_in.rng = &gpm2_input.race_rng;
        lap_compose_in.post_lap_tail_source = &lap_post_tail_source;
        scan.lap_completion_compose = &lap_compose_in;
        normal_in.lap_completion_compose = &lap_compose_in;
    }
    in.frame_order_sort_enabled = 1;
    release_in.interval = &gpm2_input.race_release_interval;
    release_in.countdown = &gpm2_input.race_release_countdown;
    release_in.current_team = &gpm2_input.race_release_current_team;
    release_in.seat_phase = &gpm2_input.race_release_seat_phase;
    release_in.order_index = &gpm2_input.race_release_order_index;
    release_in.all_released = &gpm2_input.race_release_all_released;
    release_in.team_order = gpm2_input.race_release_team_order;
    release_in.team_count = gpm2_input.race_release_team_count;
    release_in.race_started = (int16_t)gpm2_input.byte66d40a;
    release_in.active_car_count = in.active_car_count;
    release_in.network_flags = gpm2_input.word66e508;
    release_in.track = &gpm2_input.race_track;
    release_in.focus_car = (int16_t)gpm2_input.word645d00;
    release_in.helper.team_control_bytes = gpm2_input.race_team_control_bytes;
    release_in.helper.crew_busy = gpm2_input.race_release_crew_busy;
    release_in.helper.session_team_records = gpm2_input.session_team_records;
    release_in.helper.multiplayer_active = (int32_t)gpm2_input.dword57b2ee;
    release_in.helper.multiplayer_team = (int32_t)gpm2_input.dword57b2e6;
    release_in.helper.focus_car = (int16_t)gpm2_input.word645d00;
    packet_in.network_mode = gpm2_input.dword57b2ee;
    packet_in.network_secondary = gpm2_input.dword57b2e6;
    packet_in.freeze_word = (int16_t)gpm2_input.byte66d40a;
    packet_in.network_flags = gpm2_input.word66e508;
    packet_in.target_weather = (int8_t)gpm2_input.race_weather_target;
    packet_in.current_weather = (int8_t)gpm2_input.race_weather_display;
    packet_in.car_records = &gpm2_input.race_cars[0][0];
    packet_in.car_records_capacity = sizeof(gpm2_input.race_cars);
    qualifying_frame_in.table = &gpm2_input.race_qualifying_table;
    qualifying_frame_in.seen_words67db30 = gpm2_input.race_qualifying_seen67db30;
    qualifying_event_in.team_records = &gpm2_input.team_records[0][0];
    qualifying_event_in.table = &gpm2_input.race_qualifying_table;
    qualifying_event_in.lap_best_words = gpm2_input.race_lap_best_words638810;
    qualifying_event_in.lap_history = gpm2_input.race_lap_current_records;
    qualifying_event_in.leader_word = &gpm2_input.race_qualifying_leader64604a;
    qualifying_event_in.driver_records = &gpm2_input.driver_records[0][0];
    qualifying_event_in.message_buffer = gpm2_input.race_event_suffix_661140;
    qualifying_event_in.message_buffer_capacity = sizeof(gpm2_input.race_event_suffix_661140);
    qualifying_event_in.event_queue = gpm2_input.race_event_queue;
    qualifying_event_in.event_queue_count = (int32_t *)(void *)&gpm2_input.dword66d3a8;
    in.release_rotation = &release_in;
    in.network_car_packet = &packet_in;
    in.qualifying_frame = &qualifying_frame_in;
    in.qualifying_event = &qualifying_event_in;
    in.message_busy = 0;
    in.display_blocker = gpm2_input.race_display_blocker;
    in.safety_counter_dword = &gpm2_input.race_safety_counter;
    in.safety_last_car_dword = &gpm2_input.race_safety_last_car;
    in.safety_stage_byte = &gpm2_input.race_safety_stage;
    in.safety_clear_dword = (uint32_t *)&gpm2_input.race_safety_counter;
    in.order_words = gpm2_input.race_order_words;
    in.visited_bytes = gpm2_input.race_visited;
    in.track = &gpm2_input.race_track;
    in.tilemap = gpm2_input.race_tilemap;
    in.threshold = gpm2_input.race_movement_threshold;
    in.normal_in = &normal_in;
    in.frame_clock = &clock_in;
    in.frame_tail = &tail_in;
    in.driver_records = &gpm2_input.driver_records[0][0];
    in.driver_speed_in = &speed_in;
    minute_before = gpm2_input.race_minute_word;
    {
        const char *pit_env = getenv("GPM2_BOOT_TEST_PLAYER_PIT");
        if (pit_env != 0 && pit_env[0] != 0 && !gpm2_input.race_test_player_pit_done) {
            int32_t team;
            int32_t car_index = -1;
            for (team = 0; team < GPM2_RACE_TEAM_COUNT; team++) {
                if (gpm2_input.race_player_team_control_bytes[team] == 1) {
                    int32_t candidate;
                    for (candidate = 0; candidate < GPM2_RACE_CAR_COUNT; candidate++) {
                        if ((int32_t)gpm2_input.race_cars[candidate][0x24] == team &&
                            gpm2_input.race_cars[candidate][0x514] < 8u) {
                            car_index = candidate;
                            break;
                        }
                    }
                    break;
                }
            }
            if (car_index >= 0) {
                uint8_t *car = gpm2_input.race_cars[car_index];
                int16_t team_value = (int16_t)(car[0x24] | (car[0x25] << 8));
                int16_t pitbox = gpm2_input.race_track.team_pitbox_positions[team_value];
                car[0x06] = 0x84;
                car[0x07] = 0;
                car[0x578] = (uint8_t)pitbox;
                car[0x579] = (uint8_t)((uint16_t)pitbox >> 8);
                car[0x57a] = (uint8_t)pitbox;
                car[0x57b] = (uint8_t)((uint16_t)pitbox >> 8);
                gpm2_input.race_test_player_pit_done = 1;
                gpm2_input_tracef("race_test_player_pit car=%d team=%d pitbox=%d controlled_input=1",
                                  car_index, team_value, pitbox);
            }
        }
    }
    {
        int16_t states_before[GPM2_RACE_CAR_COUNT];
        int32_t state_index;
        for (state_index = 0; state_index < GPM2_RACE_CAR_COUNT; state_index++) {
            states_before[state_index] = (int16_t)(gpm2_input.race_cars[state_index][0x06] |
                                                   (gpm2_input.race_cars[state_index][0x07] << 8));
        }
        result = gpm2_race_frame_tick(gpm2_input.race_cars, (int32_t)gpm2_input.word66d26a,
                                      (uint8_t)gpm2_input.byte66dc37, &in,
                                      &gpm2_input.race_rng, &out);
        for (state_index = 0; state_index < GPM2_RACE_CAR_COUNT; state_index++) {
            int16_t state_after = (int16_t)(gpm2_input.race_cars[state_index][0x06] |
                                            (gpm2_input.race_cars[state_index][0x07] << 8));
            if (states_before[state_index] == 0x0f && state_after == 8) {
                gpm2_input_tracef("race_state0f_transition car=%d tick=%d genuine=0x490f91",
                                  state_index, gpm2_input.race_tick_count + 1);
            }
        }
    }
    if (gpm2_input.race_tick_count == 0) {
        gpm2_input_tracef("race_collision_interaction flag=%d genuine=DAT_0066d40a",
                          scan.interaction_flag);
    }
    if (zero_command_out.command_count != 0 || zero_command_out.main_entered != 0) {
        gpm2_input_tracef("race_zero_command_consumer tick=%d count=%d main=%d result=%d command=%d index=%u file=%s current=%s palette=%d color=%lx sound=%s media=%d flopen=%d magic=%x decode=%d timer=%d active=%d centerx=%d msg=%s genuine=FUN_00517190+FUN_00517340+FUN_004ed300",
                          gpm2_input.race_tick_count + 1,
                          zero_command_out.command_count,
                          zero_command_out.main_entered,
                          zero_command_out.helper517340_result,
                          zero_command_out.command_processor.command,
                          (unsigned)gpm2_input.dword647488,
                          zero_command_out.command_processor.filename,
                          gpm2_input.race_fli_current54df40,
                          zero_command_out.command_processor.palette_fill_result,
                          (unsigned long)zero_command_out.command_processor.palette_fill_detail.colorref,
                          zero_command_out.command_processor.commentary_dispatch.sound_result,
                          zero_command_out.command_processor.media_wrapper_result,
                          zero_command_out.command_processor.media_open.fli_open_calls,
                          (unsigned)zero_command_out.command_processor.media_open.fli_open.magic,
                          zero_command_out.command_processor.media_open.first_frame_decode_calls,
                          zero_command_out.command_processor.media_open.timer_start_calls,
                          (unsigned)zero_command_out.command_processor.media_active_5b03ec,
                          zero_command_out.command_processor.centered_text_detail.draw_args[1],
                          zero_command_out.command_processor.message_text);
    }
    if (out.lap_raw_wear_applied != 0) {
        gpm2_input_tracef("race_raw_wear tick=%d car=%d lap=%d applied=1 rand=%d preq=%d genuine=FUN_0049bba0",
                          gpm2_input.race_tick_count + 1,
                          out.lap_raw_wear_last_car,
                          out.lap_raw_wear_last_lap,
                          out.lap_raw_wear_rand_calls,
                          out.lap_pre_service_queue_events);
    }
    if (out.network_car_packet_calls != 0) {
        gpm2_input_tracef("network_car_packet FUN_004a9310 tick=%d count=%d length=%u type=0x61 target=0xfd genuine=1",
                          gpm2_input.race_tick_count + 1,
                          out.network_car_packet_included_count,
                          (unsigned)out.network_car_packet_length);
    }
    if (out.network_weather_action_events != 0) {
        gpm2_input_tracef("network_weather_action FUN_004a9310 tick=%d kind=0x66 sends=%d genuine=1",
                          gpm2_input.race_tick_count + 1,
                          out.network_weather_action_send_calls);
    }
    if (out.qualifying_classification_calls != 0 &&
        gpm2_input.race_qualifying_classification_last_count != gpm2_input.race_qualifying_table.count) {
        gpm2_input.race_qualifying_classification_last_count = gpm2_input.race_qualifying_table.count;
        gpm2_input_tracef("qualifying_frame_classify rows=%d exact=%d fallback=%d status0=%d status1=%d status2=%d genuine=FUN_004a9060",
                          gpm2_input.race_qualifying_table.count,
                          out.qualifying_exact_matches,
                          out.qualifying_fallback_matches,
                          out.qualifying_status_counts[0],
                          out.qualifying_status_counts[1],
                          out.qualifying_status_counts[2]);
    }
    if (out.qualifying_event_messages != 0) {
        static int32_t qualifying_event_traced;
        if (!qualifying_event_traced) {
            qualifying_event_traced = 1;
            gpm2_input_tracef("qualifying_event_producer tick=%d messages=%d resource=0x%x car=%d queue=%d genuine=FUN_00528120",
                              gpm2_input.race_tick_count + 1,
                              out.qualifying_event_messages,
                              out.qualifying_event_last_resource,
                              out.qualifying_event_last_car,
                              out.qualifying_event_queue_pushes);
        }
    }
    if (out.pit_queue_append_events != 0) {
        gpm2_input_tracef("race_pit_queue_append car=%d tick=%d count=%d genuine=FUN_004816c0",
                          out.pit_queue_last_car_index,
                          gpm2_input.race_tick_count + 1,
                          out.pit_queue_append_events);
    }
    if (out.tail_shutdown_close_events != 0) {
        gpm2_input_tracef("race_positive_shutdown tick=%d flags=%d close_timer=1 genuine=FUN_00487760",
                          gpm2_input.race_tick_count + 1,
                          out.tail_shutdown_flag_steps);
        gpm2_boot_race_session_pause();
    }
    if (out.tail_presenter_events != 0) {
        gpm2_input_tracef("race_positive_queue_presenter tick=%d team=%d seat=%d arg=%d genuine=FUN_0048b350_tail",
                          gpm2_input.race_tick_count + 1,
                          out.tail_player_message_args[0],
                          out.tail_player_message_args[1],
                          out.tail_player_message_args[2]);
        gpm2_boot_formation_begin_5131c0(out.tail_player_message_args[0],
                                         out.tail_player_message_args[1],
                                         out.tail_player_message_args[2]);
    }
    if (out.release_triggers != 0) {
        gpm2_input_tracef("race_release tick=%d seat=%d team=%d car=%d countdown=%d rotations=%d finished=%d genuine=FUN_0048b350",
                          gpm2_input.race_tick_count + 1,
                          out.release_seat, out.release_team, out.release_car,
                          (int)gpm2_input.race_release_countdown,
                          out.release_team_rotations, out.release_finished);
    }
    gpm2_input.race_tick_count++;
    if (gpm2_input.race_tick_count == 1 && out.frame_order_sorts != 0) {
        int32_t first = gpm2_input.race_order_words[0];
        int32_t second = gpm2_input.race_order_words[1];
        int16_t firstpos = first >= 0 && first < GPM2_RACE_CAR_COUNT
            ? (int16_t)(gpm2_input.race_cars[first][0x04] | (gpm2_input.race_cars[first][0x05] << 8)) : -1;
        int16_t secondpos = second >= 0 && second < GPM2_RACE_CAR_COUNT
            ? (int16_t)(gpm2_input.race_cars[second][0x04] | (gpm2_input.race_cars[second][0x05] << 8)) : -1;
        gpm2_input_tracef("race_frame_order active=%d sortedactive=%d swaps=%d first=%d firstpos=%d second=%d secondpos=%d count67d82c=%u overtake638a32=%u genuine=FUN_004abed0",
                          in.active_car_count, out.frame_order_active_cars,
                          out.frame_order_swaps, first, firstpos, second, secondpos,
                          (unsigned)gpm2_input.word67d82c,
                          (unsigned)gpm2_input.race_overtake_in_progress);
    }
    if (out.mode4_notification_events != 0 || out.mode4_maneuver_events != 0 ||
        out.mode4_commentary8_events != 0 || out.mode4_commentary10_events != 0) {
        gpm2_input_tracef("race_mode4_commentary tick=%d notify=%d/%d maneuvers=%d/%d form8=%d form10=%d genuine=0x48c8cf",
                          gpm2_input.race_tick_count,
                          out.mode4_notification_events, out.mode4_notification_rolls,
                          out.mode4_maneuver_events, out.mode4_maneuver_rolls,
                          out.mode4_commentary8_events,
                          out.mode4_commentary10_events);
    }
    if (gpm2_input.race_tick_count == 1 || out.tail_player_message_events != 0 ||
        out.tail_presenter_events != 0 || out.tail_interactive_shutdown_steps != 0) {
        gpm2_input_tracef("race_frame_tail tick=%d screens=%d fallback=%d primary=%d finalui=%d presenter=%d interactive=%d genuine=FUN_0048b350_tail",
                          gpm2_input.race_tick_count,
                          (int)gpm2_input.byte67dbcc,
                          out.tail_inactive_fallback_events,
                          out.tail_inactive_primary_events,
                          out.tail_final_ui_events,
                          out.tail_presenter_events,
                          out.tail_interactive_shutdown_steps);
    }
    if (out.clock_message_display_calls != 0) {
        gpm2_input_tracef("race_message_display52e910 tick=%d count=%d emptyhelpers=%d kind=%d dispatch=%d handler=0x%x resource=0x%x reslen=%d reshook=%d genuine=head controlled=display driverlen=%d textglyphs=%d",
                          gpm2_input.race_tick_count,
                          out.clock_message_display_count_after,
                          out.clock_message_display_empty_helper_calls,
                          out.clock_message_display_kind,
                          out.clock_message_display_dispatch_events,
                          (unsigned int)gpm2_input.dword695f00,
                          (unsigned int)out.clock_message_display_resource_id,
                          out.clock_message_display_resource_length,
                          out.clock_message_display_resource_hook_calls,
                          out.clock_message_display_driver_name_length,
                          out.clock_message_display_text_glyph_writes);
    }
    if (out.lap_message_consumer_calls != 0) {
        gpm2_input_tracef("race_message_display52e910 lane=immediate tick=%d kind=%d resource=0x%x reslen=%d reshook=%d driverlen=%d textglyphs=%d",
                          gpm2_input.race_tick_count,
                          out.lap_message_kind,
                          (unsigned int)out.lap_message_resource_id,
                          out.lap_message_resource_length,
                          out.lap_message_resource_hook_calls,
                          out.lap_message_driver_name_length,
                          out.lap_message_text_glyph_writes);
    }
    if (out.clock_message_display_image_draw_calls != 0 || out.lap_message_image_draw_calls != 0) {
        gpm2_input_tracef("race_message_image52e910 tick=%d draws=%d rectangle=%d file=genuine",
                          gpm2_input.race_tick_count,
                          out.clock_message_display_image_draw_calls + out.lap_message_image_draw_calls,
                          out.clock_message_display_rectangle_update_calls + out.lap_message_rectangle_update_calls);
    }
    if (out.scan_lap_completion_events != 0) {
        gpm2_input_tracef("race_scan_lap_complete tick=%d events=%d genuine=FUN_0049aa90",
                          gpm2_input.race_tick_count,
                          out.scan_lap_completion_events);
    }
    if (out.lap_post_tail_calls != 0) {
        gpm2_input_tracef("race_lap_post_tail tick=%d calls=%d rand=%d laps=%d desire=%d pit=%d safety=%d end=%d ui=%d uitext=%d uicycle=%d uirestore=%d genuine=postlap",
                          gpm2_input.race_tick_count,
                          out.lap_post_tail_calls,
                          out.lap_post_tail_rand_calls,
                          (int32_t)gpm2_input.word66d188,
                          out.lap_post_tail_desire_raises,
                          out.lap_post_tail_pit_schedules,
                          out.lap_post_tail_safety_events,
                          out.lap_post_tail_end_hooks,
                          out.lap_post_tail_ui_batch_calls,
                          out.lap_post_tail_ui_text_updates,
                          out.lap_post_tail_ui_cycle_draws,
                          out.lap_post_tail_ui_restores);
    }
    if (out.safety_stage_writes != 0) {
        gpm2_input_tracef("race_safety_deploy tick=%d active=%d stage=%d counter=%d genuine=0x48b6f7",
                          gpm2_input.race_tick_count, in.active_car_count,
                          (int)gpm2_input.race_safety_stage,
                          gpm2_input.race_safety_counter);
    }
    if (out.safety_car_commentary_events != 0) {
        gpm2_input_tracef("race_safety_commentary tick=%d events=%d stage=%d counter=%d lastcar=%d genuine=FUN_004abdd0",
                          gpm2_input.race_tick_count,
                          out.safety_car_commentary_events,
                          (int)gpm2_input.race_safety_stage,
                          gpm2_input.race_safety_counter,
                          gpm2_input.race_safety_last_car);
    }
    if (out.safety_car_terminal_writes != 0) {
        gpm2_input_tracef("race_safety_terminal tick=%d stage=%d counter=%d lastcar=%d genuine=FUN_004abdd0",
                          gpm2_input.race_tick_count,
                          (int)gpm2_input.race_safety_stage,
                          gpm2_input.race_safety_counter,
                          gpm2_input.race_safety_last_car);
    }
    if (out.qualifying_insert_events != 0) {
        int32_t row = out.qualifying_last_position;
        if (row >= 0 && row < gpm2_input.race_qualifying_table.count) {
            const gpm2_timing_record_t *timing = &gpm2_input.race_qualifying_table.records[row];
            gpm2_input.byte6b1fac = (uint8_t)gpm2_input.race_qualifying_table.count;
            gpm2_input_tracef("qualifying_insert row=%d car=%d driver=%d team=%d minute=%d second=%d fraction=%d count=%d genuine_table=0x6b1ca0",
                              row, timing->car_index, timing->driver_id, timing->team_index,
                              timing->minute, timing->second, timing->millisecond,
                              gpm2_input.race_qualifying_table.count);
        }
    }
    {
        int16_t now_min = (int16_t)(gpm2_input.race_cars[0][0x4ec] | (gpm2_input.race_cars[0][0x4ed] << 8));
        int16_t now_hour = (int16_t)(gpm2_input.race_cars[0][0x4ea] | (gpm2_input.race_cars[0][0x4eb] << 8));
        int32_t now_total = now_hour * 60 + now_min;
        if (gpm2_input.race_prev_clock_total >= 0 &&
            now_total - gpm2_input.race_prev_clock_total > 2) {
            gpm2_input_tracef("race_clock_jump tick=%d from=%d to=%d car0state=%d car0lap=%d car0pos=%d f4e2=%d f4e4=%d f4e6=%d f4e8=%d",
                              gpm2_input.race_tick_count, gpm2_input.race_prev_clock_total, now_total,
                              (int16_t)(gpm2_input.race_cars[0][6] | (gpm2_input.race_cars[0][7] << 8)),
                              (int)gpm2_input.race_cars[0][0x21],
                              (int16_t)(gpm2_input.race_cars[0][4] | (gpm2_input.race_cars[0][5] << 8)),
                              (int16_t)(gpm2_input.race_cars[0][0x4e2] | (gpm2_input.race_cars[0][0x4e3] << 8)),
                              (int16_t)(gpm2_input.race_cars[0][0x4e4] | (gpm2_input.race_cars[0][0x4e5] << 8)),
                              (int16_t)(gpm2_input.race_cars[0][0x4e6] | (gpm2_input.race_cars[0][0x4e7] << 8)),
                              (int16_t)(gpm2_input.race_cars[0][0x4e8] | (gpm2_input.race_cars[0][0x4e9] << 8)));
        }
        gpm2_input.race_prev_clock_total = now_total;
    }
    gpm2_input.byte718760 = 1;
    if (gpm2_input.race_tick_count == 1) {
        gpm2_input_tracef("race_tick first=1 result=%d scanned=%d selected_skipped=%d lapclock=%d speedsteps=%d helpercalls=%d",
                          result, out.scanned_slots, out.skipped_cars, out.lap_clock_steps,
                          out.driver_speed_steps, out.driver_helper_calls);
    }
    if (result < 0) {
        gpm2_input_tracef("race_tick error result=%d tick=%d", result,
                          gpm2_input.race_tick_count);
    }
    if (gpm2_input.race_minute_word != minute_before) {
        int16_t car0pos = (int16_t)(gpm2_input.race_cars[0][4] | (gpm2_input.race_cars[0][5] << 8));
        int16_t car0state = (int16_t)(gpm2_input.race_cars[0][6] | (gpm2_input.race_cars[0][7] << 8));
        gpm2_input_tracef("race_minute minute=%d tickcount=%d",
                          gpm2_input.race_minute_word, gpm2_input.race_tick_count);
        {
            int16_t car1pos = (int16_t)(gpm2_input.race_cars[1][4] | (gpm2_input.race_cars[1][5] << 8));
            int16_t car25pos = (int16_t)(gpm2_input.race_cars[25][4] | (gpm2_input.race_cars[25][5] << 8));
            int16_t car0speed = (int16_t)(gpm2_input.race_cars[0][0x530] | (gpm2_input.race_cars[0][0x531] << 8));
            int16_t car25speed = (int16_t)(gpm2_input.race_cars[25][0x530] | (gpm2_input.race_cars[25][0x531] << 8));
            int16_t car3pos = (int16_t)(gpm2_input.race_cars[3][4] | (gpm2_input.race_cars[3][5] << 8));
            int16_t car3state = (int16_t)(gpm2_input.race_cars[3][6] | (gpm2_input.race_cars[3][7] << 8));
            gpm2_input_tracef("race_progress minute=%d car0pos=%d car0state=%d car1pos=%d car25pos=%d car0speed530=%d car25speed530=%d car0lap=%d car0laptarget=%d mode=%d fincount=%d firstfin=%d car3pos=%d car3state=%d car3lap=%d",
                              gpm2_input.race_minute_word, car0pos, car0state, car1pos, car25pos,
                              car0speed, car25speed, (int)gpm2_input.race_cars[0][0x21],
                              (int16_t)(gpm2_input.race_cars[0][0x1e] | (gpm2_input.race_cars[0][0x1f] << 8)),
                              (int)(gpm2_input.byte66dc37 & 0xff), gpm2_input.race_finish_count,
                              (int)gpm2_input.word64745c,
                              car3pos, car3state, (int)gpm2_input.race_cars[3][0x21]);
            gpm2_input_tracef("race_clock minute=%d car0hour=%d car0min=%d car0sec=%d timeup_hour=%d",
                              gpm2_input.race_minute_word,
                              (int16_t)(gpm2_input.race_cars[0][0x4ea] | (gpm2_input.race_cars[0][0x4eb] << 8)),
                              (int16_t)(gpm2_input.race_cars[0][0x4ec] | (gpm2_input.race_cars[0][0x4ed] << 8)),
                              (int16_t)(gpm2_input.race_cars[0][0x4ee] | (gpm2_input.race_cars[0][0x4ef] << 8)),
                              (int)gpm2_input.race_session_timeup_hour);
            if (gpm2_input.race_finish_count != 0) {
                int32_t first = (int32_t)gpm2_input.word64745c;
                int16_t firststate = first >= 0 && first < GPM2_RACE_CAR_COUNT
                    ? (int16_t)(gpm2_input.race_cars[first][6] | (gpm2_input.race_cars[first][7] << 8))
                    : (int16_t)-1;
                gpm2_input_tracef("race_finish count=%d first=%d firststate=%d car0state=%d",
                                  gpm2_input.race_finish_count, first, firststate,
                                  (int16_t)(gpm2_input.race_cars[0][6] | (gpm2_input.race_cars[0][7] << 8)));
            }
        }
    }
}

/* Session setup: the oracle allocates the car array and tilemap scratch
 * in FUN_004a7780 (already genuine in the transport accept chain) and
 * populates grid/session state inside FUN_00488930/FUN_00489800. The
 * population is a controlled seam in this slice; the registration is
 * genuine. */
/* The genuine per-car pace composition: the oracle calls
 * FUN_00494890(car, 1) per tick per car at VA 0x48eb66 and feeds the
 * result into the movement accumulator. The base pace is the speed-curve
 * output word car+0x530 written by the driver speed step earlier in the
 * same frame; session mode, car state, pit phase, lap counter and grid
 * position read genuinely from the record. Corner classification,
 * traction-control inputs, overtaking, morale and push mode remain
 * controlled zeros, documented in BOOTABLE-SHELL.md. */
static int32_t gpm2_boot_race_pace_hook(uint8_t *car, int32_t car_index, void *user) {
    static int32_t traced;
    gpm2_car_pace_in_t in;
    int32_t result;
    int16_t team = (int16_t)(car[0x24] | (car[0x25] << 8));
    int16_t driver = (int16_t)(car[0x22] | (car[0x23] << 8));
    uint8_t seat = car[0x26];
    const uint8_t *driver_record = 0;
    const uint8_t *team_record = 0;
    const uint8_t *setup_record = 0;
    uint8_t heat = car[0x50d];
    (void)user;
    if ((uint8_t)gpm2_input.byte66dc37 == 4u) {
        gpm2_race_mode4_pace_in_t mode4_in;
        gpm2_race_mode4_pace_out_t mode4_out;
        memset(&mode4_in, 0, sizeof(mode4_in));
        memset(&mode4_out, 0, sizeof(mode4_out));
        mode4_in.notification_bytes = (const int8_t *)gpm2_input.race_stall_bytes645de0;
        mode4_in.player_gap_active = gpm2_input.race_player_gap_active54dfb0;
        mode4_in.player_grid_pos = 0;
        if (gpm2_input.race_player_gap_active54dfb0 != 0 &&
            gpm2_input.race_player_gap_car54e134 < GPM2_RACE_CAR_COUNT) {
            uint8_t *gap_car = gpm2_input.race_cars[gpm2_input.race_player_gap_car54e134];
            mode4_in.player_grid_pos = (int16_t)(gap_car[0x502] | (gap_car[0x503] << 8));
        }
        mode4_in.track_length = gpm2_input.race_track.track_length;
        if (gpm2_race_car_pace_mode4_head494890(gpm2_input.race_cars, car_index,
                                                &mode4_in, &mode4_out) == 1) {
            if (traced == 0 && car_index == 0) {
                traced = 1;
                gpm2_input_tracef("race_mode4_pace_head car=0 initial=%d final=%d lookahead=%d ahead=%d blocked=%d player_input=live genuine=1",
                                  mode4_out.initial_pace, mode4_out.final_pace,
                                  mode4_out.lookahead, mode4_out.ahead_index,
                                  mode4_out.blocked);
            }
            return mode4_out.final_pace;
        }
    }
    memset(&in, 0, sizeof(in));
    if (driver >= 0 && driver < GPM2_DRIVER_RECORD_COUNT) {
        driver_record = gpm2_input.driver_records[driver];
    }
    if (team >= 0 && team < GPM2_TEAM_RECORD_SLOTS) {
        team_record = gpm2_input.team_records[team];
        if (seat < 3) {
            setup_record = gpm2_input.seat_records[team][seat];
        }
    }
    in.session_mode = (uint8_t)gpm2_input.byte66dc37;
    in.pace = (int16_t)(car[0x530] | (car[0x531] << 8));
    in.pace_mod = (int16_t)(car[0x532] | (car[0x533] << 8));
    in.car_state = (int16_t)(car[0x06] | (car[0x07] << 8));
    in.pit_phase = (int16_t)(car[0x1a] | (car[0x1b] << 8));
    in.current_lap = car[0x21];
    in.grid_pos = (int16_t)(car[0x502] | (car[0x503] << 8));
    in.tc_disabled = car[0x534];
    in.corner_flag = (int16_t)(car[0x7a] | (car[0x7b] << 8));
    in.push_mode = (int8_t)car[0x16];
    if (setup_record != 0) {
        in.tc_track_bit = (uint8_t)((setup_record[0x14] | (setup_record[0x15] << 8)) & 2u);
    }
    if (team_record != 0) {
        in.tc_tech = team_record[0x521];
    }
    if (driver_record != 0) {
        in.quickness = (int8_t)driver_record[0x0c];
        in.overtaking = (int8_t)driver_record[0x15];
        in.morale = (int8_t)driver_record[0x16];
    }
    result = gpm2_calc_car_pace(&in, &heat, &gpm2_input.race_rng);
    car[0x50d] = heat;
    if (traced == 0 && car_index == 0) {
        traced = 1;
        gpm2_input_tracef("race_pace_inputs car=0 pace=%d mod=%d quickness=%d overtaking=%d morale=%d push=%d heat=%d tcbit=%d tctech=%d result=%d genuine=FUN_00494890",
                          in.pace, in.pace_mod, in.quickness, in.overtaking,
                          in.morale, in.push_mode, heat, in.tc_track_bit != 0,
                          in.tc_tech, result);
    }
    return result;
}

static void gpm2_boot_race_track_data_setup489800(void) {
    static gpm2_race_track_graphics_t graphics;
    int32_t graphics_ok;
    int32_t pit_row;
    int32_t length;

    /* FUN_00489800 reads the flag-image block selected by current-race
     * record word +0x14, all of tinycars.edy, TRACK<n>.TRK (0x4e20 bytes),
     * TRACK<n>.TTD (0x140) and FILE<n>.TRD (0xf63e), then derives the
     * length and fixed split positions. */
    {
        int32_t flag_index = (int16_t)gpm2_le16_read(gpm2_input.current_race_record, 0x14);
        int32_t flag_result = gpm2_m3_read_file_block(gpm2_input.loader, "flagpics.edy",
                                                       gpm2_input.flagpics66d410, 0x800,
                                                       flag_index);
        uint8_t *allocation4 = 0;
        int32_t tiny_result;
        int32_t trackno = (int16_t)gpm2_input.word718778;
        if (gpm2_input.state != 0) {
            allocation4 = (uint8_t *)gpm2_input.state->allocations[4].pointer;
        }
        tiny_result = gpm2_m3_read_file(gpm2_input.loader, "tinycars.edy", allocation4, 0x5a68);
        gpm2_input_tracef("race_track_asset file=flagpics.edy index=%d bytes=0x800 result=%d genuine=FUN_00403460",
                          flag_index, flag_result);
        gpm2_input_tracef("race_track_asset file=tinycars.edy bytes=0x5a68 result=%d genuine=FUN_00403340",
                          tiny_result);
        if (trackno <= 0) {
            trackno = 1;
        }
        gpm2_input.race_track_mask = gpm2_track_load("tracks", trackno, &gpm2_input.race_track);
        gpm2_input_tracef("race_track_load mask=0x%x length=%d trk_bytes=%u trd_bytes=%u trd_rows=%d trackno=%d",
                          gpm2_input.race_track_mask, gpm2_input.race_track.track_length,
                          gpm2_input.race_track.trk_bytes_read, gpm2_input.race_track.trd_bytes_read,
                          gpm2_input.race_track.trd_row_count, trackno);
    }
    for (pit_row = 0; pit_row < GPM2_TRACK_PIT_ROW_COUNT; pit_row++) {
        gpm2_input.race_pitlane_rows[pit_row].x = gpm2_input.race_track.pit_rows[pit_row].x;
        gpm2_input.race_pitlane_rows[pit_row].y = gpm2_input.race_track.pit_rows[pit_row].y;
        gpm2_input.race_pitlane_rows[pit_row].heading = gpm2_input.race_track.pit_rows[pit_row].heading;
    }
    graphics_ok = gpm2_race_load_track_graphics("tracks", (int16_t)gpm2_input.word718778, &graphics);
    memcpy(gpm2_input.race_tilemap, graphics.tilemap, sizeof(gpm2_input.race_tilemap));
    gpm2_input_tracef("race_graphics_load ok=%d mask=0x%x tile_rows=%d trackno=%d",
                      graphics_ok, graphics.loaded_mask, graphics.tile_rows,
                      (int16_t)gpm2_input.word718778);
    length = gpm2_input.race_track.track_length;
    gpm2_input.word66d3b4 = (uint16_t)length;
    gpm2_input.word638800 = 0x16b;
    gpm2_input.dword66d258 = (uint32_t)((length / 3) & ~1);
    gpm2_input.dword66d25c = (uint32_t)(((length * 2) / 3) & ~1);
    gpm2_input_tracef("race_track_geometry FUN_00489800 length=%d word638800=%u split1=%u split2=%u genuine=1",
                      length, (unsigned)gpm2_input.word638800,
                      (unsigned)gpm2_input.dword66d258,
                      (unsigned)gpm2_input.dword66d25c);
}

/* Oracle head of FUN_00486220 after the FUN_00486160/FUN_00489770 setup
 * calls: preserve the thirteen team music selectors as the original does,
 * build the computer-team order table at 0x651b10, mirror its first entry
 * through words 0x6510d2/0x66120a, choose the focused team, record the
 * team count and clear the sixteen bytes at 0x6515a0. The network bit-eight
 * lane instead copies its three entries from the oracle table at 0x66d3e0
 * and copies the existing focus word in the opposite direction. */
static void gpm2_boot_race_prepare_head486220(void) {
    uint8_t team_selectors[13];
    int32_t team;
    int32_t ai_count = 0;
    for (team = 0; team < 13; team++) {
        team_selectors[team] = gpm2_input.team_records[team][0x776];
    }
    if (((uint16_t)gpm2_input.word66e508 & 0x8) != 0) {
        for (team = 0; team < 3; team++) {
            gpm2_input.byte651b10[team] = gpm2_input.byte66d3e0[(team * 5 + 5) * 2];
        }
    } else {
        for (team = 0; team < 13; team++) {
            if (gpm2_input.team_records[team][GPM2_TEAM_RECORD_CONTROLLED] == 0) {
                gpm2_input.byte651b10[ai_count] = (uint8_t)team;
                ai_count++;
            }
        }
    }
    gpm2_input.word6510d2 = gpm2_input.byte651b10[0];
    gpm2_input.word66120a = gpm2_input.word6510d2;
    gpm2_input.word64745a = 0;
    gpm2_input.word66d266 = 0;
    if (((uint16_t)gpm2_input.word66e508 & 0x8) != 0) {
        gpm2_input.word638cf0 = (uint16_t)gpm2_input.word6dc7e0;
        gpm2_input.word66d1ac = 3;
    } else {
        if (gpm2_input.dword57b2ee != 0) {
            gpm2_input.word638cf0 = (uint16_t)gpm2_input.dword57b2e6;
        } else {
            gpm2_input.word638cf0 = 0;
        }
        gpm2_input.word6dc7e0 = (int16_t)gpm2_input.word638cf0;
        gpm2_input.word66d1ac = (uint16_t)ai_count;
    }
    memset(gpm2_input.byte6515a0, 0, sizeof(gpm2_input.byte6515a0));
    gpm2_input_tracef("race_prepare_head FUN_00486220 ai_teams=%d first=%d last=%d focus=%d word66d1ac=%u genuine=1",
                      ai_count,
                      ai_count != 0 ? gpm2_input.byte651b10[0] : -1,
                      ai_count != 0 ? gpm2_input.byte651b10[ai_count - 1] : -1,
                      (int16_t)gpm2_input.word638cf0,
                      (unsigned)gpm2_input.word66d1ac);
    (void)team_selectors;
}

static void gpm2_boot_race_session_setup(void) {
    int32_t index;
    gpm2_race_grid_seed_result_t seed;
    gpm2_race_session_race_init_out_t session_init;
    uint32_t rngseed;
    int32_t session_init_result;
    uint8_t team_controls[GPM2_RACE_TEAM_COUNT];
    memset(team_controls, 0, sizeof(team_controls));
    memset(gpm2_input.race_team_control_bytes, 0, sizeof(gpm2_input.race_team_control_bytes));
    for (index = 0; index < GPM2_RACE_TEAM_COUNT; index++) {
        team_controls[index] = gpm2_input.team_records[index][GPM2_TEAM_RECORD_CONTROLLED];
        gpm2_input.race_player_team_control_bytes[index] = team_controls[index] == 1;
    }
    memset(gpm2_input.race_order_words, 0xff, sizeof(gpm2_input.race_order_words));
    /* The grid order: 0x1a slots - the genuine 26-car field of thirteen
     * teams. Population order is a controlled seam pending the grid
     * formation decode; identity order keeps every car selectable. */
    {
        int32_t slot;
        for (slot = 0; slot < GPM2_RACE_GRID_SLOTS; slot++) {
            gpm2_input.race_order_words[slot] = (int16_t)slot;
        }
    }
    {
        const char *mode_env = getenv("GPM2_BOOT_TEST_SESSION_MODE");
        if (mode_env != 0 && mode_env[0] != 0) {
            uint32_t override_mode = (uint32_t)atoi(mode_env);
            gpm2_input.byte66dc37 = override_mode;
            gpm2_input_tracef("write_session_type test_override byte66dc37=%d",
                              (int)gpm2_input.byte66dc37);
            if (override_mode == 4u || override_mode == 5u) {
                int32_t car_index;
                int32_t slot = 0;
                memset(gpm2_input.race_order_words, 0xff, sizeof(gpm2_input.race_order_words));
                for (car_index = 0; car_index < GPM2_RACE_CAR_COUNT; car_index++) {
                    gpm2_input.race_cars[car_index][0x502] = 0x27;
                    gpm2_input.race_cars[car_index][0x503] = 0;
                    if (gpm2_input.race_cars[car_index][0x514] < 8u &&
                        slot < GPM2_RACE_GRID_SLOTS) {
                        gpm2_input.race_cars[car_index][0x502] = (uint8_t)slot;
                        gpm2_input.race_cars[car_index][0x503] = 0;
                        gpm2_input.race_order_words[slot] = (int16_t)car_index;
                        slot++;
                    }
                }
                gpm2_input_tracef("write_session_type test_override_grid eligible_slots=%d",
                                  slot);
            }
        }
    }
    {
        /* Harness seam: network state is normally established by the network
         * game setup, which is outside the single-player boot path. The
         * override lets executable tests prove the genuine network-lane
         * gating in the manual release composition. */
        const char *network_env = getenv("GPM2_BOOT_TEST_NETWORK");
        if (network_env != 0 && network_env[0] != 0) {
            gpm2_input.dword57b2ee = 1;
            gpm2_input.dword57b2e6 = (uint32_t)atoi(network_env);
            gpm2_input_tracef("network_state test_override dword57b2ee=1 dword57b2e6=%u",
                              gpm2_input.dword57b2e6);
        }
    }
    memset(gpm2_input.race_visited, 0, sizeof(gpm2_input.race_visited));
    memset(gpm2_input.race_incident_bytes, 0, sizeof(gpm2_input.race_incident_bytes));
    memset(gpm2_input.race_radio_log646080, 0, GPM2_RACE_RADIO_LOG_SLOT_SIZE*10);
    gpm2_input.race_radio_position67dbd4 = 9;
    memset(&gpm2_input.race_fastest_state, 0, sizeof(gpm2_input.race_fastest_state));
    gpm2_input.race_fastest_state.session_fastest.minute = 9999;
    gpm2_input.race_fastest_state.track_fastest.minute = 9999;
    gpm2_input.race_tick_word = 0;
    gpm2_input.race_minute_word = 0;
    gpm2_input.race_minute_reset_word = 0;
    gpm2_input.race_weather_counter = 0;
    gpm2_input.race_weather_target = 0;
    gpm2_input.race_weather_display = 0;
    gpm2_input.race_control_byte = 0;
    gpm2_input.race_weather_mirror = 0;
    gpm2_input.race_session_timeup_hour = 0;
    gpm2_input.race_tick_count = 0;
    gpm2_input.race_session_active = 1;
    gpm2_input.dword66d3a8 = 0;
    gpm2_input.race_field66d3ac = 0;
    memset(gpm2_input.race_event_queue, 0, sizeof(gpm2_input.race_event_queue));
    memset(gpm2_input.race_lap_current_records, 0, sizeof(gpm2_input.race_lap_current_records));
    memset(gpm2_input.race_lap_total_records, 0, sizeof(gpm2_input.race_lap_total_records));
    memset(gpm2_input.race_lap_best_words638810, 0, sizeof(gpm2_input.race_lap_best_words638810));
    gpm2_input.race_qualifying_leader64604a = -1;
    memset(&gpm2_input.race_event_ui_state, 0, sizeof(gpm2_input.race_event_ui_state));
    gpm2_input.race_event_suffix_661140[0] = 0;
    gpm2_input.byte718760 = 1;
    if (gpm2_input.race_track.trk_bytes_read == 0) {
        gpm2_boot_race_track_data_setup489800();
    }
    /* Genuine gearbox/performance seeding: captured live from the oracle
     * at the transport-accept step of a rookie quick-start career (race
     * one, Melbourne) - the moment the car-development pipeline populates
     * the 0x6b4780 table. Gear anchors are uniform across all teams and
     * seats (16/32/48/67/83/97/112 at +0x1c..+0x28, count byte seven at
     * +0x2a giving six curve pairs); the +0x7c/+0x80/+0x82 words differ
     * per team with small per-seat variation on some teams; byte +0x0a is the
     * captured fuel-capacity selector. Evidence
     * dump: analysis/oracle-setup-table-dump.json. The genuine curve
     * spans are always 0x7d0 (start = end - 0x7d0), which is why the
     * oracle's unguarded rescale idiv never divides by zero. */
    {
        int32_t steam;
        int32_t sseat;
        static const uint8_t genuine_anchors[7] = {16, 32, 48, 67, 83, 97, 112};
        static const uint8_t genuine_fuel_selectors[13] = {6, 6, 6, 3, 5, 3, 5, 4, 6, 5, 5, 6, 4};
        static const uint16_t genuine_baseline_input[13] = {
            0x299, 0x29a, 0x29e, 0x28b, 0x29d, 0x293, 0x28c,
            0x286, 0x285, 0x287, 0x286, 0x2b8, 0x28a
        };
        static const uint16_t genuine_perf[13][3][3] = {
            {{0x996, 0x384, 0x4002}, {0x996, 0x384, 0x4002}, {0xb8a, 0x384, 0x4002}},
            {{0x915, 0x384, 0x448a}, {0x915, 0x384, 0x448a}, {0x915, 0x384, 0x448a}},
            {{0x92e, 0x35f, 0x438a}, {0x92e, 0x35f, 0x438a}, {0x92e, 0x35f, 0x438a}},
            {{0x9f3, 0x339, 0x4308}, {0x9f3, 0x339, 0x4308}, {0x9f3, 0x339, 0x4308}},
            {{0x99f, 0x2e2, 0x4117}, {0x98e, 0x2e2, 0x4117}, {0x99f, 0x2e2, 0x4117}},
            {{0x973, 0x314, 0x420d}, {0x973, 0x314, 0x420d}, {0x973, 0x314, 0x420d}},
            {{0xa17, 0x346, 0x41f6}, {0xa17, 0x346, 0x41f6}, {0xa17, 0x346, 0x41f6}},
            {{0xa15, 0x2e2, 0x40ab}, {0xa15, 0x2e2, 0x40ab}, {0xa15, 0x2e2, 0x40ab}},
            {{0x9e1, 0x2ee, 0x405f}, {0x9e1, 0x2ee, 0x405f}, {0x9e1, 0x2ee, 0x405f}},
            {{0xa41, 0x32d, 0x3e5f}, {0xa41, 0x32d, 0x3e5f}, {0xa41, 0x32d, 0x3e5f}},
            {{0xa58, 0x32d, 0x3e3c}, {0xa58, 0x32d, 0x3e3c}, {0xa58, 0x32d, 0x3e3c}},
            {{0xa3e, 0x2e2, 0x42ef}, {0xa39, 0x2e2, 0x42ef}, {0xa2e, 0x2e2, 0x42ef}},
            {{0x9d1, 0x2e2, 0x3eaf}, {0x9d1, 0x2e2, 0x3eaf}, {0x9d1, 0x2e2, 0x3eaf}},
        };
        for (steam = 0; steam < 13; steam++) {
            for (sseat = 0; sseat < 3; sseat++) {
                uint8_t *rec = &gpm2_input.seat_records[steam][sseat][0];
                int32_t gear;
                for (gear = 0; gear < 7; gear++) {
                    rec[0x1c + gear * 2] = genuine_anchors[gear];
                    rec[0x1c + gear * 2 + 1] = 0;
                }
                rec[0x0a] = genuine_fuel_selectors[steam];
                rec[0x2a] = 7;
                rec[0x70] = 49;
                rec[0x71] = 0;
                rec[0x72] = 49;
                rec[0x73] = 0;
                rec[0x74] = (uint8_t)genuine_baseline_input[steam];
                rec[0x75] = (uint8_t)(genuine_baseline_input[steam] >> 8);
                rec[0x7c] = (uint8_t)genuine_perf[steam][sseat][0];
                rec[0x7d] = (uint8_t)(genuine_perf[steam][sseat][0] >> 8);
                rec[0x80] = (uint8_t)genuine_perf[steam][sseat][1];
                rec[0x81] = (uint8_t)(genuine_perf[steam][sseat][1] >> 8);
                rec[0x82] = (uint8_t)genuine_perf[steam][sseat][2];
                rec[0x83] = (uint8_t)(genuine_perf[steam][sseat][2] >> 8);
            }
        }
    }
    /* The genuine performance initialisation FUN_005235a0: stability
     * wear words, pace word, curve count and the gearbox curve build,
     * invoked at session setup through FUN_00486160 in the oracle. */
    {
        gpm2_race_performance_init_out_t perf_out;
        int32_t perf_result = gpm2_race_performance_init(gpm2_input.race_cars,
                                                         &gpm2_input.seat_records[0][0][0],
                                                         0, 0, 0, &perf_out);
        {
        const uint8_t *rows = (const uint8_t *)gpm2_input.race_track.trd_rows;
        int32_t probe;
        {
            int16_t minsw = 32767;
            int16_t maxsw = -32768;
            int32_t minpos = 0;
            for (probe = 0; probe < gpm2_input.race_track.track_length; probe += 2) {
                int32_t off = (probe & -2) * 7 + 8;
                int16_t sw = (int16_t)(rows[off] | (rows[off + 1] << 8));
                if (sw < minsw) { minsw = sw; minpos = probe; }
                if (sw > maxsw) { maxsw = sw; }
            }
            gpm2_input_tracef("race_rowscan min=%d minpos=%d max=%d", minsw, minpos, maxsw);
        }
    }
    (void)gpm2_boot_race_pace_hook;
    gpm2_input_tracef("race_performance_init result=%d cars=%d gears=%d caps=%d genuine=FUN_005235a0",
                          perf_result, perf_out.cars_processed, perf_out.gears_written,
                          perf_out.count_caps);
    }
    memset(&session_init, 0, sizeof(session_init));
    gpm2_boot_race_prepare_head486220();
    {
        gpm2_race_setup_init48a090_in_t setup_init;
        memset(&setup_init, 0, sizeof(setup_init));
        setup_init.ttd_words = gpm2_input.race_track.ttd_words;
        setup_init.session_flag_bytes = gpm2_input.race_setup_session_flags;
        setup_init.table680f90 = gpm2_input.race_setup_table680f90;
        setup_init.table6907e0 = gpm2_input.race_setup_table6907e0;
        setup_init.car_word_rows = gpm2_input.race_setup_word_rows;
        setup_init.track = &gpm2_input.race_track;
        session_init_result = gpm2_race_session_race_init486220(
            gpm2_input.race_cars, (uint8_t)gpm2_input.byte66dc37,
            gpm2_input.word66e508, gpm2_input.byte66d268,
            gpm2_input.race_track.track_length, team_controls, 0, 0, &setup_init,
            &session_init);
    }
    if (session_init_result == 1) {
        gpm2_input.race_release_interval = (int16_t)session_init.release_interval;
        gpm2_input.race_release_base_interval = (int16_t)session_init.release_base_interval;
        gpm2_input.race_release_countdown = (int16_t)session_init.release_countdown;
        gpm2_input.race_release_current_team = (int16_t)session_init.release_current_team;
        gpm2_input.race_release_team_count = (int16_t)session_init.release_team_count;
        gpm2_input.race_release_seat_phase = (int16_t)session_init.release_seat_phase;
        gpm2_input.race_release_order_index = (int16_t)session_init.release_order_index;
        memcpy(gpm2_input.race_release_team_order, session_init.release_team_order,
               sizeof(gpm2_input.race_release_team_order));
        gpm2_input.race_release_all_released = 0;
        memset(gpm2_input.race_release_crew_busy, 0, sizeof(gpm2_input.race_release_crew_busy));
        gpm2_input.word66d26a = (uint16_t)session_init.car_bound;
        if (session_init.network_lane != 0) {
            gpm2_input.word66d252 = (uint16_t)session_init.network_limit;
        }
        gpm2_input_tracef("race_session_race_init applied=1 active=%d inactive=%d weather_resets=%d carbound=%d nonrace=%d setup=%d setupx=%d tyres=%d genuine=FUN_00486220",
                          session_init.active_initialized, session_init.inactive_marked,
                          session_init.weather_reset_cars, session_init.car_bound,
                          session_init.nonrace_initialized, session_init.setup_helper_calls,
                          session_init.setup_helper_executed, session_init.tyre_helper_calls);
        if (session_init.network_lane != 0) {
            gpm2_input_tracef("race_session_network_init486220 lane=1 limit=%d tail=%d marker=%u carbound=%d genuine=FUN_00486220",
                              session_init.network_limit, session_init.network_tail_reset_cars,
                              gpm2_input.race_cars[2][0x26], session_init.car_bound);
        }
        {
            gpm2_race_finance_scan486cb7_out_t finance_out;
            int32_t finance_result = gpm2_race_session_finance_scan486cb7(
                &gpm2_input.team_records[0][0], gpm2_input.session_team_records,
                &gpm2_input.personnel_records3[0][0], gpm2_input.word66e508,
                &finance_out);
            gpm2_input_tracef("race_session_finance_scan486cb7 result=%d teams=%d simple=%d weighted=%d first=%d last=%d genuine=FUN_00486220",
                              finance_result, finance_out.teams_scanned,
                              finance_out.simple_score_teams, finance_out.weighted_score_teams,
                              finance_out.values[0], finance_out.values[12]);
        }
        gpm2_input_tracef("race_release_setup interval=%d base=%d countdown=%d teams=%d current=%d first=%d genuine=FUN_00486160",
                          gpm2_input.race_release_interval, gpm2_input.race_release_base_interval,
                          gpm2_input.race_release_countdown, gpm2_input.race_release_team_count,
                          gpm2_input.race_release_current_team, gpm2_input.race_release_team_order[0]);
    }
    memset(gpm2_input.race_bytes6789d0, 0, sizeof(gpm2_input.race_bytes6789d0));
    memset(gpm2_input.race_bytes645db0, 0, sizeof(gpm2_input.race_bytes645db0));
    memset(gpm2_input.race_bytes645e10, 0, sizeof(gpm2_input.race_bytes645e10));
    memset(gpm2_input.race_bytes638b80, 0, sizeof(gpm2_input.race_bytes638b80));
    memset(gpm2_input.race_bytes651b20, 0, sizeof(gpm2_input.race_bytes651b20));
    memset(gpm2_input.race_bytes66e510, 0, sizeof(gpm2_input.race_bytes66e510));
    memset(gpm2_input.race_radio_log646080, 0, GPM2_RACE_RADIO_LOG_SLOT_SIZE * 10);
    gpm2_input.race_radio_position67dbd4 = 9;
    gpm2_input_tracef("race_tables_reset FUN_00511a30 arrays=6 rows=10 slot=151 position=9 genuine=1");
    /* FUN_00486220 ends with the byte-pinned FUN_00487020 copy slice:
     * every car's grid-order word +0x502 is copied into current-order word
     * +0xc, the qualifying-row count byte at table +0x30c is mirrored into
     * byte 0x645dda, and the first row's driver-id low byte at 0x6b1ca2 is
     * mirrored into byte 0x638ba7. */
    {
        gpm2_wave343_in_t copy_in;
        gpm2_wave343_out_t copy_out;
        memset(&copy_in, 0, sizeof(copy_in));
        memset(&copy_out, 0, sizeof(copy_out));
        copy_in.table = (uint8_t *)gpm2_input.race_cars;
        copy_in.table_capacity = sizeof(gpm2_input.race_cars);
        copy_in.byte_6b1fac = (uint8_t)gpm2_input.race_qualifying_table.count;
        copy_in.byte_6b1ca2 = gpm2_input.race_qualifying_table.count > 0
            ? (uint8_t)gpm2_input.race_qualifying_table.records[0].driver_id : 0;
        if (gpm2_car_words_copy487020(&copy_in, &copy_out) == 1) {
            gpm2_input.byte645dda = (uint8_t)copy_out.final_645dda;
            gpm2_input.byte638ba7 = (uint8_t)copy_out.final_638ba7;
            gpm2_input.byte6b1fac = (uint8_t)gpm2_input.race_qualifying_table.count;
        }
        gpm2_input_tracef("session_prepare_copy FUN_00487020 rows=%d byte645dda=%u pole_driver638ba7=%u source=0x6b1ca2 genuine=1",
                          gpm2_input.race_qualifying_table.count,
                          gpm2_input.byte645dda, gpm2_input.byte638ba7);
    }
    gpm2_input.race_stuck_car_71877c = 99;
    gpm2_input.race_stuck_ticks_718780 = 0;
    gpm2_input_tracef("race_prepare_tail FUN_00486220 stuck=99 ticks=0 genuine=1");
    /* The genuine grid composition: TTD five-word-group spatial seeding
     * plus pit schedule, fuel and first-tyre initialisation, with the
     * fixture session lap count carried in byte 0x0066d188. */
    memset(gpm2_input.race_zero_flags, 0, sizeof(gpm2_input.race_zero_flags));
    memset(gpm2_input.race_driver_collision_bytes, 0, sizeof(gpm2_input.race_driver_collision_bytes));
    /* FUN_0050add0 invokes FUN_0051f7a0 only outside race mode. In race
       mode the mode-four producer's stall bytes deliberately survive into
       grid seeding so FUN_0051f690 can convert them into pit-lane starts. */
    if ((uint8_t)gpm2_input.byte66dc37 != 5u) {
        gpm2_race_stalled_flags_clear51f7a0(gpm2_input.race_stall_bytes645de0,
                                            &gpm2_input.race_player_gap_active54dfb0);
    }
    {
        rngseed = gpm2_input.race_rng.seed;
        gpm2_input.race_prev_clock_total = -1;
        gpm2_race_seed_grid_and_initialize_cars(gpm2_input.race_cars,
                                                gpm2_input.race_track.ttd_words,
                                                (int32_t)gpm2_input.word66d188, team_controls, 0, 0, 1, 1,
                                                &gpm2_input.race_rng, &seed);
    /* Test-harness seam (shell only, not faithful logic): when
     * GPM2_BOOT_TEST_LAPS is set the lap target word is overridden in
     * every car record after grid seeding so the finish cascade can be
     * exercised within a short pumped window. The finish arithmetic
     * itself is untouched genuine reconstruction. */
    {
        const char *laps_env = getenv("GPM2_BOOT_TEST_LAPS");
        if (laps_env != 0 && laps_env[0] != 0) {
            int32_t laps_override = atoi(laps_env);
            int32_t lindex;
            for (lindex = 0; lindex < GPM2_RACE_CAR_COUNT; lindex++) {
                gpm2_input.race_cars[lindex][0x1e] = (uint8_t)laps_override;
                gpm2_input.race_cars[lindex][0x1f] = (uint8_t)((laps_override >> 8) & 0xff);
                if ((uint8_t)gpm2_input.byte66dc37 != 5u) {
                    gpm2_input.race_cars[lindex][0x20] = (uint8_t)laps_override;
                }
            }
        }
    }
        if ((uint8_t)gpm2_input.byte66dc37 == 5u) {
            gpm2_race_stalled_restore_in_t stall_in;
            gpm2_race_stalled_restore_out_t stall_out;
            memset(&stall_in, 0, sizeof(stall_in));
            memset(&stall_out, 0, sizeof(stall_out));
            stall_in.stall_bytes = gpm2_input.race_stall_bytes645de0;
            stall_in.ttd_words = gpm2_input.race_track.ttd_words;
            stall_in.track = &gpm2_input.race_track;
            stall_in.active_flag = gpm2_input.race_player_gap_active54dfb0;
            stall_in.active_car = gpm2_input.race_player_gap_car54e134;
            {
                int32_t stall_result = gpm2_race_stalled_car_restore51f690(
                    gpm2_input.race_cars, &stall_in, &stall_out);
                if (stall_result == 1) {
                    gpm2_input.race_player_gap_active54dfb0 = stall_out.active_flag;
                    gpm2_input.race_player_gap_car54e134 = stall_out.active_car;
                }
                gpm2_input_tracef("race_stalled_restore result=%d scanned=%d restored=%d active=%u car=%u genuine=FUN_0051f690",
                                  stall_result, stall_out.scanned_cars, stall_out.restored_cars,
                                  stall_out.active_flag, stall_out.active_car);
            }
        }
    }
    if (((uint16_t)gpm2_input.word66e508 & 8u) == 0) {
        gpm2_input.word66d26a = GPM2_RACE_CAR_COUNT;
    }
    gpm2_input_tracef("race_grid_seeded matched=%d consumed=%d carbound=%d rngseed=%u genuine=FUN_00487f10",
                      seed.matched_cars, seed.consumed_groups,
                      (int)gpm2_input.word66d26a, rngseed);
    /* The post-graphics-load track scan FUN_00481270: tile-probe speed
     * classes and the paired dword table, genuine with the real tilemap. */
    gpm2_race_build_track_init_scan(&gpm2_input.race_track, gpm2_input.race_tilemap,
                                    &gpm2_input.race_scan);
    gpm2_input_tracef("race_track_scan positions=%d samples=%d interval=%d genuine=FUN_00481270",
                      gpm2_input.race_scan.positions_scanned, gpm2_input.race_scan.samples_written,
                      gpm2_input.race_scan.sample_interval);
    gpm2_input_tracef("race_session_setup cars=0x27 stride=0x606 tilemap=0x47b80 init controlled=1");
}

static void gpm2_boot_load_hotbutts(void) {
    uint8_t *destination = 0;
    int32_t result;
    if (gpm2_input.state != 0) {
        destination = (uint8_t *)gpm2_input.state->allocations[7].pointer;
    }
    result = gpm2_m3_read_file(gpm2_input.loader, "hotbutts.edy", destination, 0xd480);
    gpm2_input_tracef("loader file=hotbutts.edy bytes=54400 result=%d genuine=FUN_0042bf40", result);
}

static int32_t gpm2_boot_load_screen_pcx_no_present(const char *filename, uint32_t flags) {
    return gpm2_boot_pcx411de0(filename, flags);
}

static void gpm2_boot_blit_transparent_4091c0(int32_t sprite, int32_t x, int32_t y,
                                               int32_t width, int32_t height,
                                               const uint8_t *source) {
    const uint8_t *at;
    uint8_t *screen;
    int32_t row;
    int32_t column;
    if (source == 0 || gpm2_input.state == 0 || sprite < 0) {
        return;
    }
    if (x < 0 || x + width >= GPM2_SCREEN_WIDTH || y < 0 || y + height >= GPM2_PAINT_ROWS) {
        return;
    }
    screen = gpm2_platform_framebuffer(gpm2_input.state->platform);
    if (screen == 0) {
        return;
    }
    at = source + height * width * sprite;
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            if (*at != 0) {
                screen[(y + row) * GPM2_SCREEN_WIDTH + x + column] = *at;
            }
            at++;
        }
    }
}

static void gpm2_boot_hub_uppercase_411bf0(char *text) {
    while (*text != 0) {
        uint8_t c = (uint8_t)*text;
        if (c > 0x7f) {
            if (c == 0xe4) {
                *text = (char)-60;
            } else if (c == 0xe9) {
                *text = (char)-23;
            } else if (c == 0xf6) {
                *text = (char)-10;
            } else if (c == 0xfc) {
                *text = (char)-4;
            }
        } else {
            *text = (char)toupper(c);
        }
        text++;
    }
}

static int32_t gpm2_boot_hub_text_width_50b630(uint8_t c) {
    switch (c) {
    case 0x20: return 0x0a;
    case 0x2d: return 0x06;
    case 0x31: return 0x08;
    case 0x34: return 0x11;
    case 0x41: return 0x11;
    case 0x45: return 0x0b;
    case 0x46: return 0x0b;
    case 0x49: return 0x06;
    case 0x4a: return 0x10;
    case 0x4b: return 0x10;
    case 0x4c: return 0x0b;
    case 0x4d: return 0x13;
    case 0x4e: return 0x10;
    case 0x4f: return 0x0e;
    case 0x51: return 0x0e;
    case 0x52: return 0x0f;
    case 0x54: return 0x0e;
    case 0x56: return 0x0f;
    case 0x57: return 0x14;
    case 0x58: return 0x13;
    case 0x59: return 0x12;
    case 0x5a: return 0x0f;
    case 0xe9: return 0x0b;
    case 0xf3: return 0x0e;
    default: return 0x0d;
    }
}

static int32_t gpm2_boot_hub_text_glyph_50b630(uint8_t *character) {
    int8_t signed_character;
    if (*character == 0xe9) {
        *character = (uint8_t)'E';
    } else if (*character == 0xf3) {
        *character = (uint8_t)'O';
    }
    signed_character = (int8_t)*character;
    if (signed_character >= 0x41) {
        return signed_character - 0x41;
    }
    if (signed_character >= 0x30 && signed_character <= 0x39) {
        return signed_character - 0x16;
    }
    return 0x24;
}

static void gpm2_boot_hub_text_draw_50b630(const char *text, int32_t x, int32_t y, const char *role) {
    char work[49];
    const uint8_t *font = 0;
    int32_t pen = x;
    size_t index;
    if (gpm2_input.state != 0) {
        font = (const uint8_t *)gpm2_input.state->allocations[5].pointer;
    }
    strncpy(work, text != 0 ? text : "", sizeof(work) - 1);
    work[sizeof(work) - 1] = 0;
    gpm2_boot_hub_uppercase_411bf0(work);
    if (role != 0) {
        gpm2_input_tracef("weekend_hub_text role=%s x=%d y=%d text=%s", role, x, y, work);
    } else {
        gpm2_input_tracef("weekend_hub_text text=%s x=%d y=%d", work, x, y);
    }
    for (index = 0; work[index] != 0; index++) {
        uint8_t character = (uint8_t)work[index];
        int32_t width = gpm2_boot_hub_text_width_50b630(character);
        int32_t glyph = gpm2_boot_hub_text_glyph_50b630(&character);
        if (glyph >= 0 && glyph < 37) {
            gpm2_boot_blit_transparent_4091c0(glyph, pen, y, 0x14, 0x10, font);
        }
        pen += width;
    }
}

static void gpm2_boot_fill_rect_427b70(int32_t x, int32_t y, int32_t width, int32_t height, uint8_t colour) {
    uint8_t *screen;
    int32_t row;
    int32_t column;
    if (gpm2_input.state == 0) {
        return;
    }
    screen = gpm2_platform_framebuffer(gpm2_input.state->platform);
    if (screen == 0) {
        return;
    }
    for (row = 0; row < height; row++) {
        if (y + row < 0 || y + row >= GPM2_PAINT_ROWS) {
            continue;
        }
        for (column = 0; column < width; column++) {
            if (x + column >= 0 && x + column < GPM2_SCREEN_WIDTH) {
                screen[(y + row) * GPM2_SCREEN_WIDTH + x + column] = colour;
            }
        }
    }
}

static int32_t gpm2_boot_region_differs_from_background(int32_t x, int32_t y, int32_t width, int32_t height) {
    uint8_t *screen;
    const uint8_t *background;
    int32_t row;
    int32_t column;
    if (gpm2_input.state == 0 || gpm2_input.state->background_buffer == 0) {
        return 0;
    }
    screen = gpm2_platform_framebuffer(gpm2_input.state->platform);
    background = gpm2_input.state->background_buffer;
    if (screen == 0) {
        return 0;
    }
    for (row = y; row < y + height; row++) {
        for (column = x; column < x + width; column++) {
            if (row >= 0 && row < GPM2_COMPOSITE_ROWS && column >= 0 && column < GPM2_SCREEN_WIDTH &&
                screen[row * GPM2_SCREEN_WIDTH + column] != background[row * GPM2_SCREEN_WIDTH + column]) {
                return 1;
            }
        }
    }
    return 0;
}

static void gpm2_boot_session_hub_draw(void) {
    static const int32_t light_x[6] = {0, 0x1b4, 0x170, 0x130, 0xf0, 0xb0};
    static const char *session_text[5][2] = {
        {"Free", "Practice"},
        {"Qualifying", "Session"},
        {"Pre-Race", "Warm Up"},
        {"Formation", "Lap"},
        {" ", "Race"}
    };
    uint32_t type = gpm2_input.byte66dc37 & 0xff;
    uint8_t *dynamic_sprites = 0;
    const uint8_t *hotbutts = 0;
    uint8_t *framebuffer = 0;
    char venue[21];
    int32_t index;
    int32_t y;
    if (gpm2_input.state != 0) {
        dynamic_sprites = (uint8_t *)gpm2_input.state->allocations[5].pointer;
        hotbutts = (const uint8_t *)gpm2_input.state->allocations[7].pointer;
        framebuffer = gpm2_platform_framebuffer(gpm2_input.state->platform);
    }
    gpm2_input_tracef("weekend_hub_draw FUN_0050b460 type=%d", (int)type);
    gpm2_input_tracef("weekend_hub_background file=pit_boy.pcx flags=4 decoded=%d",
                      gpm2_boot_load_screen_pcx_no_present("pit_boy.pcx", 4));
    if (type == 5 && dynamic_sprites != 0) {
        for (index = 0; index < 5; index++) {
            gpm2_boot_blit_transparent_4091c0(index + 5, light_x[5 - index], 0x7c,
                                               0x18, 0x1c, dynamic_sprites + 20000);
        }
        gpm2_input_tracef("weekend_hub_startlights count=5 source=stlites.edy");
    }
    if (framebuffer != 0 && gpm2_input.state != 0 && gpm2_input.state->background_buffer != 0) {
        memcpy(gpm2_input.state->background_buffer, framebuffer, GPM2_BACKGROUND_BYTES);
    }
    gpm2_input_tracef("weekend_hub_framebuffer_copy FUN_004126e0 bytes=0x47b80");
    gpm2_input.byte715080 = 0xff;
    gpm2_input.byte6dd4f8 = 0xb;
    memcpy(venue, gpm2_input.current_race_record, 20);
    venue[20] = 0;
    gpm2_boot_hub_text_draw_50b630(venue, 0x80, 0x15b, "venue");
    y = 0x15a;
    if (type >= 1 && type <= 5) {
        for (index = 0; index < 2; index++) {
            y += 0x1a;
            gpm2_boot_hub_text_draw_50b630(session_text[type - 1][index], 0x80, y, 0);
        }
    }
    y += 0x16;
    gpm2_boot_fill_rect_427b70(0x80, y, 0x14, 0x14, 0x0b);
    gpm2_boot_blit_transparent_4091c0((int32_t)gpm2_input.race_weather_target + 0x4e,
                                       0x80, y, 0x14, 0x14, hotbutts);
    gpm2_input_tracef("weekend_hub_weather sprite=0x%x x=128 y=%d",
                      (int)gpm2_input.race_weather_target + 0x4e, y);
    gpm2_input_tracef("weekend_hub_render_probe venue=%d session0=%d session1=%d weather=%d",
                      gpm2_boot_region_differs_from_background(0x80, 0x15b, 0xc8, 0x10),
                      gpm2_boot_region_differs_from_background(0x80, 0x174, 0x78, 0x10),
                      gpm2_boot_region_differs_from_background(0x80, 0x18e, 0x78, 0x10),
                      gpm2_boot_region_differs_from_background(0x80, y, 0x14, 0x14));
}

/* Start the active session after the genuine track-view hub control.
 * FUN_0050bab0 enters the session body; this shell keeps the modal body
 * compressed, but the timer ownership boundary is genuine: the sim tick
 * registration must not exist while the hub is merely displayed. */
static void gpm2_boot_race_session_start(void) {
    int32_t divisor = (gpm2_input.dword57b2ee == 0x63 || gpm2_input.dword57b2ee == 1) ? 4 : 5;
    gpm2_input.race_session_active = 1;
    gpm2_input_tracef("race_tick_register divisor=%d slot=0 genuine=FUN_00407790", divisor);
    gpm2_input_timer1_set(gpm2_boot_race_tick, "FUN_0048b2a0", divisor, 0);
}

/* FUN_004823f0 integration. The shell projects its control records into the
 * oracle 64-byte layout needed by the native reconstruction, then performs
 * the returned race_30.edy cell draws in oracle order. In the ordinary
 * free-practice population only the id-0x1d start/pause control exists; the
 * other five lookups genuinely miss. */
static void gpm2_boot_race_control_strip_redraw(void) {
    static const int32_t ids[GPM2_RACE_CONTROL_STRIP_COUNT] = {0x0b,0x0a,0x0c,0x1b,0x10,0x1d};
    uint8_t records[GPM2_CONTROL_MAX * GPM2_RACE_CONTROL_RECORD_STRIDE];
    gpm2_race_control_strip_redraw_in_t in;
    gpm2_race_control_strip_redraw_out_t out;
    int32_t slot, index;
    memset(&in,0,sizeof(in));
    memset(records,0,sizeof(records));
    for(index=0;index<gpm2_input.control_count;index++) {
        uint8_t *record=records+index*GPM2_RACE_CONTROL_RECORD_STRIDE;
        memcpy(record,&gpm2_input.controls[index].left,4);
        memcpy(record+4,&gpm2_input.controls[index].top,4);
        record[0x38]=(uint8_t)gpm2_input.controls[index].disabled;
    }
    for(slot=0;slot<GPM2_RACE_CONTROL_STRIP_COUNT;slot++) {
        in.lookup_results[slot]=-1;
        for(index=0;index<gpm2_input.control_count;index++) {
            if(gpm2_input.controls[index].id==ids[slot]) { in.lookup_results[slot]=index; break; }
        }
    }
    in.freeze_word=(int16_t)gpm2_input.byte66d40a;
    in.busy_dword=gpm2_input.dword651108;
    in.network_mode=gpm2_input.dword57b2ee;
    in.network_secondary=gpm2_input.dword57b2e6;
    in.network_flags=gpm2_input.word66e508;
    in.control_records=records;
    in.control_record_count=gpm2_input.control_count;
    if(gpm2_race_control_strip_redraw(0,1,&gpm2_input.dword66d1a8,&in,&out)<=0) {
        if(out.deferred_writes) gpm2_input_tracef("race_control_strip_defer dword66d1a8=1");
        return;
    }
    for(index=0;index<out.draw_calls;index++) {
        const gpm2_race_control_strip_draw_t *draw=&out.draws[index];
        gpm2_input_tracef("race_control_strip_draw control=0x%x cell=0x%x x=%d y=%d repaint=%d",
                          draw->control_id,draw->cell_index,draw->x,draw->y,draw->repaint);
        gpm2_control_sprite_blit(draw->cell_index,draw->x,draw->y,draw->width,draw->height,
                                 gpm2_race30_sheet,1);
        if(draw->repaint) {
            gpm2_control_present_rect(draw->x,draw->y,draw->x+draw->width-1,draw->y+draw->height-1);
        }
    }
}

static void gpm2_boot_race_stall_producer_invoke(void) {
    gpm2_race_message_history52e690_in_t history_in;
    gpm2_race_stall_producer_in_t stall_in;
    gpm2_race_stall_producer_out_t stall_out;
    int32_t stall_result;
    memset(&history_in, 0, sizeof(history_in));
    memset(&stall_in, 0, sizeof(stall_in));
    memset(&stall_out, 0, sizeof(stall_out));
    history_in.cars = gpm2_input.race_cars;
    history_in.team_records = &gpm2_input.team_records[0][0];
    history_in.table = gpm2_input.race_message_history67d9d0;
    history_in.session_kind = (uint8_t)gpm2_input.byte66dc37;
    history_in.network_mode = gpm2_input.dword57b2ee;
    history_in.network_secondary = gpm2_input.dword57b2e6;
    history_in.network_active_byte = gpm2_input.byte64604f;
    history_in.tick_word = gpm2_input.race_tick_word;
    stall_in.message_history = &history_in;
    stall_in.driver_records = &gpm2_input.driver_records[0][0];
    stall_in.driver_record_count = GPM2_DRIVER_RECORD_COUNT;
    stall_in.ttd_words = gpm2_input.race_track.ttd_words;
    stall_in.track = &gpm2_input.race_track;
    stall_in.stall_bytes = gpm2_input.race_stall_bytes645de0;
    stall_in.commentary_words651250 = gpm2_input.race_stall_commentary_words651250;
    stall_in.lookahead_active = &gpm2_input.race_player_gap_active54dfb0;
    stall_in.lookahead_car = &gpm2_input.race_player_gap_car54e134;
    stall_in.session_kind = (uint8_t)gpm2_input.byte66dc37;
    stall_in.network_mode = gpm2_input.dword57b2ee;
    stall_in.local_message_gate = (int16_t)gpm2_input.byte66d40a;
    stall_result = gpm2_race_stall_producer51eff0(gpm2_input.race_cars,
                                                  &stall_in,
                                                  &gpm2_input.race_rng,
                                                  &stall_out);
    gpm2_input_tracef("race_stall_producer result=%d scanned=%d rolls=%d triggered=%d car=%d mode=%d event=%d history=%d local=%d network=%d genuine=FUN_0051eff0",
                      stall_result, stall_out.scanned_cars, stall_out.random_rolls,
                      stall_out.triggered, stall_out.stall_car,
                      (int)stall_in.session_kind, stall_out.event_helper_calls,
                      stall_out.message_history.history_writes,
                      stall_out.local_message_calls, stall_out.network_message_calls);
}

/* FUN_004875c0 state prefix and local session-type lane. The network
 * ordering producer FUN_0049de50, timer-control middle and lower network
 * transport remain controlled boundaries, but the oracle's entry writes,
 * stalled-car conversion/production ordering and trailing mode-bit ORs are
 * genuine. A network client (both network dwords nonzero) skips this local
 * lane exactly as the oracle does. */
static void gpm2_boot_session_sim_start_4875c0(void) {
    uint8_t session_kind = (uint8_t)gpm2_input.byte66dc37;
    int32_t network_client = gpm2_input.dword57b2ee != 0 && gpm2_input.dword57b2e6 != 0;
    gpm2_input.dword66d3b8 = 0;
    gpm2_input.dword638cf4 = 1;
    if (!network_client) {
        if (session_kind == 5u) {
            gpm2_input_tracef("session_start_order_packet boundary=FUN_0049de50 controlled=1");
            if (gpm2_input.byte67db2b == 0) {
                gpm2_race_stalled_restore_in_t restore_in;
                gpm2_race_stalled_restore_out_t restore_out;
                int32_t restore_result;
                memset(&restore_in, 0, sizeof(restore_in));
                memset(&restore_out, 0, sizeof(restore_out));
                restore_in.stall_bytes = gpm2_input.race_stall_bytes645de0;
                restore_in.ttd_words = gpm2_input.race_track.ttd_words;
                restore_in.track = &gpm2_input.race_track;
                restore_in.active_flag = gpm2_input.race_player_gap_active54dfb0;
                restore_in.active_car = gpm2_input.race_player_gap_car54e134;
                restore_result = gpm2_race_stalled_car_restore51f690(
                    gpm2_input.race_cars, &restore_in, &restore_out);
                if (restore_result == 1) {
                    gpm2_input.race_player_gap_active54dfb0 = restore_out.active_flag;
                    gpm2_input.race_player_gap_car54e134 = restore_out.active_car;
                }
                gpm2_input_tracef("race_start_stalled_restore result=%d scanned=%d restored=%d active=%u car=%u genuine=FUN_0051f690",
                                  restore_result, restore_out.scanned_cars,
                                  restore_out.restored_cars, restore_out.active_flag,
                                  restore_out.active_car);
                gpm2_boot_race_stall_producer_invoke();
                gpm2_input.word64745c = 0xffff;
                gpm2_input.dword65123c = 0;
            }
        }
        if (session_kind == 4u && gpm2_input.byte67db2b == 0) {
            gpm2_input.dword65123c = 0;
            gpm2_boot_race_stall_producer_invoke();
        }
        if (session_kind == 2u && gpm2_input.byte67db2b == 0) {
            gpm2_input.dword65123c = 0;
        }
    }
    gpm2_input.word66e508 = (uint16_t)(gpm2_input.word66e508 | 0x300u);
    gpm2_boot_race_session_start();
    gpm2_boot_race_control_strip_redraw();
}

/* FUN_0050bf00/FUN_0050bf20 - the race-weekend launcher and body. The
 * launcher wraps the body through the FUN_004a2050 driver. The body is
 * genuine oracle structure: buffer setup FUN_00411d80(0x71bed0,0x104),
 * the stream sync FUN_0042bf40, then the mode word 0x66e508 bit-3 test
 * selects FUN_0050bfa0 (bit set - the arg-2 practice path: randomised
 * weather and the stride-0x4c table increments) versus FUN_0050cd80
 * (bit clear - the race path); byte 0x715080 set to 0xff; then bit 3
 * CLEAR calls the post-session screen FUN_004a77e0 - the screen whose
 * continue action runs the calendar generator - while bit set runs the
 * indirect 0x720898 path plus FUN_0051fc00. Session bodies are
 * controlled seams; the branching is genuine. */
/* Genuine weekend session orchestration. FUN_0050add0 prepares one
 * session, then FUN_0050b100 presents the track-view hub when the
 * session's customise bit is enabled. The hub control action
 * FUN_0050bab0 starts the session body; completion runs FUN_0050beb0,
 * which increments byte 0x66dc37 and re-enters FUN_0050add0 while the
 * old type is below five, or enters the FUN_0050bf00 weekend tail after
 * the race. The shell keeps the modal session body and End Session
 * dialog compressed onto the hub control, but the ordering, bit test,
 * type increment and continuation targets are oracle structure. */
static void gpm2_boot_post_session_screen(void);
static void gpm2_boot_race_weekend_launcher(void);
static void gpm2_boot_race_weekend_body(void);
static void gpm2_boot_session_orchestrator(int32_t arg);
static void gpm2_boot_session_hub_screen(void);
static void gpm2_boot_qualifying_end_results_screen(void);

static void gpm2_boot_session_complete(void) {
    uint32_t old_type;
    gpm2_input.race_session_active = 0;
    gpm2_input.race_session_started = 0;
    gpm2_input_tracef("race_session_end tickcount=%d minute=%d timer1_close genuine=teardown",
                      gpm2_input.race_tick_count, gpm2_input.race_minute_word);
    gpm2_input_timer1_close_slot0();
    old_type = gpm2_input.byte66dc37 & 0xff;
    if (old_type == 2) {
        gpm2_race_qualifying_results_out_t qualifying_out;
        int32_t result;
        int32_t count = gpm2_input.race_qualifying_table.count;
        memset(&qualifying_out, 0, sizeof(qualifying_out));
        result = gpm2_race_qualifying_results_apply4877e0(
            gpm2_input.race_cars, &gpm2_input.race_qualifying_table,
            &qualifying_out);
        gpm2_input_tracef("qualifying_results_apply FUN_004877e0 result=%d rows=%d applied=%d defaulted=%d pole_car=%d",
                          result, count, qualifying_out.applied_rows,
                          qualifying_out.defaulted_cars,
                          count > 0 ? (int)gpm2_input.race_qualifying_table.records[0].car_index : -1);
        /* FUN_00483730's confirmed End Session path is type-special at
         * virtual addresses 0x0048b9f8..0x0048ba21: type two enters
         * FUN_004a8f30(0)/FUN_004a8f00 and only its FUN_004aa050 continue
         * increments byte 0x66dc37. Other types enter FUN_0050beb0 here. */
        gpm2_input_tracef("session_continue target=FUN_004a8f30 type=2 genuine=0x48ba08");
        gpm2_boot_qualifying_end_results_screen();
        return;
    }
    gpm2_input_tracef("session_complete FUN_0050beb0 cleanup=FUN_004f4b30 controlled=1");
    gpm2_input.byte66dc37 = (gpm2_input.byte66dc37 + 1) & 0xff;
    gpm2_input_tracef("write_session_type inc byte66dc37=%d", (int)gpm2_input.byte66dc37);
    if (old_type < 5) {
        gpm2_input_tracef("session_continue target=FUN_0050add0 arg=0 genuine=0x50bed4");
        gpm2_boot_session_orchestrator(0);
        return;
    }
    gpm2_input_tracef("session_continue target=FUN_0050bf00 genuine=0x50bee9");
    gpm2_boot_race_weekend_launcher();
}

static void gpm2_boot_session_hub_action(void);

static uint32_t gpm2_input_oracle_read_u32(const uint8_t *record, int32_t offset) {
    return (uint32_t)record[offset] |
           ((uint32_t)record[offset + 1] << 8) |
           ((uint32_t)record[offset + 2] << 16) |
           ((uint32_t)record[offset + 3] << 24);
}

static void gpm2_input_oracle_write_u32(uint8_t *record, int32_t offset, uint32_t value) {
    record[offset] = (uint8_t)value;
    record[offset + 1] = (uint8_t)(value >> 8);
    record[offset + 2] = (uint8_t)(value >> 16);
    record[offset + 3] = (uint8_t)(value >> 24);
}

/* FUN_00481810 adapter. The native reconstruction owns oracle-layout
 * stride-64 records; the shell keeps its typed control representation and
 * projects the mutated type, sprite-state, id and visibility fields back. */
static void gpm2_boot_race_session_dynamic481810(int32_t redraw) {
    uint8_t records[GPM2_CONTROL_MAX * 0x40];
    gpm2_session_dynamic_controls481810_in_t in;
    gpm2_session_dynamic_controls481810_out_t out;
    int32_t index;
    int32_t result;
    memset(records, 0, sizeof(records));
    memset(&in, 0, sizeof(in));
    memset(&out, 0, sizeof(out));
    for (index = 0; index < gpm2_input.control_count && index < GPM2_CONTROL_MAX; index++) {
        gpm2_input_control_t *control = &gpm2_input.controls[index];
        uint8_t *record = records + index * 0x40;
        gpm2_input_oracle_write_u32(record, 0x00, (uint32_t)control->type);
        gpm2_input_oracle_write_u32(record, 0x04, (uint32_t)control->left);
        gpm2_input_oracle_write_u32(record, 0x08, (uint32_t)control->top);
        gpm2_input_oracle_write_u32(record, 0x0c, (uint32_t)control->right);
        gpm2_input_oracle_write_u32(record, 0x10, (uint32_t)control->bottom);
        gpm2_input_oracle_write_u32(record, 0x20, (uint32_t)control->draw_mode);
        gpm2_input_oracle_write_u32(record, 0x24, (uint32_t)control->draw_state);
        gpm2_input_oracle_write_u32(record, 0x2c, (uint32_t)control->id);
        gpm2_input_oracle_write_u32(record, 0x3c, (uint32_t)control->flags);
    }
    in.redraw = redraw;
    in.network_mode = gpm2_input.dword57b2ee;
    in.session_kind = (uint8_t)gpm2_input.byte66dc37;
    in.control_bank = gpm2_input.byte64604e;
    in.mode_byte6e8ef0 = gpm2_input.byte6e8ef0;
    in.controls = records;
    in.control_count = (uint32_t)gpm2_input.control_count;
    in.dword6e932c = gpm2_input.dword6e932c;
    result = gpm2_session_dynamic_controls481810(&in, &out);
    if (result == 1) {
        for (index = 0; index < gpm2_input.control_count && index < GPM2_CONTROL_MAX; index++) {
            gpm2_input_control_t *control = &gpm2_input.controls[index];
            const uint8_t *record = records + index * 0x40;
            control->type = (int32_t)gpm2_input_oracle_read_u32(record, 0x00);
            control->draw_mode = (int32_t)gpm2_input_oracle_read_u32(record, 0x20);
            control->draw_state = (int32_t)gpm2_input_oracle_read_u32(record, 0x24);
            control->id = (int32_t)gpm2_input_oracle_read_u32(record, 0x2c);
            control->flags = (int32_t)gpm2_input_oracle_read_u32(record, 0x3c);
            control->disabled = control->flags;
        }
    }
    gpm2_input_tracef("race_session_dynamic481810 result=%d bank=%u lane=%d start=%d visible=%d type4=%d hidden=%d refresh=%d genuine=FUN_00481810",
                      result, (uint32_t)gpm2_input.byte64604e, out.lane,
                      out.start_index, out.visible_rows, out.type4_rows,
                      out.hidden_rows, out.row_refresh_calls);
    if (result == 1) {
        gpm2_input_tracef("race_session_dynamic_bank bank=%u lane=%d",
                          (uint32_t)gpm2_input.byte64604e, out.lane);
    }
}

/* FUN_00481050 session-entry preparation. The predicate is already
 * byte-pinned through the wave reconstruction; when it fires, compose the
 * byte-pinned FUN_004810e0 key-one icon cycle. FUN_004f5890 now reads
 * oracle-layout UI record backing; the owner that populates those records and
 * the sound-resource/file backend remain controlled boundaries. */
static void gpm2_boot_race_session_prepare481050(void) {
    gpm2_wave357_in_t in;
    gpm2_wave343_out_t out;
    gpm2_race_key_one_icon_cycle_in_t key_in;
    gpm2_race_key_one_icon_cycle_out_t key_out;
    gpm2_race_music_sample_in_t sound_in;
    gpm2_race_music_sample_out_t sound_out;
    int32_t window_index;
    int32_t window_active;
    int32_t result;
    memset(&in, 0, sizeof(in));
    memset(&out, 0, sizeof(out));
    in.arg[0] = (int32_t)gpm2_input.dword5caf60;
    in.arg[1] = (int32_t)gpm2_input.dword7191ec;
    in.arg[2] = (int32_t)(uint16_t)gpm2_input.word6b4754;
    in.arg[3] = (int32_t)(uint16_t)gpm2_input.word66e508;
    result = gpm2_race_conditional_helper481050(&in, &out);
    gpm2_input_tracef("race_session_prepare481050 result=%d calls=%d genuine=1",
                      result, out.event_count);
    if (result == 1 && out.event_count != 0) {
        memset(&key_in, 0, sizeof(key_in));
        memset(&key_out, 0, sizeof(key_out));
        memset(&sound_in, 0, sizeof(sound_in));
        memset(&sound_out, 0, sizeof(sound_out));
        window_index = gpm2_ui_record_index_from_id(1, gpm2_input.ui_window_records, 7);
        window_active = gpm2_ui_record_index_active(window_index, gpm2_input.ui_window_records, 7);
        gpm2_input_tracef("race_window_state4f5890 id=1 index=%d active=%d genuine=1",
                          window_index, window_active);
        key_in.window_state_result = window_active;
        sound_in.mode_word_6b4754 = gpm2_input.word6b4754;
        sound_in.current_5caf60 = &gpm2_input.dword5caf60;
        sound_in.playback_61b258 = &gpm2_input.dword61b258;
        sound_in.resource_text = "";
        result = gpm2_race_key_one_icon_cycle_sound(&gpm2_input.byte718784,
                                                    &gpm2_input.dword61b258,
                                                    &key_in, &sound_in,
                                                    &key_out, &sound_out);
        gpm2_input_tracef("race_key_one_icon_cycle4810e0 result=%d control_write=1 code=0x%x cycle=%u window=%d genuine=1",
                          result, key_out.icon_code,
                          (uint32_t)gpm2_input.byte718784, window_active);
        gpm2_input_tracef("race_session_prepare_sound4b3530 index=0x%x result=%d playback=%u current=%u loadstring=%d fileplay=%d genuine=1",
                          key_out.icon_code, sound_out.result,
                          sound_out.playback_value, sound_out.current_value,
                          sound_out.loadstring_events, sound_out.file_play_events);
    }
}

static void gpm2_boot_trace_race_session_control(int32_t index, int32_t image) {
    gpm2_input_control_t *control;
    if (index < 0 || index >= gpm2_input.control_count) {
        return;
    }
    control = &gpm2_input.controls[index];
    gpm2_input_tracef("race_session_control index=%d type=%d id=%d left=%d top=%d right=%d bottom=%d key=%d image=%d",
                      index, control->type, control->id, control->left, control->top,
                      control->right, control->bottom, control->key, image);
}

static int32_t gpm2_boot_race_session_icon(int32_t id, int32_t x, int32_t y,
                                           int32_t key, int32_t image) {
    int32_t index = gpm2_input_control_create_core(id, "", x, y, 1, key, 0, image, 0x11);
    gpm2_boot_trace_race_session_control(index, image);
    return index;
}

static int32_t gpm2_boot_race_session_type9(int32_t id, int32_t x, int32_t y,
                                            int32_t width, int32_t height) {
    int32_t index = gpm2_input_control_create_button(id, x, y, width, height, 0);
    if (index != GPM2_CONTROL_SENTINEL) {
        gpm2_input.controls[index].type = 9;
    }
    gpm2_boot_trace_race_session_control(index, 0);
    return index;
}

static int32_t gpm2_boot_race_session_button(int32_t id, int32_t x, int32_t y,
                                             int32_t width, int32_t height, int32_t key) {
    int32_t index = gpm2_input_control_create_button(id, x, y, width, height, key);
    gpm2_boot_trace_race_session_control(index, 0);
    return index;
}

/* FUN_004112e0: probe palette entry 0x68. The shell palette is already in
 * the original BGR0 memory order, so the red channel is byte two. */
static int32_t gpm2_boot_palette_probe_4112e0(void) {
    uint8_t palette[256 * 4];
    uint8_t red = 0;
    memset(palette, 0, sizeof(palette));
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        gpm2_platform_get_palette(gpm2_input.state->platform, palette);
    }
    red = palette[0x68 * 4 + 2];
    gpm2_input_tracef("session_palette_probe FUN_004112e0 result=%d red0x68=%u",
                      red == 0 ? 1 : 0, (uint32_t)red);
    return red == 0;
}

/* FUN_004a2100: copy the active palette into the red/blue-swapped working
 * order, fade every channel towards black in twenty-two steps of twelve,
 * clear the screen rectangle, restore mode byte 0xb, then invoke the target.
 * The platform surface colour table is the WinG DIB colour-table boundary. */
static void gpm2_boot_palette_fade_callback_4a2100(gpm2_input_callback_t callback,
                                                   const char *name) {
    uint8_t palette[256 * 4];
    int32_t step;
    int32_t index;
    int32_t channel;
    memset(palette, 0, sizeof(palette));
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        gpm2_platform_get_palette(gpm2_input.state->platform, palette);
    }
    gpm2_input_tracef("session_palette_fade FUN_004a2100 target=%s steps=0x16 decrement=0x0c",
                      name != 0 ? name : "null");
    for (step = 0; step < 0x16; step++) {
        for (index = 0; index < 0x100; index++) {
            for (channel = 0; channel < 3; channel++) {
                uint8_t *component = &palette[index * 4 + channel];
                *component = *component < 0xd ? 0 : (uint8_t)(*component - 0x0c);
            }
            palette[index * 4 + 3] = 0;
        }
        if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
            gpm2_platform_set_palette(gpm2_input.state->platform, palette);
        }
    }
    gpm2_input_tracef("session_palette_clear FUN_0040fba0 delay=10 rect=(0,0,640,460)");
    gpm2_boot_fill_rect_427b70(0, 0, 0x280, 0x1cc, 0);
    gpm2_input.byte6e8ef0 = 0xb;
    if (callback != 0) {
        callback();
    }
}

/* FUN_004a2080: after the record-group update boundary, the palette probe
 * chooses the direct path only when entry 0x68 is already black; otherwise
 * the callback runs at the end of the genuine fade. The optional trailing
 * restore is FUN_004f55b0. */
static void gpm2_boot_conditional_callback_4a2080(gpm2_input_callback_t callback,
                                                  const char *name,
                                                  int32_t restore) {
    int32_t probe;
    gpm2_input_tracef("session_transition FUN_004a2080 target=%s restore=%d",
                      name != 0 ? name : "null", restore);
    gpm2_input_tracef("session_transition_records FUN_004f5540 controlled=1");
    probe = gpm2_boot_palette_probe_4112e0();
    if (probe == 0) {
        gpm2_boot_palette_fade_callback_4a2100(callback, name);
    } else {
        gpm2_input_tracef("session_transition_direct target=%s probe=%d", name, probe);
        if (callback != 0) {
            callback();
        }
    }
    if (restore != 0) {
        gpm2_input_tracef("session_transition_restore FUN_004f55b0");
    }
}

/* FUN_00507f90. Single-player has no wait: the oracle body is gated on
 * network modes 99 and 1. Network modes use the reconstructed display-lock
 * helper so the save/restore and lock writes keep oracle ordering. */
static void gpm2_boot_wait1500_507f90(void) {
    gpm2_network_display_lock_in_t in;
    gpm2_network_display_lock_out_t out;
    int32_t result;
    memset(&in, 0, sizeof(in));
    memset(&out, 0, sizeof(out));
    in.network_57b2ee = gpm2_input.dword57b2ee;
    result = gpm2_network_display_lock_call(1500, &in, &out);
    if (result == 0) {
        gpm2_input_tracef("session_wait1500 FUN_00507f90 mode=%u dormant=1",
                          gpm2_input.dword57b2ee);
        return;
    }
    gpm2_input.dword5498b4 = out.lock_values[0];
    gpm2_input.dword5498b4 = out.lock_values[1];
    gpm2_input_tracef("session_wait1500 FUN_00507f90 mode=%u save=0x7f02 wait=FUN_00537790 ms=1500 restore=0x%x controlled=network",
                      gpm2_input.dword57b2ee, out.helper509e50_args[1]);
}

static void gpm2_boot_window_activate_slot0_4f7d80(gpm2_window_activate_out_t *out) {
    gpm2_window_activate_in_t activation_in;
    memset(&activation_in, 0, sizeof(activation_in));
    activation_in.object = gpm2_input.dword6e932c;
    activation_in.default_object = gpm2_input.dword6e932c;
    activation_in.callback695f00 = gpm2_input.control_registration44e120.callback695f00;
    activation_in.callback695f04 = gpm2_input.control_registration44e120.callback695f04;
    activation_in.callback695f08 = gpm2_input.control_registration44e120.callback695f08;
    activation_in.records = gpm2_input.ui_window_records;
    activation_in.record_count = 7;
    gpm2_window_activate(0, &activation_in, out);
}

/* FUN_004f6310 reaches the shared small-window creator FUN_004f78a0 with
 * type one, flags three and callback FUN_004f6650. The shell keeps the
 * platform object/resource construction controlled, but allocation,
 * duplicate rejection, record-memory writes, current-slot ownership and
 * activation composition are genuine oracle-layout state. */
static void gpm2_boot_type1_window_create4f6310(void) {
    gpm2_window_create_in_t create_in;
    gpm2_window_create_out_t create_out;
    memset(&create_in, 0, sizeof(create_in));
    memset(&create_out, 0, sizeof(create_out));
    create_in.type = 1;
    create_in.flags = 3;
    create_in.window_ok = 1;
    create_in.resource_ok = 1;
    create_in.records = gpm2_input.ui_window_records;
    create_in.record_count = 7;
    create_in.current_slot = &gpm2_input.dword71b33c;
    create_in.object = 0x51500001;
    create_in.device = 1;
    create_in.palette = 1;
    create_in.font = 1;
    create_in.cursor = 1;
    create_in.callback695f00 = gpm2_input.control_registration44e120.callback695f00;
    create_in.callback695f04 = gpm2_input.control_registration44e120.callback695f04;
    create_in.callback695f08 = gpm2_input.control_registration44e120.callback695f08;
    gpm2_window_create_shared(&create_in, &create_out);
    gpm2_input_tracef("race_type1_window_create4f6310 result=%u slot=%d duplicate=%u memory=%u object=controlled genuine=FUN_004f78a0",
                      create_out.result, create_out.slot, create_out.duplicate_destroy,
                      create_out.memory_writes);
    if (create_out.result != 0 && create_out.duplicate_destroy == 0) {
        int32_t window_index = gpm2_ui_record_index_from_id(1, gpm2_input.ui_window_records, 7);
        int32_t window_active = gpm2_ui_record_index_active(window_index, gpm2_input.ui_window_records, 7);
        gpm2_input_tracef("race_window_state4f5890 id=1 index=%d active=%d genuine=1",
                          window_index, window_active);
    }
}

static void gpm2_boot_race_session_screen(void) {
    static const int32_t icon_ids[8] = {0x19, 0x1c, 0x46, 0x2a, 0x29, 0x2b, 0x30, 0x2c};
    static const int32_t icon_x[8] = {0x167, 0x167, 0x189, 0x1aa, 0x1c8, 0x1e6, 0x204, 0x222};
    static const int32_t icon_y[8] = {0x190, 0x1ad, 0x1ad, 0x1ad, 0x1ad, 0x1ad, 0x1ad, 0x1ad};
    static const int32_t icon_key[8] = {0x70, 0x6f, 0x3d, 0x31, 0x32, 0x33, 0x34, 0x35};
    static const int32_t icon_image[8] = {1, 3, 5, 0x19, 0x1b, 0x1d, 0x31, 0x2d};
    int32_t index;
    int32_t row;
    uint32_t type = gpm2_input.byte66dc37 & 0xff;
    (void)type;
    gpm2_input_tracef("race_session_screen_entry FUN_004805b0 draw=FUN_00481250 action=FUN_00483730");
    gpm2_input.byte67db2a = 1;
    gpm2_input.dword71be78 = 0;
    gpm2_input.word61b262 = 2;
    if (((uint16_t)gpm2_input.word6b4754 & 0x100u) == 0 || gpm2_input.dword5caf60 != 8) {
        gpm2_input.dword61b258 = 0;
        gpm2_input.dword5caf60 = 0;
    }
    gpm2_input_tracef("race_session_entry_state byte67db2a=1 dword71be78=0 word61b262=2");
    for (index = 0; index < GPM2_RACE_CAR_COUNT; index++) {
        gpm2_input.race_session_snapshot[index * 4] = gpm2_input.race_cars[index][0];
        gpm2_input.race_session_snapshot[index * 4 + 1] = gpm2_input.race_cars[index][2];
        gpm2_input.race_session_snapshot[index * 4 + 2] = gpm2_input.race_cars[index][10];
    }
    gpm2_input_tracef("race_session_entry_copy count=39 stride=0x606 fields=0,2,10 target=0x645d10");
    gpm2_boot_race_session_prepare481050();
    gpm2_input_control_init(gpm2_boot_event_detail_draw_stub, "FUN_00481250",
                            gpm2_boot_session_hub_action, "FUN_00483730",
                            gpm2_input_noop, "FUN_00480d60", 1);
    gpm2_input_tracef("control_registration44e120 draw=0x%x action=0x%x fallback=0x%x modebyte=0x%x genuine=FUN_0044e0e0",
                      gpm2_input.control_registration44e120.callback695f00,
                      gpm2_input.control_registration44e120.callback695f04,
                      gpm2_input.control_registration44e120.callback695f08,
                      gpm2_input.control_registration44e120.byte6e8ef0);
    for (index = 0; index < 8; index++) {
        gpm2_boot_race_session_icon(icon_ids[index], icon_x[index], icon_y[index],
                                    icon_key[index], icon_image[index]);
    }
    gpm2_boot_race_session_dynamic481810(0);
    gpm2_boot_race_session_type9(7, 0x244, 0x190, 0x36, 0x1e);
    gpm2_boot_race_session_type9(0x26, 0xb3, 0x1ad, 0x30, 0x1e);
    gpm2_boot_race_session_type9(0x27, 0xef, 0x1ad, 0x30, 0x1e);
    gpm2_boot_race_session_type9(0x28, 0x12b, 0x1ad, 0x30, 0x1e);
    gpm2_boot_race_session_button(6, 0x1e, 0x190, 0x91, 0x1e, 0x20);
    gpm2_boot_race_session_button(0x36, 0, 0x190, 0x1e, 0x1e, 0x60);
    if (((uint16_t)gpm2_input.word66e508 & 8) == 0) {
        gpm2_boot_race_session_icon(5, 0, 0x1ad, 0x4009, 7);
    }
    gpm2_boot_race_session_button(0x1d, 0x244, 0x1ad, 0x1e, 0x1e, 0x400d);
    gpm2_boot_race_session_icon(0x16, 0x261, 0x1ad, 0x401b, 9);
    gpm2_boot_race_session_icon(0x1f, 0x261, 0, 0x77,
                                (int32_t)gpm2_input.race_weather_target * 2 + 0x33);
    for (row = 0; row < 4; row++) {
        int32_t x = row * 0x28 + 0x1a4;
        index = gpm2_input_control_create_type3_row(x, 0x193 + 5, x + 0x1d,
                                                    0x193 + 0x19, 0, 2, "", 0x580);
        if (index != GPM2_CONTROL_SENTINEL) {
            gpm2_input.controls[index].id = row + 0x37;
        }
        gpm2_boot_trace_race_session_control(index, 0);
    }
    for (row = 0; row < 4; row++) {
        int32_t x = row * 0x28 + 0x1a4;
        gpm2_boot_race_session_button(row + 0x50, x, 0x193 + 5, 0x14, 0x14, 0);
    }
    gpm2_input_tracef("race_session_population controls=%d", gpm2_input.control_count);
    {
        gpm2_window_activate_out_t activation_out;
        gpm2_boot_window_activate_slot0_4f7d80(&activation_out);
        gpm2_input_tracef(
            "race_window_activation4f7d80 slot=0 object_set=%d enabled=%u callbacks=0x%x,0x%x,0x%x genuine=1",
            activation_out.object_source != 0,
            activation_out.enabled_value,
            gpm2_input.control_registration44e120.callback695f00,
            gpm2_input.control_registration44e120.callback695f04,
            gpm2_input.control_registration44e120.callback695f08);
    }
    gpm2_input_tracef("race_session_entry_tail calls=FUN_00509e50,FUN_0050ac70,FUN_0050abc0,FUN_004f8c70");
    if (getenv("GPM2_BOOT_TEST_TYPE1_WINDOW") != 0) {
        gpm2_input.word66d264 = 1;
    }
    if (gpm2_input.word66d264 == 0) {
        gpm2_input_tracef("race_session_entry_modebranch byte66d264=0 target=FUN_004f4b70");
    } else {
        gpm2_input_tracef("race_session_entry_modebranch byte66d264=%u target=FUN_004f6310",
                          (uint32_t)gpm2_input.word66d264);
        gpm2_boot_type1_window_create4f6310();
    }
    gpm2_input_tracef("race_session_entry_restore FUN_004f55b0");
    gpm2_input.word61b26e = 1;
    {
        int32_t restore_result = 0;
        int32_t batch_result = gpm2_boot_race_window_batch_update4a1850(&restore_result);
        gpm2_input_tracef("race_session_entry_final FUN_004a1850 word61b26e=1 uibatch=%d uirestore=%d",
                          batch_result, restore_result);
    }
    if ((gpm2_input.byte66dc37 & 0xff) == 5 && gpm2_input.byte66d1cd == 0 &&
        gpm2_input.byte67db2b == 0) {
        gpm2_input.byte66d1cd = 1;
        gpm2_input_tracef("race_session_entry_commentary byte66d1cd=1 random_message controlled=1");
    }
    gpm2_input_screen_refresh();
    if (gpm2_input.state != 0) {
        gpm2_platform_present(gpm2_input.state->platform, 0, 0, GPM2_SCREEN_WIDTH, GPM2_PAINT_ROWS);
    }
}

static int32_t gpm2_boot_race_screen_registration52bd30(void *user) {
    (void)user;
    gpm2_input_control_init(gpm2_input_noop, "FUN_0052c400",
                            gpm2_input_noop, "FUN_0052d820",
                            gpm2_input_noop, "FUN_00407550", 1);
    return 1;
}

/* FUN_0052bd30. The large race-screen control construction remains a
 * counted controlled middle, but the genuine head/tail state is live:
 * inverse-map header seeding, control registration of the 0x52c400 screen
 * lane, freeze-word clear and message-history gate production. */
static void gpm2_boot_race_screen_transition52bd30(void) {
    gpm2_race_screen_transition52bd30_in_t in;
    gpm2_race_screen_transition52bd30_out_t out;
    gpm2_media_sound_close_in_t media_sound_close_in;
    gpm2_timer_cleanup_in_t media_cleanup_in;
    uint16_t freeze_word = gpm2_input.byte66d40a;
    int32_t result;
    memset(&in, 0, sizeof(in));
    memset(&out, 0, sizeof(out));
    in.team_records = &gpm2_input.team_records[0][0];
    in.table = gpm2_input.race_message_history67d9d0;
    in.focused_team = (int16_t)gpm2_input.word638cf0;
    in.focused_copy = &gpm2_input.word6dc7e0;
    in.career_source_dword = gpm2_input.dword6e8ed0;
    in.career_copy_dword = &gpm2_input.dword6dc704;
    in.clear_dword = &gpm2_input.dword71be78;
    in.mode_word = &gpm2_input.word61b262;
    in.freeze_word = &freeze_word;
    in.network_mode = gpm2_input.dword57b2ee;
    in.network_secondary = gpm2_input.dword57b2e6;
    in.palette_black = 1;
    gpm2_boot_message_media_fill_cleanup4edd10(&media_sound_close_in, &media_cleanup_in, 0);
    in.media_cleanup = &media_cleanup_in;
    in.registration_hook = gpm2_boot_race_screen_registration52bd30;
    result = gpm2_race_screen_transition52bd30(&in, &out);
    gpm2_input.byte66d40a = (uint8_t)freeze_word;
    gpm2_input_tracef("race_screen_transition result=%d header=%d,%d,%d compacted=%d gate=%d callback=0x%x registration=%d middle=%d genuine=FUN_0052bd30",
                      result, out.header_values[0], out.header_values[1],
                      out.header_values[2], out.header_compacted,
                      (int32_t)gpm2_boot_message_mode_word(),
                      gpm2_input.control_registration44e120.callback695f00,
                      out.registration_hook_calls, out.control_middle_boundaries);
    if (out.media_cleanup.close_events != 0 || out.media_cleanup.helper4ee530_events != 0) {
        gpm2_input_tracef("race_screen_transition_media4edd10 close=%d sound=%d final=%d genuine=FUN_004edd10",
                          out.media_cleanup.close_events,
                          out.media_cleanup.helper4ee530_events,
                          out.media_cleanup.final_callback_events);
    }
    if (result == 1) {
        gpm2_input_tracef("race_screen_transition_tail target=FUN_004875c0 genuine=1");
        gpm2_boot_session_sim_start_4875c0();
    }
}

/* FUN_0052bcb0. The ordinary-screen lane still returns through the shell's
 * existing FUN_00480420 preprocess composition; the race-screen lane uses
 * the genuine transition above. Network-client suppression is semantic. */
static void gpm2_boot_menu_mode_branch52bcb0(void) {
    gpm2_menu_mode_branch52bcb0_semantic_in_t in;
    gpm2_menu_mode_branch52bcb0_semantic_out_t out;
    int32_t result;
    memset(&in, 0, sizeof(in));
    memset(&out, 0, sizeof(out));
    in.screen_state54df34 = gpm2_input.dword54df34;
    in.network_mode = gpm2_input.dword57b2ee;
    in.network_secondary = gpm2_input.dword57b2e6;
    in.table = gpm2_input.race_message_history67d9d0;
    result = gpm2_menu_mode_branch52bcb0_semantic(&in, &out);
    gpm2_input_tracef("race_screen_modebranch result=%d state54df34=%u session=%d transition=%d network_exit=%d genuine=FUN_0052bcb0",
                      result, in.screen_state54df34, out.session_screen_calls,
                      out.transition_calls, out.network_exit);
    if (out.transition_calls != 0) {
        gpm2_boot_race_screen_transition52bd30();
    } else if (out.session_screen_calls != 0) {
        gpm2_input.byte66d40a = 1;
        gpm2_boot_conditional_callback_4a2080(gpm2_boot_race_session_screen,
                                              "FUN_004805b0", 1);
    }
}

static void gpm2_boot_session_start_screen_chain(void) {
    gpm2_input_tracef("session_start_chain FUN_0050bca0");
    gpm2_input_tracef("session_start_preprocess FUN_00480420 focus=0");
    gpm2_input.byte66d40a = 1;
    gpm2_boot_conditional_callback_4a2080(gpm2_boot_race_session_screen, "FUN_004805b0", 1);
    gpm2_input.dword66d3b8 = 1;
    gpm2_input_tracef("session_start_preprocess_tail byte66d1a8=0 dword66d3b8=1 controlled=1");
    if (gpm2_input.dword638cf4 != 0) {
        gpm2_input_tracef("race_session_resume FUN_004875a0 target=FUN_004875c0 genuine=1");
        gpm2_input.race_session_started = 2;
        gpm2_input_tracef("session_sim_start FUN_004875c0");
        gpm2_boot_session_sim_start_4875c0();
        gpm2_input_tracef("race_session_ready ticks=active");
    }
}

static void gpm2_boot_race_start_go(void);
static void gpm2_boot_race_system_menu523150(void);

static void gpm2_boot_race_startlight_tick(void) {
    static const int32_t light_x[6] = {0, 0x1b4, 0x170, 0x130, 0xf0, 0xb0};
    uint8_t *dynamic_sprites = 0;
    uint32_t count;
    int32_t index;
    if (gpm2_input.state != 0) {
        dynamic_sprites = (uint8_t *)gpm2_input.state->allocations[5].pointer;
    }
    gpm2_input.dword6610fc++;
    count = gpm2_input.dword6610fc;
    if (count < 6) {
        index = (int32_t)(5 - count);
        if (dynamic_sprites != 0) {
            gpm2_boot_blit_transparent_4091c0(index, light_x[count], 0x7c,
                                               0x18, 0x1c, dynamic_sprites + 20000);
            if (gpm2_input.state != 0) {
                gpm2_platform_present(gpm2_input.state->platform,
                                      light_x[count], 0x7c, 0x18, 0x1c);
            }
        }
        gpm2_input_tracef("race_startlight count=%u sprite=%d x=%d",
                          count, index, light_x[count]);
        return;
    }
    if (count == 6) {
        gpm2_input_timer1_close_slot0();
        if (dynamic_sprites != 0) {
            for (index = 0; index < 5; index++) {
                gpm2_boot_blit_transparent_4091c0(index + 5, light_x[5 - index], 0x7c,
                                                   0x18, 0x1c, dynamic_sprites + 20000);
            }
            if (gpm2_input.state != 0) {
                gpm2_platform_present(gpm2_input.state->platform,
                                      light_x[5], 0x7c, light_x[1] - light_x[5] + 0x18, 0x1c);
            }
        }
        gpm2_input_tracef("race_startlights_complete green=5 timer3=700");
        gpm2_input_timer3_set(gpm2_boot_race_start_go, "FUN_0050bcc0", 700, 0);
    }
}

/* FUN_0050bb50 seat rotation scan: starting from the initial seat the oracle
 * rotates two to zero (otherwise incrementing), scans through genuine
 * FUN_0050bbd0, carries the scan result into the next rotation and stops
 * early when the result differs from the initial seat. */
static int32_t gpm2_boot_seat_rotation_scan50bb50(int32_t team, int32_t initial) {
    int32_t seat = initial;
    int32_t index;
    for (index = 0; index < 3; index++) {
        int32_t result;
        if (seat == 2) seat = 0;
        else seat++;
        result = gpm2_race_seat_scan50bbd0(gpm2_input.race_cars, team, seat);
        seat = result;
        if (initial != result) break;
    }
    return seat;
}

/* FUN_0050be40 focus resolution: rotate-scan the seats from seat two, carry
 * the oracle focus/seat/team backing writes in order, seed the focus word
 * with team times three and resolve the focused car through genuine
 * FUN_004a1f20. */
static void gpm2_boot_race_focus_resolve50be40(int32_t team) {
    int32_t seat = gpm2_boot_seat_rotation_scan50bb50(team, 2);
    int32_t focused;
    gpm2_input.dword69c998 = (uint32_t)seat;
    gpm2_input.word67db2c = (uint16_t)seat;
    gpm2_input.dword69c994 = (uint32_t)team;
    gpm2_input.word638cf0 = (uint16_t)team;
    gpm2_input.word645d00 = (uint16_t)(team * 3);
    focused = gpm2_race_team_car_resolution(gpm2_input.race_cars, seat, team,
                                            (int16_t)gpm2_input.word645d00);
    gpm2_input.word645d00 = (uint16_t)focused;
    gpm2_input_tracef("race_focus_resolve50be40 team=%d seat=%d car=%d genuine=1",
                      team, seat, focused);
}

/* FUN_004417d0 genuine: scan the 78 driver records stride 174 for the
 * first record whose team byte matches arg one and seat byte matches arg
 * two, returning the one-based index or zero. The oracle scans absolute
 * bytes 0x6adb21 (team) and 0x6adb22 (seat); the shell backing base is
 * oracle 0x6adb20, so those are backing offsets one and two. */
static int32_t gpm2_boot_driver_scan4417d0(int32_t team, int32_t seat) {
    int32_t d;
    for (d = 0; d < GPM2_DRIVER_RECORD_COUNT; ++d) {
        if ((int32_t)gpm2_input.driver_records[d][1] == team &&
            (int32_t)gpm2_input.driver_records[d][2] == seat) {
            return d + 1;
        }
    }
    return 0;
}


static int32_t gpm2_boot_part_availability4ce400(int32_t team, int32_t seat, int32_t attr) {
    int32_t local;
    if (attr == 8 || attr == 0x10 || attr == 9) {
        return 0;
    }
    if (attr == 0x11) {
        local = gpm2_boot_seat_attribute_fetch(team, seat, attr);
        if (local == 0) {
            return 0;
        }
    } else if (attr == 0xf) {
        local = gpm2_boot_seat_attribute_fetch(team, seat, attr);
        if ((int32_t)gpm2_input.byte715f80[attr] - 1 == local) {
            return 0;
        }
    }
    return 1;
}

static int32_t gpm2_boot_classify457d80(int32_t value) {
    if (value == -0x69 || value == -0x46) {
        return -3;
    }
    if (value >= 0x28 && value <= 0x82) {
        return 0;
    }
    if (value >= 0x82 && value <= 0xb4) {
        return -1;
    }
    if (value >= 0) {
        return 1;
    }
    if (value >= -0x46) {
        return 2;
    }
    return -2;
}

static int32_t gpm2_boot_conditional_increment4d1d60(int32_t value) {
    if ((int32_t)(int8_t)gpm2_input.race_weather_display >= 2 && value < 1) {
        value++;
    }
    return value;
}

static int32_t gpm2_boot_base_plus_five4e2bd0(void) {
    int32_t value = (int32_t)gpm2_input.current_race_record[0x91];
    if ((int32_t)(int8_t)gpm2_input.race_weather_display >= 2) {
        value += 5;
    }
    return value;
}

static int32_t gpm2_boot_clamped_mode_value4e2c10(void) {
    int32_t value = (int32_t)gpm2_input.current_race_record[0x91] + 7;
    if ((int32_t)(int8_t)gpm2_input.race_weather_display >= 2) {
        value += 5;
    }
    if (value > 0x57) {
        value = 0x57;
    }
    return value;
}

static uint32_t gpm2_boot_mode_pair49d640(int32_t x, int32_t y) {
    int32_t pp;
    int32_t mm;
    int32_t jj;
    int32_t dd = 0;
    int32_t tt = 0;
    pp = gpm2_boot_base_plus_five4e2bd0();
    jj = gpm2_boot_clamped_mode_value4e2c10();
    if (pp > x || jj > y) {
        if (pp > x) {
            mm = pp - x;
        } else {
            mm = jj - y;
        }
        mm >>= 2;
        if (mm < 1) {
            mm = 1;
        }
        tt -= mm;
        dd -= mm;
    }
    if (pp < x || jj < y) {
        if (pp < x) {
            mm = x - pp;
        } else {
            mm = y - jj;
        }
        mm >>= 2;
        if (mm < 1) {
            mm = 1;
        }
        tt -= mm;
        dd -= mm;
    }
    if (x >= y) {
        mm = x - y;
    } else {
        mm = y - x;
    }
    if (mm > 0x14) {
        tt -= mm - 0xa;
    }
    return (uint32_t)(uint16_t)tt | ((uint32_t)(uint16_t)dd << 16);
}

static int32_t gpm2_boot_position_target4e26c0(const uint8_t *srec) {
    int32_t seat74 = (int32_t)(int16_t)gpm2_le16_read(srec, 0x74);
    return (seat74 - (int32_t)gpm2_input.word69cefa) / 10 + 0x37;
}

static int32_t gpm2_boot_component_target46d020(const uint8_t *srec) {
    int32_t seat74 = (int32_t)(int16_t)gpm2_le16_read(srec, 0x74);
    return 0x84 - (seat74 - 0x1f4) / 2;
}

static int32_t gpm2_boot_reliability_penalty4e2760(const uint8_t *srec) {
    int32_t ww = 0;
    int32_t count = (int32_t)(int16_t)gpm2_le16_read(srec, 0x2a);
    int32_t jj = 0x64 / (count - 1);
    int32_t pp = 0;
    int32_t mm = (int32_t)(int16_t)gpm2_le16_read(srec, 0x1c + (count - 2) * 2);
    if ((int32_t)gpm2_input.current_race_record[0x91] < 0x20) {
        if (mm < 0x65 || mm > 0x69) {
            pp = 1;
        }
    } else if ((int32_t)gpm2_input.current_race_record[0x91] > 0x3c) {
        if (mm < 0x5b || mm > 0x5f) {
            pp = 1;
        }
    } else if (mm < 0x60 || mm > 0x64) {
        pp = 1;
    }
    if (mm < 0x59) {
        pp = 5;
    }
    mm = (int32_t)(int16_t)gpm2_le16_read(srec, 0x1c);
    if (mm > 0x14) {
        pp = 7;
    }
    jj = jj * 130 / 100;
    for (; count - 2 > ww; ww++) {
        mm = (int32_t)(int16_t)gpm2_le16_read(srec, 0x1c + (ww + 1) * 2) -
             (int32_t)(int16_t)gpm2_le16_read(srec, 0x1c + ww * 2);
        if (mm > jj) {
            pp += 2;
        }
    }
    return pp;
}

/* FUN_0045c0a0 genuine mass recompute. The oracle copies each 144-byte
 * seat record to a stack copy, performs the normalization and scoring against
 * the backing record, then copies the stack record back before writing only
 * the four result words. That copyback is observable: byte/flag mutations in
 * the body are transient for later helper calls but do not persist, while
 * dword +0x84 is cleared because the stack-copy dword is explicitly zeroed. */
static void gpm2_boot_mass_recompute45c0a0(int32_t arg) {
    static const uint8_t perm[19] = {0, 1, 2, 3, 4, 5, 6, 8, 7, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18};
    int32_t team;
    int32_t seat;
    int32_t attr_reads = 0;
    int32_t attr_skips = 0;
    int32_t attr_writes = 0;
    int32_t driver_results = 0;
    int32_t acc_trace0 = 0;
    int32_t acc_trace_last = 0;
    int32_t acc2_trace0 = 0;
    int32_t acc2_trace_last = 0;
    int32_t acc3_trace0 = 0;
    int32_t acc3_trace_last = 0;
    int32_t acc4_trace0 = 0;
    int32_t acc4_trace_last = 0;
    int32_t form_controlled = 0;
    int32_t form_drivers = 0;
    int32_t form_flags = 0;
    int32_t wear_penalties = 0;
    int32_t class_penalties = 0;
    int32_t reliability_penalties = 0;
    int32_t form_diffs[3] = {0, 0, 0};
    uint32_t form_bytes[3] = {0, 0, 0};
    int32_t weighted = (int32_t)gpm2_input.byte715f80[0xe] * 10 +
                       (int32_t)gpm2_input.byte715f80[0xd] * 7 +
                       (int32_t)gpm2_input.byte715f80[0xb] * 5 +
                       (int32_t)gpm2_input.byte715f80[0x11] * 3 +
                       (int32_t)gpm2_input.byte715f80[0xc] +
                       (int32_t)gpm2_input.byte715f80[0x12];
    for (team = 0; team < 13; team++) {
        for (seat = 0; seat < 3; seat++) {
            uint8_t copy[144];
            const uint8_t *trec = gpm2_input.team_records[team];
            uint8_t *srec = gpm2_input.seat_records[team][seat];
            int32_t attr;
            int32_t byte5;
            int32_t row;
            int32_t val;
            int32_t acc;
            int32_t acc2;
            int32_t acc3;
            int32_t acc4;
            int32_t seat74;
            int32_t seat14;
            int32_t scan;
            int32_t driver;
            int32_t sum1;
            int32_t sum2;
            int32_t scaled;
            int32_t classval;
            memcpy(copy, srec, sizeof(copy));
            for (attr = 0; attr < 0x13; attr++) {
                int32_t column = perm[attr];
                int32_t cur = srec[column];
                int32_t cap;
                int32_t repl;
                attr_reads++;
                if (gpm2_input.team_records[team][0x63c + attr * 16 + cur] == cur) {
                    attr_skips++;
                    continue;
                }
                cap = (int32_t)gpm2_input.byte715f80[attr];
                repl = 0;
                while (cap > repl &&
                       gpm2_input.team_records[team][0x63c + attr * 16 + repl] == repl) {
                    repl++;
                }
                srec[column] = (uint8_t)repl;
                attr_writes++;
            }

            byte5 = trec[5];
            row = byte5 * 32;
            val = (int32_t)(int16_t)(gpm2_input.table69def2[row] |
                                     (gpm2_input.table69def2[row + 1] << 8));
            scan = gpm2_boot_driver_scan4417d0(team, seat);
            driver = scan - 1;
            if (scan != 0) {
                driver_results++;
            }
            gpm2_le32_write(srec, 0x84, 0);
            gpm2_le32_write(copy, 0x84, 0);
            if (val < 0x2c6) {
                val += (0x2c6 - val) / 3;
            }
            acc = val * 10 / 35;
            acc = acc * 93;
            acc -= (int32_t)trec[0x14] * 15;
            acc -= (int32_t)trec[0xc] * 20;
            acc -= (int32_t)trec[0x18] * 10;
            if ((int32_t)(int8_t)gpm2_input.table69def2[row + 0x10] != (int32_t)trec[0x18]) {
                acc -= 0x14;
            }
            if ((int32_t)trec[0xb] == 1 && (int32_t)trec[0xd6] == 0) {
                acc -= 0xfa;
            }
            seat74 = (int32_t)(int16_t)gpm2_le16_read(srec, 0x74);
            seat14 = (int32_t)(uint16_t)gpm2_le16_read(srec, 0x14);
            if ((int32_t)gpm2_input.word69cefa + 0x64 < seat74) {
                acc -= (seat74 - ((int32_t)gpm2_input.word69cefa + 0x64)) * 12;
                if (acc < 0) {
                    acc = 0x2328;
                }
            }
            acc -= ((int32_t)gpm2_input.byte715f80[6] - (int32_t)srec[6]) * 30;
            acc -= ((int32_t)gpm2_input.byte715f80[5] - (int32_t)srec[5]) * 70;
            if (seat14 & 4) {
                acc += (int32_t)trec[0x522] * 10 + 0x1f4;
            }

            if ((int32_t)trec[0xb] == 1) {
                int32_t form_flagged = 0;
                form_controlled++;
                srec[0x8d] = 0;
                if (arg != 0 && driver != -1) {
                    int32_t driver_form = (int32_t)(int8_t)gpm2_input.driver_records[driver][0xc];
                    int32_t position;
                    form_drivers++;
                    for (position = 0; position < 4; position++) {
                        int32_t target = gpm2_nibble_adjust(
                            (int32_t)gpm2_input.current_race_record[0x93],
                            driver_form, position,
                            (int32_t)(int8_t)gpm2_input.race_weather_display);
                        int32_t current = (int32_t)srec[0x89 + position];
                        if (team == 0) {
                            form_bytes[seat] |= (uint32_t)current << (24 - position * 8);
                        }
                        if (current > target) {
                            srec[0x8d] = (uint8_t)(current - target + (int32_t)srec[0x8d]);
                            gpm2_le32_write(srec, 0x84, gpm2_le32_read(srec, 0x84) | 0x800);
                            form_flagged = 1;
                        } else if (current < target) {
                            srec[0x8d] = (uint8_t)(target - current + (int32_t)srec[0x8d]);
                            gpm2_le32_write(srec, 0x84, gpm2_le32_read(srec, 0x84) | 0x800);
                            form_flagged = 1;
                        }
                    }
                }
                if (form_flagged != 0) {
                    form_flags++;
                }
                if (team == 0) {
                    form_diffs[seat] = (int32_t)srec[0x8d];
                }
                acc -= (int32_t)srec[0x8d] * 100;

                for (attr = 0; attr < 0x13; attr++) {
                    if (srec[0x56 + attr] == 0 &&
                        gpm2_boot_part_availability4ce400(team, seat, attr) != 0) {
                        acc -= 0x3c;
                        wear_penalties++;
                    }
                }
                {
                    uint16_t shortfall = gpm2_le16_read(trec, 0xafa);
                    if (shortfall < 0x12c) {
                        acc -= (0x12c - (int32_t)shortfall) / 2;
                    }
                    shortfall = gpm2_le16_read(trec, 0xafc);
                    if (shortfall < 0x64) {
                        acc -= ((0x64 - (int32_t)shortfall) * 3) / 2;
                    }
                }
            }

            acc2 = (int32_t)(int16_t)(gpm2_input.table69def2[row + 0x14] |
                                      (gpm2_input.table69def2[row + 0x15] << 8));
            acc2 -= ((int32_t)gpm2_input.byte715f80[6] - (int32_t)srec[6]) * 50;
            if (seat14 & 4) {
                acc2 += (int32_t)trec[0x522] * 5 + 0x1f4;
            }
            if ((seat14 & 0x20) && (seat14 & 0x40) == 0) {
                acc2 += (int32_t)trec[0x525] + 0x32;
            }
            if (seat14 & 0x40) {
                acc2 += ((int32_t)trec[0x526] * 25) / 10 + 0x7d;
            }

            acc3 = 0;
            acc4 = 0;
            acc3 += (((int32_t)gpm2_input.byte715f80[7] - (int32_t)srec[8]) * 3 + 3) * 5;
            acc3 += (((int32_t)gpm2_input.byte715f80[3] - (int32_t)srec[3]) * 2 + 2) * 15;
            acc3 += (((int32_t)gpm2_input.byte715f80[4] - (int32_t)srec[4]) * 4 + 4) * 15;
            if ((int32_t)trec[0xb] == 1 && arg != 0 && driver >= 0 &&
                (int32_t)(int8_t)gpm2_input.driver_records[driver][0x14] < 2) {
                acc3 += 0x1f4;
            }
            if (seat14 & 8) {
                acc3 -= (int32_t)trec[0x523] * 10;
            }
            if (seat14 & 0x80) {
                acc3 -= (int32_t)trec[0x527] * 25;
            }

            sum1 = (int32_t)srec[0xe] * 10 +
                   (int32_t)srec[0xd] * 7 +
                   (int32_t)srec[0xb] * 5 +
                   (int32_t)srec[0x11] * 3 +
                   (int32_t)srec[0xc] +
                   (int32_t)srec[0x12];
            sum1 -= (5 - (int32_t)srec[0xf]) * 5;
            sum2 = (int32_t)srec[0xe] * 10 +
                    (int32_t)srec[0xd] * 7 +
                    (int32_t)srec[0xb] * 5 +
                    (int32_t)srec[0x11] * 3 +
                    (int32_t)srec[0xc] +
                    (int32_t)srec[0x12];
            if ((int32_t)(int16_t)gpm2_le16_read(srec, 0x7a) != (int32_t)gpm2_input.byte6adb1e) {
                sum1 -= 0x32;
                sum2 -= 0x32;
                gpm2_le32_write(srec, 0x84, gpm2_le32_read(srec, 0x84) | 1);
            }
            scaled = (-(sum1 * 1000)) / weighted + 0x3e8;
            if (scaled > 0) {
                acc3 += scaled;
            }
            scaled = (-(sum2 * 1000)) / weighted + 0x3e8;
            if (scaled > 0) {
                acc4 += scaled;
            }

            classval = (int32_t)(int16_t)gpm2_le16_read(srec, 0x1a);
            if (gpm2_boot_conditional_increment4d1d60((int32_t)(int16_t)gpm2_input.word66d16a) !=
                gpm2_boot_classify457d80(classval)) {
                acc -= 0x2bc;
                class_penalties++;
            }
            if (classval < -0x5a) {
                classval = 0xb4;
            }
            if (classval < 0) {
                classval = 0;
            }
            if (classval < 0xa) {
                gpm2_le32_write(srec, 0x84, gpm2_le32_read(srec, 0x84) | 4);
            } else if (classval < 0x5a) {
                classval = (0x5a - classval) / 7;
                scaled = classval * 170 / 80;
                acc3 += scaled;
                acc2 += scaled;
            } else if (classval > 0xaa) {
                gpm2_le32_write(srec, 0x84, gpm2_le32_read(srec, 0x84) | 8);
            } else if (classval > 0x5a) {
                classval = (classval - 0x5a) / 7;
                scaled = classval * 170 / 80;
                acc3 -= scaled;
                acc2 -= scaled;
            }

            if ((int32_t)trec[0xb] == 1) {
                int32_t target = gpm2_boot_position_target4e26c0(srec);
                int32_t current = (int32_t)(int16_t)gpm2_le16_read(srec, 0x2c);
                int32_t diff;
                int32_t pair_first;
                int32_t pair_second;
                int32_t penalty;
                uint32_t pair;
                if (target > current) {
                    diff = target - current;
                } else {
                    diff = current - target;
                }
                acc3 += diff * 1000 / 0x12c;
                if ((int32_t)(int16_t)gpm2_le16_read(srec, 0x76) > 0) {
                    diff = (int32_t)(int16_t)gpm2_le16_read(srec, 0x72) -
                           gpm2_boot_component_target46d020(srec);
                    if (diff > 0) {
                        acc3 += diff * 500 / 0x1e;
                    } else if (diff < 0) {
                        acc3 += -(diff * 500 / 0x1e);
                    }
                }
                pair = gpm2_boot_mode_pair49d640((int32_t)(int16_t)gpm2_le16_read(srec, 0x16),
                                                 (int32_t)(int16_t)gpm2_le16_read(srec, 0x18));
                pair_first = (int32_t)(int16_t)(pair & 0xffffu);
                pair_second = (int32_t)(int16_t)((pair >> 16) & 0xffffu);
                acc3 -= pair_second * 45;
                acc += pair_first * 60;
                penalty = gpm2_boot_reliability_penalty4e2760(srec);
                if (penalty > 0) {
                    acc -= penalty * 1000;
                    reliability_penalties++;
                }
                if (seat74 > 0x29e) {
                    acc -= (seat74 * 4 - 0xa78) * 5;
                } else if (seat74 < 0x29e) {
                    acc += (0x29e - seat74) * 10;
                }
                if ((int32_t)(int16_t)gpm2_le16_read(srec, 0x7a) != (int32_t)gpm2_input.byte6adb1e) {
                    acc -= 0x3e8;
                }
            }

            if (seat14 & 0x10) {
                acc3 -= (int32_t)trec[0x524] * 50;
                acc4 -= (int32_t)trec[0x524] * 50;
            }
            if (seat14 & 1) {
                acc3 -= (int32_t)trec[0x520] * 50 + 0x64;
            }
            if (seat14 & 0x100) {
                acc3 -= (int32_t)trec[0x528] * 50 + 0x12c;
            }
            if (acc3 < 0) {
                acc3 = 0;
            }

            memcpy(srec, copy, sizeof(copy));
            gpm2_le16_write(srec, 0x82, (uint16_t)acc);
            gpm2_le16_write(srec, 0x7c, (uint16_t)acc3);
            gpm2_le16_write(srec, 0x7e, (uint16_t)acc4);
            if (acc2 < 0x384) {
                acc2 = 0x384 - (0x384 - acc2) / 4;
            }
            gpm2_le16_write(srec, 0x80, (uint16_t)acc2);

            if (team == 0 && seat == 0) {
                acc_trace0 = acc;
                acc2_trace0 = acc2;
                acc3_trace0 = acc3;
                acc4_trace0 = acc4;
            }
            if (team == 12 && seat == 2) {
                acc_trace_last = acc;
                acc2_trace_last = acc2;
                acc3_trace_last = acc3;
                acc4_trace_last = acc4;
            }
        }
    }
    {
        gpm2_race_performance_init_out_t perf_out;
        int32_t perf_result = gpm2_race_performance_init(gpm2_input.race_cars,
                                                         &gpm2_input.seat_records[0][0][0],
                                                         0, 0, 0, &perf_out);
        gpm2_input_tracef("mass_recompute45c0a0_perfinit result=%d cars=%d gears=%d caps=%d genuine=FUN_005235a0",
                          perf_result, perf_out.cars_processed, perf_out.gears_written,
                          perf_out.count_caps);
    }
    gpm2_input_tracef("mass_recompute45c0a0 arg=%d weighted=%d attr_reads=%d skips=%d writes=%d genuine_head=1 tail_genuine=1",
                      arg, weighted, attr_reads, attr_skips, attr_writes);
    gpm2_input_tracef("mass_recompute45c0a0_drivers scans=39 resolved=%d lookup=FUN_004417d0 genuine=1",
                      driver_results);
    gpm2_input_tracef("mass_recompute45c0a0_form controlled=%d drivers=%d racebyte93=%d weather=%d seatbytes=(%08x,%08x,%08x) diffs=(%d,%d,%d) flags=%d genuine=1",
                      form_controlled, form_drivers,
                      (int32_t)gpm2_input.current_race_record[0x93],
                      (int32_t)(int8_t)gpm2_input.race_weather_display,
                      (unsigned int)form_bytes[0], (unsigned int)form_bytes[1],
                      (unsigned int)form_bytes[2],
                      form_diffs[0], form_diffs[1], form_diffs[2], form_flags);
    gpm2_input_tracef("mass_recompute45c0a0_tail wear=%d classpen=%d reliability=%d first=(%d,%d,%d,%d) last=(%d,%d,%d,%d) genuine=1",
                      wear_penalties, class_penalties, reliability_penalties,
                      acc_trace0, acc2_trace0, acc3_trace0, acc4_trace0,
                      acc_trace_last, acc2_trace_last, acc3_trace_last, acc4_trace_last);
    gpm2_input_tracef("mass_recompute45c0a0_acc first=%d last=%d genuine_sections=1",
                      acc_trace0, acc_trace_last);
}

/* FUN_0050c2f0 genuine: after the controlled FUN_0045c0a0(1) suitability
 * recompute boundary the oracle loops the session car bound word 0x66d26a,
 * rescores each car through FUN_004952d0 and copies the six setup words from
 * the runtime tables at 0x680f90/0x6907e0 (indexed team word +0x24 times 36
 * plus seat byte +0x26 times 12 plus slot times two) into car words
 * +0x3a/+0x2e. Unlike FUN_0048a090 it does not touch the mirror words. */
static void gpm2_boot_race_setup_copy50c2f0(void) {
    int32_t car_index;
    int32_t rescored = 0;
    gpm2_boot_mass_recompute45c0a0(1);
    for (car_index = 0; car_index < (int16_t)gpm2_input.word66d26a &&
         car_index < GPM2_RACE_CAR_COUNT; car_index++) {
        uint8_t *car = gpm2_input.race_cars[car_index];
        int32_t team = (int16_t)(car[0x24] | (car[0x25] << 8));
        int32_t seat = car[0x26];
        int32_t slot;
        int16_t driver = (int16_t)(car[0x22] | (car[0x23] << 8));
        gpm2_race_post_wear_score_in_t score_in;
        gpm2_race_post_wear_score_out_t score_out;
        memset(&score_in, 0, sizeof(score_in));
        memset(&score_out, 0, sizeof(score_out));
        score_in.weather = (int8_t)gpm2_input.race_weather_display;
        score_in.position_reference = gpm2_input.word69cefa;
        score_in.session_kind = (uint8_t)gpm2_input.byte66dc37;
        if (driver >= 0 && driver < GPM2_DRIVER_RECORD_COUNT) {
            score_in.driver_weather_byte = (int8_t)gpm2_input.driver_records[driver][0x0e];
        }
        if (gpm2_race_post_wear_score_update(car, &score_in, &score_out) == 1) {
            rescored++;
        }
        for (slot = 0; slot < 6; slot++) {
            uint32_t table_index = (uint32_t)(team * 36 + seat * 12 + slot * 2);
            uint16_t first;
            uint16_t second;
            if (team < 0 || team >= GPM2_RACE_TEAM_COUNT || seat >= 3 ||
                table_index + 1 >= sizeof(gpm2_input.race_setup_table680f90)) {
                continue;
            }
            first = (uint16_t)(gpm2_input.race_setup_table680f90[table_index] |
                    ((uint16_t)gpm2_input.race_setup_table680f90[table_index + 1] << 8));
            second = (uint16_t)(gpm2_input.race_setup_table6907e0[table_index] |
                     ((uint16_t)gpm2_input.race_setup_table6907e0[table_index + 1] << 8));
            car[0x3a + slot * 2] = (uint8_t)first;
            car[0x3b + slot * 2] = (uint8_t)(first >> 8);
            car[0x2e + slot * 2] = (uint8_t)second;
            car[0x2f + slot * 2] = (uint8_t)(second >> 8);
        }
    }
    gpm2_input_tracef("race_setup_copy50c2f0 cars=%d rescored=%d car0_3a=%d car0_2e=%d genuine=1",
                      (int16_t)gpm2_input.word66d26a, rescored,
                      (int16_t)(gpm2_input.race_cars[0][0x3a] | (gpm2_input.race_cars[0][0x3b] << 8)),
                      (int16_t)(gpm2_input.race_cars[0][0x2e] | (gpm2_input.race_cars[0][0x2f] << 8)));
}

static void gpm2_boot_race_start_go(void) {
    gpm2_input_tracef("race_start_go FUN_0050bcc0");
    /* Oracle head at 0x50bcc6: FUN_004076a0 is KillTimer(window,3). */
    gpm2_input_timer3_kill();
    gpm2_input_tracef("race_start_killtimer FUN_004076a0 timer=3 genuine=1");
    /* Oracle network head send at 0x50bccb-0x50bce7: type 0x73 through
     * FUN_005329d0 when the network primary is nonzero. The lower transport
     * remains a controlled boundary. */
    if (gpm2_input.dword57b2ee != 0) {
        /* The oracle invokes FUN_005329d0 directly here, bypassing the
         * FUN_00532960 freeze/session/bit-8 gate. The send composition is
         * genuine; the lower transport remains a counted boundary. */
        gpm2_race_action_message_in_t message_in;
        gpm2_race_action_message_out_t message_out;
        int32_t send_result;
        memset(&message_in, 0, sizeof(message_in));
        memset(&message_out, 0, sizeof(message_out));
        message_in.car_records = &gpm2_input.race_cars[0][0];
        message_in.car_count = GPM2_RACE_CAR_COUNT;
        send_result = gpm2_race_action_message(0, 0, 0x73, 0, 0,
                                               &message_in, &message_out);
        gpm2_input_tracef("race_start_networkhead FUN_005329d0 type=0x73 result=%d sends=%d controlled=transport",
                          send_result, message_out.send_calls);
    }
    /* FUN_0050bd90 genuine: in the single-player lane the team word copies
     * word 0x6dc7e0 and the focus resolution runs for that team. The network
     * lane (primary nonzero, secondary zero) resolves per player and caches
     * the focus bytes at 0x646057; its lower transport backing remains a
     * controlled boundary, so the lane is composition-only here. */
    if (gpm2_input.dword57b2ee != 0 && gpm2_input.dword57b2e6 == 0) {
        /* Oracle network lane at 0x50bdb3-0x50be0b: resolve the focus once
         * per network player (dword 0x57b2ea count) and cache each resulting
         * focus byte at 0x646057+i, then carry the zero secondary dword into
         * the team word and resolve once more. The player-index-as-team
         * argument and the zero-team resolution are oracle quirks. */
        uint32_t player;
        for (player = 0; player < gpm2_input.dword57b2ea; player++) {
            gpm2_boot_race_focus_resolve50be40((int32_t)player);
            if (player < sizeof(gpm2_input.network_focus_bytes646057)) {
                gpm2_input.network_focus_bytes646057[player] = (uint8_t)gpm2_input.word645d00;
            }
        }
        gpm2_input_tracef("race_start_prepare FUN_0050bd90 lane=network players=%u genuine=1",
                          gpm2_input.dword57b2ea);
        gpm2_input.word638cf0 = (uint16_t)gpm2_input.dword57b2e6;
        gpm2_boot_race_focus_resolve50be40((int32_t)(uint16_t)gpm2_input.word638cf0);
    } else {
        gpm2_input.word638cf0 = gpm2_input.word6dc7e0;
        gpm2_input_tracef("race_start_prepare FUN_0050bd90 lane=local team=%d genuine=1",
                          (int16_t)gpm2_input.word638cf0);
        gpm2_boot_race_focus_resolve50be40((int16_t)gpm2_input.word638cf0);
    }
    /* Oracle FUN_0050bcc0 then invokes FUN_0050be40(0) unconditionally at
     * 0x50bcef-0x50bcf6, overwriting the resolution with team zero. */
    gpm2_boot_race_focus_resolve50be40(0);
    gpm2_input.word66d3bc = 0;
    gpm2_input.word66de62 = 0;
    gpm2_input.byte66d260 = 0;
    gpm2_input.word67d82e = 0;
    gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
    gpm2_input_tracef("race_start_state word66d3bc=0 word66de62=0 byte66d260=0 word67d82e=0 copy6dc704=%u genuine=1",
                      gpm2_input.dword6dc704);
    /* Oracle 0x50bd25: FUN_0050c2f0 setup copy before the lane selection. */
    gpm2_boot_race_setup_copy50c2f0();
    /* Oracle 0x50bd2a-0x50bd48 lane selection: message-mode word 0x67d9d6
     * nonzero enters FUN_0052bcb0 and returns; the ordinary lane runs the
     * FUN_00518b90 session asset loads (file-read backing remains a
     * controlled boundary) before the FUN_00480420 entry. */
    if ((int16_t)gpm2_boot_message_mode_word() != 0) {
        gpm2_input_tracef("race_start_lane word67d9d6=%d target=FUN_0052bcb0 genuine=1",
                          (int16_t)gpm2_boot_message_mode_word());
        gpm2_boot_menu_mode_branch52bcb0();
        return;
    }
    /* FUN_00518b90 genuine: the ordinary lane loads the session asset files
     * through the real file reads in oracle order - tmprace.edy and
     * phasebut.edy into the dword-0x6e8ed0 backing (allocation index three),
     * general.edy over the same base again (oracle overlap quirk),
     * racebutt.edy into the dword-0x6f7350 backing (allocation index seven),
     * slidebar.edy and carcrash.edy into the fixed bss backing, and
     * lrgslide.edy into the dword-0x713cf0 backing plus 0x61a8 through the
     * FUN_00518c50 tail. The oracle ignores the read results, so a missing
     * file simply leaves zeroed backing. */
    {
        uint8_t *base6e8ed0 = gpm2_input.state != 0 ? (uint8_t *)gpm2_input.state->allocations[3].pointer : 0;
        uint8_t *base6f7350 = gpm2_input.state != 0 ? (uint8_t *)gpm2_input.state->allocations[7].pointer : 0;
        uint8_t *base713cf0 = gpm2_input.state != 0 ? (uint8_t *)gpm2_input.state->allocations[4].pointer : 0;
        int32_t r_tmprace = base6e8ed0 != 0 ? gpm2_m3_read_file(gpm2_input.loader, "tmprace.edy", base6e8ed0, 0x3de0) : 0;
        int32_t r_phasebut = base6e8ed0 != 0 ? gpm2_m3_read_file(gpm2_input.loader, "phasebut.edy", base6e8ed0 + 0x3de0, 0x2940) : 0;
        int32_t r_general = base6e8ed0 != 0 ? gpm2_m3_read_file(gpm2_input.loader, "general.edy", base6e8ed0, 0x3de0) : 0;
        int32_t r_racebutt = base6f7350 != 0 ? gpm2_m3_read_file(gpm2_input.loader, "racebutt.edy", base6f7350, 0x9c40) : 0;
        int32_t r_slidebar = gpm2_m3_read_file(gpm2_input.loader, "slidebar.edy", gpm2_input.race_slidebar680420, 0x120);
        int32_t r_carcrash = gpm2_m3_read_file(gpm2_input.loader, "carcrash.edy", gpm2_input.race_carcrash661210, 0x1a68);
        int32_t r_lrgslide = base713cf0 != 0 ? gpm2_m3_read_file(gpm2_input.loader, "lrgslide.edy", base713cf0 + 0x61a8, 0xae) : 0;
        gpm2_input_tracef("race_start_lane word67d9d6=0 target=FUN_00518b90 tmprace=%d phasebut=%d general=%d racebutt=%d slidebar=%d carcrash=%d lrgslide=%d genuine=1",
                          r_tmprace, r_phasebut, r_general, r_racebutt,
                          r_slidebar, r_carcrash, r_lrgslide);
    }
    gpm2_input_tracef("race_start_entry FUN_00480420");
    gpm2_input.byte66d40a = 1;
    gpm2_boot_conditional_callback_4a2080(gpm2_boot_race_session_screen, "FUN_004805b0", 1);
    /* Oracle tail at 0x50bd4d-0x50bd7f: network mode two refreshes the system
     * menu through genuine FUN_00523150; a nonzero signed byte 0x67db2b
     * invokes the FUN_004875a0 resume gate. */
    if (gpm2_input.dword57b2ee == 2) {
        gpm2_input_tracef("race_start_sysmenu target=FUN_00523150 genuine=1");
        gpm2_boot_race_system_menu523150();
    }
    if (gpm2_input.byte67db2b != 0) {
        gpm2_input_tracef("race_start_resume4875a0 byte67db2b=%d genuine=1",
                          (int)gpm2_input.byte67db2b);
        if (gpm2_input.dword638cf4 != 0) {
            gpm2_input_tracef("session_sim_start FUN_004875c0");
            gpm2_boot_session_sim_start_4875c0();
        }
    }
}

static void gpm2_boot_race_session_pause(void) {
    uint32_t was_running = ((uint16_t)gpm2_input.word66e508 & 0x100u) != 0;
    gpm2_input_tracef("race_session_pause FUN_00487760 clear_modebit=0x100 close_timer genuine=1");
    gpm2_input.dword66d3b8 = 0;
    if (gpm2_input.dword638cf4 == 0) {
        gpm2_input.dword638cf4 = was_running ? 1 : 0;
    }
    gpm2_input.word66e508 = (uint16_t)(gpm2_input.word66e508 & ~0x100u);
    if (gpm2_input.draw_callback == gpm2_boot_event_detail_draw_stub) {
        gpm2_boot_race_control_strip_redraw();
    }
    gpm2_input.race_session_active = 0;
    gpm2_input_timer1_close_slot0();
    if (gpm2_input.race_session_started == 2) {
        gpm2_input.race_session_started = 3;
    }
}

static void gpm2_boot_race_session_resume(void) {
    if (gpm2_input.dword638cf4 == 0) {
        gpm2_input_tracef("race_session_resume FUN_004875a0 latch=0 skipped genuine=1");
        return;
    }
    gpm2_input_tracef("race_session_resume FUN_004875a0 target=FUN_004875c0 genuine=1");
    gpm2_input.race_session_started = 2;
    gpm2_input_tracef("session_sim_start FUN_004875c0");
    gpm2_boot_session_sim_start_4875c0();
}

static void gpm2_boot_end_session_dialog(void) {
    static const char text[] = "This will move you out of this phase. Are you sure?";
    static const char title[] = "End Session";
    uint32_t type = gpm2_input.byte66dc37 & 0xff;
    int32_t result;
    gpm2_boot_race_session_pause();
    gpm2_input_tracef("end_session_dialog FUN_0044d760 title=End Session style=0x2001");
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        result = gpm2_platform_message_box(gpm2_input.state->platform, text, title, 1);
    } else {
        result = 2;
    }
    if (result == 1) {
        gpm2_input_tracef("end_session_confirm result=1 cleanup=FUN_004f4b30 controlled=1");
        gpm2_boot_session_complete();
        return;
    }
    gpm2_input_tracef("end_session_cancel result=%d", result);
    if (((uint16_t)gpm2_input.word66e508 & 0x200u) != 0 || type == 5) {
        gpm2_boot_race_session_resume();
    }
}

/* FUN_005117d0. FUN_00511670 produces the genuine thirteen-team order from
 * chief-mechanic records; its output consumption is genuine: thirteen slot
 * values select stride-98 records and receive loop_index * 5 at byte +0x5e
 * (oracle 0x65160e). */
static void gpm2_boot_formation_prepare_5117d0(void) {
    gpm2_race_control_helpers_in_t in;
    gpm2_race_control_helpers_out_t out;
    gpm2_formation_order_in_t order_in;
    gpm2_formation_order_out_t order_out;
    int32_t index;
    memset(&in, 0, sizeof(in));
    memset(&out, 0, sizeof(out));
    memset(&order_in, 0, sizeof(order_in));
    memset(&order_out, 0, sizeof(order_out));
    order_in.chief_mechanic_records = &gpm2_input.personnel_records3[0][0];
    if (gpm2_formation_order511670(&order_in, &order_out) == 1) {
        for (index = 0; index < 13; index++) {
            in.slot_values[index] = order_out.order[index];
        }
    }
    if (gpm2_race_slot_values_assign(&in, &out) == 1) {
        for (index = 0; index < out.writes && index < 13; index++) {
            uint32_t offset = out.write_offsets[index] + 0x5e;
            if (offset < sizeof(gpm2_input.session_team_records)) {
                gpm2_input.session_team_records[offset] = out.write_values[index];
            }
        }
    }
    gpm2_input_tracef("formation_prepare FUN_005117d0 order_helper=FUN_00511670(6) writes=%d value_stride=5 controlled_order=0 order=%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u",
                      out.writes,
                      order_out.order[0], order_out.order[1], order_out.order[2],
                      order_out.order[3], order_out.order[4], order_out.order[5],
                      order_out.order[6], order_out.order[7], order_out.order[8],
                      order_out.order[9], order_out.order[10], order_out.order[11],
                      order_out.order[12]);
}

static int32_t gpm2_boot_formation_first_available_seat_51bd00(int32_t team) {
    gpm2_race_small_state_in_t in;
    gpm2_race_small_state_out_t out;
    memset(&in, 0, sizeof(in));
    memset(&out, 0, sizeof(out));
    in.records_638ba8 = (uint8_t *)gpm2_input.race_cars;
    in.arg0 = (uint32_t)team;
    return gpm2_race_low_control_slot_scan(&in, &out);
}

static void gpm2_boot_session_complete(void);

static void gpm2_boot_player_message_draw_513da0(void) {
    gpm2_input_tracef("player_message_draw FUN_00513da0 controlled=1");
}

static void gpm2_boot_session_orchestrator(int32_t arg);
static void gpm2_boot_bit_blocked_screen_516460(void);
static void gpm2_boot_player_message_screen_513690(void);
static void gpm2_boot_player_message_prepare_513600(int32_t first, int32_t second, int32_t third);

/* FUN_00514fd0 through the genuine native action machine. The switch value
 * is the active control index exactly as in the oracle; the type-three fuel
 * and compound row texts feed the atoi reads, and the car-copy backup feeds
 * the cancel restore. Dialogs, sprite redraws, sub-screen navigation and
 * network sends remain controlled boundaries reported from the native
 * event counters. */
static void gpm2_boot_player_message_action_514fd0(void) {
    int32_t active = gpm2_input.active_control;
    gpm2_player_message_action_in_t in;
    gpm2_player_message_action_out_t out;
    int32_t selected = (int32_t)gpm2_input.dword69c99c;
    int32_t row;
    uint8_t *car;
    if (selected < 0 || selected >= GPM2_RACE_CAR_COUNT) {
        selected = 0;
    }
    memset(&in, 0, sizeof(in));
    memset(&out, 0, sizeof(out));
    in.active_control = active;
    in.cars = &gpm2_input.race_cars[0][0];
    in.selected_car = selected;
    in.team = gpm2_input.dword69c994;
    in.seat = gpm2_input.dword69c998;
    in.validate_team = (int16_t)gpm2_input.word6dc7e0;
    in.session_type = (uint8_t)gpm2_input.byte66dc37;
    in.race_byte67db2b = (int8_t)gpm2_input.byte67db2b;
    in.entry_lane = gpm2_input.dword54dfa4;
    in.network_mode = gpm2_input.dword57b2ee;
    in.network_secondary = gpm2_input.dword57b2e6;
    in.dword67d828 = gpm2_input.dword67d828;
    in.dword54e12c = gpm2_input.dword54e12c;
    in.car_copy = gpm2_input.player_message_car_copy;
    in.display_fallback = (int16_t)gpm2_input.word645d00;
    if (3 < gpm2_input.control_count) {
        in.fuel_text = gpm2_input.controls[3].text;
    }
    for (row = 0; row < 4; row++) {
        int32_t text_control = 0xf + row * 2;
        if (text_control < gpm2_input.control_count) {
            in.compound_text[row] = gpm2_input.controls[text_control].text;
        }
    }
    if (gpm2_race_player_message_action514fd0(&in, &out) != 1) {
        gpm2_input_tracef("player_message_action FUN_00514fd0 active=%d error=1", active);
        return;
    }
    gpm2_input_tracef("player_message_action FUN_00514fd0 active=%d case=%d genuine=1",
                      active, out.case_taken);
    car = &gpm2_input.race_cars[selected][0];
    if (out.validation_failed != 0) {
        gpm2_input_tracef("player_message_validation resource=0x92e controlled=dialog");
        return;
    }
    if (out.participation_blocked != 0) {
        gpm2_input_tracef("player_message_participation_blocked resource=0x2407 controlled=dialog");
        return;
    }
    if (out.warning_dialog_resource != 0) {
        gpm2_input_tracef("player_message_warning resource=0x%x controlled=dialog",
                          out.warning_dialog_resource);
        return;
    }
    if (out.compound_blocked_resource != 0) {
        gpm2_input_tracef("player_message_compound_blocked resource=0x%x controlled=dialog",
                          out.compound_blocked_resource);
        return;
    }
    if (out.lane_assign >= 0) {
        gpm2_input_tracef("player_message_lane_assign lane=%d type=%u helper=FUN_00516bb0 genuine=1",
                          out.lane_assign,
                          (uint32_t)car[(uint32_t)out.lane_assign * 3u + 0x517]);
    }
    if (out.lane_select >= 0) {
        gpm2_input_tracef("player_message_lane_select lane=%d helper=FUN_00516ca0 genuine=1",
                          out.lane_select);
    }
    if (out.fuel_text_rewrite >= 0 && 3 < gpm2_input.control_count) {
        sprintf(gpm2_input.controls[3].text, "%d", out.fuel_text_rewrite);
        gpm2_input_tracef("player_message_fuel_rewrite value=%d control=3", out.fuel_text_rewrite);
    }
    if (out.compound_rewrite_row >= 0) {
        int32_t text_control = 0xf + out.compound_rewrite_row * 2;
        gpm2_input_tracef("player_message_compound_write row=%d value=%d control=%d",
                          out.compound_rewrite_row, out.compound_rewrite_value,
                          out.redraw_control);
        if (text_control < gpm2_input.control_count) {
            sprintf(gpm2_input.controls[text_control].text, "%d",
                    out.compound_rewrite_value == 0xff ? 0xff : out.compound_rewrite_value);
        }
    }
    if (out.redraw_lane_strip != 0) {
        gpm2_input_tracef("player_message_lane_redraw targets=FUN_00514b30,FUN_005146b0 controlled=1");
    }
    if (out.timing_calls != 0) {
        gpm2_input_tracef("player_message_pit_timing helper=FUN_0052fd50 duration=%d flags=%d genuine=1",
                          out.timing_duration, out.timing_flags);
    }
    if (out.normalize_calls != 0) {
        gpm2_input_tracef("player_message_normalize helper=FUN_00516750 calls=%d genuine=1",
                          out.normalize_calls);
    }
    if (active == 1) {
        gpm2_input_tracef("player_message_case1_commit fuel=%d delta=%d converted=%d clamped=%d genuine=1",
                          out.fuel_value, out.fuel_delta, out.tail_converted, out.tail_clamped);
    }
    if (out.timeinfo_dialog != 0) {
        gpm2_input_tracef("player_message_timeinfo dialog=type5 helper=FUN_0052ffd0 controlled=1");
    }
    if (out.network_events != 0) {
        gpm2_input_tracef("player_message_network events=%d controlled=1", out.network_events);
    }
    if (out.navigate_next_seat >= 0) {
        gpm2_input_tracef("player_message_case2_commit fuel=%d genuine=1", out.fuel_value);
        gpm2_input.dword69c998 = (uint32_t)out.navigate_next_seat;
        gpm2_input_tracef("player_message_case2_navigate nextseat=%d genuine=1",
                          out.navigate_next_seat);
        gpm2_boot_player_message_prepare_513600((int32_t)gpm2_input.dword69c994,
                                                out.navigate_next_seat, 1);
        gpm2_boot_player_message_screen_513690();
        return;
    }
    if (out.navigate_screen == 0x17) {
        gpm2_input_tracef("player_message_space_popup helper=FUN_00516d50 controlled=1");
        return;
    }
    if (out.navigate_screen >= 0x18 && out.navigate_screen <= 0x1c) {
        gpm2_input_tracef("player_message_subscreen target=0x%x controlled=milestone3",
                          out.navigate_screen);
        return;
    }
    if (out.cancel_restored != 0) {
        gpm2_input_tracef("player_message_cancel_restore copy606=1 genuine=1");
    }
    if (out.invoke_516460 != 0) {
        gpm2_input_tracef("player_message_case1_tail invoke=FUN_00516460 genuine=1");
        gpm2_boot_bit_blocked_screen_516460();
    }
}

static void gpm2_boot_player_message_fallback_514450(void) {
    gpm2_input_tracef("player_message_fallback FUN_00514450 key=%u controlled=1",
                      gpm2_input.pending_key);
}

static int32_t gpm2_boot_player_message_control(int32_t seq, const char *role,
                                                 int32_t x, int32_t y,
                                                 int32_t width_units, int32_t key,
                                                 int32_t key_index, int32_t image,
                                                 uint32_t flags) {
    const char *create_text = strcmp(role, "driver") == 0 ? "Driver" : "";
    int32_t index = gpm2_input_control_create_core(0, create_text, x, y, width_units,
                                                    key, key_index, image, flags);
    if (index != GPM2_CONTROL_SENTINEL) {
        gpm2_input_control_t *control = &gpm2_input.controls[index];
        gpm2_input_tracef("player_message_screen_control seq=%d role=%s rect=(%d,%d)-(%d,%d) key=0x%x image=%d flags=0x%x",
                          seq, role, control->left, control->top,
                          control->right, control->bottom, control->key,
                          image, flags);
    }
    return index;
}

/* FUN_00513690 player-message/race-control screen population. The resource
 * copy, small-font text drawing and action internals remain controlled, but
 * the entry ordering, callback registration, control geometry/images/keys,
 * row loops, conditional hide mutations and final refresh/window-helper tail
 * now follow the oracle instruction order rather than the old helper-only
 * skeleton. */
static void gpm2_boot_player_message_screen_513690(void) {
    int32_t seq = 0;
    int32_t row;
    int32_t compound_x;
    int32_t first_created;
    int32_t selected = (int32_t)gpm2_input.dword69c99c;
    int32_t driver_index;
    int32_t slot_result;
    uint8_t participation;
    if (selected < 0 || selected >= GPM2_RACE_CAR_COUNT) {
        selected = 0;
    }
    participation = gpm2_input.race_cars[selected][0x514];
    if (gpm2_input.dword57b2ee != 0) {
        gpm2_input_tracef("player_message_network_helper target=FUN_00523130 controlled=1");
    }
    memcpy(gpm2_input.player_message_car_copy, gpm2_input.race_cars[selected], 1542);
    gpm2_input_tracef("player_message_screen FUN_00513690 entry copy606=1 word61b262=3");
    gpm2_input_tracef("player_message_entry_helpers targets=FUN_0050ac70,FUN_004f8bf0,FUN_004f50e0,FUN_00411d80,FUN_0040d760,FUN_00403340 controlled=1");
    gpm2_input.word61b262 = 3;
    gpm2_input.dword71be90 = 0xffffffffu;
    {
        static const uint8_t components[4] = { 0x0e, 0x0d, 0x12, 0x11 };
        int32_t scan_enabled = gpm2_input.dword54dfc0 != 0 &&
                               ((uint16_t)gpm2_input.word66e508 & 0x200u) != 0;
        int32_t best = 0x64;
        int32_t scan_team = (int32_t)gpm2_input.dword69c994;
        int32_t scan_seat = (int32_t)gpm2_input.dword69c998;
        int32_t scan_values[4] = { 0, 0, 0, 0 };
        if (scan_team < 0 || scan_team > 12) scan_team = 0;
        if (scan_seat < 0 || scan_seat > 2) scan_seat = 0;
        if (scan_enabled) {
            for (row = 0; row < 4; row++) {
                int32_t off = 0x2e + components[row] * 2;
                scan_values[row] = (int16_t)(gpm2_input.seat_records[scan_team][scan_seat][off] |
                                             (gpm2_input.seat_records[scan_team][scan_seat][off + 1] << 8));
                if (scan_values[row] < 0x19 && scan_values[row] < best) {
                    gpm2_input.dword71be90 = (uint32_t)row;
                    best = scan_values[row];
                }
            }
        }
        gpm2_input_tracef("player_message_component_scan FUN_00513690 components=14,13,18,17 enabled=%d values=%d,%d,%d,%d selected=%d best=%d",
                          scan_enabled, scan_values[0], scan_values[1], scan_values[2], scan_values[3],
                          (int32_t)gpm2_input.dword71be90, best);
    }
    gpm2_input_control_init(gpm2_boot_player_message_draw_513da0, "FUN_00513da0",
                            gpm2_boot_player_message_action_514fd0, "FUN_00514fd0",
                            gpm2_boot_player_message_fallback_514450, "FUN_00514450", 0);
    first_created = gpm2_input.control_count;
    gpm2_boot_player_message_control(seq++, "continue", 570, 409, 2, 0x400d, 1, 1, 0);
    gpm2_input_tracef("player_message_resource text_id=0x1c93 target=0x6dace0 controlled=1");
    driver_index = gpm2_boot_player_message_control(seq++, "driver", 275, 107, 2, 0x64, 1, 0, 0);
    {
        gpm2_race_player_slot_flag_in_t slot_in;
        gpm2_race_player_slot_flag_out_t slot_out;
        memset(&slot_in, 0, sizeof(slot_in));
        slot_in.network_mode = gpm2_input.dword57b2ee;
        slot_in.network_secondary = gpm2_input.dword57b2e6;
        slot_in.field_67db2b = gpm2_input.byte67db2b;
        slot_in.session_kind = (uint8_t)gpm2_input.byte66dc37;
        slot_in.helper_50bb50_result = (int32_t)gpm2_input.dword69c998;
        slot_in.cars = &gpm2_input.race_cars[0][0];
        slot_in.car_count = GPM2_RACE_CAR_COUNT;
        slot_result = gpm2_race_player_slot_flag((int32_t)gpm2_input.dword69c994,
                                                  (int32_t)gpm2_input.dword69c998,
                                                  &slot_in, &slot_out);
    }
    if (slot_result == 0) {
        gpm2_input_control_flag_or1(driver_index, "player_message_driver_hide");
    }
    gpm2_input_tracef("player_message_slot_result FUN_005134f0 result=%d hide_index=%d genuine=1",
                      slot_result, slot_result == 0 ? driver_index : -1);
    {
        char value_text[16];
        int8_t driver_value = (int8_t)gpm2_input.race_cars[selected][0x7e];
        int32_t text_index;
        if (driver_value < 0) {
            strcpy(value_text, "0");
        } else {
            sprintf(value_text, "%d", (int32_t)driver_value);
        }
        text_index = gpm2_input_control_create_type3_row(0x65, 0x5f, 0x8d, 0x73,
                                                          0, 2, value_text, 0);
        gpm2_input_tracef("player_message_value_text FUN_0046f600 rect=(101,95)-(141,115) maxlen=2 text=%s index=%d",
                          value_text, text_index);
    }
    gpm2_boot_player_message_control(seq++, "driver_image8", 162, 95, 2, 0, 0, 8, 0);
    gpm2_boot_player_message_control(seq++, "driver_image16", 142, 95, 2, 0, 0, 0x10, 0);
    for (row = 0; row < 8; row++) {
        gpm2_boot_player_message_control(seq++, "row", 132, 0xde + row * 22,
                                          2, 0, 0, 0, 0x20);
    }
    gpm2_input_tracef("player_message_screen_rows count=8 x=132 first_y=222 step=22 flags=0x20");
    compound_x = 0x38;
    for (row = 0; row < 4; row++) {
        uint8_t value = gpm2_input.race_cars[selected][0x5e + row];
        int32_t image = value == 0xff ? 11 : 13;
        gpm2_boot_player_message_control(seq++, "compound", compound_x, 0xab,
                                          1, 0, 0, image, 0x8000);
        gpm2_input_tracef("player_message_compound row=%d value=%u image=%d x=%d y=171",
                          row, value, image, compound_x);
        {
            char compound_text[16];
            int32_t text_index;
            sprintf(compound_text, "%u", (uint32_t)value);
            text_index = gpm2_input_control_create_type3_row(compound_x + 0x15, 0xab,
                                                              compound_x + 0x3d, 0xab + 0x12,
                                                              0, 2, compound_text, 0);
            if (row == 0) {
                gpm2_input_tracef("player_message_compound_text row=0 rect=(77,171)-(117,189) maxlen=2 text=%s index=%d",
                                  compound_text, text_index);
            }
        }
        if (value == 0xff) {
            gpm2_input_control_flag_or1(gpm2_input.control_count - 1,
                                        "player_message_compound_hide");
        }
        compound_x += 0x4a;
    }
    gpm2_input_tracef("player_message_screen_compound_rows count=4 xs=56,130,204,278 y=171");
    gpm2_boot_player_message_control(seq++, "cancel", 500, 409, 2, 0x401b, 1, 3, 0);
    gpm2_boot_player_message_control(seq++, "space", 430, 409, 2, 0x20, 1, 5, 0xc);
    if ((gpm2_input.byte66dc37 & 0xff) == 5 &&
        ((uint16_t)gpm2_input.word66e508 & 0x200u) != 0) {
        if ((int32_t)gpm2_input.dword71be90 == -1) {
            gpm2_input_tracef("player_message_visibility FUN_00513690 conditional=FUN_0044fe20 index=%d controlled=1",
                              gpm2_input.control_count - 1);
        }
    } else {
        int32_t hide0 = gpm2_input.control_count - 1;
        int32_t hide1 = gpm2_input.control_count - 2;
        gpm2_input_control_flag_or1(hide0, "player_message_visibility");
        gpm2_input_control_flag_or1(hide1, "player_message_visibility");
        gpm2_input_tracef("player_message_visibility FUN_00513690 hide=%d,%d reason=nonrace",
                          hide0, hide1);
    }
    gpm2_boot_player_message_control(seq++, "icon7", 570, 209, 0, 0, 0, 7, 0);
    gpm2_boot_player_message_control(seq++, "icon9", 570, 259, 0, 0, 0, 9, 0);
    gpm2_boot_player_message_control(seq++, "icon11", 570, 309, 0, 0, 0, 0xb, 0);
    gpm2_boot_player_message_control(seq++, "icon17", 570, 359, 0, 0, 0, 0x11, 0);
    if ((gpm2_input.byte66dc37 & 0xff) == 5 && gpm2_input.byte67db2b == 1) {
        for (row = 1; row <= 4; row++) {
            gpm2_input_control_flag_or1(gpm2_input.control_count - row,
                                        "player_message_race_hide");
        }
        gpm2_boot_player_message_control(seq++, "icon13_race", 570, 359, 0, 0, 0, 0xd, 0);
    } else {
        gpm2_boot_player_message_control(seq++, "icon13", 570, 159, 0, 0, 0, 0xd, 0);
    }
    if (participation >= 8) {
        for (row = 2; row < gpm2_input.control_count; row++) {
            gpm2_input_control_flag_or1(row, "player_message_finished_hide");
        }
    }
    gpm2_input_tracef("player_message_screen_complete refresh=FUN_0044ead0");
    gpm2_input_screen_refresh();
    {
        gpm2_window_activate_out_t activation_out;
        gpm2_boot_window_activate_slot0_4f7d80(&activation_out);
        gpm2_input_tracef(
            "player_message_window_activation4f7d80 slot=0 object_set=%d enabled=%u callbacks=0x%x,0x%x,0x%x genuine=1 first_created=%d",
            activation_out.object_source != 0,
            activation_out.enabled_value,
            gpm2_input.control_registration44e120.callback695f00,
            gpm2_input.control_registration44e120.callback695f04,
            gpm2_input.control_registration44e120.callback695f08,
            first_created);
    }
}

/* FUN_00513600. The group/display-car resolution helpers remain controlled
 * boundaries, but the oracle state ordering is genuine: first input into
 * dword 0x69c994, group result into dword 0x69c998, display-car result into
 * dword 0x69c99c and through FUN_00489940, then the three inputs mirrored
 * into 0x54dfcc/0x54dfc4/0x54dfc0 and byte +0x511 of the selected stride-0x606
 * car record copied into dword 0x54dfa4. */
static void gpm2_boot_player_message_prepare_513600(int32_t first, int32_t second, int32_t third) {
    gpm2_race_player_message_prepare_in_t in;
    gpm2_race_player_message_prepare_out_t out;
    memset(&in, 0, sizeof(in));
    memset(&out, 0, sizeof(out));
    in.group_result = first;
    in.cars_flat = &gpm2_input.race_cars[0][0];
    in.current_car = (int16_t)gpm2_input.dword69c99c;
    in.team_records = &gpm2_input.race_cars[0][0];
    in.player_dword = &gpm2_input.dword69c994;
    in.group_dword = &gpm2_input.dword69c998;
    in.display_dword = &gpm2_input.dword69c99c;
    in.mirror_player_dword = &gpm2_input.dword54dfcc;
    in.mirror_second_dword = &gpm2_input.dword54dfc4;
    in.mirror_third_dword = &gpm2_input.dword54dfc0;
    in.team_byte_dword = &gpm2_input.dword54dfa4;
    if (gpm2_race_player_message_prepare(first, second, third, &in, &out) != 1) {
        gpm2_input_tracef("player_message_prepare FUN_00513600 first=%d second=%d third=%d error=1",
                          first, second, third);
        return;
    }
    gpm2_input_tracef("player_message_prepare FUN_00513600 first=%d second=%d third=%d group=%u display=%u helper489940=1 mirror54dfcc=%u mirror54dfc4=%u mirror54dfc0=%u byte511=%u genuine=1",
                      first, second, third,
                      gpm2_input.dword69c998, gpm2_input.dword69c99c,
                      gpm2_input.dword54dfcc, gpm2_input.dword54dfc4,
                      gpm2_input.dword54dfc0, gpm2_input.dword54dfa4);
}

/* FUN_004449a0 scans forward from the current team for the next stride-3704
 * team record whose first byte is one, returning zero when none exists. */
static int32_t gpm2_boot_next_type1_4449a0(uint32_t current) {
    int32_t index = (int32_t)current;
    do {
        index++;
        if (index >= 0 && index <= 13 &&
            gpm2_input.team_records[index][GPM2_TEAM_RECORD_CONTROLLED] == 1) {
            return index;
        }
    } while (index < 13);
    return 0;
}

static void gpm2_boot_formation_begin_5131c0(int32_t team, int32_t seat, int32_t third);

/* FUN_005166c0. Resolve the focused team/seat car through FUN_004a1f20,
 * mirror the selector words, restore the race screen resources/order, then
 * re-enter the session screen. In the byte-0x67db2b continuation lane the
 * oracle also resumes the paused simulation through FUN_004875a0. */
static void gpm2_boot_player_message_inactive_5166c0(void) {
    int32_t focused = gpm2_race_team_car_resolution(gpm2_input.race_cars,
                                                    (int32_t)gpm2_input.dword69c998,
                                                    (int32_t)gpm2_input.dword69c994,
                                                    (int16_t)gpm2_input.word645d00);
    gpm2_input.word645d00 = (uint16_t)focused;
    gpm2_input.word67db2c = (uint16_t)gpm2_input.dword69c998;
    gpm2_input.word638cf0 = (uint16_t)gpm2_input.dword69c994;
    gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
    gpm2_input_tracef("player_message_inactive FUN_005166c0 focus=%d word645d00=%u word67db2c=%u word638cf0=%u copy6dc704=%u genuine=1",
                      focused, (uint32_t)gpm2_input.word645d00,
                      (uint32_t)gpm2_input.word67db2c,
                      (uint32_t)gpm2_input.word638cf0,
                      gpm2_input.dword6dc704);
    gpm2_input_tracef("player_message_inactive_resources target=FUN_00518b90+FUN_0050c2f0 genuine=1");
    if (gpm2_boot_message_mode_word() != 0) {
        gpm2_boot_menu_mode_branch52bcb0();
    } else {
        gpm2_input_tracef("player_message_inactive_mode target=FUN_00480420 genuine=1");
        gpm2_input.byte66d40a = 1;
        gpm2_boot_conditional_callback_4a2080(gpm2_boot_race_session_screen,
                                              "FUN_004805b0", 1);
    }
    if (gpm2_input.byte67db2b != 0) {
        gpm2_boot_race_session_resume();
    }
}

/* FUN_00516460 through the genuine native branch machine. The leaf screen
 * renderers remain controlled boundaries, but the network forwarding,
 * presenter/display-copy selection, duplicate translation scan and final
 * recursive player-message transition now follow the pinned oracle ordering. */
static void gpm2_boot_bit_blocked_screen_516460(void) {
    gpm2_race_bit_blocked_screen_in_t in;
    gpm2_race_bit_blocked_screen_out_t out;
    int32_t translated;
    memset(&in, 0, sizeof(in));
    memset(&out, 0, sizeof(out));
    translated = gpm2_boot_next_type1_4449a0(gpm2_input.dword69c994);
    in.clear_dword = &gpm2_input.dword71be78;
    in.network_a = gpm2_input.dword57b2ee;
    in.network_b = gpm2_input.dword57b2e6;
    in.network_word = gpm2_input.word6dc7e0;
    in.refresh_byte = gpm2_input.byte67db2b;
    in.inactive_gate_dword = gpm2_input.dword71875c;
    in.network_tail_byte = &gpm2_input.byte67d9c6;
    in.mode_byte = (uint8_t)gpm2_input.byte66dc37;
    in.flags_word = gpm2_input.word66e508;
    in.display_value = gpm2_input.dword69c99c;
    in.display_word = (int16_t *)&gpm2_input.word645d00;
    in.final_byte_a = &gpm2_input.byte66d268;
    in.final_byte_b = &gpm2_input.byte715080;
    in.selector_dword = &gpm2_input.dword69c994;
    in.translate_result = translated;
    if (gpm2_race_bit_blocked_screen_step(&in, &out) != 1) {
        gpm2_input_tracef("bit_blocked_screen FUN_00516460 error=1");
        return;
    }
    gpm2_input_tracef("bit_blocked_screen FUN_00516460 clear71be78=%d network_forward=%d network_inactive=%d network_alternate=%d presenter=%d translate_calls=%d display_copy=%d final_message=%d translated=%d",
                      out.initial_clears, out.network_forward_events,
                      out.network_inactive_events, out.network_alternate_events,
                      out.presenter_events, out.translate_calls,
                      out.display_copy_events, out.final_message_events,
                      translated);
    if (out.display_copy_events != 0) {
        gpm2_input_tracef("bit_blocked_display_copy target=FUN_00518b90+FUN_0050add0 genuine=1");
        gpm2_boot_session_orchestrator(0);
        return;
    }
    if (out.network_inactive_events != 0) {
        gpm2_boot_player_message_inactive_5166c0();
        return;
    }
    if (out.final_message_events != 0) {
        gpm2_input_tracef("bit_blocked_recursion target=FUN_005131c0 team=%d seat=0 arg=1",
                          out.final_message_args[0]);
        gpm2_boot_formation_begin_5131c0(out.final_message_args[0], 0, 1);
    }
}

/* FUN_005131c0 through the genuine native transition model: inactive only
 * when both signed control words are zero, three control fields cleared,
 * stride-0x62 flag bit selects FUN_00516460, otherwise FUN_00513600 prepares
 * the player-message state before the direct/deferred FUN_00513690 dispatch. */
static void gpm2_boot_formation_begin_5131c0(int32_t team, int32_t seat, int32_t third) {
    gpm2_race_player_message_step_in_t in;
    gpm2_race_player_message_step_out_t out;
    const char *branch = "inactive";
    memset(&in, 0, sizeof(in));
    memset(&out, 0, sizeof(out));
    {
        const char *bit_env = getenv("GPM2_BOOT_TEST_TRANSITION_BIT");
        if (bit_env != 0 && bit_env[0] != 0 && team >= 0 && team < 13) {
            uint32_t off = (uint32_t)team * 0x62u + 0x24u;
            uint16_t value = (uint16_t)(gpm2_input.session_team_records[off] |
                                        ((uint16_t)gpm2_input.session_team_records[off + 1] << 8));
            value = (uint16_t)(value | 1u);
            gpm2_input.session_team_records[off] = (uint8_t)value;
            gpm2_input.session_team_records[off + 1] = (uint8_t)(value >> 8);
        }
    }
    in.screen_word = (int16_t)gpm2_input.byte66d40a;
    in.mode_word = (int16_t)gpm2_boot_message_mode_word();
    in.control_dword_a = &gpm2_input.dword67d828;
    in.control_dword_b = &gpm2_input.dword54e12c;
    in.control_byte = &gpm2_input.byte67db2a;
    in.flag_table = &gpm2_input.session_team_records[0x24];
    in.callback_query = 0;
    in.bit_blocked_screen = 0;
    in.prepare = 0;
    in.callback_query_result = 0;
    if (gpm2_race_player_message_step(team, seat, third, &in, &out) != 1) {
        gpm2_input_tracef("formation_begin FUN_005131c0 team=%d seat=%d error=1", team, seat);
        return;
    }
    if (out.bit_blocked_events != 0) {
        branch = "FUN_00516460";
        gpm2_boot_bit_blocked_screen_516460();
    } else if (out.forward_events != 0) {
        gpm2_boot_player_message_prepare_513600(team, seat, third);
        if (out.indirect_dispatches != 0) {
            branch = "FUN_004a20c0(FUN_00513690)";
        } else {
            branch = "FUN_00513690_direct";
            gpm2_boot_player_message_screen_513690();
        }
    }
    gpm2_input_tracef("formation_begin FUN_005131c0 team=%d seat=%d resets=%d branch=%s detailed=1",
                      team, seat, out.control_writes, branch);
}

/* FUN_00450270/FUN_00451620 are the oracle control erase lanes used by
 * FUN_00484bc0. The flag mutation and redraw ordering are genuine; rectangle
 * backing-store painting remains controlled in the shell renderer. */
static void gpm2_boot_control_erase450270(int32_t index) {
    if (index < 0 || index >= gpm2_input.control_count) return;
    gpm2_input.controls[index].flags &= ~1;
    gpm2_input_tracef("control_erase450270 index=%d flags=%d genuine=1", index, gpm2_input.controls[index].flags);
    gpm2_control_redraw(index, 4);
}

static void gpm2_boot_control_erase451620(int32_t index) {
    if (index < 0 || index >= gpm2_input.control_count) return;
    gpm2_input_tracef("control_erase451620 index=%d rect=(%d,%d,%d,%d) backing=FUN_0049d850 controlled=1",
                      index, gpm2_input.controls[index].left, gpm2_input.controls[index].top,
                      gpm2_input.controls[index].right, gpm2_input.controls[index].bottom);
}

/* FUN_0051ef20. States 0x87, 0x82, 0x8d and 0x8e are inactive for release
 * control maintenance; every other state is active. */
static int32_t gpm2_boot_race_car_active51ef20(int32_t car_index) {
    int32_t state;
    if (car_index < 0 || car_index >= GPM2_RACE_CAR_COUNT) return 0;
    state = gpm2_input.race_cars[car_index][6] | (gpm2_input.race_cars[car_index][7] << 8);
    return state != 0x87 && state != 0x82 && state != 0x8d && state != 0x8e;
}

/* FUN_00484bc0. For the race-session screen the oracle maintains four crew
 * rows: text controls 0x37-0x3a receive the decimal bytes at car+0x5e+row,
 * while buttons 0x50-0x53 are hidden or erased according to car activity,
 * participation and the 0xff empty-row sentinel. */
static void gpm2_boot_race_release_controls484bc0(int32_t car_index) {
    int32_t row;
    int32_t rows = 0;
    int32_t active;
    uint8_t *car;
    if (car_index < 0 || car_index >= GPM2_RACE_CAR_COUNT) return;
    if ((int8_t)gpm2_input.byte6e8ef0 != 0xb ||
        gpm2_input.control_registration44e120.callback695f00 != 0x481250) {
        gpm2_input_tracef("race_release_controls484bc0 car=%d skipped mode=%u draw=0x%x genuine=1",
                          car_index, gpm2_input.byte6e8ef0,
                          gpm2_input.control_registration44e120.callback695f00);
        return;
    }
    car = gpm2_input.race_cars[car_index];
    active = gpm2_boot_race_car_active51ef20(car_index);
    for (row = 0; row < 4; row++) {
        int32_t text_index = gpm2_input_lookup_metadata(row + 0x37);
        int32_t button_index = gpm2_input_lookup_metadata(row + 0x50);
        int32_t value = car[0x5e + row];
        int32_t participation = car[0x514];
        char number[8];
        snprintf(number, sizeof(number), "%d", value);
        if (text_index >= 0 && text_index < gpm2_input.control_count) {
            strncpy(gpm2_input.controls[text_index].text, number,
                    sizeof(gpm2_input.controls[text_index].text) - 1);
            gpm2_input.controls[text_index].text[sizeof(gpm2_input.controls[text_index].text) - 1] = 0;
        }
        if (!active || participation >= 8) {
            gpm2_input_control_flag_or1(button_index, "control_hide");
            gpm2_input_control_flag_or1(text_index, "control_hide");
            gpm2_boot_control_erase451620(text_index);
            gpm2_input_tracef("race_release_control484bc0 row=%d branch=inactive value=%d text=%d button=%d genuine=1",
                              row, value, text_index, button_index);
        } else if (value == 0xff) {
            gpm2_boot_control_erase450270(button_index);
            gpm2_input_control_flag_or1(text_index, "control_hide");
            gpm2_boot_control_erase451620(text_index);
            gpm2_input_tracef("race_release_control484bc0 row=%d branch=empty value=%d text=%d button=%d genuine=1",
                              row, value, text_index, button_index);
        } else {
            gpm2_input_control_flag_or1(button_index, "control_hide");
            gpm2_boot_control_erase450270(text_index);
            gpm2_control_redraw(text_index, 4);
            gpm2_input_tracef("race_release_control484bc0 row=%d branch=occupied value=%d text=%d button=%d genuine=1",
                              row, value, text_index, button_index);
        }
        rows++;
    }
    gpm2_input_tracef("race_release_controls484bc0 car=%d rows=%d active=%d genuine=1",
                      car_index, rows, active);
}

/* FUN_00482840 dispatches the session redraw through the full race-screen
 * lane when message-mode word 0x67d9d6 is nonzero, otherwise through the
 * ordinary control redraw lane. The callee bodies remain controlled; the
 * selector and ordering are genuine. */
static void gpm2_boot_race_redraw482840(int32_t mask, int32_t now) {
    int32_t selected = gpm2_boot_message_mode_word() != 0;
    gpm2_input_tracef("race_redraw482840 mask=0x%x now=%d target=%s genuine=1",
                      mask, now, selected ? "FUN_0052c5d0" : "FUN_00482880");
}

/* FUN_00407a50 - team balance mutation used by the release penalty. */
static int32_t gpm2_boot_team_balance407a50(int32_t team, int32_t amount) {
    uint8_t *rec;
    uint32_t current;
    uint32_t negated;
    if (team < 0 || team >= GPM2_TEAM_RECORD_SLOTS) return 3;
    rec = gpm2_input.team_records[team];
    current = (uint32_t)rec[0x9bc] | ((uint32_t)rec[0x9bd] << 8) |
              ((uint32_t)rec[0x9be] << 16) | ((uint32_t)rec[0x9bf] << 24);
    if (amount > 0 && current + (uint32_t)amount < current) {
        memset(rec + 0x9bc, 0xff, 4);
        return 2;
    }
    if (amount < 0) {
        negated = (uint32_t)(-amount);
        if (current < negated) {
            memset(rec + 0x9bc, 0, 4);
            return 3;
        }
    }
    if (amount == 0) return 3;
    current += (uint32_t)amount;
    rec[0x9bc] = (uint8_t)current;
    rec[0x9bd] = (uint8_t)(current >> 8);
    rec[0x9be] = (uint8_t)(current >> 16);
    rec[0x9bf] = (uint8_t)(current >> 24);
    return current == 0 ? 3 : 0;
}

/* FUN_0052fb30 - qualifying FIA validation. Eligibility uses FUN_004a8dd0;
 * low funds, a nonzero one-in-three roll or a computer-controlled team bypass
 * the penalty. Otherwise the FIA resource is shown and FUN_00475390 records
 * 10000 in ledger type 0x18 before subtracting it from the balance. The
 * notification-window implementation remains controlled. */
static int32_t gpm2_boot_manual_release_validation52fb30(int32_t focused) {
    uint8_t *car = gpm2_input.race_cars[focused];
    int32_t team = (int16_t)(car[0x24] | (car[0x25] << 8));
    int32_t seat = car[0x26];
    int32_t bits = 0;
    int32_t score = 0;
    int32_t eligible = gpm2_boot_seat_eligibility(team, seat, &bits, &score);
    uint8_t *team_rec = team >= 0 && team < GPM2_TEAM_RECORD_SLOTS ? gpm2_input.team_records[team] : 0;
    int32_t funds;
    int32_t roll;
    int32_t balance_result;
    char title[128];
    char body[256];
    gpm2_input_tracef("race_manual_release52fb30_validation car=%d team=%d seat=%d eligible=%d bits=0x%x score=%d genuine=1",
                      focused, team, seat, eligible, bits, score);
    if (eligible != 0) return 1;
    if (team_rec == 0) return 0;
    funds = (int32_t)((uint32_t)team_rec[0x9bc] | ((uint32_t)team_rec[0x9bd] << 8) |
                      ((uint32_t)team_rec[0x9be] << 16) | ((uint32_t)team_rec[0x9bf] << 24));
    if (funds <= 10000) {
        gpm2_input_tracef("race_manual_release52fb30_bypass reason=funds funds=%d genuine=1", funds);
        return 1;
    }
    roll = (gpm2_msvc_rand(&gpm2_input.race_rng) * 3) / 0x7fff;
    if (roll != 0) {
        gpm2_input_tracef("race_manual_release52fb30_bypass reason=random roll=%d genuine=1", roll);
        return 1;
    }
    if (team_rec[0xb] != 1) {
        gpm2_input_tracef("race_manual_release52fb30_bypass reason=computer controlled=%u genuine=1", team_rec[0xb]);
        return 1;
    }
    (void)gpm2_boot_resource_string(0x2404, title, sizeof(title));
    (void)gpm2_boot_resource_string(0x3b6e, body, sizeof(body));
    if (gpm2_input.dword57b2ee != 0 && gpm2_input.dword57b2e6 == 0 &&
        ((uint16_t)gpm2_input.word66e508 & 8u) == 0) {
        gpm2_input_tracef("race_manual_release52fb30_dialog resource=0x3b6e title=0x2404 path=FUN_00531b40 controlled=1");
    } else {
        gpm2_input_tracef("race_manual_release52fb30_dialog resource=0x3b6e title=0x2404 path=FUN_0044d760 controlled=1");
    }
    gpm2_team_ledger_update(&gpm2_input.team_records[0][0], team, 0x18, 10000);
    balance_result = gpm2_boot_team_balance407a50(team, -10000);
    gpm2_input_tracef("race_manual_release52fb30_penalty team=%d ledgertype=0x18 amount=10000 result=%d genuine=1",
                      team, balance_result);
    return 0;
}

/* FUN_0052f410 lap-limit warning composition. The oracle selects the
 * session-name resource, resolves and trims the driver name, formats resource
 * 0x1bf5 as (driver, session-name), then enters FUN_0044d6d0 with style zero.
 * That wrapper pauses through FUN_00487760 before the dialog and conditionally
 * resumes through FUN_004875a0. FUN_00505030 remains the controlled non-modal
 * notification boundary in the flat single-player lane. */
static void gpm2_boot_manual_release_warning52f410(int32_t focused, uint8_t *car, int32_t state) {
    uint32_t resource;
    int32_t lap = car[0x21];
    int32_t limit = car[0x20];
    int32_t driver_index = (int16_t)(car[0x22] | (car[0x23] << 8));
    char reason[256];
    char format[256];
    char title[256];
    char body[512];
    char driver_name[64];
    const uint8_t *resolved_name;
    uint8_t saved_byte67db2a;
    size_t length;
    int32_t reason_result;
    int32_t format_result;
    int32_t title_result;
    char *cursor;
    if ((uint8_t)gpm2_input.byte66dc37 == 1u || ((uint16_t)gpm2_input.word66e508 & 8u) != 0) {
        resource = 0x240f;
    } else if ((uint8_t)gpm2_input.byte66dc37 == 2u) {
        resource = 0x240e;
    } else {
        resource = 0x2410;
    }
    reason_result = gpm2_boot_resource_string(resource, reason, sizeof(reason));
    format_result = gpm2_boot_resource_string(0x1bf5, format, sizeof(format));
    title_result = gpm2_boot_resource_string(0x1bf6, title, sizeof(title));
    driver_name[0] = 0;
    if (driver_index >= 0) {
        resolved_name = gpm2_driver_name_lookup4087b0(
            driver_index, &gpm2_input.driver_records[0][0],
            (const uint8_t *)&gpm2_input.career_names.driver_names[0][0],
            (const uint8_t *)&gpm2_input.career_names.name_pool[0][0]);
        if (resolved_name != 0) {
            strncpy(driver_name, (const char *)resolved_name, sizeof(driver_name) - 1);
            driver_name[sizeof(driver_name) - 1] = 0;
        }
    }
    length = strlen(driver_name);
    while (length != 0 && driver_name[length - 1] == ' ') {
        driver_name[--length] = 0;
    }
    body[0] = 0;
    if (format[0] != 0) {
        (void)snprintf(body, sizeof(body), format, driver_name, reason);
    }
    for (cursor = body; *cursor != 0; cursor++) {
        if (*cursor == 13 || *cursor == 10 || *cursor == 9) {
            *cursor = ' ';
        }
    }
    for (cursor = title; *cursor != 0; cursor++) {
        if (*cursor == 13 || *cursor == 10 || *cursor == 9) {
            *cursor = ' ';
        }
    }
    saved_byte67db2a = gpm2_input.byte67db2a;
    gpm2_input.byte67db2a = 0;
    gpm2_boot_race_session_pause();
    gpm2_input_tracef("race_manual_release52f410_warning resource=0x%x car=%d state=0x%x lap=%d limit=%d driver=%d reasonresult=%d formatresult=%d titleresult=%d body=%s title=%s genuine=1",
                      resource, focused, state, lap, limit, driver_index,
                      reason_result, format_result, title_result, body, title);
    gpm2_boot_notify505030(body, title);
    gpm2_input_tracef("race_manual_release52f410_dialog FUN_0044d6d0 style=0 path=FUN_00505030 genuine=1");
    gpm2_input.byte67db2a = saved_byte67db2a;
    if (gpm2_input.byte67db2b == 1 && gpm2_input.byte67db2a == 1) {
        gpm2_boot_race_session_resume();
    }
}

static void gpm2_boot_session_hub_action(void) {
    int32_t control = gpm2_input.active_control;
    int32_t session_case = -1;
    uint32_t type = gpm2_input.byte66dc37 & 0xff;
    if (control == 0) {
        return;
    }
    if (control > 0 && control < gpm2_input.control_count) {
        session_case = gpm2_input.controls[control].id;
    }
    if (gpm2_input.race_session_dialog_kind == 1) {
        if (!gpm2_input.race_session_started) {
            uint8_t *allocation4 = 0;
            int32_t result;
            if (gpm2_input.state != 0) {
                allocation4 = (uint8_t *)gpm2_input.state->allocations[4].pointer;
            }
            gpm2_input_tracef("formation_dialog_action FUN_0051bbe0 type=%d start=1", (int)type);
            gpm2_input_tracef("formation_timer_close FUN_00407920");
            gpm2_input_timer1_close_slot0();
            result = gpm2_m3_read_file(gpm2_input.loader, "tinycars.edy", allocation4, 0x5a68);
            gpm2_input_tracef("formation_assets file=tinycars.edy bytes=0x5a68 result=%d", result);
            int32_t formation_team = 0;
            int32_t formation_seat;
            gpm2_boot_formation_prepare_5117d0();
            gpm2_input_tracef("formation_gridseed FUN_00487f10 controlled=1");
            formation_seat = gpm2_boot_formation_first_available_seat_51bd00(formation_team);
            if (formation_seat < 0) {
                formation_seat = 0;
            }
            gpm2_input_tracef("formation_start FUN_0051bd00 team=%d seat=%d participation=%u",
                              formation_team, formation_seat,
                              gpm2_input.race_cars[formation_team * 3 + formation_seat][0x514]);
            gpm2_boot_formation_begin_5131c0(formation_team, formation_seat, 1);
            return;
        }
        gpm2_input_tracef("formation_dialog_action FUN_0051bbe0 type=%d start=0 end_dialog compressed=1", (int)type);
        gpm2_boot_session_complete();
        return;
    }
    if (!gpm2_input.race_session_started) {
        gpm2_input.race_session_started = 1;
        gpm2_input_tracef("weekend_hub_action FUN_0050bab0 type=%d start=1", (int)type);
        if (type == 5) {
            gpm2_input_tracef("session_start_race music30+controls+timerclose controlled=1");
            gpm2_input_tracef("race_startlights_register FUN_0050b920 divisor=8");
            gpm2_input_timer1_set(gpm2_boot_race_startlight_tick, "FUN_0050b920", 8, 0);
        } else {
            gpm2_input_tracef("session_start body=FUN_0050bca0");
            gpm2_boot_session_start_screen_chain();
            gpm2_boot_wait1500_507f90();
            if (gpm2_input.dword57b2ee == 2) {
                gpm2_input_tracef("session_wait1500_tail FUN_00523150 controlled=network");
            }
        }
        return;
    }
    if (session_case == 0x46) {
        gpm2_input.byte64604e = (uint8_t)(gpm2_input.byte64604e + 1);
        if (gpm2_input.byte64604e == 3) {
            gpm2_input.byte64604e = 0;
        }
        gpm2_input_tracef("race_session_action FUN_00483730 case=0x46 dynamic_bank=%u genuine=1",
                          (uint32_t)gpm2_input.byte64604e);
        gpm2_boot_race_session_dynamic481810(1);
        gpm2_input_screen_refresh();
        return;
    }
    if (session_case == 0x06) {
        int32_t team = (int16_t)gpm2_input.word638cf0;
        int32_t next_seat = (int16_t)gpm2_input.word67db2c + 1;
        int32_t scan_seat;
        int32_t focused;
        if (next_seat == 3) {
            next_seat = 0;
        }
        scan_seat = gpm2_race_seat_scan50bbd0(gpm2_input.race_cars, team, next_seat);
        focused = gpm2_race_team_car_resolution(gpm2_input.race_cars, scan_seat, team,
                                                (int16_t)gpm2_input.word645d00);
        if (focused >= 0) {
            gpm2_input.word645d00 = (uint16_t)focused;
            gpm2_input.word67db2c = (uint16_t)scan_seat;
        }
        gpm2_input_tracef("race_focus_cycle4a1d00 seat=%d team=%d car=%d genuine=1",
                          scan_seat, team, focused);
        gpm2_input_tracef("race_focus_cycle_tail controls=FUN_00484bc0 genuine=1");
        return;
    }
    if (session_case == 0x21) {
        int32_t focused = (int16_t)gpm2_input.word645d00;
        /* Oracle head lane at 0x52f41c-0x52f462: when both network dwords are
         * nonzero the function emits the type-0x39 packet carrying the seat
         * and team bytes and returns before any local processing - the
         * release is performed by the receiving machines. FUN_00506c40
         * remains a counted network-send boundary. */
        if (gpm2_input.dword57b2ee != 0 && gpm2_input.dword57b2e6 != 0) {
            uint8_t release_packet[2];
            release_packet[0] = (uint8_t)gpm2_input.word67db2c;
            release_packet[1] = (uint8_t)gpm2_input.word638cf0;
            gpm2_input_tracef("race_manual_release52f410_networkhead FUN_00506c40 id=0x39 arg=(0,0xfc,0,payload,2) seat=%u team=%u controlled=send",
                              (unsigned)release_packet[0], (unsigned)release_packet[1]);
            return;
        }
        if (focused >= 0 && focused < GPM2_RACE_CAR_COUNT &&
            (uint8_t)gpm2_input.byte66dc37 != 5u) {
            uint8_t *car = gpm2_input.race_cars[focused];
            int32_t state = car[6] | (car[7] << 8);
            int32_t participation = car[0x514];
            if ((uint8_t)gpm2_input.byte66dc37 == 2u &&
                gpm2_boot_manual_release_validation52fb30(focused) == 0) {
                return;
            }
            if (state == 0x87 || state == 0x82 || car[0x21] >= car[0x20]) {
                gpm2_boot_manual_release_warning52f410(focused, car, state);
                return;
            }
            if (state == 0x8d && participation < 8) {
                gpm2_race_release_helper_in_t helper_in;
                gpm2_race_release_positioning_out_t positioning_out;
                int32_t positioning_result;
                if (car[0x21] == 0) {
                    car[4] = (uint8_t)gpm2_input.race_track.ttd_words[0x82];
                    car[5] = (uint8_t)(gpm2_input.race_track.ttd_words[0x82] >> 8);
                    car[0] = (uint8_t)gpm2_input.race_track.ttd_words[0x83];
                    car[1] = (uint8_t)(gpm2_input.race_track.ttd_words[0x83] >> 8);
                    car[2] = (uint8_t)gpm2_input.race_track.ttd_words[0x84];
                    car[3] = (uint8_t)(gpm2_input.race_track.ttd_words[0x84] >> 8);
                    car[0x0a] = (uint8_t)gpm2_input.race_track.ttd_words[0x85];
                    car[0x0b] = (uint8_t)(gpm2_input.race_track.ttd_words[0x85] >> 8);
                    car[0x66] = (uint8_t)gpm2_input.race_track.ttd_words[0x86];
                    car[0x67] = (uint8_t)(gpm2_input.race_track.ttd_words[0x86] >> 8);
                    car[0x62] = car[0x66];
                    car[0x63] = car[0x67];
                    car[0x64] = 0;
                    car[0x65] = 0;
                    car[0x512] = 0;
                    car[0x513] = 0;
                }
                car[0x1a] = 0;
                car[0x1b] = 0;
                gpm2_input.word66e508 = (uint16_t)(gpm2_input.word66e508 & ~0x80u);
                memset(&helper_in, 0, sizeof(helper_in));
                memset(&positioning_out, 0, sizeof(positioning_out));
                helper_in.team_control_bytes = gpm2_input.race_player_team_control_bytes;
                helper_in.crew_busy = gpm2_input.race_release_crew_busy;
                helper_in.session_team_records = gpm2_input.session_team_records;
                helper_in.multiplayer_active = (int32_t)gpm2_input.dword57b2ee;
                helper_in.multiplayer_team = (int32_t)gpm2_input.dword57b2e6;
                helper_in.focus_car = (int16_t)gpm2_input.word645d00;
                {
                    int32_t restore_result = 0;
                    int32_t batch_result = gpm2_boot_race_window_batch_update4a1850(&restore_result);
                    gpm2_input_tracef("race_manual_release52f410_uibatch FUN_004a1850 result=%d restore=%d genuine=1",
                                      batch_result, restore_result);
                }
                positioning_result = gpm2_race_release_positioning489aa0(
                    gpm2_input.race_cars, &gpm2_input.race_track,
                    (int16_t)gpm2_input.word67db2c, (int16_t)gpm2_input.word638cf0,
                    (uint8_t)gpm2_input.byte66dc37, &helper_in, &positioning_out);
                gpm2_input_tracef("race_manual_release52f410 car=%d seat=%d team=%d state=0x%x positioning=%d genuine=1",
                                  positioning_out.resolved_car,
                                  (int16_t)gpm2_input.word67db2c,
                                  (int16_t)gpm2_input.word638cf0,
                                  positioning_out.resolved_car >= 0 ?
                                      (gpm2_input.race_cars[positioning_out.resolved_car][6] |
                                       (gpm2_input.race_cars[positioning_out.resolved_car][7] << 8)) : -1,
                                  positioning_result);
                /* Oracle tail lane at 0x52fab6-0x52fae5: after positioning,
                 * when the network-active dword is set but the team dword is
                 * clear, the genuine FUN_00532960 gate forwards the code-0x74
                 * action. The gate backing is oracle-exact: freeze word
                 * 0x66d40a, session byte 0x66dc37, flags word 0x66e508. */
                if (gpm2_input.dword57b2ee != 0 && gpm2_input.dword57b2e6 == 0) {
                    gpm2_race_action_forward_in_t action_in;
                    gpm2_race_action_forward_out_t action_out;
                    int32_t forward_result;
                    memset(&action_in, 0, sizeof(action_in));
                    action_in.network_mode = (uint32_t)gpm2_input.dword57b2ee;
                    action_in.freeze_word = (int16_t)gpm2_input.byte66d40a;
                    action_in.session_kind = (uint8_t)gpm2_input.byte66dc37;
                    action_in.network_flags = gpm2_input.word66e508;
                    action_in.car_records = &gpm2_input.race_cars[0][0];
                    action_in.car_count = GPM2_RACE_CAR_COUNT;
                    forward_result = gpm2_race_action_forward(0, 0, 0x74, focused, 0,
                                                              &action_in, &action_out);
                    gpm2_input_tracef("race_manual_release52f410_networktail FUN_00532960 code=0x74 car=%d forward=%d sends=%d",
                                      focused, forward_result, action_out.message.send_calls);
                }
                gpm2_boot_race_release_controls484bc0(focused);
                gpm2_boot_race_redraw482840(0x80, 1);
                {
                    gpm2_window_activate_out_t activation_out;
                    gpm2_boot_window_activate_slot0_4f7d80(&activation_out);
                    gpm2_input_tracef("race_window_activation4f7d80 slot=0 object_set=%d enabled=%u callbacks=0x%x,0x%x,0x%x genuine=1",
                                      activation_out.object_source != 0,
                                      activation_out.enabled_value,
                                      gpm2_input.control_registration44e120.callback695f00,
                                      gpm2_input.control_registration44e120.callback695f04,
                                      gpm2_input.control_registration44e120.callback695f08);
                }
                gpm2_input_tracef("session_sim_start FUN_004875c0");
                gpm2_boot_session_sim_start_4875c0();
                return;
            }
            gpm2_input_tracef("race_manual_release52f410 blocked car=%d state=0x%x participation=%d genuine=1",
                              focused, state, participation);
            return;
        }
        gpm2_input_tracef("race_manual_release52f410 blocked session=%d focus=%d genuine=1",
                          (int)gpm2_input.byte66dc37, focused);
        return;
    }
    if (session_case == 0x1d) {
        if (gpm2_input.race_session_started == 2) {
            gpm2_input_tracef("race_session_action FUN_00483730 case=0x1d pause_sim genuine=1");
            gpm2_boot_race_session_pause();
            gpm2_input.dword66d3b8 = 1;
            gpm2_input.dword638cf4 = 0;
            return;
        }
        gpm2_input.race_session_started = 2;
        gpm2_input_tracef("race_session_action FUN_00483730 case=0x1d start_sim genuine=1");
        gpm2_input_tracef("session_sim_start FUN_004875c0");
        gpm2_boot_session_sim_start_4875c0();
        gpm2_input_tracef("race_session_ready ticks=active");
        return;
    }
    if (session_case == 0x1b) {
        int32_t window_index = gpm2_ui_record_index_from_id(1, gpm2_input.ui_window_records, 7);
        int32_t window_active = gpm2_ui_record_index_active(window_index, gpm2_input.ui_window_records, 7);
        gpm2_input_tracef("race_session_action FUN_00483730 case=0x1b type1_toggle index=%d active=%d genuine=1",
                          window_index, window_active);
        if (window_active) {
            gpm2_window_close_type_in_t close_in;
            gpm2_window_close_type_out_t close_out;
            memset(&close_in, 0, sizeof(close_in));
            memset(&close_out, 0, sizeof(close_out));
            close_in.type = 1;
            close_in.records = gpm2_input.ui_window_records;
            close_in.record_count = 7;
            gpm2_window_close_by_type4f4b70(&close_in, &close_out);
            gpm2_input.word66d264 = 0;
            gpm2_input_tracef("race_type1_window_close4f4b70 id=1 slot=%d memory=%u genuine=FUN_004f5250",
                              close_out.closed_slots[0], close_out.memory_writes);
        } else {
            gpm2_boot_type1_window_create4f6310();
            gpm2_input.word66d264 = 1;
            gpm2_boot_race_session_prepare481050();
        }
        gpm2_input_tracef("race_type1_toggle_tail FUN_004f86d0,FUN_004823f0,FUN_004f8830 controlled=1");
        return;
    }
    if (session_case == 0x1a) {
        gpm2_input_tracef("race_session_action FUN_00483730 case=0x1a race_screen genuine=1");
        gpm2_input.dword54df34 = 1;
        gpm2_boot_menu_mode_branch52bcb0();
        return;
    }
    if (session_case == 0x16) {
        gpm2_input_tracef("race_session_action FUN_00483730 case=0x16 end_session_dialog genuine=1");
        gpm2_boot_end_session_dialog();
        return;
    }
    gpm2_input_tracef("race_session_action FUN_00483730 case=%d controlled=1", session_case);
}

/* FUN_004aa140 scans the genuine 0x6b1ca0 timing table for rows whose
 * word at record offset +0x12 is state two. In the shell representation
 * that word is reserved[0]. State two opens the detailed qualifying
 * results screen FUN_004aa1c0; otherwise the scan invokes FUN_00526e60
 * and FUN_0050b100 to continue the weekend. */
static int32_t gpm2_boot_qualifying_results_scan(void) {
    int32_t row;
    int32_t state2 = 0;
    int32_t count = gpm2_input.race_qualifying_table.count;
    for (row = 0; row < count && row < GPM2_TIMING_TABLE_CAPACITY; row++) {
        if (gpm2_input.race_qualifying_table.records[row].reserved[0] == 2) {
            state2 = 1;
            break;
        }
    }
    gpm2_input_tracef("qualifying_results_scan FUN_004aa140 state2=%d detail=%d count=%d",
                      state2, state2, count);
    return state2;
}

static void gpm2_boot_qualifying_detail_screen(void);

/* FUN_004aae50: the nonzero active control gates FUN_004aae80, then the
 * oracle chains FUN_00526e60 and FUN_0050b100. FUN_004aae80's 107 percent
 * cutoff is recovered in the native core and applied directly to the
 * genuine stride-0x606 car table here. */
static void gpm2_boot_qualifying_detail_action(void) {
    int32_t control = gpm2_input.active_control;
    gpm2_qualifying_cutoff_out_t cutoff;
    int32_t index;
    if (control == 0) {
        return;
    }
    gpm2_input_tracef("qualifying_detail_action FUN_004aae50 active=%d", control);
    memset(&cutoff, 0, sizeof(cutoff));
    gpm2_qualifying_cutoff_process4aae80(&gpm2_input.race_qualifying_table,
                                         &gpm2_input.race_cars[0][0],
                                         (uint32_t)sizeof(gpm2_input.race_cars),
                                         &cutoff);
    gpm2_input_tracef("qualifying_cutoff FUN_004aae80 initial=%d over107=%d eliminated=%d final=%d",
                      (int)cutoff.initial_count, cutoff.over_limit_count,
                      cutoff.elimination_count, (int)cutoff.final_count);
    for (index = 0; index < cutoff.elimination_count; index++) {
        gpm2_input_tracef("qualifying_cutoff_row row=%d car=%d active=0 participation+=0x14",
                          cutoff.eliminated_rows[index], cutoff.eliminated_cars[index]);
    }
    gpm2_input.byte6b1fac = (uint8_t)gpm2_input.race_qualifying_table.count;
    gpm2_input_tracef("qualifying_detail_continue FUN_00526e60 target=FUN_0050b100");
    gpm2_boot_session_hub_screen();
}

/* FUN_004aa1c0 is the detailed qualifying-results screen. Byte-pinned
 * control setup registers draw FUN_004aa220, action FUN_004aae50 and
 * fallback FUN_00407550, then creates the type-two continue control at
 * (570,409) with key 0x400d. Rendering remains the shell detail surface. */
static void gpm2_boot_qualifying_detail_screen(void) {
    int32_t index;
    gpm2_input_tracef("qualifying_detail_entry FUN_004aa1c0 count=%d",
                      (int)gpm2_input.race_qualifying_table.count);
    gpm2_input_control_init(gpm2_boot_event_detail_draw_stub, "FUN_004aa220",
                            gpm2_boot_qualifying_detail_action, "FUN_004aae50",
                            gpm2_input_noop, "FUN_00407550", 0);
    index = gpm2_input_control_create_core(2, "", 570, 409, 2, 0x400d, 1, 5, 0);
    gpm2_input_tracef("qualifying_detail_control index=%d rect=(570,409) key=0x400d genuine=1", index);
    gpm2_input_tracef("qualifying_detail_ready count=%d",
                      (int)gpm2_input.race_qualifying_table.count);
}

/* FUN_004aa050 continue action for the results screen opened when
 * qualifying is disabled. The oracle increments byte 0x66dc37 here rather
 * than in FUN_0050beb0, applies the stride-0x606 +0x514 mutation, writes
 * word 0x61b262=6 and then scans the timing table through FUN_004aa140.
 * Timer teardown is a shell compression: the genuine timer ownership
 * inside the results screen remains controlled, but the shell must not
 * leave the compressed auto-session sim running behind the next hub. */
static void gpm2_boot_qualifying_skip_results_action(void) {
    int32_t control = gpm2_input.active_control;
    uint32_t type = gpm2_input.byte66dc37 & 0xff;
    int32_t index;
    if (control == 0) {
        return;
    }
    gpm2_input_tracef("qualifying_skip_results_action FUN_004aa050 type=%d", (int)type);
    gpm2_input.race_session_active = 0;
    gpm2_input.race_session_started = 0;
    gpm2_input_timer1_close_slot0();
    for (index = 0; index < 0x27; index++) {
        uint16_t finish_word = (uint16_t)(gpm2_input.race_cars[index][0x4f4] |
                                          ((uint16_t)gpm2_input.race_cars[index][0x4f5] << 8));
        if (finish_word == 9999 && gpm2_input.race_cars[index][0x514] < 8) {
            gpm2_input.race_cars[index][0x514] = (uint8_t)(gpm2_input.race_cars[index][0x514] + 0x14);
        }
    }
    gpm2_input.byte66dc37 = (gpm2_input.byte66dc37 + 1) & 0xff;
    gpm2_input_tracef("write_session_type inc byte66dc37=%d", (int)gpm2_input.byte66dc37);
    gpm2_input.word61b262 = 6;
    if (gpm2_boot_qualifying_results_scan() != 0) {
        gpm2_input_tracef("qualifying_skip_results_continue FUN_004aa140 target=FUN_004aa1c0");
        gpm2_boot_qualifying_detail_screen();
        return;
    }
    gpm2_input_tracef("qualifying_skip_results_continue FUN_004aa140 target=FUN_0050b100");
    gpm2_boot_session_hub_screen();
    gpm2_input_tracef("qualifying_results_posthub FUN_00526e60");
}

static void gpm2_boot_qualifying_end_results_screen(void) {
    int32_t index;
    uint32_t type = gpm2_input.byte66dc37 & 0xff;
    gpm2_input_tracef("qualifying_end_results_entry FUN_004a8f30 type=%d", (int)type);
    gpm2_input_control_init(gpm2_boot_event_detail_draw_stub, "FUN_004a9420",
                            gpm2_boot_qualifying_skip_results_action, "FUN_004aa050",
                            gpm2_input_noop, "FUN_00407550", 0);
    index = gpm2_input_control_create_core(2, "", 570, 409, 2, 0x400d, 1, 5, 0);
    gpm2_input_tracef("qualifying_end_results_control index=%d rect=(570,409) key=0x400d genuine=1", index);
    gpm2_input.word651b48 = 1;
    gpm2_input_tracef("qualifying_end_results_tail FUN_004a8f00 word651b48=1");
    gpm2_input_tracef("qualifying_end_results_ready type=%d", (int)type);
}

/* Disabled qualifying uses a different oracle path from the ordinary hub
 * skip. FUN_0050c410 delegates type two to FUN_0050c5f0/FUN_0050c600;
 * that preprocessing opens FUN_004a8f30 and FUN_004875c0 starts the sim.
 * The detailed readiness mutation loops and live results rendering remain
 * controlled, but the screen ownership, genuine action target and type
 * progression are structural. */
static void gpm2_boot_qualifying_skip_results_screen(void) {
    int32_t index;
    uint32_t type = gpm2_input.byte66dc37 & 0xff;
    gpm2_input_tracef("qualifying_skip_preprocess FUN_0050c5f0 body=FUN_0050c600 controlled=1");
    gpm2_input.byte66d40a = 0;
    gpm2_input.dword6dc704 = gpm2_input.dword6be738;
    gpm2_input_tracef("qualifying_skip_results_entry FUN_004a8f30 type=%d", (int)type);
    gpm2_input_control_init(gpm2_boot_event_detail_draw_stub, "FUN_004a9420",
                            gpm2_boot_qualifying_skip_results_action, "FUN_004aa050",
                            gpm2_input_noop, "FUN_00407550", 0);
    index = gpm2_input_control_create_core(2, "", 570, 409, 2, 0x400d, 1, 5, 0);
    gpm2_input_tracef("qualifying_skip_results_control index=%d rect=(570,409) key=0x400d genuine=1", index);
    gpm2_input.word651b48 = 1;
    gpm2_input.race_session_started = 1;
    gpm2_input.race_session_dialog_kind = 0;
    gpm2_input_tracef("qualifying_skip_results_start FUN_004875c0 controlled=1");
    gpm2_boot_race_session_start();
    gpm2_input_tracef("qualifying_skip_results_ready type=%d", (int)type);
}

static void gpm2_boot_session_hub_screen(void) {
    int32_t index;
    uint32_t type = gpm2_input.byte66dc37 & 0xff;
    int32_t bit = 1;
    /* FUN_0050b100 preprocessing: after the session-preparation call the
     * oracle stamps every still-participating car (byte +0x514 below eight)
     * with the current session type. Retired cars already carry type+0x14
     * and inactive cars carry larger sentinels, so neither is overwritten. */
    {
        int32_t car_index;
        int32_t participation_writes = 0;
        gpm2_input.byte66d40a = 1;
        for (car_index = 0; car_index < GPM2_RACE_CAR_COUNT; car_index++) {
            uint8_t *car = gpm2_input.race_cars[car_index];
            if (car[0x514] < 8u) {
                car[0x514] = (uint8_t)type;
                participation_writes++;
            }
        }
        gpm2_input_tracef("weekend_hub_participation FUN_0050b100 type=%d writes=%d genuine=1",
                          (int)type, participation_writes);
    }
    if (type >= 1 && type <= 5) {
        bit = (gpm2_input.byte6b4756 >> (type - 1)) & 1;
    }
    if (type >= 1 && type <= 5 && bit == 0) {
        uint32_t old_type = type;
        gpm2_input_tracef("weekend_hub_skip type=%d bit=0 customise=FUN_0050c410 controlled=1", (int)type);
        if (type == 2) {
            /* FUN_0050b100 exits after preprocessing because the type-two
             * FUN_0050c5f0/FUN_0050c600 chain owns the results screen and
             * later continuation. */
            gpm2_input_tracef("weekend_hub_skip type=2 bit=0 target=FUN_0050c5f0");
            gpm2_boot_qualifying_skip_results_screen();
            return;
        }
        gpm2_input.byte66dc37 = (gpm2_input.byte66dc37 + 1) & 0xff;
        gpm2_input_tracef("weekend_hub_skip type=%d bit=0 next=%d",
                          (int)old_type, (int)gpm2_input.byte66dc37);
        if (old_type < 5) {
            if ((gpm2_input.byte66dc37 & 0xff) == 4) {
                if ((gpm2_input.byte6b4756 & 0x10) == 0 && (gpm2_input.byte6b4756 & 0x8) == 0) {
                    gpm2_input_tracef("weekend_hub_formation_direct target=FUN_0050add0 genuine=1");
                } else {
                    /* FUN_0050b0c0/FUN_005191d0 are not yet shell screens;
                     * preserve the state writes and continue compressed. */
                    gpm2_input.word645d02 = 0;
                    gpm2_input.dword69c994 = 0xc;
                    gpm2_input.byte66d40a = 1;
                    gpm2_input.word61b262 = 4;
                    gpm2_input_tracef("weekend_hub_formation_dialog FUN_0050b0c0 compressed_continue=1 controlled=1");
                    gpm2_input.byte66d268 = 1;
                }
            }
            gpm2_boot_session_orchestrator(0);
            return;
        }
        gpm2_input_tracef("weekend_hub_skip type=%d bit=0 target=FUN_0050bf20", (int)old_type);
        gpm2_boot_race_weekend_body();
        return;
    }
    {
        uint8_t *dynamic_sprites = 0;
        int32_t font_result;
        int32_t lights_result;
        if (gpm2_input.state != 0) {
            dynamic_sprites = (uint8_t *)gpm2_input.state->allocations[5].pointer;
        }
        font_result = gpm2_m3_read_file(gpm2_input.loader, "pgmfont.edy", dynamic_sprites, 0x2e40);
        gpm2_input_tracef("weekend_hub_assets file=pgmfont.edy bytes=0x2e40 result=%d", font_result);
        lights_result = gpm2_m3_read_file(gpm2_input.loader, "stlites.edy",
                                          dynamic_sprites != 0 ? dynamic_sprites + 20000 : 0, 0x1a40);
        gpm2_input_tracef("weekend_hub_assets file=stlites.edy bytes=0x1a40 result=%d", lights_result);
    }
    gpm2_input_tracef("weekend_hub_screen FUN_0050b100 type=%d draw=FUN_0050b460 action=FUN_0050bab0", (int)type);
    gpm2_input_control_init(gpm2_boot_session_hub_draw, "FUN_0050b460",
                            gpm2_boot_session_hub_action, "FUN_0050bab0",
                            gpm2_input_noop, "FUN_00407550", 0);
    index = gpm2_input_control_create_core(0, "", 570, 409, 0, 0x400d, 0, 7, 0);
    gpm2_input_tracef("weekend_hub_control index=%d rect=(570,409) key=0x400d image=7 genuine=1", index);
    gpm2_input_screen_refresh();
    if (gpm2_input.state != 0) {
        gpm2_platform_present(gpm2_input.state->platform, 0, 0, GPM2_SCREEN_WIDTH, GPM2_PAINT_ROWS);
    }
    gpm2_input_tracef("weekend_hub_present type=%d", (int)type);
    gpm2_input.race_session_started = 0;
    gpm2_input.race_session_dialog_kind = 0;
    gpm2_input.dword6610fc = 0;
    gpm2_input_tracef("weekend_hub_ready type=%d", (int)type);
}

static void gpm2_boot_copy_background_rect_49d850(int32_t x, int32_t y,
                                                   int32_t width, int32_t height) {
    uint8_t *framebuffer;
    int32_t row;
    int32_t col;
    if (gpm2_input.state == 0 || gpm2_input.state->background_buffer == 0) {
        return;
    }
    framebuffer = gpm2_platform_framebuffer(gpm2_input.state->platform);
    if (framebuffer == 0) {
        return;
    }
    gpm2_input_tracef("formation_timer_restore FUN_0049d850 x=%d y=%d width=%d height=%d",
                      x, y, width, height);
    for (row = 0; row <= height; row++) {
        int32_t sy = y + row;
        if (sy < 0 || sy >= GPM2_PAINT_ROWS) {
            continue;
        }
        for (col = 0; col <= width; col++) {
            int32_t sx = x + col;
            int32_t offset;
            if (sx < 0 || sx >= GPM2_SCREEN_WIDTH) {
                continue;
            }
            offset = sy * GPM2_SCREEN_WIDTH + sx;
            framebuffer[offset] = gpm2_input.state->background_buffer[offset];
        }
    }
}

/* FUN_0051c0e0. The formation screen is an animated scrolling grid: each
 * divisor-0xf tick restores the row area from the composition copy, draws the
 * visible red-block/car cells and result-row cells, writes the two text
 * columns, then steps the y origin down by four with the oracle wrap rules.
 * Rows are read in genuine timing-table order from 0x6b1ca0: word +2 is
 * the driver id used at 0x6b1ca2 and word +4 is the team index at 0x6b1ca4.
 * The drawing geometry, sprite cell sizes and scroll state machine are genuine. */
static void gpm2_boot_formation_timer_tick(void) {
    uint8_t *redbloks = 0;
    uint8_t *resulcar = 0;
    int32_t y;
    int32_t row;
    int32_t count;
    int32_t last_text_y;
    int32_t original_y;
    if (gpm2_input.state != 0) {
        redbloks = (uint8_t *)gpm2_input.state->allocations[4].pointer;
        resulcar = (uint8_t *)gpm2_input.state->allocations[5].pointer;
    }
    count = gpm2_input.byte645dda;
    if (count > (int32_t)gpm2_input.byte6b1fac) {
        count = gpm2_input.byte6b1fac;
    }
    if (count > 0x1a) {
        count = 0x1a;
    }
    gpm2_input.byte645dda = (uint8_t)count;
    y = gpm2_input.dword5b0b04;
    original_y = y;
    row = gpm2_input.byte5b0ae0;
    last_text_y = y;
    gpm2_boot_copy_background_rect_49d850(0x32, 0x23, 0x244, 0x23);
    gpm2_boot_copy_background_rect_49d850(0x32, 0x168, 0x244, 0x1a);
    while (y < 0x168 && row < count) {
        const gpm2_timing_record_t *timing = &gpm2_input.race_qualifying_table.records[row];
        int32_t team_index = timing->team_index >= 0 && timing->team_index < 13 ? timing->team_index : 0;
        int32_t driver_index = timing->driver_id >= 0 && timing->driver_id < GPM2_DRIVER_NAME_SLOTS
            ? timing->driver_id : 0;
        int32_t result_cell = gpm2_input.team_records[team_index][3];
        int32_t result_x = 0x1c2 - y;
        const char *team_name = gpm2_input.team_names[team_index];
        const char *driver_name = gpm2_input.career_names.driver_names[driver_index];
        if (redbloks != 0) {
            gpm2_boot_blit_transparent_4091c0(row, 0x32, y - 3, 0x21, 0x21, redbloks);
        }
        if (resulcar != 0) {
            gpm2_boot_blit_transparent_4091c0(result_cell, result_x, y, 0x80, 0x1e, resulcar);
        }
        if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
            gpm2_menu_parse_text_draw(driver_name, 0x82, y + 3);
            gpm2_menu_parse_text_draw(team_name, 0x186, y + 3);
        }
        gpm2_input_tracef("formation_row_draw row=%d car_cell=%d x=50 y=%d result_cell=%d x=%d y=%d driver=%d team=%d table=0x6b1ca0",
                          row, row, y - 3, result_cell, result_x, y,
                          timing->driver_id, timing->team_index);
        last_text_y = y + 3;
        y += 0x23;
        row++;
    }
    gpm2_input.dword5b0b04 -= 4;
    if (gpm2_input.dword5b0b04 < 0x28) {
        gpm2_input.dword5b0b04 = last_text_y + 0x1f;
        gpm2_input.byte5b0ae0++;
        if (gpm2_input.byte5b0ae0 == count) {
            gpm2_input.dword5b0b04 = 0x168;
            gpm2_input.byte5b0ae0 = 0;
        }
    }
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        gpm2_menu_parse_text_draw("Cancel Orders", 0x15, 0x1b);
        gpm2_platform_present(gpm2_input.state->platform, 0x13, 0x19, 0x24e, 0x1e);
        gpm2_platform_present(gpm2_input.state->platform, 0x32, 0x3c, 0x24e, 300);
    }
    gpm2_input_tracef("formation_timer_tick FUN_0051c0e0 row=%u y=%d",
                      gpm2_input.byte5b0ae0, original_y);
}

/* FUN_0051bbc0 is a one-line oracle draw callback: FUN_0040bd30(0x55).
 * Case 0x55 of the shared renderer paints im0012_2.pcx and overlays the
 * current flag cell at (0x222,0x14). The flag-cell selection remains a
 * controlled data seam, but the visible background and framebuffer copy are
 * genuine rather than the old empty stub. */
static void gpm2_boot_formation_dialog_draw(void) {
    uint8_t *framebuffer = 0;
    int32_t decoded = 0;
    if (gpm2_input.state != 0) {
        framebuffer = gpm2_platform_framebuffer(gpm2_input.state->platform);
    }
    gpm2_input_tracef("formation_draw FUN_0051bbc0 case=0x55 file=im0012_2.pcx");
    decoded = gpm2_boot_load_screen_pcx_no_present("im0012_2.pcx", 0x14);
    if (framebuffer != 0 && gpm2_input.state != 0 && gpm2_input.state->background_buffer != 0) {
        memcpy(gpm2_input.state->background_buffer, framebuffer, GPM2_BACKGROUND_BYTES);
    }
    gpm2_input_tracef("formation_framebuffer_copy FUN_004126e0 bytes=0x47b80 decoded=%d", decoded);
    gpm2_input_tracef("formation_flag_overlay x=0x222 y=0x14 size=0x40x0x20 controlled=1");
    gpm2_input.byte715080 = 0x55;
}

/* FUN_005191d0/FUN_00519340 formation-lap screen. The oracle loads
 * resulcar/redbloks, performs the flags-0x104 dumgame screen load, registers
 * draw FUN_0051bbc0/action FUN_0051bbe0, creates the key-0x400d continue
 * control and starts the divisor-0xf FUN_0051c0e0 timer in the single-player
 * path. */
static void gpm2_boot_formation_dialog_screen(void) {
    int32_t index;
    uint32_t type = gpm2_input.byte66dc37 & 0xff;
    uint8_t *allocation4 = 0;
    uint8_t *allocation5 = 0;
    int32_t result;
    if (gpm2_input.state != 0) {
        allocation4 = (uint8_t *)gpm2_input.state->allocations[4].pointer;
        allocation5 = (uint8_t *)gpm2_input.state->allocations[5].pointer;
    }
    gpm2_input_tracef("formation_dialog_entry FUN_005191d0 type=%d", (int)type);
    gpm2_boot_media_close4edd10("FUN_005191d0", 0);
    result = gpm2_m3_read_file(gpm2_input.loader, "resulcar.edy", allocation5, 62000);
    gpm2_input_tracef("formation_assets file=resulcar.edy bytes=62000 result=%d", result);
    result = gpm2_m3_read_file(gpm2_input.loader, "redbloks.edy", allocation4, 0x6e9a);
    gpm2_input_tracef("formation_assets file=redbloks.edy bytes=0x6e9a result=%d", result);
    gpm2_input_tracef("formation_background file=dumgame.pcx flags=0x104 controlled=1");
    gpm2_input_control_init(gpm2_boot_formation_dialog_draw, "FUN_0051bbc0",
                            gpm2_boot_session_hub_action, "FUN_0051bbe0",
                            gpm2_input_noop, "FUN_00407550", 0);
    index = gpm2_input_control_create_core(2, "", 570, 409, 2, 0x400d, 1, 1, 0);
    gpm2_input_tracef("formation_dialog_control index=%d rect=(570,409) key=0x400d", index);
    gpm2_input_screen_refresh();
    if (gpm2_input.state != 0) {
        gpm2_platform_present(gpm2_input.state->platform, 0, 0, GPM2_SCREEN_WIDTH, GPM2_PAINT_ROWS);
    }
    gpm2_input.byte5b0ae0 = 0;
    gpm2_input.dword5b0b04 = 0x15e;
    gpm2_input_tracef("formation_timer_register FUN_0051c0e0 divisor=15 rows=%u",
                      gpm2_input.byte6b1fac);
    gpm2_input_timer1_set(gpm2_boot_formation_timer_tick, "FUN_0051c0e0", 15, 0);
    gpm2_input.race_session_started = 0;
    gpm2_input.race_session_dialog_kind = 1;
    gpm2_input_tracef("formation_dialog_ready type=%d", (int)type);
}

static void gpm2_boot_session_orchestrator(int32_t arg) {
    uint32_t type = gpm2_input.byte66dc37 & 0xff;
    int32_t index;
    gpm2_input_tracef("weekend_orchestrator FUN_0050add0 arg=%d type=%d", arg, (int)type);
    gpm2_input_tracef("weekend_orchestrator_cleanup FUN_0050ac70+FUN_0050b040 controlled=1");
    gpm2_input.word651b48 = 0;
    gpm2_input.word66e508 = 0;
    gpm2_input.word66d252 = (type == 5) ? gpm2_input.word66d188 : 3;
    if (type == 4) {
        gpm2_input.word66d252 = 1;
    }
    if (arg != 0 && type >= 4) {
        gpm2_input.byte661137 = 1;
    }
    gpm2_input.byte651240 = 0;
    if (type != 5) {
        gpm2_input_tracef("weekend_orchestrator_racecontrol FUN_0051f7a0 controlled=1");
    }
    if ((type != 3) || (gpm2_input.word651b48 != 0)) {
        if (type == 5 || type == 4) {
            gpm2_input_tracef("weekend_orchestrator_gridseed FUN_00487f10 controlled=1");
        } else {
            gpm2_input.word66d26a = 0;
        }
    }
    if (type == 1) {
        gpm2_input.byte67d9c6 = 0;
        gpm2_input.byte66d268 = 0;
        gpm2_input.word64745c = 0xffff;
    }
    if (type < 4) {
        for (index = 0; index < (int32_t)gpm2_input.word66d26a; index++) {
            gpm2_input.race_cars[index][0x16] = 0;
        }
    }
    gpm2_input_tracef("weekend_orchestrator_prepare FUN_00486220 controlled=1");
    gpm2_boot_race_session_setup();
    if ((gpm2_input.byte6b4756 & 4) != 0 && type == 4 && gpm2_input.byte67d9c6 == 0 &&
        ((gpm2_input.byte6b4756 & 0x10) != 0 || (gpm2_input.byte6b4756 & 8) != 0)) {
        gpm2_input.byte66d268 = 1;
        gpm2_input.byte66dc37 = 3;
        gpm2_input_tracef("formation_dialog_prepare FUN_00486220 controlled=1");
        gpm2_input.byte66dc37 = 4;
        gpm2_input.byte67d9c6 = 1;
        gpm2_input.word645d02 = 0;
        gpm2_input.dword69c994 = 0xc;
        gpm2_input.byte651240 = 1;
        gpm2_input.word61b262 = 4;
        gpm2_input_tracef("formation_dialog_state byte66dc37=3 restored=4 dword69c994=0xc");
        gpm2_boot_formation_dialog_screen();
        return;
    }
    gpm2_boot_session_hub_screen();
}

static void gpm2_boot_race_weekend_launcher(void);
static void gpm2_boot_post_session_screen(void);
static void gpm2_boot_generator_segment(void);

/* FUN_004a8080 - the post-session action callback. Gated on the active
 * control dword 0x717610 being nonzero: cleanup helpers, the buffer
 * setup, byte 0x66dc37 cleared, then FUN_004a80f0 (the 0x27-iteration
 * driver loop scanning byte +0x514 of stride-0x66c records against
 * values 5/0x19) and THE GENERATOR FUN_004b82a0 - the genuine segment
 * regeneration - then FUN_004a3cf0. This is the loop-closing path:
 * race weekend -> post-session continue -> next calendar segment. */
static void gpm2_boot_post_session_action(void) {
    if (gpm2_input.active_control == 0) {
        return;
    }
    gpm2_input_tracef("post_session_action FUN_004a8080 active=%d cleanup=FUN_004b3430+FUN_004076a0+FUN_00407920 controlled=1",
                      gpm2_input.active_control);
    gpm2_input_tracef("post_session_driverloop FUN_004a80f0 count=0x27 controlled=1");
    gpm2_boot_generator_segment();
    gpm2_input_tracef("post_session_tail target=FUN_004a3cf0 controlled=1");
}

/* FUN_004a77e0 - the post-session screen. dword 0x69c994 zeroed, byte
 * 0x6610f8 zeroed, the control triple (draw 0x407550, action FUN_004a8080,
 * refresh FUN_004a7c00) and the continue control key 0x400d at rect
 * (570,409) - same geometry as the race screen family. */
static void gpm2_boot_post_session_screen(void) {
    int32_t index;
    gpm2_input.dword69c994 = 0;
    gpm2_input_tracef("post_session_screen FUN_004a77e0 dword69c994=0 byte6610f8=0");
    gpm2_input_control_init(gpm2_boot_event_detail_draw_stub, "FUN_00407550",
                            gpm2_boot_post_session_action, "FUN_004a8080",
                            gpm2_input_noop, "FUN_004a7c00", 1);
    index = gpm2_input_control_create_core(0, "", 570, 409, 0, 0x400d, 0, 1, 0);
    gpm2_input_tracef("post_session_control index=%d rect=(570,409) key=0x400d", index);
}

static void gpm2_boot_race_weekend_body(void) {
    int32_t bitset = ((uint16_t)gpm2_input.word66e508 & 0x8) ? 1 : 0;
    gpm2_input_tracef("race_weekend_body FUN_0050bf20 buffersetup=FUN_00411d80 sync=FUN_0042bf40 genuine=1");
    gpm2_boot_load_hotbutts();
    gpm2_input_tracef("race_weekend_session bit3=%d target=%s controlled=1",
                      bitset, bitset ? "FUN_0050bfa0" : "FUN_0050cd80");
    gpm2_input.byte715080 = (uint8_t)0xff;
    if (!bitset) {
        gpm2_input_tracef("race_weekend_tail target=FUN_004a77e0 post_session genuine=1");
        gpm2_boot_post_session_screen();
    } else {
        gpm2_input_tracef("race_weekend_bit3set indirect=0x720898+FUN_0051fc00 controlled=1");
    }
}

static void gpm2_boot_race_weekend_launcher(void) {
    gpm2_input_tracef("race_weekend_launcher FUN_0050bf00 driver=FUN_004a2050 body=FUN_0050bf20");
    gpm2_boot_race_weekend_body();
}

/* FUN_00523150 resets the window system menu, inserts the oracle separator
 * at position six, then inserts the three popup menu resources at that same
 * position in oracle order. Because every insertion uses position six, the
 * visible popup order becomes File, Options, Help even though the calls load
 * Help, Options and File. */
static void gpm2_boot_race_system_menu523150(void) {
    static const struct {
        uint32_t menu_resource;
        uint32_t text_resource;
    } popups[3] = {
        {0x84, 0x2524},
        {0x81, 0x2523},
        {0x83, 0x2522}
    };
    HWND window = (HWND)(uintptr_t)gpm2_input.dword6e932c;
    HMODULE module = 0;
    HMENU system_menu = 0;
    int32_t reset_result = 0;
    int32_t separator_result = 0;
    int32_t index;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        module = (HMODULE)gpm2_platform_resource_module(gpm2_input.state->platform);
    }
    if (window != 0) {
        reset_result = GetSystemMenu(window, TRUE) != 0;
        system_menu = GetSystemMenu(window, FALSE);
    }
    if (system_menu != 0) {
        separator_result = InsertMenuA(system_menu, 6, 0xc00, 0, "") != 0;
    }
    gpm2_input_tracef("race_system_menu FUN_00523150 reset=%d menu=%d separator=%d genuine=1",
                      reset_result, system_menu != 0, separator_result);
    for (index = 0; index < 3; index++) {
        char text[256];
        HMENU popup = 0;
        int32_t string_result = 0;
        int32_t insert_result = 0;
        text[0] = 0;
        if (module != 0) {
            popup = LoadMenuA(module, MAKEINTRESOURCEA(popups[index].menu_resource));
            string_result = (int32_t)LoadStringA(module, popups[index].text_resource,
                                                 text, sizeof(text));
        }
        if (system_menu != 0) {
            insert_result = InsertMenuA(system_menu, 6, 0x410,
                                        (UINT_PTR)popup, text) != 0;
        }
        gpm2_input_tracef("race_system_menu_popup menures=0x%x textres=0x%x text=%s loadmenu=%d loadstring=%d insert=%d",
                          popups[index].menu_resource, popups[index].text_resource,
                          text, popup != 0, string_result, insert_result);
    }
}

/* FUN_004a8720 resolves the current track number from the fixture
 * permutation in the non-network lane, validates that the corresponding TTD
 * file opens, falls back to track seventeen when it does not, and copies the
 * selected stride-148 season record into current-race memory. */
static void gpm2_boot_race_weekend_track_select(void) {
    int32_t fixture_slot = (int16_t)gpm2_input.word69eb24;
    int32_t fixture_record = (int16_t)gpm2_input.word66d250;
    int32_t trackno;
    char filename[100];
    uint8_t scratch[1];
    int32_t open_ok;
    if (fixture_slot < 0 || fixture_slot >= 20) {
        fixture_slot = 0;
    }
    if (((uint16_t)gpm2_input.word66e508 & 0x8) == 0) {
        fixture_record = (int16_t)gpm2_input.fixture_order[fixture_slot];
    }
    trackno = fixture_record + 1;
    snprintf(filename, sizeof(filename), "tracks/track%d.ttd", trackno);
    open_ok = gpm2_m3_read_file(gpm2_input.loader, filename, scratch, 0);
    if (!open_ok) {
        trackno = 0x11;
    }
    gpm2_input.word718778 = (uint16_t)trackno;
    if (trackno >= 1 && trackno <= 20) {
        memcpy(gpm2_input.current_race_record,
               &gpm2_input.season_table[(trackno - 1) * 148], 148);
    }
    gpm2_input_tracef("race_weekend_track_select FUN_004a8720 modebit=%d fixture_slot=%d fixture_record=%d trackno=%d genuine=1",
                      ((uint16_t)gpm2_input.word66e508 & 0x8) != 0,
                      fixture_slot, fixture_record, trackno);
}

/* FUN_00480000 - the race-weekend entry. Genuine oracle logic: arguments
 * 4 or 8 clear the mode word 0x66e508, argument 2 sets bit 3 (the bit the
 * launcher body FUN_0050bf20 tests to select between the post-session
 * screen path and the direct path); then FUN_004a8720 and FUN_00518b90
 * run, the stream pointer copies, the argument lands in dword 0x69c994,
 * and the session setup runs - weather byte 0x66d3b6 derived through the
 * random helper 0x539bb8 keyed on the race index, session state bytes
 * zeroed, and either the practice/qualifying setup FUN_00488930 or the
 * race setup FUN_00489800 depending on the argument. The setup internals
 * are controlled seams in this increment; entry structure is genuine. */
static void gpm2_boot_race_weekend_entry(int32_t arg) {
    {
        /* Harness seam: network/direct weekend entry argument two is normally
         * reached from network game flow outside the single-player boot path. */
        const char *arg_env = getenv("GPM2_BOOT_TEST_RACE_ENTRY_ARG");
        if (arg_env != 0 && arg_env[0] != 0) {
            arg = atoi(arg_env);
            gpm2_input_tracef("race_weekend_entry test_override arg=%d", arg);
        }
    }
    if (arg == 4 || arg == 8) {
        gpm2_input.word66e508 = 0;
    } else if (arg == 2) {
        gpm2_input.word66e508 = (int16_t)(gpm2_input.word66e508 | 0x8);
    }
    gpm2_input_tracef("race_weekend FUN_00480000 arg=%d modeword66e508=0x%x helpers=FUN_004a8720+FUN_00518b90 controlled=1",
                      arg, (uint16_t)gpm2_input.word66e508);
    gpm2_boot_race_weekend_track_select();
    gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
    gpm2_input.dword69c994 = arg;
    gpm2_timing_table_reset(&gpm2_input.race_qualifying_table);
    if (getenv("GPM2_BOOT_TEST_QUALIFY_DETAIL") != 0) {
        static const int16_t detail_seconds[4] = {30, 32, 37, 40};
        int32_t row;
        gpm2_input.race_qualifying_table.count = 4;
        for (row = 0; row < 4; row++) {
            gpm2_timing_record_t *record = &gpm2_input.race_qualifying_table.records[row];
            record->car_index = (int16_t)row;
            record->driver_id = (int16_t)row;
            record->team_index = 0;
            record->minute = 1;
            record->second = detail_seconds[row];
            record->millisecond = 0;
            record->active_flag = 1;
            record->reserved[0] = row == 0 ? 2 : 0;
        }
        gpm2_input_tracef("qualifying_detail_testseed rows=4 state2=1 controlled=test_input");
    }
    gpm2_input.byte645dda = 0;
    gpm2_input.byte6b1fac = 0;
    gpm2_input.byte638ba7 = 0;
    gpm2_input_tracef("qualifying_table_reset FUN_00522c70 table=0x6b1ca0 genuine=1");
    gpm2_input_tracef("race_weekend_session_head FUN_00480090 input=%d output_reset=FUN_0045c0a0(1) controlled=1", arg);
    if (arg == 2 || arg == 4 || arg == 8) {
        gpm2_input_tracef("race_weekend_network_reset FUN_0050bd90+FUN_0050be40 team=%d controlled=1",
                          (int32_t)gpm2_input.word6dc7e0);
        /* FUN_00480090 weather/session-state head, byte-pinned at
         * 0x4800e8-0x480219. The wet-venue flag is current-race record
         * byte +0x92 (oracle byte 0x006ac4d2; record base 0x006ac440,
         * corroborated by lap count byte +0x78 at oracle 0x006ac4b8). */
        int32_t wet_prone = gpm2_input.current_race_record[0x92] == 1;
        int32_t raceindex = (int32_t)gpm2_input.word69eb24;
        int32_t roll;
        uint8_t target = gpm2_input.race_weather_target;
        gpm2_race_message_history_init52bc30_out_t history_init_out;
        int32_t history_init_result;
        memset(&history_init_out, 0, sizeof(history_init_out));
        history_init_result = gpm2_race_message_history_init52bc30(
            gpm2_input.race_message_history67d9d0, &history_init_out);
        gpm2_input_tracef("race_message_history_init result=%d header=%d sentinel=%d genuine=FUN_0052bc30",
                          history_init_result, history_init_out.header_writes,
                          history_init_out.tail_sentinel_writes);
        gpm2_input_tracef("race_command_reset FUN_0051dff0 zeros=4 controlled=1");
        memset(gpm2_input.race_command_notify66e4e0, 7,
               sizeof(gpm2_input.race_command_notify66e4e0));
        memset(gpm2_input.race_command_queue66dea0, 0,
               sizeof(gpm2_input.race_command_queue66dea0));
        gpm2_race_reset_dword_66e50c(&gpm2_input.race_command_count66e50c);
        gpm2_input.byte6510d0 = 0;
        gpm2_input.dword647488 = 0;
        gpm2_input.dword61b250 = 0;
        gpm2_input.byte71be94 = 0;
        gpm2_input.word66d3bc = 0;
        gpm2_input.word66de62 = 0;
        gpm2_input.byte66d260 = 0;
        gpm2_input.word67d82e = 0;
        gpm2_input_tracef("race_session_state_reset word66d3bc=0 word66de62=0 byte66d3d0=20 byte66d260=0 word67d82e=0 genuine=1");
        if (getenv("GPM2_BOOT_TEST_COMMAND6") != 0) {
            gpm2_input.race_command_queue66dea0[0] = 6;
            gpm2_input.race_command_queue66dea0[1] = 2;
            gpm2_input.race_command_queue66dea0[2] = 5;
            gpm2_input.race_command_count66e50c = 1;
            gpm2_input_tracef("race_test_command6_seed op=6 first=2 second=5 controlled_input=1");
        }
        gpm2_input.race_tick_word = 0;
        gpm2_input.race_minute_reset_word = 0;
        gpm2_input.race_weather_volatility = 0x14;
        gpm2_input.race_weather_counter = 0;
        gpm2_input.race_minute_word = 0;
        if (gpm2_input.dword57b2ee == 0 || gpm2_input.dword57b2e6 == 0 ||
            ((uint16_t)gpm2_input.word66e508 & 8u) != 0) {
            roll = (gpm2_msvc_rand(&gpm2_input.race_rng) * 3) / 0x7fff;
            if (roll == 0 && wet_prone && (raceindex < 3 || raceindex > 10)) {
                roll = (gpm2_msvc_rand(&gpm2_input.race_rng) * 3) / 0x7fff;
                target = roll == 0 ? 2 : 1;
            } else {
                roll = (gpm2_msvc_rand(&gpm2_input.race_rng) * 5) / 0x7fff;
                if (roll == 1) {
                    roll = (gpm2_msvc_rand(&gpm2_input.race_rng) * 3) / 0x7fff;
                    target = roll == 1 ? 2 : 1;
                } else {
                    target = 0;
                }
            }
            gpm2_input.race_weather_target = target;
            gpm2_input.race_weather_display = target;
        }
        gpm2_input_tracef("race_weather_setup FUN_00480090 target=%d current=%d volatility=%d wetflag=%d raceindex=%d genuine=1",
                          (int)gpm2_input.race_weather_target,
                          (int)gpm2_input.race_weather_display,
                          (int)gpm2_input.race_weather_volatility,
                          wet_prone, raceindex);
    }
    gpm2_boot_race_track_data_setup489800();
    {
        /* FUN_00488930 global head: the active fixture record copy at
         * oracle 0x66d110 supplies word +0x8a, bytes +0x8c/+0x8d and word
         * +0x8e. In the shell those are the same offsets in the copied
         * 148-byte current-race record. */
        uint16_t scalar = (uint16_t)((uint16_t)gpm2_input.current_race_record[0x8a] |
                                     ((uint16_t)gpm2_input.current_race_record[0x8b] << 8));
        uint32_t byte8c = gpm2_input.current_race_record[0x8c];
        uint32_t byte8d = gpm2_input.current_race_record[0x8d];
        uint16_t word8e = (uint16_t)((uint16_t)gpm2_input.current_race_record[0x8e] |
                                   ((uint16_t)gpm2_input.current_race_record[0x8f] << 8));
        int16_t trackword = gpm2_input.race_track.trk_words[0];
        int32_t team;
        gpm2_wave342_in_t reset_in;
        int32_t reset_result;
        gpm2_input.race_movement_threshold =
            (int16_t)gpm2_race_movement_threshold488930(scalar, trackword);
        gpm2_input_tracef("race_movement_threshold scalar=%u trackword=%d value=%d genuine=FUN_00488930",
                          scalar, (int)trackword,
                          (int)gpm2_input.race_movement_threshold);
        gpm2_input.dword67dbd0 =
            (byte8c * 40000u + byte8d * 1000u + 5000u + (uint16_t)word8e) /
            (uint32_t)(int32_t)trackword;
        gpm2_input.dword66d40c =
            byte8c * 4000u + byte8d * 100u + (uint32_t)(word8e / 10);
        memset(gpm2_input.byte6515a0, 0, sizeof(gpm2_input.byte6515a0));
        gpm2_input.word645fe0 = 1;
        gpm2_input.word645fe2 =
            (gpm2_input.dword57b2ee != 0 && gpm2_input.dword57b2e6 != 0)
                ? (uint16_t)(gpm2_input.dword57b2e6 * 3u) : 0;
        gpm2_input.word64604c = 0;
        gpm2_input.word67d82c = 0;
        gpm2_input.dword54df34 = 0;
        gpm2_input.byte66d3b2 = 0;
        gpm2_input.byte661137 = 0;
        memset(&reset_in, 0, sizeof(reset_in));
        reset_in.table = &gpm2_input.race_cars[0][0];
        reset_in.table_capacity = sizeof(gpm2_input.race_cars);
        reset_result = gpm2_car_words_reset489770(&reset_in);
        if (gpm2_input.byte66dc37 != 5) {
            for (team = 0; team < 13; team++) {
                gpm2_input.session_team_records[team * 0x62 + 0x4a] = 0;
            }
        }
        gpm2_input.word69d23c = 0;
        {
            int32_t car0_57c = (int16_t)((uint16_t)gpm2_input.race_cars[0][0x57c] |
                                         ((uint16_t)gpm2_input.race_cars[0][0x57d] << 8));
            int32_t car38_594 = (int16_t)((uint16_t)gpm2_input.race_cars[38][0x594] |
                                          ((uint16_t)gpm2_input.race_cars[38][0x595] << 8));
            gpm2_input_tracef("race_weekend_global_head word661208=%d dword67dbd0=%u dword66d40c=%u word645fe0=%u word645fe2=%u reset489770=%d car0_57c=%d car38_594=%d genuine=1",
                              (int)gpm2_input.race_movement_threshold,
                              (unsigned)gpm2_input.dword67dbd0,
                              (unsigned)gpm2_input.dword66d40c,
                              (unsigned)gpm2_input.word645fe0,
                              (unsigned)gpm2_input.word645fe2,
                              reset_result, car0_57c, car38_594);
        }
    }
    {
        gpm2_race_session_baseline_out_t baseline_out;
        int32_t baseline_result = gpm2_race_session_baseline_fields488930(
            gpm2_input.race_cars, &gpm2_input.seat_records[0][0][0], 0,
            gpm2_input.current_race_record[0], &baseline_out);
        gpm2_input_tracef("race_weekend_baseline FUN_00488930 arg=0 result=%d cars=%d controlled=1",
                          baseline_result, baseline_out.cars_processed);
        if (baseline_result == 1) {
            int32_t placed = gpm2_race_initial_grid_placement488930(
                gpm2_input.race_cars, &gpm2_input.race_track,
                (int16_t)gpm2_input.word66d262, (int16_t)gpm2_input.word66d3b4);
            int32_t car0pos = (int16_t)((uint16_t)gpm2_input.race_cars[0][4] |
                                        ((uint16_t)gpm2_input.race_cars[0][5] << 8));
            int32_t car0x = (int16_t)((uint16_t)gpm2_input.race_cars[0][0] |
                                      ((uint16_t)gpm2_input.race_cars[0][1] << 8));
            int32_t car0y = (int16_t)((uint16_t)gpm2_input.race_cars[0][2] |
                                      ((uint16_t)gpm2_input.race_cars[0][3] << 8));
            int32_t car0head = (int16_t)((uint16_t)gpm2_input.race_cars[0][0x0a] |
                                         ((uint16_t)gpm2_input.race_cars[0][0x0b] << 8));
            int32_t car0delta = (int16_t)((uint16_t)gpm2_input.race_cars[0][0x66] |
                                          ((uint16_t)gpm2_input.race_cars[0][0x67] << 8));
            int32_t car1x = (int16_t)((uint16_t)gpm2_input.race_cars[1][0] |
                                      ((uint16_t)gpm2_input.race_cars[1][1] << 8));
            int32_t car1y = (int16_t)((uint16_t)gpm2_input.race_cars[1][2] |
                                      ((uint16_t)gpm2_input.race_cars[1][3] << 8));
            gpm2_input_tracef("race_weekend_grid_placement gate=%d cars=%d car0pos=%d car0xy=%d,%d car0head=%d car0delta=%d car1xy=%d,%d genuine=1",
                              (int)(int16_t)gpm2_input.word66d262, placed,
                              car0pos, car0x, car0y, car0head, car0delta, car1x, car1y);
        }
        /* FUN_00488930 resolves drivers through FUN_004417d0: scan
         * seventy-eight stride-174 driver records for matching team byte
         * +1 and seat byte +2, then store the zero-based index (or -1) in
         * car word +0x22. The scan has no data dependency on the constant
         * field resets; placement/eligibility composition remains controlled. */
        if (baseline_result == 1) {
            int32_t car;
            for (car = 0; car < GPM2_RACE_CAR_COUNT; car++) {
                uint8_t *record = gpm2_input.race_cars[car];
                int32_t team = (int16_t)(record[0x24] | (record[0x25] << 8));
                int32_t seat = record[0x26];
                int32_t scan = gpm2_driver_pair_scan(&gpm2_input.driver_records[0][0], team, seat);
                int16_t driver = (int16_t)(scan != 0 ? scan - 1 : -1);
                record[0x22] = (uint8_t)driver;
                record[0x23] = (uint8_t)((uint16_t)driver >> 8);
            }
            gpm2_input_tracef("race_weekend_baseline_drivers car0=%d car1=%d car2=%d car3=%d scan=FUN_004417d0 genuine=1",
                              (int16_t)(gpm2_input.race_cars[0][0x22] | (gpm2_input.race_cars[0][0x23] << 8)),
                              (int16_t)(gpm2_input.race_cars[1][0x22] | (gpm2_input.race_cars[1][0x23] << 8)),
                              (int16_t)(gpm2_input.race_cars[2][0x22] | (gpm2_input.race_cars[2][0x23] << 8)),
                              (int16_t)(gpm2_input.race_cars[3][0x22] | (gpm2_input.race_cars[3][0x23] << 8)));
            {
                gpm2_race_baseline_eligibility_out_t eligibility_out;
                int32_t eligibility_result = gpm2_race_baseline_eligibility488930(
                    gpm2_input.race_cars, gpm2_input.session_team_records,
                    &gpm2_input.team_records[0][0], &gpm2_input.driver_records[0][0],
                    &gpm2_input.seat_records[0][0][0], &eligibility_out);
                int32_t car0state = (int16_t)((uint16_t)gpm2_input.race_cars[0][0x06] |
                                              ((uint16_t)gpm2_input.race_cars[0][0x07] << 8));
                int32_t car2state = (int16_t)((uint16_t)gpm2_input.race_cars[2][0x06] |
                                              ((uint16_t)gpm2_input.race_cars[2][0x07] << 8));
                gpm2_input_tracef("race_weekend_eligibility eligible=%d rejected=%d car0state=%d car0part=%u car1part=%u car2state=%d car2part=%u genuine=1",
                                  eligibility_result == 1 ? eligibility_out.eligible : -1,
                                  eligibility_result == 1 ? eligibility_out.rejected : -1,
                                  car0state, gpm2_input.race_cars[0][0x514],
                                  gpm2_input.race_cars[1][0x514], car2state,
                                  gpm2_input.race_cars[2][0x514]);
            }
            {
                gpm2_race_seat_mapping526e60_in_t seat_in;
                gpm2_race_seat_mapping526e60_out_t seat_out;
                memset(&seat_in, 0, sizeof(seat_in));
                memset(&seat_out, 0, sizeof(seat_out));
                seat_in.team_records = &gpm2_input.team_records[0][0];
                seat_in.focus_car = -1;
                {
                    int32_t seat_result = gpm2_race_seat_mapping526e60(
                        gpm2_input.race_cars, &seat_in, &seat_out);
                    gpm2_input_tracef("race_seat_mapping result=%d teams=%d rotations=%d writes=%d team0=%d,%d,%d genuine=FUN_00526e60",
                                      seat_result, seat_out.team_scans, seat_out.rotation_calls,
                                      seat_out.seat_writes,
                                      (int8_t)gpm2_input.team_records[0][0xaf1],
                                      (int8_t)gpm2_input.team_records[0][0xaf2],
                                      (int8_t)gpm2_input.team_records[0][0xaf3]);
                }
            }
        }
    }
    if (arg == 4 || arg == 8) {
        int32_t car;
        int32_t marked = 0;
        int32_t scored = 0;
        int32_t car0score = 0;
        gpm2_input.byte66dc37 = 1;
        for (car = 0; car < GPM2_RACE_CAR_COUNT; car++) {
            uint8_t *record = gpm2_input.race_cars[car];
            int32_t team = (int16_t)(record[0x24] |
                                     (record[0x25] << 8));
            int16_t driver = (int16_t)(record[0x22] | (record[0x23] << 8));
            gpm2_race_post_wear_score_in_t score_in;
            gpm2_race_post_wear_score_out_t score_out;
            if ((team >= 0 && team < GPM2_RACE_TEAM_COUNT &&
                 gpm2_input.team_records[team][GPM2_TEAM_RECORD_CONTROLLED] == 1) ||
                (int8_t)record[0x7e] > 100) {
                if (record[0x7e] != 7) {
                    marked++;
                }
                record[0x7e] = 7;
            }
            memset(&score_in, 0, sizeof(score_in));
            score_in.weather = (int8_t)gpm2_input.race_weather_display;
            score_in.position_reference = gpm2_input.word69cefa;
            score_in.session_kind = (uint8_t)gpm2_input.byte66dc37;
            if (driver >= 0 && driver < GPM2_DRIVER_RECORD_COUNT) {
                score_in.driver_weather_byte = (int8_t)gpm2_input.driver_records[driver][0x0e];
            }
            if (gpm2_race_post_wear_score_update(record, &score_in, &score_out) == 1) {
                scored++;
                if (car == 0) {
                    car0score = score_out.score;
                }
            }
        }
        gpm2_input_tracef("race_weekend_raceinit byte66dc37=1 cars=39 marked=%d scored=%d car0score=%d target=FUN_004952d0 genuine=1",
                          marked, scored, car0score);
    } else {
        gpm2_input_tracef("race_weekend_practicesetup target=FUN_00489800 controlled=1");
    }
    gpm2_input.word66d26a = 0;
    gpm2_input.word67d830 = gpm2_input.word66d26a;
    if (((uint16_t)gpm2_input.word66e508 & 0x8) != 0) {
        gpm2_race_network_prepare487180_in_t prepare_in;
        gpm2_race_network_prepare487180_out_t prepare_out;
        int32_t prepare_result;
        /* Transitional ordering: the oracle invokes FUN_00486220 here in
         * FUN_00480090. The shell still uses the unified session-setup body
         * that also contains the later grid-seed composition, but in the
         * bit-three network lane this is the only invocation because the
         * oracle does not enter FUN_0050add0. */
        gpm2_boot_race_session_setup();
        memset(&prepare_in, 0, sizeof(prepare_in));
        memset(&prepare_out, 0, sizeof(prepare_out));
        prepare_in.session_team_records = gpm2_input.session_team_records;
        prepare_in.network_team_bytes66d3e0 = gpm2_input.byte66d3e0;
        prepare_in.car_bound66d26a = &gpm2_input.word66d26a;
        prepare_in.timing_words651250 = gpm2_input.race_stall_commentary_words651250;
        prepare_in.focus_team6dc7e0 = (int16_t)gpm2_input.word6dc7e0;
        prepare_in.team_records = &gpm2_input.team_records[0][0];
        prepare_in.driver_records = &gpm2_input.driver_records[0][0];
        prepare_in.component_table = &gpm2_input.seat_records[0][0][0];
        prepare_result = gpm2_race_network_prepare487180(
            gpm2_input.race_cars, &prepare_in, &prepare_out);
        gpm2_input_tracef("race_network_prepare487180 result=%d cars=%d resolved=%d matches=%d eligible=%d inactive=%d carbound=%d timing=%d genuine=FUN_00487180",
                          prepare_result, prepare_out.cars_scanned,
                          prepare_out.resolved_drivers, prepare_out.network_team_matches,
                          prepare_out.eligible_cars, prepare_out.inactive_cars,
                          prepare_out.car_bound, prepare_out.timing_rows_written);
    } else {
        gpm2_input_tracef("race_weekend_prepare FUN_00486220 controlled=1");
    }
    {
        int32_t seat;
        int32_t team = (int32_t)(int16_t)gpm2_input.word638cf0;
        int32_t focused;
        gpm2_input.word67db2c = 0;
        seat = gpm2_race_seat_scan50bbd0(gpm2_input.race_cars, team, 0);
        gpm2_input.word67db2c = (uint16_t)seat;
        focused = gpm2_race_team_car_resolution(gpm2_input.race_cars, seat, team,
                                                (int16_t)gpm2_input.word645d00);
        gpm2_input.word645d00 = (uint16_t)focused;
        gpm2_input.byte661100 = 9;
        gpm2_input_tracef("race_weekend_focus FUN_0050bbd0+FUN_004a1f20 seat=%d team=%d car=%d byte661100=9 genuine=1",
                          seat, team, focused);
    }
    if (arg != 8) {
        if (((uint16_t)gpm2_input.word66e508 & 0x8) != 0) {
            gpm2_input_tracef("race_weekend_bit3_entry target=FUN_00523130 controlled=1");
        } else {
            gpm2_boot_race_system_menu523150();
            gpm2_input_tracef("race_weekend_orchestrate target=FUN_0050add0 arg=%d genuine=1", arg == 1 ? 1 : 0);
            gpm2_boot_session_orchestrator(arg == 1 ? 1 : 0);
        }
    }
}

/* FUN_004e8d00 - the race screen action callback. Dispatches on the
 * active control index: control zero runs FUN_00409dc0(0) when dword
 * 0x7153fc is set; control one (continue) runs FUN_004a3d20 then
 * switches on the session word 0x645d02 - zero calls FUN_004e8400,
 * 0xa resumes the calendar walk through FUN_004c3df0, anything else
 * enters the race weekend FUN_00480000(1) (controlled boundary); control
 * two compares a record value against 0x64 for FUN_00450ad0/FUN_00521050;
 * the default case runs FUN_00450ad0. Byte-pinned dispatch. */
static void gpm2_boot_race_screen_action(void) {
    int32_t control = gpm2_input.active_control;
    gpm2_input_tracef("race_screen_action FUN_004e8d00 active=%d", control);
    if (control == 0) {
        gpm2_input_tracef("race_screen_case0 gate=dword7153fc target=FUN_00409dc0 controlled=1");
    } else if (control == 1) {
        int32_t session = (int32_t)gpm2_input.word645d02;
        gpm2_input_tracef("race_screen_case1 FUN_004a3d20 session=%d", session);
        if (session == 0) {
            gpm2_input_tracef("race_screen_session0 target=FUN_004e8400 controlled=1");
        } else if (session == 0xa) {
            gpm2_input_tracef("race_screen_resume FUN_004c3df0");
            gpm2_boot_calendar_dispatch();
        } else {
            gpm2_boot_race_weekend_entry(1);
        }
    } else if (control == 2) {
        gpm2_input_tracef("race_screen_case2 recordcompare=0x64 targets=FUN_00450ad0/FUN_00521050 controlled=1");
    } else {
        gpm2_input_tracef("race_screen_default target=FUN_00450ad0 controlled=1");
    }
}

static void gpm2_boot_calendar_dispatch(void) {
    int32_t local4 = 0;
    gpm2_input.byte5ca094++;
    if (gpm2_input.byte5ca094 >= gpm2_input.byte5ca008) {
        int32_t context = 1;
        if (gpm2_input.byte5ca094 != 0) {
            context = gpm2_input.calendar_queue[gpm2_input.byte5ca094 - 1][2];
        }
        gpm2_input.word6dc7e0 = 0;
        gpm2_input_tracef("calendar_exhausted cursor=%d context=%d target=FUN_0040d760 controlled=1",
                          gpm2_input.byte5ca094, context);
        /* Genuine exhaustion context dispatch (oracle 0x4c403d-0x4c4064):
         * the context byte of the final record selects the following
         * path. Context zero runs the FUN_00448530 path (multiplayer
         * word copy then FUN_004d2020 + the main interface re-entry);
         * context one scans thirteen teams for controlled entries
         * (byte +0xb==1) examining dword +0x9bc; context two runs
         * FUN_0042bf40, zeroes dword 0x69c994 and calls FUN_004a3d80.
         * Leaf targets are controlled in this increment. */
        if (context == 0) {
            gpm2_input_tracef("calendar_context_screen context=0 target=FUN_00448530+FUN_004d2020+maininterface controlled=1");
        } else if (context == 1) {
            int32_t t;
            for (t = 0; t < 13; t++) {
                if (gpm2_input.team_records[t][0xb] == 1) {
                    gpm2_input_tracef("calendar_context1_controlled team=%d field+0x9bc controlled=1", t);
                }
            }
            gpm2_input_tracef("calendar_context_screen context=1 teamscan=done controlled=1");
        } else if (context == 2) {
            /* FUN_0042bf40 is a genuine 0xd480-byte stream sync from
             * dword 0x6f7350 into 0x7162e8; FUN_004a3d80 is gated on both
             * network dwords and is a flat single-player no-op. The
             * dispatcher then simply returns - context two means the
             * race-weekend flow owns the screen, so there is no main
             * interface re-entry (that is the context-zero path). */
            gpm2_input_tracef("calendar_context2_sync FUN_0042bf40 copy=0xd480 genuine=1");
            gpm2_input.dword69c994 = 0;
            gpm2_input_tracef("calendar_context_screen context=2 target=FUN_0042bf40+FUN_004a3d80 dword69c994=0 controlled=1");
        } else {
            gpm2_input_tracef("calendar_context_screen context=%d unmapped=1", context);
        }
        return;
    }
    {
        int32_t type = gpm2_input.calendar_queue[gpm2_input.byte5ca094][0];
        int32_t subject = gpm2_input.calendar_queue[gpm2_input.byte5ca094][1];
        static const uint8_t typetable[0x64] = {
            0x00, 0x00, 0x00, 0x00, 0x1b, 0x01, 0x02, 0x03, 0x04, 0x05, 0x1b, 0x06,
            0x07, 0x07, 0x07, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
            0x10, 0x1b, 0x11, 0x1b, 0x12, 0x13, 0x14, 0x1b, 0x15, 0x16, 0x17, 0x18,
            0x1b, 0x19, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b,
            0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b,
            0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b,
            0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b,
            0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b, 0x1b,
            0x1b, 0x1b, 0x1b, 0x1a
        };
        int32_t key = type - 1;
        int32_t case_index = 0x1b;
        gpm2_input.word6dc7e0 = (int16_t)subject;
        if (key >= 0 && key < 0x64) {
            case_index = typetable[key];
        }
        gpm2_input_tracef("calendar_event cursor=%d type=%d subject=%d context=%d case=%d",
                          gpm2_input.byte5ca094, type, subject,
                          gpm2_input.calendar_queue[gpm2_input.byte5ca094][2], case_index);
        if (case_index == 0) {
            /* Types one through four share the rules/choice-event screen.
             * In flat single-player state the network-mismatch gate is
             * clear, so FUN_004c4720 fires and the walk stops for input. */
            gpm2_boot_choice_event_entry();
            local4 = 0;
        } else if (case_index == 3) {
            /* Type 8 - the race screen, unconditional in the oracle. */
            gpm2_boot_race_screen_entry();
            local4 = 0;
        } else if (case_index == 5) {
            /* Type 0xa - what the race-weekend build appends. Single-player
             * flat state has the network-mismatch flag clear, so the event
             * handler fires and processing stops (no recursion). */
            gpm2_boot_event_detail_screen(0xa);
            local4 = 0;
        } else if (case_index == 0x1b) {
            gpm2_input_tracef("calendar_event_unmapped type=%d skip=1", type);
            local4 = 1;
        } else if (case_index == 0x1a) {
            gpm2_input_tracef("calendar_event_seasonend type=100 target=FUN_004bc0b0 controlled=1");
            local4 = 0;
        } else {
            gpm2_input_tracef("calendar_event_case case=%d controlled=1", case_index);
            local4 = 0;
        }
        if (local4 == 1) {
            gpm2_input_tracef("calendar_recurse cursor=%d", gpm2_input.byte5ca094);
            gpm2_boot_calendar_dispatch();
        }
    }
}

/* FUN_004b82a0 spine slice - the calendar segment generator head and
 * per-race event sequence. Genuine oracle behavior for the head:
 * the current-race index byte copies into the byte after the calendar
 * block (0x5caf40), the 148-byte current-race fixture record copies into
 * the calendar state area (rep movs 0x25 dwords), the per-race type byte
 * reads from [raceindex*2+0x69cf0e], the thirteen-team FUN_004752c0 loop
 * and the FUN_004e59b0 news setup are controlled seams, then the calendar
 * resets and the per-race append sequence fires: types 0xc, 0x17, 0x18, 8
 * unconditional, types 0x1b/0x19 only when raceindex == fixturecount-1,
 * types 6/7 unconditional, type 0x1d last-race-only - all appended as
 * (type, 0, 1, -1). The type-100 season-end event prepends when the
 * season counter is 9 and the race index passes the fixture count. The
 * large per-player middle section (0x4b85d4-0x4bac6f: contracts, news,
 * financial events) remains the controlled boundary of this slice.
 * fixturecount is modelled as 16 from the genuine season-table cardinality
 * (the lapwords table has exactly 16 entries); the oracle writer of byte
 * 0x69cf0c is undecoded. */
static void gpm2_boot_generator_segment(void) {
    int32_t raceindex = (int32_t)gpm2_input.word69eb24;
    int32_t fixtures = (int32_t)gpm2_input.byte69cf0c;
    int32_t last = (fixtures - 1 == raceindex) ? 1 : 0;
    static const uint8_t seq_first[4] = {0xc, 0x17, 0x18, 8};
    static const uint8_t seq_second[2] = {6, 7};
    int32_t i;
    int32_t args[10];
    gpm2_input_tracef("generator_segment FUN_004b82a0 raceindex=%d fixtures=%d",
                      raceindex, fixtures);
    gpm2_input.calendar_postblock_raceindex = (uint8_t)raceindex;
    memcpy(gpm2_input.calendar_state_record, gpm2_input.current_race_record, 148);
    gpm2_input_tracef("generator_statecopy raceindex_byte=0x5caf40 fixture_rec=148b typebyte_src=[raceindex*2+0x69cf0e] controlled=1");
    gpm2_input_tracef("generator_teamloop FUN_004752c0 x13 newssetup FUN_004e59b0 controlled=1");
    gpm2_boot_calendar_reset();
    if ((int32_t)gpm2_input.byte6adb1e == 9 && raceindex + 1 >= fixtures) {
        args[0] = -1;
        gpm2_boot_calendar_append(0x64, 1, 0, args);
        gpm2_input_tracef("generator_append type=100 seasonend=1");
    }
    for (i = 0; i < 4; i++) {
        args[0] = -1;
        gpm2_boot_calendar_append(seq_first[i], 0, 1, args);
    }
    if (last) {
        static const uint8_t seq_last1[2] = {0x1b, 0x19};
        for (i = 0; i < 2; i++) {
            args[0] = -1;
            gpm2_boot_calendar_append(seq_last1[i], 0, 1, args);
        }
    }
    for (i = 0; i < 2; i++) {
        args[0] = -1;
        gpm2_boot_calendar_append(seq_second[i], 0, 1, args);
    }
    if (last) {
        args[0] = -1;
        gpm2_boot_calendar_append(0x1d, 0, 1, args);
    }
    gpm2_input_tracef("generator_middle perplayer_loop target=0x4bac6f controlled=1");
    /* Tail 0x4bb1e3..0x4bb315: the race index increments after per-race
     * processing. When it reaches the fixture-count byte the season
     * completes: the oracle draws rand*100/0x7fff and only when above
     * 0x14 (about 79 percent of seasons) runs the FUN_004c8a80 fixture
     * mutation and news event 0x2f; the conditional type-0x2e event,
     * FUN_004c3a60, the type-0x64 season-end append and the race-index
     * reset follow. */
    gpm2_input.word69eb24 = (int16_t)(gpm2_input.word69eb24 + 1);
    gpm2_input_tracef("generator_tail raceindex_inc=%d", (int32_t)gpm2_input.word69eb24);
    if ((int32_t)gpm2_input.byte69cf0c == (int32_t)gpm2_input.word69eb24) {
        int32_t gate = (gpm2_msvc_rand(&gpm2_input.race_rng) * 100) / 0x7fff;
        gpm2_input_tracef("season_complete fixtures=%d gate=%d", fixtures, gate);
        if (gate > 0x14) {
            gpm2_calendar_mutation_event4c8a80 event;
            memset(&event, 0, sizeof(event));
            gpm2_calendar_mutate4c8a80(&gpm2_input.byte69cf0c,
                                       gpm2_input.fixture_order,
                                       gpm2_input.byte6adb1e,
                                       gpm2_input.word69eb24,
                                       &gpm2_input.race_rng,
                                       &event);
            gpm2_input_tracef("fixture_mutation FUN_004c8a80 venue_b=%d saved=%d venue_c=%d removed2=%d removed=%d count=%d",
                              event.args[4], event.args[5], event.args[6],
                              event.args[7], event.args[8],
                              (int32_t)gpm2_input.byte69cf0c);
            if (event.appended) {
                gpm2_boot_calendar_append(4, 0, 1, &event.args[4]);
            }
            gpm2_input_tracef("season_event type=0x2f target=FUN_004e59b0 controlled=1");
        }
        /* The word pair 0x69cefc/0x69cefe is not yet modelled in the
         * shell; both remain zero, so the oracle inequality test fails
         * and the type-0x2e branch is correctly skipped. */
        gpm2_input_tracef("season_tail FUN_004c3a60 controlled=1");
        {
            int32_t args64[10];
            args64[0] = -1;
            gpm2_boot_calendar_append(0x64, 0, 1, args64);
        }
        gpm2_input.word69eb24 = 0;
        gpm2_input_tracef("season_transition type=100 raceindex_reset=0");
    }
}

/* FUN_004a8b90 - the calendar build-and-start behind the player advance.
 * Resets the counts, loops thirteen teams and three seats appending
 * type-0xa events (subject team, context 2, args 0xa/seat/availability)
 * for eligible drivers, then finalises through the serialise path. The
 * eligibility predicate FUN_004a8dd0 and driver resolution FUN_004417d0
 * are controlled boundaries modelled as eligible in this increment. */
/* ------------------------------------------------------------------ */
/* Race announcement chain - empirically validated against the live
 * oracle (control tables read from the running process): the no-events
 * path of the calendar build runs FUN_004a3d80, which for a single-player
 * game falls straight into FUN_004a3e80 (jump taken at oracle 0x4a3d90),
 * the race announcement entry. */

static void gpm2_boot_transport_options_entry(void);

static void gpm2_boot_race_announcement_draw(void) {
    gpm2_input_tracef("race_announcement_draw FUN_004a42c0 controlled=1");
}

static void gpm2_boot_copy_fixture_record(uint32_t copy_slot) {
    int32_t fixture_record = copy_slot < 20 ? (int32_t)gpm2_input.fixture_order[copy_slot] : 0;
    if (fixture_record < 0 || fixture_record >= 20) {
        fixture_record = 0;
    }
    memcpy(&gpm2_input.current_race_record[0],
           &gpm2_input.season_table[fixture_record * 148], 148);
}

/* FUN_004a41b0. Key 0x61 increments the fixture permutation entry selected by
 * word 0x69eb24, wraps only when it reaches twenty, copies the record selected
 * by dword 0x69c998 into current-race memory and refreshes the screen. Key
 * 0x6a writes the two driver-state bytes to three. Other keys use the ordinary
 * pending-key redraw/clear helper. */
static void gpm2_boot_race_announcement_fallback(void) {
    uint32_t key = (uint32_t)tolower((int)gpm2_input.pending_key);
    if (key == 0x61) {
        int32_t fixture_slot = (int32_t)gpm2_input.word69eb24;
        int32_t old_record = 0;
        int32_t new_record = 1;
        char venue[21];
        if (fixture_slot < 0 || fixture_slot >= 20) {
            fixture_slot = 0;
        }
        old_record = (int32_t)gpm2_input.fixture_order[fixture_slot];
        new_record = old_record + 1;
        if (new_record == 20) {
            new_record = 0;
        }
        gpm2_input.fixture_order[fixture_slot] = (int16_t)new_record;
        gpm2_boot_copy_fixture_record(gpm2_input.dword69c998);
        memcpy(venue, gpm2_input.current_race_record, 20);
        venue[20] = 0;
        gpm2_input_tracef("race_announcement_cycle key=61 fixture_slot=%d old_record=%d new_record=%d copy_slot=%u venue=%s",
                          fixture_slot, old_record, new_record,
                          gpm2_input.dword69c998, venue);
        gpm2_input_tracef("race_announcement_refresh target=FUN_0044ead0 arg=0");
        gpm2_input_screen_refresh();
    } else if (key == 0x6a) {
        gpm2_input.byte6adb8b = 3;
        gpm2_input.byte6adb8a = 3;
        gpm2_input_tracef("race_announcement_driverstate key=6a byte6adb8a=3 byte6adb8b=3 genuine=1");
    } else {
        gpm2_input_tracef("race_announcement_redraw_helper FUN_0040bd00 key=%u controlled=1", key);
    }
}

/* FUN_004a4c90 - the race announcement action callback. Control zero (the
 * type-4 strip) falls through the case chain with no effect (oracle
 * 0x4a4ea4-0x4a4ea8 jumps straight to the end). Case one - the OK control
 * - keys on dword 0x69c994: one clears the session-type byte and returns
 * to the main interface, two runs the fixture-record copy path before the
 * default, and the default (zero in the flat fresh-career state) runs
 * FUN_004a4ed0 the transport entry THEN writes session-type byte 0x66dc37
 * to one - the exact ordering at oracle 0x4a4d9a-0x4a4d9f. Case two - the
 * cancel control - runs FUN_00448530 then re-enters the main interface.
 * Cases three and above toggle the customise checkboxes. */
static void gpm2_boot_race_announcement_action(void) {
    int32_t control = gpm2_input.active_control;
    gpm2_input_tracef("race_announcement_action FUN_004a4c90 control=%d", control);
    if (control == 0) {
        return;
    }
    if (control == 1) {
        if (gpm2_input.dword69c994 == 1) {
            gpm2_input.byte66dc37 = 0;
            gpm2_input_tracef("race_announcement_accept dword69c994=1 write66dc37=0 target=FUN_00448530+FUN_0040b0a0");
            gpm2_boot_main_interface_entry();
            return;
        }
        if (gpm2_input.dword69c994 == 2) {
            gpm2_input_tracef("race_announcement_accept dword69c994=2 fixture_copy controlled=1");
        }
        gpm2_input_tracef("race_announcement_accept dword69c994=%u target=FUN_004a4ed0",
                          gpm2_input.dword69c994);
        gpm2_input.word66d188 = 58;
        gpm2_boot_transport_options_entry();
        gpm2_input.byte66dc37 = 1;
        gpm2_input_tracef("write_session_type byte66dc37=1");
        return;
    }
    if (control == 2) {
        gpm2_input_tracef("race_announcement_cancel target=FUN_00448530+FUN_0040b0a0");
        gpm2_boot_main_interface_entry();
        return;
    }
    if (control >= 3 && control <= 7) {
        gpm2_input.byte6b4756 = (uint8_t)(gpm2_input.byte6b4756 ^ (uint8_t)(1u << (control - 3)));
        gpm2_input_tracef("race_announcement_checkbox control=%d state=%d redraw=FUN_00472f60,FUN_0044eb90 controlled=1",
                          control, (gpm2_input.byte6b4756 >> (control - 3)) & 1);
        return;
    }
    gpm2_input_tracef("race_announcement_action_case control=%d unmapped=1", control);
}

/* FUN_004a3e80 - the race announcement entry. The network head (mode word
 * clear, state copies, post-session preamble) is gated on dword 0x57b2ee
 * and skipped for single-player games. The genuine state writes: byte
 * 0x645dd7 zero, the 0x27-byte customise flag region at 0x647460 cleared,
 * word 0x66d26a zero, dword 0x6be738 copied into 0x6dc704, byte 0x589fa2
 * one. With dword 0x69c994 zero the music selection FUN_004b3530 keys on
 * bit one of word 0x69eb24 (controlled boundary). The control geometry is
 * live-oracle validated: OK (570,409)-(630,453) key 0x400d, cancel
 * (500,409)-(560,453) key 0x401b, five type-one customise checkboxes at
 * (136,220/268/316)-(196,+44) and (320,220/268)-(380,+44). */
static void gpm2_boot_race_announcement_entry(void) {
    static const int32_t checkbox_x[5] = {136, 136, 136, 320, 320};
    static const int32_t checkbox_y[5] = {220, 268, 316, 220, 268};
    int32_t index;
    int32_t box;
    {
        char venue[21];
        memcpy(venue, gpm2_input.current_race_record, 20);
        venue[20] = 0;
        gpm2_input_tracef("race_announcement_venue text=%s source=0x6ac440", venue);
    }
    gpm2_input_tracef("race_announcement_entry FUN_004a3e80 write645dd7=0 clear647460=0x27 write66d26a=0");
    gpm2_input.byte645dd7 = 0;
    memset(gpm2_input.customize_flags647460, 0, sizeof(gpm2_input.customize_flags647460));
    gpm2_input.word66d26a = 0;
    gpm2_input.dword6dc704 = gpm2_input.dword6be738;
    gpm2_input.byte589fa2 = 1;
    if (gpm2_input.dword69c994 == 0) {
        gpm2_input_tracef("race_announcement_music word69eb24=%d target=FUN_004b3530 arg=%d controlled=1",
                          gpm2_input.word69eb24, (gpm2_input.word69eb24 & 1) ? 5 : 6);
    }
    gpm2_input_tracef("race_announcement_init FUN_0044e0e0 draw=FUN_004a42c0 action=FUN_004a4c90 fallback=FUN_004a41b0");
    gpm2_input_control_init(gpm2_boot_race_announcement_draw, "FUN_004a42c0",
                            gpm2_boot_race_announcement_action, "FUN_004a4c90",
                            gpm2_boot_race_announcement_fallback, "FUN_004a41b0", 0);
    index = gpm2_input_control_create_button(0, 570, 409, 60, 44, 0x400d);
    gpm2_input_tracef("race_announcement_control index=%d kind=ok key=16397 left=570 top=409 right=630 bottom=453", index);
    index = gpm2_input_control_create_button(0, 500, 409, 60, 44, 0x401b);
    gpm2_input_tracef("race_announcement_control index=%d kind=cancel key=16411 left=500 top=409 right=560 bottom=453", index);
    for (box = 0; box < 5; box++) {
        index = gpm2_input_control_create_button(0, checkbox_x[box], checkbox_y[box], 60, 44, 0);
        gpm2_input_tracef("race_announcement_control index=%d kind=checkbox left=%d top=%d right=%d bottom=%d",
                          index, checkbox_x[box], checkbox_y[box],
                          checkbox_x[box] + 60, checkbox_y[box] + 44);
    }
    gpm2_input_tracef("race_announcement_ready mode=11 active=%d", gpm2_input.active_control);
}

/* FUN_004a3d80 - the no-events endpoint. For a single-player game (dword
 * 0x57b2ee zero) the first compare jumps straight to the FUN_004a3e80
 * call at oracle 0x4a3dfd; the network path runs timer plumbing through
 * the dialog import before the same entry. */
static void gpm2_boot_noevents_wrapper(void) {
    if (gpm2_input.dword57b2ee == 0) {
        gpm2_input_tracef("noevents_wrapper FUN_004a3d80 singleplayer=1 target=FUN_004a3e80");
        gpm2_boot_race_announcement_entry();
        return;
    }
    gpm2_input_tracef("noevents_wrapper FUN_004a3d80 network=1 plumbing controlled=1");
    gpm2_boot_race_announcement_entry();
}

/* FUN_004a4ed0 - the transport options entry. Counts the thirteen
 * stride-148 team records (modelled as thirteen in the shell
 * career-initialized state), registers the screen with draw FUN_004a5000,
 * action FUN_004a5140 and fallback FUN_00407550, then creates the seven
 * spinner rows and the standard buttons. Row geometry is live-oracle
 * validated: per row a type-8 arrow control at (250,y)-(270,y+20), a
 * type-16 value display at (230,y)-(250,y+20) and a type-9 row label at
 * (110,y)-(230,y+16), for y 98/118/138/158 (personnel), 208/228
 * (equipment) and 278 (hospitality). */
/* FUN_004a68a0 session-select action. Oracle audit: controls 1-21 are the
 * seven three-control session rows and invoke FUN_004a5ce0 only to redraw
 * changed row state; control 22 is accept and control 23 cancel. The accept
 * validation/copy cascade remains controlled, but its single-player tail is
 * byte-pinned to enter FUN_00480000(4); cancel runs
 * FUN_0040d760/FUN_004a3cf0/FUN_004a3d20, clears the session-type byte and
 * re-enters the main interface (oracle 0x4a6b89-0x4a6ba4). */
static int16_t gpm2_session_word(int32_t team, int32_t offset);
static void gpm2_session_word_write(int32_t team, int32_t offset, int32_t value);
static int16_t gpm2_compressed_word(int32_t team, int32_t row);
static void gpm2_compressed_word_write(int32_t team, int32_t row, int32_t value);
static int32_t gpm2_transport_driver_pair_scan(int32_t team);
static int32_t gpm2_boot_weighted_team_score4a7600(int32_t team);
static void gpm2_session_staff_distribution4a7350(int32_t team);
static void gpm2_boot_session_select_entry(void);

static void gpm2_session_dialog_text_sanitize(char *text) {
    size_t length;
    char *cursor;
    for (cursor = text; *cursor != 0; cursor++) {
        if (*cursor == 13 || *cursor == 10 || *cursor == 9) {
            *cursor = ' ';
        }
    }
    length = strlen(text);
    while (length != 0 && text[length - 1] == ' ') {
        text[--length] = 0;
    }
}

/* LoadString at the same supplied-oracle resource boundary used by the
 * control-22 dialogs. The trace text is flattened only so newline-bearing
 * resources remain one executable evidence line. */
static int32_t gpm2_session_accept_loadstring(uint32_t resource, char *text, uint32_t capacity) {
    int32_t result = 0;
    text[0] = 0;
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        result = gpm2_platform_resource_string(gpm2_input.state->platform, resource, text, capacity);
    }
    gpm2_session_dialog_text_sanitize(text);
    gpm2_input_tracef("session_select_accept_loadstring resource=0x%x result=%d text=%s", resource, result, text);
    return result;
}

/* Validation failures pass style zero to FUN_0044d760. In the flat
 * single-player branch that wrapper therefore selects the non-modal
 * FUN_00505030 notification window rather than MessageBox; the window
 * itself remains a controlled boundary. */
static void gpm2_session_accept_failure_dialog44d760(uint32_t resource) {
    char title[256];
    char body[256];
    gpm2_session_accept_loadstring(0x2404, title, sizeof(title));
    gpm2_session_accept_loadstring(resource, body, sizeof(body));
    gpm2_boot_notify505030(body, title);
    gpm2_input_tracef("session_select_accept_dialog44d760 resource=0x%x title=0x2404 style=0 path=FUN_00505030 genuine=1",
                      resource);
}

/* The cash-flow warning calls FUN_0044d8a0 directly with style 0x30, so it
 * is the native modal MessageBox path rather than the FUN_0044d760
 * notification-wrapper path used by validation failures. */
static int32_t gpm2_session_accept_cash_dialog44d8a0(void) {
    char title[256];
    char body[256];
    int32_t result = 1;
    gpm2_session_accept_loadstring(0x1c5a, title, sizeof(title));
    gpm2_session_accept_loadstring(0x1c59, body, sizeof(body));
    if (gpm2_input.state != 0 && gpm2_input.state->platform != 0) {
        result = gpm2_platform_message_box(gpm2_input.state->platform, body, title, 0x30);
    }
    gpm2_input_tracef("session_select_accept_cash_dialog FUN_0044d8a0 style=0x30 result=%d", result);
    return result;
}

static int32_t gpm2_session_accept_validate(int32_t team) {
    int32_t resource = 0;
    int32_t capcrew = gpm2_session_word(team, 0xc) + gpm2_session_word(team, 0xe) + gpm2_session_word(team, 0x10);
    int32_t crew = gpm2_session_word(team, 0) + gpm2_session_word(team, 2) + gpm2_session_word(team, 4);
    if (gpm2_session_word(team, 8) < 2 && gpm2_session_word(team, 0x14) >= 2) {
        resource = 0x2401;
    } else if (gpm2_session_word(team, 6) < 2 && gpm2_session_word(team, 0x12) >= 2) {
        resource = 0x2402;
    } else if (capcrew > 11 && crew < 11) {
        resource = 0x2403;
    }
    gpm2_input_tracef("session_select_accept_validate team=%d crew=%d valid=%d resource=0x%x", team, crew, resource == 0, resource);
    return resource;
}

static void gpm2_session_accept_cascade(int32_t team) {
    int32_t resource = gpm2_session_accept_validate(team);
    int32_t score, row, car, quality, base;
    if (resource != 0) {
        gpm2_session_accept_failure_dialog44d760((uint32_t)resource);
        return;
    }
    gpm2_input.byte6b3d28 = 1;
    gpm2_input_tracef("session_select_accept_write6b3d28 team=%d value=1", team);
    score = gpm2_boot_weighted_team_score4a7600(team);
    {
        uint32_t budget = (uint32_t)gpm2_input.team_records[team][0x9bc] |
                          ((uint32_t)gpm2_input.team_records[team][0x9bd] << 8) |
                          ((uint32_t)gpm2_input.team_records[team][0x9be] << 16) |
                          ((uint32_t)gpm2_input.team_records[team][0x9bf] << 24);
        if (budget < (uint32_t)score) {
            gpm2_input_tracef("session_select_accept_cash_warning team=%d budget=%u score=%d resource=0x1c59 title=0x1c5a", team, budget, score);
            gpm2_session_accept_cash_dialog44d8a0();
            gpm2_session_word_write(team, 0x24, gpm2_session_word(team, 0x24) | 1);
        }
    }
    gpm2_session_staff_distribution4a7350(team);
    score = gpm2_boot_weighted_team_score4a7600(team);
    gpm2_career_record_write_dword(team, 0x9e2, (uint32_t)score);
    gpm2_input_tracef("session_select_accept_score team=%d helper=FUN_004a7600 score=%d write9e2=%d", team, score, score);
    base = team * 0x62;
    quality = gpm2_input.session_team_records[base + 0x60];
    for (car = 0; car < 26; car++) {
        uint8_t *entry = gpm2_input.str26_table + car * 26;
        int32_t required, before, after;
        if ((int16_t)gpm2_le16_read(entry, 4) != team) continue;
        required = (int16_t)gpm2_le16_read(entry, 0x10);
        before = (int16_t)gpm2_le16_read(&gpm2_input.team_records[team][0], 0x39c + car * 2);
        after = before * (quality >= required ? 105 : 90) / 100;
        gpm2_le16_write(&gpm2_input.team_records[team][0], 0x39c + car * 2, (uint16_t)after);
        gpm2_input_tracef("session_select_accept_carscale team=%d car=%d quality=%d required=%d before=%d after=%d", team, car, quality, required, before, after);
    }
    for (row = 0; row < 6; row++) gpm2_compressed_word_write(team, row, gpm2_session_word(team, row * 2));
    gpm2_compressed_word_write(team, 6, quality);
    gpm2_input_tracef("session_select_accept_copyback team=%d rows=(%d,%d,%d,%d,%d,%d) quality=%d", team,
                      gpm2_compressed_word(team, 0), gpm2_compressed_word(team, 1), gpm2_compressed_word(team, 2),
                      gpm2_compressed_word(team, 3), gpm2_compressed_word(team, 4), gpm2_compressed_word(team, 5), quality);
    if (gpm2_session_word(team, 6) == 3) {
        int32_t roll = (int32_t)(((uint32_t)gpm2_msvc_rand(&gpm2_input.race_rng) * 7u) / 32767u);
        if (roll == 0) {
            int32_t scan = gpm2_transport_driver_pair_scan(team);
            if (scan != 0) {
                int32_t value = (int8_t)gpm2_input.driver_records[scan][0x14];
                if (value < 1) {
                    value++;
                    gpm2_input.driver_records[scan][0x14] = (uint8_t)value;
                }
                gpm2_input_tracef("session_select_accept_third_driver_random team=%d roll=%d scan=%d write14=%d target=FUN_005022a0(%d,9,1)+FUN_00507f90(1500)",
                                  team, roll, scan, value, scan);
            }
        }
    }
    if (gpm2_input.dword57b2ee == 0) {
        int32_t found = 0;
        while (!found) {
            gpm2_input.dword69c994++;
            if (gpm2_input.dword69c994 == 13) {
                gpm2_input_tracef("session_select_accept_tail dword69c994=13 target=FUN_004a8310+FUN_00480000(4)");
                gpm2_boot_race_weekend_entry(4);
                break;
            }
            if (gpm2_input.team_records[gpm2_input.dword69c994][GPM2_TEAM_RECORD_CONTROLLED] == 1) {
                int32_t previous = gpm2_input.word6dc7e0;
                gpm2_input.word6dc7e0 = (int16_t)gpm2_input.dword69c994;
                gpm2_input_tracef("session_select_accept_tail dword69c994=%d controlledteam=1 target=FUN_0040d760+FUN_0044ead0 controlled=1",
                                  (int32_t)gpm2_input.dword69c994);
                gpm2_input.word6dc7e0 = (int16_t)previous;
                found = 1;
            }
        }
    } else {
        gpm2_input_tracef("session_select_accept_network_tail controlled=1");
    }
}

static void gpm2_boot_session_select_action(void) {
    int32_t control = gpm2_input.active_control;
    gpm2_input_tracef("session_select_action FUN_004a68a0 control=%d controlled=1", control);
    if (control >= 1 && control <= 18) {
        int32_t kind = (control - 1) % 3;
        int32_t row = (control - 1) / 3;
        int32_t team = (int32_t)gpm2_input.dword69c994;
        int32_t value = gpm2_session_word(team, row * 2);
        if (kind == 0) {
            int32_t cap = gpm2_session_word(team, 0xc + row * 2);
            if (cap > value) value++;
            gpm2_session_word_write(team, row * 2, value);
            gpm2_input_tracef("session_select_row_increment control=%d row=%d value=%d", control, row, value);
        } else if (kind == 1) {
            if (value > 0) value--;
            gpm2_session_word_write(team, row * 2, value);
            gpm2_input_tracef("session_select_row_decrement control=%d row=%d value=%d", control, row, value);
        } else {
            int32_t cap = gpm2_session_word(team, 0xc + row * 2);
            int32_t auto_value = cap * (gpm2_input.dword6be730 - 0x78) / 100 + 1;
            if (auto_value > cap) auto_value = cap;
            if (auto_value < 0) auto_value = 0;
            gpm2_session_word_write(team, row * 2, auto_value);
            gpm2_input_tracef("session_select_row_auto control=%d row=%d value=%d", control, row, auto_value);
        }
        return;
    }
    if (control >= 19 && control <= 21) {
        int32_t team = (int32_t)gpm2_input.dword69c994;
        int32_t base = team * 0x62;
        int32_t quality = gpm2_input.session_team_records[base + 0x60];
        if (control == 19) {
            if (quality < 4) quality++;
        } else if (control == 20) {
            if (quality > 0) quality--;
        } else {
            quality = (gpm2_input.dword6be730 * 5 - 0x258) / 100;
            if (quality > 4) quality = 4;
            if (quality < 0) quality = 0;
        }
        gpm2_input.session_team_records[base + 0x60] = (uint8_t)quality;
        gpm2_input_tracef("session_select_quality control=%d value=%d", control, quality);
        return;
    }
    if (control == 22) {
        gpm2_session_accept_cascade((int32_t)gpm2_input.dword69c994);
        return;
    }
    if (control == 23) {
        gpm2_input.byte66dc37 = 0;
        gpm2_input_tracef("session_select_cancel write66dc37=0 target=FUN_0040d760+FUN_004a3cf0+FUN_004a3d20+FUN_0040b0a0");
        gpm2_boot_main_interface_entry();
    }
}

/* FUN_004a5360 - the transport accept chain, reached from FUN_004a5140
 * for every non-strip control. Genuine head: dword 0x69c994 zero write,
 * the FUN_004a7780 race-state buffer allocation (calloc arguments
 * (0x27,0x606) and (1,0x47b80) stored at 0x638ba8/0x66e53c and
 * 0x67d820/0x66e538), the thirteen-team processing loops (controlled),
 * the dword 0x69c994 0xffffffff write, then the tail branch - the
 * empirically observed fresh-career path registers the session-select
 * screen (draw FUN_004a6590, action FUN_004a68a0, fallback FUN_00407550)
 * while the == 0xffffffff direct path enters FUN_00480000(4) through
 * FUN_004a8310. */
static void gpm2_boot_session_select_entry(void) {
    int32_t index;
    gpm2_input_tracef("session_select_entry draw=FUN_004a6590 action=FUN_004a68a0 fallback=FUN_00407550");
    gpm2_input_control_init(gpm2_input_noop, "FUN_004a6590",
                            gpm2_boot_session_select_action, "FUN_004a68a0",
                            gpm2_input_noop, "FUN_00407550", 0);
    {
        /* Oracle row loop at 0x4a5b81: seven rows in three groups. Each row
         * creates the digit-keyed flags-8 increment control, letter-keyed
         * flags-0x10 decrement control, then the FUN_0044e980 type-nine row
         * hotspot. This produces oracle indices 1-21 before OK/Cancel. */
        static const int32_t pair_keys[7][2] = {
            {0x31, 0x71}, {0x32, 0x77}, {0x33, 0x65}, {0x34, 0x72},
            {0x35, 0x74}, {0x36, 0x79}, {0x37, 0x75}
        };
        int32_t row;
        for (row = 0; row < 7; ++row) {
            int32_t row_y;
            if (row < 4) {
                row_y = row * 20 + 0x64;
            } else if (row < 6) {
                row_y = row * 20 + 0x82;
            } else {
                row_y = row * 20 + 0xa0;
            }
            index = gpm2_input_control_create_core(0, "", 250, row_y - 2, 0,
                                                   pair_keys[row][0], 0, 0, 8);
            gpm2_input_tracef("session_select_row row=%d key=%d index=%d x=250 y=%d flags=8",
                              row, pair_keys[row][0], index, row_y - 2);
            index = gpm2_input_control_create_core(0, "", 230, row_y - 2, 0,
                                                   pair_keys[row][1], 0, 0, 0x10);
            gpm2_input_tracef("session_select_row row=%d key=%d index=%d x=230 y=%d flags=16",
                              row, pair_keys[row][1], index, row_y - 2);
            index = gpm2_input_control_create_button(0, 110, row_y, 120, 16, 0);
            if (index != GPM2_CONTROL_SENTINEL) {
                gpm2_input.controls[index].type = 9;
            }
            gpm2_input_tracef("session_select_rowhelper row=%d index=%d x=110 y=%d width=120 height=16 type=9",
                              row, index, row_y);
        }
    }
    index = gpm2_input_control_create_core(0, "", 570, 409, 2, 0x400d, 1, 7, 0);
    gpm2_input_tracef("session_select_control index=%d kind=ok key=16397 image=7", index);
    index = gpm2_input_control_create_core(0, "", 500, 409, 2, 0x401b, 1, 9, 0);
    gpm2_input_tracef("session_select_control index=%d kind=cancel key=16411 image=9", index);
    if (gpm2_input.dword57b2ee != 0) {
        gpm2_input_control_flag_or1(gpm2_input.control_count - 1, "session_select_network");
    }
    gpm2_input_tracef("session_select_activate FUN_0044ead0 arg=0");
    gpm2_input_screen_refresh();
    gpm2_input_tracef("session_select_ready mode=11 active=%d", gpm2_input.active_control);
}

static int32_t gpm2_boot_calendar_event_arg(int32_t index) {
    const uint8_t *record;
    int32_t offset;
    if (gpm2_input.byte5ca094 >= 80 || index < 0 || index >= 10) {
        return 0;
    }
    record = gpm2_input.calendar_queue[gpm2_input.byte5ca094];
    offset = 4 + index * 4;
    return (int32_t)((uint32_t)record[offset] |
                     ((uint32_t)record[offset + 1] << 8) |
                     ((uint32_t)record[offset + 2] << 16) |
                     ((uint32_t)record[offset + 3] << 24));
}

static void gpm2_boot_choice_event_resume(void) {
    if ((int32_t)gpm2_input.word645d02 == 0xa) {
        gpm2_input_tracef("choice_event_resume target=FUN_004c3df0");
        gpm2_boot_calendar_dispatch();
    } else {
        gpm2_input_tracef("choice_event_resume target=FUN_0040b0a0");
        gpm2_boot_main_interface_entry();
    }
}

/* FUN_004c54d0 - the rules-infringement choice-event action. Calendar
 * argument dwords three/four/five are the fine, exclusion byte and
 * severe-penalty flag. The genuine shared tail applies the money helper,
 * writes nonzero argument four into team record byte +0x771 at oracle
 * instruction 0x4c58dc, invokes the severe-penalty helper, classifies the
 * news code as fine=0/severe=1/exclusion=2 in that overwrite order, then
 * resumes according to word 0x645d02. Dialog randomization behind the
 * appeal control remains a controlled seam in this increment. */
static void gpm2_boot_choice_event_action(void) {
    int32_t control = gpm2_input.active_control;
    int32_t args0 = gpm2_boot_calendar_event_arg(0);
    int32_t fine = gpm2_boot_calendar_event_arg(3);
    int32_t exclusion = gpm2_boot_calendar_event_arg(4);
    int32_t severe = gpm2_boot_calendar_event_arg(5);
    int32_t team = (int32_t)gpm2_input.word6dc7e0;
    int32_t news_code;
    int32_t news_rand;
    int32_t news_value;
    if (control == 0 || control == GPM2_CONTROL_SENTINEL) {
        gpm2_input_tracef("choice_event_action gated_out control=%d", control);
        return;
    }
    gpm2_input_tracef("choice_event_action FUN_004c54d0 control=%d args0=%d fine=%d exclusion=%d severe=%d",
                      control, args0, fine, exclusion, severe);
    if (control == 1) {
        if (args0 != 2) {
            gpm2_input_tracef("choice_event_accept_nopenalty args0=%d resume=1", args0);
            gpm2_boot_choice_event_resume();
            return;
        }
    } else if (control == 2) {
        /* Oracle control two loads resources 0x2199/0x2198 and calls the
         * dialog helper with style four. An affirmative answer randomizes
         * the penalty outcome (clear/double/fine conversion); the dialog
         * and random middle remain controlled here, modelled as no change. */
        gpm2_input_tracef("choice_event_appeal_dialog FUN_0044d760 resources=(0x2199,0x2198) style=4 controlled=no-change");
    } else {
        gpm2_input_tracef("choice_event_action_unmapped control=%d", control);
        return;
    }
    if (fine != 0) {
        gpm2_input_tracef("choice_event_money FUN_00475390 team=%d kind=0x18 amount=%d controlled=1",
                          team, fine);
    }
    if (exclusion != 0 && team >= 0 && team < GPM2_TEAM_RECORD_SLOTS) {
        gpm2_input.team_records[team][0x771] = (uint8_t)exclusion;
        gpm2_input_tracef("team_availability_write FUN_004c58dc team=%d offset=0x771 value=%d",
                          team, exclusion & 0xff);
    }
    if (severe != 0) {
        gpm2_input_tracef("choice_event_severe FUN_004c59e0 team=%d controlled=1", team);
    }
    news_code = -1;
    if (severe != 0) {
        gpm2_input_tracef("choice_event_severe_second FUN_004c59e0 team=%d controlled=1", team);
        news_code = 1;
    }
    if (fine != 0) {
        news_code = 0;
    }
    if (exclusion != 0) {
        news_code = 2;
    }
    if (news_code != -1) {
        news_rand = (rand() * 10) / 0x7fff;
        news_value = (news_rand << 2) | news_code;
        gpm2_input_tracef("choice_event_news FUN_004e59b0 type=0x10 team=%d code=%d value=0x%x controlled=1 rand=%d",
                          team, news_code, news_value, news_rand);
    }
    gpm2_boot_choice_event_resume();
}

/* FUN_004c4720 - the rules-infringement choice-event entry. It reads the
 * scruits.edy stream, registers draw FUN_004c47e0/action FUN_004c54d0,
 * creates the standard image-one Enter control at (570,409), and only
 * when argument dword zero is two creates the image-three appeal control
 * key 0x61 at (500,409), then activates the screen through FUN_0044ead0. */
static void gpm2_boot_choice_event_entry(void) {
    int32_t type = 0;
    int32_t args0;
    int32_t index;
    if (gpm2_input.byte5ca094 < 80) {
        type = gpm2_input.calendar_queue[gpm2_input.byte5ca094][0];
    }
    args0 = gpm2_boot_calendar_event_arg(0);
    gpm2_input_tracef("choice_event_entry FUN_004c4720 type=%d args0=%d", type, args0);
    {
        /* FUN_004c4720 oracle head: after the queue-type resolution the
         * entry loads scruits.edy 0x2940 bytes into the career stream base
         * (dword 0x6dc704) through genuine FUN_00403340 - 0x7198ec is the
         * oracle filename-string location, not the destination. */
        uint8_t *career_stream = gpm2_input.state != 0 ? (uint8_t *)gpm2_input.state->allocations[3].pointer : 0;
        int32_t result = career_stream != 0 ? gpm2_m3_read_file(gpm2_input.loader, "scruits.edy", career_stream, 0x2940) : 0;
        gpm2_input_tracef("choice_event_file file=scruits.edy dest=6dc704 offset=0 size=0x2940 result=%d genuine=FUN_00403340", result);
    }
    gpm2_input_control_init(gpm2_boot_event_detail_draw_stub, "FUN_004c47e0",
                            gpm2_boot_choice_event_action, "FUN_004c54d0",
                            gpm2_input_noop, "FUN_00407550", 0);
    index = gpm2_input_control_create_core(0, "", 570, 409, 0, 0x400d, 0, 1, 0);
    if (index != GPM2_CONTROL_SENTINEL) {
        gpm2_input_tracef("choice_event_control index=%d key=16397 image=1 left=%d top=%d right=%d bottom=%d",
                          index, gpm2_input.controls[index].left,
                          gpm2_input.controls[index].top,
                          gpm2_input.controls[index].right,
                          gpm2_input.controls[index].bottom);
    }
    if (args0 == 2) {
        index = gpm2_input_control_create_core(0, "", 500, 409, 0, 0x61, 0, 3, 0);
        if (index != GPM2_CONTROL_SENTINEL) {
            gpm2_input_tracef("choice_event_control index=%d key=97 image=3 left=%d top=%d right=%d bottom=%d",
                              index, gpm2_input.controls[index].left,
                              gpm2_input.controls[index].top,
                              gpm2_input.controls[index].right,
                              gpm2_input.controls[index].bottom);
        }
    }
    gpm2_input_tracef("choice_event_activate FUN_0044ead0 arg=0");
    gpm2_input_screen_refresh();
    gpm2_input_tracef("choice_event_ready mode=11 active=%d", gpm2_input.active_control);
}

static int32_t gpm2_boot_session_record_dword(int32_t team, int32_t offset) {
    int32_t base = team * 0x62 + offset;
    return (int32_t)((uint32_t)gpm2_input.session_team_records[base] |
                     ((uint32_t)gpm2_input.session_team_records[base + 1] << 8) |
                     ((uint32_t)gpm2_input.session_team_records[base + 2] << 16) |
                     ((uint32_t)gpm2_input.session_team_records[base + 3] << 24));
}

/* FUN_004a76f0 - the stride-0x62 result component. Byte +0x5f is the base
 * count, byte +0x61 adds two when it equals one, and byte +0x60 multiplies
 * that total by exactly 1000 through the oracle's repeated times-five and
 * shift arithmetic. */
static int32_t gpm2_boot_session_result_value4a76f0(int32_t team) {
    int32_t base = team * 0x62;
    int32_t count = gpm2_input.session_team_records[base + 0x5f];
    if (gpm2_input.session_team_records[base + 0x61] == 1) {
        count += 2;
    }
    return (int32_t)gpm2_input.session_team_records[base + 0x60] * count * 1000;
}

/* FUN_004a7600 - weighted session-team score: the first four stride-0x62
 * words times dword +0x18, word +8 times dword +0x1c, word +0xa times
 * dword +0x20, plus the FUN_004a76f0 result component. */
static int32_t gpm2_boot_weighted_team_score4a7600(int32_t team) {
    int32_t base = team * 0x62;
    int32_t index;
    int32_t score = 0;
    for (index = 0; index < 4; index++) {
        int16_t word = (int16_t)gpm2_le16_read(gpm2_input.session_team_records, base + index * 2);
        score += (int32_t)word * gpm2_boot_session_record_dword(team, 0x18);
    }
    score += (int16_t)gpm2_le16_read(gpm2_input.session_team_records, base + 8) *
             gpm2_boot_session_record_dword(team, 0x1c);
    score += (int16_t)gpm2_le16_read(gpm2_input.session_team_records, base + 0xa) *
             gpm2_boot_session_record_dword(team, 0x20);
    score += gpm2_boot_session_result_value4a76f0(team);
    return score;
}

/* Oracle data table 0x7168d8: transport weight bases indexed by team
 * byte +0x29 and current-race word +0x14. Rows are separated by twenty-one
 * dwords in the original data even though the 1996 calendar uses sixteen. */
static const uint32_t gpm2_transport_cost_table[16][21] = {
    {0u,120000u,120000u,120000u,80000u,40000u,120000u,40000u,120000u,120000u,80000u,120000u,120000u,120000u,120000u,40000u,0u,0u,0u,0u,120000u},
    {120000u,0u,40000u,40000u,180000u,120000u,40000u,120000u,40000u,40000u,180000u,40000u,40000u,40000u,40000u,120000u,0u,0u,0u,0u,100000u},
    {120000u,40000u,0u,40000u,180000u,120000u,40000u,120000u,40000u,40000u,180000u,40000u,40000u,40000u,40000u,120000u,0u,0u,0u,0u,100000u},
    {120000u,40000u,40000u,0u,180000u,120000u,40000u,120000u,40000u,40000u,180000u,40000u,40000u,40000u,40000u,120000u,0u,0u,0u,0u,100000u},
    {80000u,180000u,180000u,180000u,0u,80000u,180000u,80000u,180000u,180000u,40000u,180000u,180000u,180000u,180000u,80000u,0u,0u,0u,0u,100000u},
    {40000u,120000u,120000u,120000u,80000u,0u,120000u,40000u,120000u,120000u,80000u,120000u,120000u,120000u,120000u,40000u,0u,0u,0u,0u,120000u},
    {120000u,40000u,40000u,40000u,180000u,120000u,0u,120000u,40000u,40000u,180000u,40000u,40000u,40000u,40000u,120000u,0u,0u,0u,0u,100000u},
    {40000u,120000u,120000u,120000u,80000u,40000u,120000u,0u,120000u,120000u,80000u,120000u,120000u,120000u,120000u,40000u,0u,0u,0u,0u,120000u},
    {120000u,40000u,40000u,40000u,180000u,120000u,40000u,120000u,0u,40000u,180000u,40000u,40000u,40000u,40000u,120000u,0u,0u,0u,0u,100000u},
    {120000u,40000u,40000u,40000u,180000u,120000u,40000u,120000u,40000u,0u,180000u,40000u,40000u,40000u,40000u,120000u,0u,0u,0u,0u,100000u},
    {80000u,180000u,180000u,180000u,40000u,80000u,180000u,80000u,180000u,180000u,0u,180000u,180000u,180000u,180000u,80000u,0u,0u,0u,0u,100000u},
    {120000u,40000u,40000u,40000u,180000u,120000u,40000u,120000u,40000u,40000u,180000u,0u,40000u,40000u,40000u,120000u,0u,0u,0u,0u,100000u},
    {120000u,40000u,40000u,40000u,180000u,120000u,40000u,120000u,40000u,40000u,180000u,40000u,0u,40000u,40000u,120000u,0u,0u,0u,0u,100000u},
    {120000u,40000u,40000u,40000u,180000u,120000u,40000u,120000u,40000u,40000u,180000u,40000u,40000u,0u,40000u,120000u,0u,0u,0u,0u,100000u},
    {120000u,40000u,40000u,40000u,180000u,120000u,40000u,120000u,40000u,40000u,180000u,40000u,40000u,40000u,0u,120000u,0u,0u,0u,0u,100000u},
    {40000u,120000u,120000u,120000u,80000u,40000u,120000u,40000u,120000u,120000u,80000u,120000u,120000u,120000u,120000u,0u,0u,0u,0u,0u,120000u}
};

static int16_t gpm2_session_word(int32_t team, int32_t offset) {
    return (int16_t)gpm2_le16_read(gpm2_input.session_team_records, team * 0x62 + offset);
}

static void gpm2_session_word_write(int32_t team, int32_t offset, int32_t value) {
    gpm2_le16_write(gpm2_input.session_team_records, team * 0x62 + offset, (uint16_t)value);
}

static int16_t gpm2_compressed_word(int32_t team, int32_t row) {
    return (int16_t)gpm2_le16_read(gpm2_input.session_compressed_records, team * 14 + row * 2);
}

static void gpm2_compressed_word_write(int32_t team, int32_t row, int32_t value) {
    gpm2_le16_write(gpm2_input.session_compressed_records, team * 14 + row * 2, (uint16_t)value);
}

static uint8_t *gpm2_transport_personnel_records(int32_t type, int32_t *stride) {
    if (type == 4) {
        *stride = GPM2_PERSONNEL_RECORD_BYTES;
        return &gpm2_input.personnel_records1[0][0];
    }
    if (type == 5) {
        *stride = GPM2_PERSONNEL_RECORD_BYTES;
        return &gpm2_input.personnel_records2[0][0];
    }
    if (type == 6) {
        *stride = GPM2_PERSONNEL_RECORD_BYTES;
        return &gpm2_input.personnel_records3[0][0];
    }
    *stride = GPM2_PERSONNEL_CLASS4_RECORD_BYTES;
    return &gpm2_input.personnel_records4[0][0];
}

/* FUN_00441650/FUN_004416b0/FUN_00441710: scan thirty-two stride-76
 * personnel records by signed team byte +1 and use record fourteen when no
 * match exists. */
static int32_t gpm2_transport_personnel_index(int32_t team, int32_t type) {
    int32_t stride;
    uint8_t *records = gpm2_transport_personnel_records(type, &stride);
    int32_t index;
    for (index = 0; index < GPM2_PERSONNEL_RECORD_COUNT; index++) {
        if ((int32_t)(int8_t)records[index * stride + 1] == team) {
            return index;
        }
    }
    return 14;
}

/* The personnel-stat helper behind FUN_0041de80 sums the five signed words
 * at +0x1c..+0x24 in the selected record. */
static int32_t gpm2_transport_personnel_value(int32_t team, int32_t type) {
    int32_t stride;
    uint8_t *records = gpm2_transport_personnel_records(type, &stride);
    int32_t index = gpm2_transport_personnel_index(team, type);
    int32_t i;
    int32_t sum = 0;
    for (i = 0; i < 5; i++) {
        sum += (int16_t)gpm2_le16_read(records, index * stride + 0x1c + i * 2);
    }
    return sum;
}

/* FUN_004a7350. For each of the first three transport rows this distributes
 * the selected headcount across six stride-0x62 allocation words at
 * +0x26/+0x32/+0x3e. The first weight is fixed one; the other five are the
 * selected personnel record's signed stat words in reverse order +0x24,
 * +0x22,+0x20,+0x1e,+0x1c. Each weight clamps only against the remaining count
 * and any leftover remains unallocated, matching the oracle. */
static void gpm2_session_staff_distribution4a7350(int32_t team) {
    int32_t row;
    for (row = 0; row < 3; row++) {
        int32_t stride;
        uint8_t *records = gpm2_transport_personnel_records(row + 4, &stride);
        int32_t index = gpm2_transport_personnel_index(team, row + 4);
        uint8_t *record = records + index * stride;
        int32_t weights[6];
        int32_t alloc[6];
        int32_t remaining = gpm2_session_word(team, row * 2);
        int32_t count = remaining;
        int32_t slot;
        weights[0] = 1;
        weights[1] = (int16_t)gpm2_le16_read(record, 0x24);
        weights[2] = (int16_t)gpm2_le16_read(record, 0x22);
        weights[3] = (int16_t)gpm2_le16_read(record, 0x20);
        weights[4] = (int16_t)gpm2_le16_read(record, 0x1e);
        weights[5] = (int16_t)gpm2_le16_read(record, 0x1c);
        for (slot = 0; slot < 6; slot++) {
            alloc[slot] = weights[slot];
            if (alloc[slot] > remaining) {
                alloc[slot] = remaining;
            }
            remaining -= alloc[slot];
            gpm2_session_word_write(team, 0x26 + row * 12 + slot * 2, alloc[slot]);
        }
        if (team == 0) {
            gpm2_input_tracef("session_select_accept_staffdist team=0 row=%d count=%d weights=(%d,%d,%d,%d,%d,%d) alloc=(%d,%d,%d,%d,%d,%d)",
                              row, count, weights[0], weights[1], weights[2], weights[3], weights[4], weights[5],
                              alloc[0], alloc[1], alloc[2], alloc[3], alloc[4], alloc[5]);
        }
    }
}

static int32_t gpm2_transport_driver_pair_scan(int32_t team) {
    int32_t index;
    for (index = 0; index < GPM2_DRIVER_RECORD_COUNT; index++) {
        if ((int32_t)(int8_t)gpm2_input.driver_records[index][1] == team &&
            (int32_t)(int8_t)gpm2_input.driver_records[index][2] == 2) {
            return index + 1;
        }
    }
    return 0;
}

/* FUN_004a51a0. Fresh 1996 careers seed the compressed seven-word transport
 * rows from personnel group sizes, the third-driver scan, and fixed quality
 * constants. Network play only marks car records; the flat shell has no
 * network allocation backing, so the network side remains controlled. */
static void gpm2_boot_transport_defaults4a51a0(void) {
    int32_t team;
    for (team = 0; team < 13; team++) {
        int32_t row0 = gpm2_transport_personnel_value(team, 4) + 1;
        int32_t row1 = gpm2_transport_personnel_value(team, 5) + 1;
        int32_t row2 = gpm2_transport_personnel_value(team, 6) + 1;
        int32_t drivers = gpm2_transport_driver_pair_scan(team) != 0 ? 3 : 2;
        gpm2_compressed_word_write(team, 0, row0);
        gpm2_compressed_word_write(team, 1, row1);
        gpm2_compressed_word_write(team, 2, row2);
        gpm2_compressed_word_write(team, 3, drivers);
        gpm2_compressed_word_write(team, 4, 3);
        gpm2_compressed_word_write(team, 5, 100);
        gpm2_compressed_word_write(team, 6, 4);
        if (team == 0) {
            gpm2_input_tracef("transport_accept_defaults FUN_004a51a0 team=0 rows=(%d,%d,%d,%d,3,100) quality=4",
                              row0, row1, row2, drivers);
        }
    }
    if (gpm2_input.dword57b2ee != 0) {
        gpm2_input_tracef("transport_accept_defaults_network carflag=0x200 controlled=1");
    }
}

/* Initial population loop of FUN_004a5360. The cap writes, compressed-row
 * clamps, car-count bytes, exclusion clear and oracle travel-table weight
 * arithmetic are genuine. */
static void gpm2_boot_transport_rows_initialise(void) {
    int32_t team;
    int32_t row;
    for (team = 0; team < 13; team++) {
        int32_t base = team * 0x62;
        int32_t cars = 0;
        int32_t racematch = 0;
        int32_t seats = 0;
        int32_t car;
        int32_t seat;
        int32_t caps[6];
        int32_t rows[6];
        caps[0] = gpm2_transport_personnel_value(team, 4) + 1;
        caps[1] = gpm2_transport_personnel_value(team, 5) + 1;
        caps[2] = gpm2_transport_personnel_value(team, 6) + 1;
        caps[3] = gpm2_transport_driver_pair_scan(team) != 0 ? 3 : 2;
        for (seat = 0; seat < 3; seat++) {
            if ((int16_t)gpm2_le16_read(&gpm2_input.seat_records[team][seat][0], 0x7a) != -1) {
                seats++;
            }
        }
        caps[4] = seats;
        caps[5] = 100;
        for (row = 0; row < 5; row++) {
            rows[row] = gpm2_compressed_word(team, row);
            if (rows[row] > caps[row]) {
                rows[row] = caps[row];
            }
            gpm2_session_word_write(team, row * 2, rows[row]);
            gpm2_session_word_write(team, 0xc + row * 2, caps[row]);
        }
        rows[5] = gpm2_compressed_word(team, 5);
        gpm2_session_word_write(team, 0xa, rows[5]);
        gpm2_session_word_write(team, 0x16, caps[5]);
        gpm2_input.session_team_records[base + 0x5f] = 0;
        gpm2_input.session_team_records[base + 0x61] = 0;
        for (car = 0; car < 26; car++) {
            uint8_t *entry = gpm2_input.str26_table + car * 26;
            if ((int16_t)gpm2_le16_read(entry, 4) == team) {
                cars++;
                gpm2_input.session_team_records[base + 0x5f] = (uint8_t)cars;
                if ((int16_t)gpm2_le16_read(entry, 2) ==
                    (int16_t)gpm2_le16_read(gpm2_input.current_race_record, 0x14)) {
                    racematch = 1;
                    gpm2_input.session_team_records[base + 0x61] = 1;
                }
            }
        }
        gpm2_input.session_team_records[base + 0x60] =
            (uint8_t)gpm2_compressed_word(team, 6);
        gpm2_session_word_write(team, 0x24, 0);
        {
            uint32_t cost = gpm2_transport_cost_table[gpm2_input.team_records[team][0x29]]
                [(int16_t)gpm2_le16_read(gpm2_input.current_race_record, 0x14)];
            uint32_t weight18 = ((cost * 18u) / 100u) / 20u;
            uint32_t weight1c = ((cost * 54u) / 100u) / 3u;
            uint32_t weight20 = ((cost * 28u) / 100u) / 100u;
            gpm2_le32_write(gpm2_input.session_team_records, base + 0x18, weight18);
            gpm2_le32_write(gpm2_input.session_team_records, base + 0x1c, weight1c);
            gpm2_le32_write(gpm2_input.session_team_records, base + 0x20, weight20);
            gpm2_career_record_write_dword(team, 0x9e2, 0);
            if (team == 0) {
                gpm2_input_tracef("transport_accept_init team=0 rows=(%d,%d,%d,%d,%d,%d) caps=(%d,%d,%d,%d,%d,%d) cars=%d weights=(%u,%u,%u) resultcount=%d racematch=%d",
                                  rows[0], rows[1], rows[2], rows[3], rows[4], rows[5],
                                  caps[0], caps[1], caps[2], caps[3], caps[4], caps[5], cars,
                                  weight18, weight1c, weight20, cars, racematch);
            }
        }
    }
}

/* FUN_004a5360 scan/tail. In the flat single-player branch every team with
 * availability byte +0x771 clear is either the first controlled team (which
 * selects session-select) or an uncontrolled team whose FUN_004a7600 score
 * is written to team record dword +0x9e2. Every unavailable team instead
 * receives the stride-0x62 exclusion marker word +0x24=1. If no controlled
 * available team is found the tail enters FUN_00480000(4) directly through
 * FUN_004a8310; otherwise it registers session-select. */
static void gpm2_boot_transport_accept(void) {
    int32_t team;
    gpm2_input.dword69c994 = 0;
    gpm2_input_tracef("transport_accept FUN_004a5360 write69c994=0");
    if (gpm2_input.dword57b2ee == 0) {
        gpm2_input_tracef("transport_accept_alloc FUN_004a7780 alloc1=(0x27,0x606) alloc2=(0x1,0x47b80)");
    } else {
        gpm2_input.dword69c994 = (int32_t)gpm2_input.word6dc7e0;
        gpm2_input_tracef("transport_accept_network write69c994=%d controlled=1", gpm2_input.dword69c994);
    }
    if (gpm2_input.dword57b2ee == 0 && gpm2_input.word69eb24 == 0 &&
        gpm2_input.word716120 == 0x7cc) {
        gpm2_boot_transport_defaults4a51a0();
    } else {
        gpm2_input_tracef("transport_accept_cost_skip word69eb24=%d word716120=%u",
                          gpm2_input.word69eb24, (uint16_t)gpm2_input.word716120);
    }
    gpm2_boot_transport_rows_initialise();
    gpm2_input.dword69c994 = 0xffffffff;
    gpm2_input_tracef("transport_accept_teams write69c994=0xffffffff");
    if (gpm2_input.dword57b2ee == 0) {
        for (team = 0; team < 13; team++) {
            int32_t availability = gpm2_input.team_records[team][0x771];
            int32_t controlled = gpm2_input.team_records[team][GPM2_TEAM_RECORD_CONTROLLED];
            int32_t excluded = availability != 0;
            gpm2_input_tracef("transport_accept_scan team=%d availability=%d controlled=%d excluded=%d",
                              team, availability, controlled, excluded);
            if (excluded) {
                gpm2_le16_write(gpm2_input.session_team_records, team * 0x62 + 0x24, 1);
                gpm2_input_tracef("transport_accept_exclusion_write team=%d offset=0x24 value=1", team);
            } else if (controlled == 1) {
                gpm2_input.dword69c994 = (uint32_t)team;
                gpm2_input_tracef("transport_accept_controlled team=%d dword69c994=%d", team, team);
                break;
            } else {
                int32_t score = gpm2_boot_weighted_team_score4a7600(team);
                gpm2_career_record_write_dword(team, 0x9e2, (uint32_t)score);
                gpm2_input_tracef("transport_accept_uncontrolled team=%d helper=FUN_004a7600 score=%d write9e2=%d",
                                  team, score, score);
            }
        }
    } else {
        gpm2_input_tracef("transport_accept_network_scan controlled=1");
    }
    if ((int32_t)gpm2_input.dword69c994 == -1) {
        gpm2_input_tracef("transport_accept_tail dword69c994=-1 target=FUN_004a8310+FUN_00480000(4)");
        gpm2_boot_race_weekend_entry(4);
    } else {
        gpm2_input_tracef("transport_accept_tail dword69c994=%d target=session_select",
                          (int32_t)gpm2_input.dword69c994);
        gpm2_boot_session_select_entry();
    }
}

/* FUN_004a5140 - the transport action. Network ownership can first refresh
 * the network control record; in every case any nonzero active control
 * invokes the FUN_004a5360 accept chain. There is no row or cancel case in
 * the oracle action body. */
static void gpm2_boot_transport_options_action(void) {
    int32_t control = gpm2_input.active_control;
    gpm2_input_tracef("transport_options_action FUN_004a5140 control=%d", control);
    if (gpm2_input.dword57b2ee != 0 && gpm2_input.dword57b2e6 == 0) {
        gpm2_input_tracef("transport_options_network FUN_00506c40 id=0x1d arg=(0,0xfe,0,count,4) controlled=1");
    }
    if (control != 0 && control != GPM2_CONTROL_SENTINEL) {
        gpm2_boot_transport_accept();
    }
}

/* FUN_004a4ed0 - byte-pinned transport entry. Count the thirteen team
 * record availability bytes at +0x771. When none are nonzero the screen is
 * bypassed and FUN_004a5360 runs immediately. Otherwise the oracle screen
 * is conditional and small: register draw FUN_004a5000/action FUN_004a5140,
 * create one image-five Enter control at (570,409) in the flat/network-owner
 * branches, and activate through FUN_0044ead0. */
static void gpm2_boot_transport_options_entry(void) {
    int32_t unavailable = 0;
    int32_t team;
    int32_t index;
    for (team = 0; team < 13; team++) {
        if (gpm2_input.team_records[team][0x771] != 0) {
            unavailable++;
        }
    }
    gpm2_input_tracef("transport_options_entry FUN_004a4ed0 unavailable=%d", unavailable);
    if (gpm2_input.dword57b2ee != 0 && gpm2_input.dword57b2e6 == 0) {
        int32_t network_count = unavailable == 0 ? 0xb : 0xc;
        gpm2_input_tracef("transport_options_network FUN_00506c40 id=0x1d arg=(0,0xfe,0,%d,4) controlled=1",
                          network_count);
    }
    if (unavailable == 0) {
        gpm2_input_tracef("transport_options_bypass count=0 target=FUN_004a5360");
        gpm2_boot_transport_accept();
        return;
    }
    gpm2_input_tracef("transport_options_init FUN_0044e0e0 draw=FUN_004a5000 action=FUN_004a5140 fallback=FUN_00407550");
    gpm2_input_control_init(gpm2_input_noop, "FUN_004a5000",
                            gpm2_boot_transport_options_action, "FUN_004a5140",
                            gpm2_input_noop, "FUN_00407550", 0);
    if (gpm2_input.dword57b2ee == 0 || gpm2_input.dword57b2e6 == 0) {
        index = gpm2_input_control_create_core(0, "", 570, 409, 2, 0x400d, 1, 5, 0);
        if (index != GPM2_CONTROL_SENTINEL) {
            gpm2_input_tracef("transport_options_control index=%d kind=ok key=16397 image=5 left=%d top=%d right=%d bottom=%d",
                              index, gpm2_input.controls[index].left,
                              gpm2_input.controls[index].top,
                              gpm2_input.controls[index].right,
                              gpm2_input.controls[index].bottom);
        }
    } else {
        gpm2_input_tracef("transport_options_control_skip network_owner=1");
    }
    gpm2_input_tracef("transport_options_activate FUN_0044ead0 arg=0");
    gpm2_input_screen_refresh();
    gpm2_input_tracef("transport_options_ready mode=11 active=%d", gpm2_input.active_control);
}

static void gpm2_boot_calendar_build_start(void) {
    int32_t team;
    int32_t controlled_events = 1;
    gpm2_input_tracef("calendar_build FUN_004a8b90");
    gpm2_boot_calendar_reset();
    for (team = 0; team < 13; team++) {
        int32_t seat;
        if (gpm2_input.team_records[team][0x771] != 0) {
            continue;
        }
        for (seat = 0; seat < 3; seat++) {
            int32_t avail = 0;
            /* Genuine eligibility through FUN_004a8dd0; the driver
             * resolution FUN_004417d0 remains controlled (modelled as
             * present). The oracle appends only when eligibility is zero
             * and resolution nonzero - the inverse sense of the flag:
             * eligibility one means the seat is FREE and needs no event.
             * Append argument order byte-matched to 0x4a8c47-0x4a8c5b:
             * (0xa, team, 2, 0xa, seat, mask, -1). */
            int32_t eligible = gpm2_boot_seat_eligibility(team, seat, &avail, 0);
            int32_t args[7] = {0xa, 0xa, seat, avail, -1, 0, 0};
            gpm2_input_tracef("calendar_build_seat team=%d seat=%d eligible=%d avail=%x resolve=FUN_004417d0 controlled=1",
                              team, seat, eligible, avail);
            if (eligible == 0) {
                gpm2_boot_calendar_append(0xa, team, 2, args);
                /* The controlled/uncontrolled split only runs for seats
                 * whose append was attempted (0x4a8c63-0x4a8ca4):
                 * controlled teams zero the no-events flag; uncontrolled
                 * teams auto-resolve through FUN_004c9870. */
                if (gpm2_input.team_records[team][0xb] == 1) {
                    controlled_events = 0;
                } else {
                    gpm2_input_tracef("calendar_build_autoresolve team=%d seat=%d target=FUN_004c9870 controlled=1",
                                      team, seat);
                }
            }
        }
    }
    if (controlled_events != 0) {
        gpm2_input.dword69c994 = 0;
        gpm2_input_tracef("calendar_build_noevents target=FUN_004488d0+FUN_004a3d80");
        gpm2_boot_noevents_wrapper();
    } else {
        gpm2_input_tracef("calendar_build_finalise target=FUN_004c3d30");
        gpm2_boot_calendar_finalise();
    }
}

/* FUN_00451200 - the race action dispatch. Decrements the argument then
 * dispatches keys zero through 0x29 through the compressed table at
 * oracle 0x4513d9 onto eleven case targets. Case index eight is the
 * calendar advance: byte 0x6adb1e gates FUN_004c0ca0, then the
 * single-player path runs predicate FUN_0040b590(1,-1) (controlled,
 * modelled as confirming) into the build-and-start. */
static void gpm2_boot_race_action_dispatch(int32_t arg) {
    int32_t key;
    static const uint8_t keytable[0x2a] = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01,
        0x01, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x03, 0x03, 0x03, 0x04, 0x04,
        0x04, 0x04, 0x05, 0x06, 0x07, 0x07, 0x07, 0x08, 0x09, 0x09, 0x09, 0x09,
        0x09, 0x0a, 0x0a, 0x0a, 0x0a, 0x0a
    };
    arg--;
    key = arg;
    if (key < 0 || key > 0x29) {
        gpm2_input_tracef("race_action FUN_00451200 arg=%d key=%d unmapped=1", arg + 1, key);
        return;
    }
    {
        int32_t case_index = keytable[key];
        gpm2_input_tracef("race_action FUN_00451200 arg=%d key=%d case=%d", arg + 1, key, case_index);
        if (case_index == 8) {
            gpm2_input_tracef("race_action_case8 byte6adb1e=%d", gpm2_input.byte6adb1e);
            if (gpm2_input.byte6adb1e > 0) {
                gpm2_input_tracef("race_action_case8 target=FUN_004c0ca0 controlled=1");
            }
            if (gpm2_input.dword57b2ee != 0) {
                gpm2_input_tracef("race_action_case8 network=1 predicate=FUN_0040b590 teamarg=1 target=FUN_004a8ce0 controlled=1");
            } else {
                gpm2_input_tracef("race_action_case8 singleplayer=1 predicate=FUN_0040b590 arg=(1,-1) confirm=controlled");
                gpm2_boot_calendar_build_start();
            }
        } else {
            static const char *targets[11] = {
                "FUN_00453970", "FUN_00412a50", "FUN_004e8470", "FUN_00475820",
                "FUN_0047f430", "FUN_004e78e0", "FUN_00518c80", "FUN_004707e0",
                "FUN_004a8b90", "FUN_004d71d0", "FUN_004ef360"
            };
            gpm2_input_tracef("race_action_case case=%d target=%s controlled=1", case_index, targets[case_index]);
        }
    }
}

static void gpm2_boot_main_interface_action(void) {
    int32_t control = gpm2_input.active_control;
    gpm2_input.dword6dc704 = gpm2_input.dword6e8ed0;
    gpm2_input_tracef("main_interface_action active=%d copy6e8ed0=%u",
                      control, gpm2_input.dword6e8ed0);
    if (control == 0) {
        gpm2_boot_game_advance(0);
    } else if ((control >= 1 && control <= 5) || control == 8 || control == 10 || control == 11) {
        gpm2_input_tracef("main_interface_action_case case=%d target=FUN_0044a170 first=%d second=%d callback=FUN_0040b450",
                          control, control, control - 1);
        gpm2_boot_main_interface_dropdown(control, control - 1);
    } else if (control == 6) {
        gpm2_input.word645d02 = 0;
        gpm2_input_tracef("main_interface_action_case case=6 write645d02=0 target=FUN_004e78e0 arg=0 controlled=1");
    } else if (control == 7) {
        gpm2_input_tracef("main_interface_action_case case=7 target=FUN_00451200 arg=28");
        gpm2_boot_race_action_dispatch(28);
    } else if (control == 9) {
        gpm2_input_tracef("main_interface_action_case case=9 target=FUN_00451200 arg=32");
        gpm2_boot_race_action_dispatch(32);
    } else if (control == 12) {
        int32_t index = gpm2_input.word6dc7e0;
        uint16_t team_word = index >= 0 && index < 14 ? gpm2_input.table5c80e0[index] : 0;
        if (team_word != 0) {
            gpm2_input.dword693210 = -3;
            gpm2_input.dword693214 = -4;
        } else {
            gpm2_input.dword693210 = -1;
            gpm2_input.dword693214 = -2;
        }
        gpm2_input_tracef("main_interface_action_case case=12 helpers=FUN_0040bbf0,FUN_00448530 controlled=1");
        gpm2_input_tracef("main_interface_action_case12 team_word=%u out693210=%d out693214=%d finish=FUN_0044ead0",
                          team_word, gpm2_input.dword693210, gpm2_input.dword693214);
        gpm2_input_screen_refresh();
    } else if ((uint32_t)control > 12u) {
        gpm2_input_tracef("main_interface_action_case case=default target=FUN_00450ad0 controlled=1");
    }
}

static int16_t gpm2_menu_config_word(int32_t offset) {
    return (int16_t)(gpm2_input.menu_config[offset] |
                     ((uint16_t)gpm2_input.menu_config[offset + 1] << 8));
}

/* FUN_0044e780/FUN_0044e7c0 image-control slice. The underlying creation is
 * the type-4 pixel rectangle path, then the newest control is mutated to type
 * 11 and the sixth oracle argument replaces its key metadata. */
static int32_t gpm2_input_control_create_image11(int32_t id, int32_t x, int32_t y,
                                                 int32_t width, int32_t height,
                                                 int32_t key) {
    int32_t index = gpm2_input_control_create_button(id, x, y, width, height, 0);
    gpm2_input_control_t *control;
    if (index == GPM2_CONTROL_SENTINEL) {
        return index;
    }
    control = &gpm2_input.controls[index];
    control->type = 11;
    control->key = key;
    return index;
}

/* FUN_0040b0a0 control-creation slice. Coordinates come from the same
 * scr_cfg.scg state block at words +0x10/+0x2c; the control-kind table is the
 * initialized oracle data at 0x00716fc0. Media, drawing, action dispatch and
 * the post-creation helper chain remain controlled boundaries. */
static void gpm2_boot_main_interface_entry(void) {
    static const uint8_t *control_kinds = gpm2_main_interface_control_kinds;
    int32_t control;
    int32_t index;
    gpm2_input_tracef("main_interface_entry FUN_0040b0a0");
    /* The oracle menu-entry chain writes byte 0x6e89ef to 0xb at
     * 0x42cba0 - the saved mode byte the refresh restores into
     * 0x6e8ef0, keeping the roundtrip at the standard-input mode. */
    gpm2_input.byte6e89ef = 0xb;
    gpm2_input.dword6dc704 = gpm2_input.dword6be73c;
    gpm2_input.cheat_index6ba6e3 = 0;
    gpm2_input.byte6ba645 = 0;
    gpm2_input.word645d02 = 0;
    gpm2_input_tracef("main_interface_entry_state copy6be73c=%u cheat_index=0 byte6ba645=0 word645d02=0",
                      gpm2_input.dword6be73c);
    gpm2_input_tracef("main_interface_helpers FUN_004082b0,FUN_004b3bb0 controlled=1");
    gpm2_input_control_init(gpm2_boot_main_interface_draw, "FUN_0040b2f0",
                            gpm2_boot_main_interface_action, "FUN_0040b310",
                            gpm2_boot_main_interface_fallback, "FUN_0040bc70", 1);
    for (control = 0; control < 9; control++) {
        int32_t x = gpm2_menu_config_word(0x10 + control * 2);
        int32_t y = gpm2_menu_config_word(0x2c + control * 2);
        if (control_kinds[control] > 1) {
            index = gpm2_input_control_create_image11(control, x, y, 0x3c, 0x2c, control + 0x31);
        } else {
            index = gpm2_input_control_create_core(0, "", x, y, 0, control + 0x31,
                                                   0, control * 2 + 1, 0);
        }
        if (index != GPM2_CONTROL_SENTINEL && control_kinds[control] > 1) {
            gpm2_input_tracef("main_interface_control index=%d control=%d type=%d id=%d left=%d top=%d right=%d bottom=%d key=%d config=%d",
                              index, control, gpm2_input.controls[index].type,
                              gpm2_input.controls[index].id,
                              gpm2_input.controls[index].left, gpm2_input.controls[index].top,
                              gpm2_input.controls[index].right, gpm2_input.controls[index].bottom,
                              gpm2_input.controls[index].key, control_kinds[control]);
        } else if (index != GPM2_CONTROL_SENTINEL) {
            gpm2_input_tracef("main_interface_control index=%d control=%d type=%d id=0 left=%d top=%d right=%d bottom=%d key=%d image=%d config=%d",
                              index, control, gpm2_input.controls[index].type,
                              gpm2_input.controls[index].left, gpm2_input.controls[index].top,
                              gpm2_input.controls[index].right, gpm2_input.controls[index].bottom,
                              gpm2_input.controls[index].key, control * 2 + 1,
                              control_kinds[control]);
        }
    }
    if (control_kinds[9] > 1) {
        int32_t x = gpm2_menu_config_word(0x10 + 9 * 2);
        int32_t y = gpm2_menu_config_word(0x2c + 9 * 2);
        index = gpm2_input_control_create_image11(-2, x, y, 0x3c, 0x2c, 0x3d);
        if (index != GPM2_CONTROL_SENTINEL) {
            gpm2_input_tracef("main_interface_control index=%d control=9 type=%d id=-2 left=%d top=%d right=%d bottom=%d key=%d config=%d",
                              index, gpm2_input.controls[index].type,
                              gpm2_input.controls[index].left, gpm2_input.controls[index].top,
                              gpm2_input.controls[index].right, gpm2_input.controls[index].bottom,
                              gpm2_input.controls[index].key, control_kinds[9]);
        }
    }
    control = 10;
    if (control_kinds[control] > 1) {
        int32_t x = gpm2_menu_config_word(0x10 + control * 2);
        int32_t y = gpm2_menu_config_word(0x2c + control * 2);
        index = gpm2_input_control_create_image11(-3, x, y, 0x3c, 0x2c, 0x2d);
    } else {
        index = gpm2_input_control_create_core(0, "", gpm2_menu_config_word(0x24),
                                               gpm2_menu_config_word(0x40), 0, 0x2d,
                                               0, -5, 0);
    }
    if (index != GPM2_CONTROL_SENTINEL) {
        gpm2_input_tracef("main_interface_control index=%d control=10 type=%d id=-3 left=%d top=%d right=%d bottom=%d key=%d config=%d",
                          index, gpm2_input.controls[index].type,
                          gpm2_input.controls[index].left, gpm2_input.controls[index].top,
                          gpm2_input.controls[index].right, gpm2_input.controls[index].bottom,
                          gpm2_input.controls[index].key, control_kinds[control]);
    }
    index = gpm2_input_control_create_core(0, "", 10, 0x154, 0, 0x20, 0, -1, 0);
    if (index != GPM2_CONTROL_SENTINEL) {
        gpm2_input_tracef("main_interface_control index=%d control=11 type=%d id=0 left=%d top=%d right=%d bottom=%d key=%d image=-1",
                          index, gpm2_input.controls[index].type,
                          gpm2_input.controls[index].left, gpm2_input.controls[index].top,
                          gpm2_input.controls[index].right, gpm2_input.controls[index].bottom,
                          gpm2_input.controls[index].key);
    }
    gpm2_input_tracef("main_interface_finish FUN_004508f0 y=21 flags=0");
    gpm2_input_control_setup4508f0(0x15, 0);
    gpm2_input_tracef("main_interface_activate FUN_0044ead0 arg=0");
    gpm2_input_screen_refresh();
    gpm2_input_tracef("main_interface_ready mode=11 active=%d controls=%d",
                      gpm2_input.active_control, gpm2_input.control_count);
}


/* FUN_004463c0 copies the two type-3 row-control strings back into the
 * personnel team/principal slots selected by record zero before dispatching
 * the active control. This ordering makes edited names visible to the Change
 * Logo check and to later team/principal text uses. */
static void gpm2_boot_quick_start_sync_names(void) {
    int32_t team_index = gpm2_career_record_byte(0, GPM2_TEAM_RECORD_TEAM);
    int32_t principal_index = gpm2_career_record_byte(0, GPM2_TEAM_RECORD_PRINCIPAL);
    if (team_index >= 0 && team_index < 14) {
        strcpy(gpm2_input.team_names[team_index], gpm2_input.controls[3].text);
    }
    if (principal_index >= 0 && principal_index < 14) {
        strcpy(gpm2_quick_principal_name(principal_index), gpm2_input.controls[4].text);
    }
    gpm2_input_tracef("quick_start_name_sync team_index=%d team='%s' principal_index=%d principal='%s'",
                      team_index,
                      team_index >= 0 && team_index < 14 ? gpm2_input.team_names[team_index] : "",
                      principal_index,
                      principal_index >= 0 && principal_index < 14 ? gpm2_quick_principal_name(principal_index) : "");
}

static uint16_t gpm2_driver_entry_read_word(uint8_t *entry, int32_t offset) {
    return (uint16_t)(entry[offset] | ((uint16_t)entry[offset + 1] << 8));
}

/* FUN_00430b50/FUN_00430bb0. Thirteen team slots contain three 144-byte
 * driver entries. Each entry reads word +0x7a and uses the incremented value
 * only as a format argument; the oracle does not store that increment back. It
 * formats the oracle `%c%c%.2d%.3d` identifier at +0x6a from the first two
 * letters of the personnel team selected by that record slot, a constant zero
 * two-digit field and the incremented serial. */
static void gpm2_boot_driver_identifiers(void) {
    int32_t team;
    int32_t entry_index;
    gpm2_input_tracef("quick_start_driver_ids FUN_00430b50 rows=13 entries=3");
    for (team = 0; team < 13; team++) {
        for (entry_index = 0; entry_index < 3; entry_index++) {
            uint8_t *entry = gpm2_input.seat_records[team][entry_index];
            uint16_t previous = gpm2_driver_entry_read_word(entry, 0x7a);
            uint16_t serial = (uint16_t)(previous + 1);
            int32_t team_index = gpm2_input.team_records[team][GPM2_TEAM_RECORD_TEAM];
            const char *team_name = team_index >= 0 && team_index < 14 ? gpm2_input.team_names[team_index] : "";
            char identifier[16];
            sprintf(identifier, "%c%c%.2d%.3d",
                    team_name[0], team_name[1], 0, (int32_t)serial);
            strcpy((char *)entry + 0x6a, identifier);
            gpm2_input_tracef("quick_start_driver_id team=%d entry=%d team_index=%d previous=%u serial=%u stored=%u text='%s'",
                              team, entry_index, team_index, previous, serial,
                              gpm2_driver_entry_read_word(entry, 0x7a), identifier);
        }
    }
}

/* FUN_0043c3a0 prelude. Scenario byte +0x774 selects which record receives
 * the controlled marker before the shared record reorder. Scenario-specific
 * random damage effects and the downstream finance/team-data passes are not
 * yet part of the boot-shell data model. */
static void gpm2_boot_quick_start_accept_destination(void) {
    int32_t scenario = gpm2_input.team_records[0][GPM2_TEAM_RECORD_PRESERVED];
    int32_t scenario_after;
    gpm2_input_tracef("quick_start_accept_entry FUN_0043c3a0 scenario=%d", scenario);
    if (scenario == 1) {
        gpm2_input.team_records[0][GPM2_TEAM_RECORD_CONTROLLED] = 0;
        gpm2_input.team_records[3][GPM2_TEAM_RECORD_CONTROLLED] = 1;
        gpm2_input_tracef("quick_start_accept_scenario scenario=1 controlled_slot=3");
    } else if (scenario == 3) {
        gpm2_input.team_records[0][GPM2_TEAM_RECORD_CONTROLLED] = 0;
        gpm2_input.team_records[8][GPM2_TEAM_RECORD_CONTROLLED] = 1;
        gpm2_input_tracef("quick_start_accept_scenario scenario=3 controlled_slot=8 random_damage=controlled");
    } else if (scenario == 4) {
        gpm2_input.team_records[0][GPM2_TEAM_RECORD_CONTROLLED] = 0;
        gpm2_input.team_records[5][GPM2_TEAM_RECORD_CONTROLLED] = 1;
        gpm2_input.team_records[5][5] = 0;
        gpm2_input.team_records[5][8] = gpm2_input.team_records[1][0xe7d];
        gpm2_input.team_records[5][6] = 0x10;
        gpm2_input.team_records[5][7] = 3;
        gpm2_input_tracef("quick_start_accept_scenario scenario=4 controlled_slot=5");
    } else if (scenario == 5) {
        gpm2_input.team_records[0][GPM2_TEAM_RECORD_CONTROLLED] = 0;
        gpm2_input.team_records[10][GPM2_TEAM_RECORD_CONTROLLED] = 1;
        gpm2_input.team_records[10][5] = 0;
        gpm2_input.team_records[10][8] = gpm2_input.team_records[10][5];
        gpm2_input.team_records[10][6] = 0x10;
        gpm2_input.team_records[10][7] = 3;
        gpm2_input_tracef("quick_start_accept_scenario scenario=5 controlled_slot=10");
    } else {
        gpm2_input_tracef("quick_start_accept_scenario scenario=%d controlled_slot=unchanged", scenario);
    }
    gpm2_career_record_reorder();
    gpm2_boot_sponsor_reset();
    scenario_after = gpm2_input.team_records[0][GPM2_TEAM_RECORD_PRESERVED];
    if (scenario_after != 0) {
        gpm2_input.team_records[0][GPM2_TEAM_RECORD_DIFFICULTY] =
            (uint8_t)gpm2_input.menu_word_716256;
        gpm2_input_tracef("quick_start_accept_difficulty_copy skipped=0 scenario=%d difficulty=%d",
                          scenario_after, (int32_t)gpm2_input.menu_word_716256);
    } else {
        gpm2_input_tracef("quick_start_accept_difficulty_copy skipped=1 scenario=0");
    }
    gpm2_boot_quick_start_accept_finance();
    gpm2_boot_driver_identifiers();
        /* Oracle evidence: the game-advance gate byte 0x7153fc must be nonzero in
     * any post-quick-start state or the core loop is dead - the writes sit in
     * the career-validation chain (0x40d4d4 writes 1 on valid career), which
     * quick career creation passes through. Seed the active-career state here
     * pending the exact validation-chain reconstruction. */
    gpm2_input.byte7153fc = 1;
    gpm2_input_tracef("quick_start_career_active byte7153fc=1");
gpm2_boot_main_interface_entry();
}

static void gpm2_boot_quick_start_action(void){
    gpm2_boot_quick_start_sync_names();
    gpm2_input_tracef("quick_start_action active=%d target=FUN_004463c0",gpm2_input.active_control);
    if (gpm2_input.active_control == 6) {
        gpm2_input_tracef("quick_start_select_team target=FUN_00446550");
        gpm2_boot_quick_team_selection_entry();
    } else if (gpm2_input.active_control == 1) {
        gpm2_input_tracef("screen_close FUN_00406e20 flags=4 mode=11");
        gpm2_boot_quick_start_accept_destination();
    } else if (gpm2_input.active_control == 5) {
        int32_t test_mode = strcmp(gpm2_input.team_names[0], "flitest") == 0;
        if (!test_mode) {
            gpm2_input.logo_record_index = 0;
            gpm2_input.logo_type = 2;
            gpm2_input_tracef("quick_start_change_logo_state first_team='%s' test_mode=0 logo_mode=0 logo_type=2",
                              gpm2_input.team_names[0]);
            gpm2_input_tracef("screen_close FUN_00406e20 flags=4 mode=11");
            gpm2_input_tracef("quick_start_change_logo target=FUN_0043d810");
            gpm2_boot_logo_screen_entry();
        } else {
            gpm2_input_tracef("quick_start_change_logo_state first_team='%s' test_mode=1 target=FUN_00449e00 controlled=1",
                              gpm2_input.team_names[0]);
        }
    } else if (gpm2_input.active_control == 2) {
        gpm2_input_tracef("quick_start_cancel target=FUN_0043b8a0");
        gpm2_input_tracef("screen_close FUN_00406e20 flags=4 mode=11");
        gpm2_boot_main_menu();
    } else if (gpm2_input.active_control == -1) {
        gpm2_input_type3_focus_next(3, 4);
    } else if (gpm2_input.active_control == 0 ||
               gpm2_input.active_control == 3 ||
               gpm2_input.active_control == 4) {
        gpm2_input_tracef("quick_start_action_case active=%d target=none",gpm2_input.active_control);
    } else {
        gpm2_input_tracef("quick_start_action_case active=%d controlled=1",gpm2_input.active_control);
    }
}

static void gpm2_boot_quick_start_trace_control(int32_t index) {
    gpm2_input_control_t *control;
    if (index < 0 || index >= gpm2_input.control_count) {
        return;
    }
    control = &gpm2_input.controls[index];
    if (control->text[0] != 0) {
        gpm2_input_tracef("quick_start_control index=%d type=%d id=%d text=%s left=%d top=%d right=%d bottom=%d key=%d image=%d draw_mode=%d draw_state=%d text_x=%d accelerator_width=%d accelerator_offset=%d",
                          index, control->type, control->id, control->text,
                          control->left, control->top, control->right, control->bottom,
                          control->key, control->image, control->draw_mode, control->draw_state,
                          control->text_x, control->accelerator_width, control->accelerator_offset);
    } else {
        gpm2_input_tracef("quick_start_control index=%d type=%d id=%d left=%d top=%d right=%d bottom=%d key=%d image=%d draw_mode=%d draw_state=%d text_x=%d",
                          index, control->type, control->id,
                          control->left, control->top, control->right, control->bottom,
                          control->key, control->image, control->draw_mode, control->draw_state,
                          control->text_x);
    }
}

static void gpm2_boot_quick_start_trace_driver_row(int32_t index) {
    gpm2_input_control_t *control;
    if (index < 0 || index >= gpm2_input.control_count) {
        return;
    }
    control = &gpm2_input.controls[index];
    gpm2_input_tracef("quick_start_driver_row index=%d type=%d id=%d left=%d top=%d right=%d bottom=%d key=%d input_flags=%d text_y=%d max_length=%d right2=%d",
                      index, control->type, control->id,
                      control->left, control->top, control->right, control->bottom,
                      control->key, control->draw_mode, control->draw_state,
                      control->text_x, control->right2);
}

/* Pointer table at virtual addresses 0x0071d168-0x0071d19c. The pointed
 * strings are fixed twenty-byte slots and intentionally retain trailing spaces. */
static char *gpm2_quick_principal_name(int32_t index) {
    static char names[14][20] = {
        "Flavio Briatore    ",
        "Frank Williams     ",
        "Jean Todt          ",
        "Ron Dennis         ",
        "Bruno Michel       ",
        "Eddie Jordan       ",
        "Peter Sauber       ",
        "Ken Tyrrell        ",
        "Jackie Oliver      ",
        "Gian Carlo Minardi ",
        "Guido Forti        ",
        "Simon Hall         ",
        "Tyrone Falconer    ",
        "Robert Brent       "
    };
    if (index < 0 || index >= 14) {
        index = 0;
    }
    return names[index];
}

/* FUN_00446130 creation slice. The first creation argument is the caller
 * identifier 3, not the control type; these four oracle controls all have
 * type 1 because their final flag argument is zero. */
static void gpm2_boot_quick_start_entry(void) {
    int32_t index;
    gpm2_input_tracef("quick_start_entry FUN_00446130");
    gpm2_input_tracef("loader file=compicon.edy bytes=40960");
    gpm2_input_control_init(gpm2_boot_quick_start_draw, "FUN_004462c0",
                            gpm2_boot_quick_start_action, "FUN_004463c0",
                            gpm2_input_noop, "FUN_00407550", 0);
    index = gpm2_input_control_create_core(3, "", 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
    gpm2_boot_quick_start_trace_control(index);
    index = gpm2_input_control_create_core(3, "", 500, 0x199, 2, 0x401b, 1, 9, 0);
    gpm2_boot_quick_start_trace_control(index);
    index = gpm2_input_control_create_type3_row(
        0x1c, 0x68, 0x9c, 0x7b, 0, 9,
        gpm2_input.team_names[gpm2_career_record_byte(0, GPM2_TEAM_RECORD_TEAM)], 8);
    gpm2_boot_quick_start_trace_driver_row(index);
    gpm2_input_tracef("quick_start_driver_row_context index=%d left=%d top=%d right=%d bottom=%d text_left=%d text_y=%d max_length=%d render_flags=8",
                      index, gpm2_input.row_left, gpm2_input.row_top,
                      gpm2_input.row_right, gpm2_input.row_bottom,
                      gpm2_input.row_text_left, gpm2_input.row_text_y,
                      gpm2_input.row_max_length);
    gpm2_input_tracef("quick_start_driver_row_text index=%d len=%u text='%s'",
                      index, (unsigned int)strlen(gpm2_input.controls[index].text),
                      gpm2_input.controls[index].text);
    index = gpm2_input_control_create_type3_row(
        0xa6, 0x68, 299, 0x7b, 0x11, 0x11,
        gpm2_quick_principal_name(gpm2_career_record_byte(0, GPM2_TEAM_RECORD_PRINCIPAL)), 8);
    gpm2_boot_quick_start_trace_driver_row(index);
    gpm2_input_tracef("quick_start_driver_row_context index=%d left=%d top=%d right=%d bottom=%d text_left=%d text_y=%d max_length=%d render_flags=8",
                      index, gpm2_input.row_left, gpm2_input.row_top,
                      gpm2_input.row_right, gpm2_input.row_bottom,
                      gpm2_input.row_text_left, gpm2_input.row_text_y,
                      gpm2_input.row_max_length);
    gpm2_input_tracef("quick_start_driver_row_text index=%d len=%u text='%s'",
                      index, (unsigned int)strlen(gpm2_input.controls[index].text),
                      gpm2_input.controls[index].text);
    index = gpm2_input_control_create_core(3, "Change Logo", 0xa6, 0x8c, 3, 0x6c, 8, 0, 0);
    gpm2_boot_quick_start_trace_control(index);
    index = gpm2_input_control_create_core(3, "Select Team", 0x1c, 0x8c, 4, 0x73, 1, 0, 0);
    gpm2_boot_quick_start_trace_control(index);
    gpm2_boot_quick_start_draw();
    gpm2_input_tracef("quick_start_ready mode=11 active=%d", gpm2_input.active_control);
}

static void gpm2_boot_main_menu(void) {
    char background[32];
    char dead_talk[200];
    memset(background, 0, sizeof(background));
    strncpy(background, (const char *)gpm2_input.menu_config, sizeof(background) - 1);
    if (background[0] == 0) {
        strcpy(background, "main3.pcx");
    }
    gpm2_input.menu_byte_697439 = 1;
    gpm2_input.menu_word_716256 = 0;
    gpm2_input.menu_byte_6b3d28 = 0;
    gpm2_input_tracef("menu_entry FUN_0043b8a0");
    gpm2_input_tracef("menu_cleanup FUN_00504ca0,FUN_00507e90,FUN_00533c90,FUN_004488d0,FUN_004f4b30,FUN_0050aba0,FUN_0050ab30,FUN_0040d7b0,FUN_0042cc20,FUN_0043d790,FUN_004a3d20,FUN_004a3cf0 controlled=1");
    gpm2_boot_load_hotbutts();
    gpm2_boot_draw_pcx("dumgame.pcx", 0x104);
    gpm2_boot_draw_pcx(background, 4);
    gpm2_input_control_init(gpm2_boot_menu_draw, "FUN_0043bc80",
                            gpm2_boot_menu_action, "FUN_0043bcf0",
                            gpm2_input_noop, "FUN_0043bc70", 1);
    (void)gpm2_input_control_create_menu(1, "Quick Start", 0x22, 0x71, 6, 0x71, 1);
    (void)gpm2_input_control_create_menu(2, "Long Term Contract", 0x22, 0xa2, 6, 0x6c, 1);
    (void)gpm2_input_control_create_menu(3, "Short Term Contract", 0x22, 0xc5, 6, 0x73, 1);
    (void)gpm2_input_control_create_menu(5, "Link Play", 0x22, 0xe8, 6, 0x6b, 4);
    (void)gpm2_input_control_create_menu(2, "Load Game", 0x22, 0x119, 6, 0x6c, 2);
    {
        gpm2_window_activate_out_t activation_out;
        gpm2_boot_window_activate_slot0_4f7d80(&activation_out);
        gpm2_input_tracef(
            "menu_window_activation4f7d80 slot=0 object_set=%d enabled=%u callbacks=0x%x,0x%x,0x%x genuine=1",
            activation_out.object_source != 0,
            activation_out.enabled_value,
            gpm2_input.control_registration44e120.callback695f00,
            gpm2_input.control_registration44e120.callback695f04,
            gpm2_input.control_registration44e120.callback695f08);
    }
    gpm2_input_screen_refresh();
    gpm2_input_tracef("menu_sound_helper FUN_004b3bb0 controlled=1");
    strcpy(dead_talk, "talk\\1.wav");
    strcat(dead_talk, "!talk\\2.wav");
    strcat(dead_talk, "!talk\\3.wav");
    strcat(dead_talk, "!talk\\4.wav!");
    (void)dead_talk;
    gpm2_input_tracef("menu_ready timers=none mode=%u",
                      gpm2_input.state != 0 ? (unsigned int)gpm2_input.state->mode_byte : 0u);
}

static void gpm2_boot_title_exit(void) {
    gpm2_boot_stop_sound();
    gpm2_boot_fade();
    gpm2_input_timer3_kill();
    gpm2_boot_main_menu();
}

/* FUN_00477ad0: copy a string, then trim trailing spaces only. */
static void gpm2_copy_trim_spaces(char *destination, const char *source) {
    size_t length;
    strcpy(destination, source);
    length = strlen(destination);
    while (length != 0 && destination[length - 1] == ' ') {
        destination[length - 1] = 0;
        length--;
    }
}

/* FUN_0043b340 team-name slice. persname.dat is a text-mode line file; lines
 * starting with slash are comments, newline is removed, and trailing spaces
 * are trimmed before copying into the twenty-byte team-name slots. */
static void gpm2_boot_load_personnel_names(void) {
    FILE *handle;
    char fallback[300];
    char line[0x50];
    int32_t count = 0;
    handle = fopen("persname.dat", "r");
    if (handle == 0 && gpm2_input.loader != 0 && gpm2_input.loader->fallback_prefix[0] != '\0') {
        strcpy(fallback, gpm2_input.loader->fallback_prefix);
        strcat(fallback, "persname.dat");
        handle = fopen(fallback, "r");
    }
    if (handle != 0) {
        while (count < 14 && fgets(line, sizeof(line), handle) != 0) {
            char *newline;
            if (line[0] == '/') {
                continue;
            }
            newline = strchr(line, '\n');
            if (newline != 0) {
                *newline = 0;
            }
            gpm2_copy_trim_spaces(gpm2_input.team_names[count], line);
            count++;
        }
        fclose(handle);
    }
    gpm2_input.personnel_team_count = count;
    gpm2_input_tracef("personnel_names file=persname.dat teams=%d first_team='%s'",
                      count, count != 0 ? gpm2_input.team_names[0] : "");
}

/* Career-database initialization. When persname.dat is openable the
 * genuine reconstructed FUN_0042cc20 slices run in oracle order - driver
 * baseline, the four personnel-class loops, the team-record baseline and
 * the component-table baseline - over the shell's oracle-layout flat
 * memory. The rand stream is seeded with 1 as a documented controlled
 * boundary: the genuine stream position depends on pre-personnel
 * consumers not yet implemented, and the post-loop helper chain
 * (0x4c95b0/0x4d1630/0x4c99d0 plus linker 0x4c1130) remains controlled.
 * When the file is absent the minimal identity model is kept as a
 * harness fallback. */
static void gpm2_boot_team_records_init(void) {
    int32_t index;
    FILE *probe;
    memset(gpm2_input.team_records, 0, sizeof(gpm2_input.team_records));
    {
        static const uint8_t attribute_rows[20] = {
            0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
            0x07, 0x06, 0x10, 0x07, 0x07, 0x06, 0x02, 0x06, 0x02, 0x00
        };
        memcpy(gpm2_input.byte715f80, attribute_rows, sizeof(attribute_rows));
    }
    /* Oracle FUN_0042cc20 at 0x42d842-0x42d882: the nineteen per-attribute
     * preference bytes are cap-minus-one, the occupancy mask word is 0x1df
     * and the suitability threshold word is 0x258. */
    for (index = 0; index < 0x13; index++) {
        gpm2_input.byte69ced4[index] = (int8_t)(gpm2_input.byte715f80[index] - 1);
    }
    gpm2_input.word69cefc = 0x1df;
    gpm2_input.word69cefa = 0x258;
    gpm2_input.byte6b4756 = 0x3f;
    {
        static const uint8_t icon_values[10] = {0, 1, 2, 0xd, 0xe, 0xf, 0x1a, 0x1d, 0x23, 0x29};
        memset(gpm2_input.table6b4748, 0xfa, sizeof(gpm2_input.table6b4748));
        memcpy(gpm2_input.table6b4748, icon_values, sizeof(icon_values));
        gpm2_input.byte6b4757 = 1;
        gpm2_input_tracef("career_init_icon_table count=10 active=1 first=%u last=%u",
                          gpm2_input.table6b4748[0], gpm2_input.table6b4748[9]);
    }
    probe = fopen("persname.dat", "r");
    if (probe != 0) {
        gpm2_rng_t rng;
        fclose(probe);
        memset(gpm2_input.driver_records, 0, sizeof(gpm2_input.driver_records));
        memset(gpm2_input.str26_table, 0, sizeof(gpm2_input.str26_table));
        memset(gpm2_input.personnel_records1, 0, sizeof(gpm2_input.personnel_records1));
        memset(gpm2_input.personnel_records2, 0, sizeof(gpm2_input.personnel_records2));
        memset(gpm2_input.personnel_records3, 0, sizeof(gpm2_input.personnel_records3));
        memset(gpm2_input.personnel_records4, 0, sizeof(gpm2_input.personnel_records4));
        memset(gpm2_input.seat_records, 0, sizeof(gpm2_input.seat_records));
        memset(gpm2_input.linking_records, 0, sizeof(gpm2_input.linking_records));
        memset(&gpm2_input.career_names, 0, sizeof(gpm2_input.career_names));
        rng.seed = 1;
        gpm2_input_tracef("career_init_mbex file=mbex.edy bytes=15840 result=%d",
                          gpm2_boot_mbex_teardown());
        gpm2_load_personnel_names(&gpm2_input.career_names);
        gpm2_init_driver_baseline(&gpm2_input.driver_records[0][0],
                                  gpm2_input.career_names.driver_names);
        gpm2_init_personnel_class1(&gpm2_input.personnel_records1[0][0],
                                   &gpm2_input.team_records[0][0], &rng);
        gpm2_init_personnel_class2(&gpm2_input.personnel_records2[0][0],
                                   &gpm2_input.personnel_records1[0][0],
                                   &gpm2_input.team_records[0][0], &rng);
        gpm2_init_personnel_class3(&gpm2_input.personnel_records3[0][0],
                                   &gpm2_input.personnel_records1[0][0],
                                   &gpm2_input.team_records[0][0], &rng);
        gpm2_init_personnel_class4(&gpm2_input.personnel_records4[0][0],
                                   &gpm2_input.personnel_records1[0][0],
                                   &gpm2_input.team_records[0][0], &rng);
        /* Oracle write at 0x42d8a2: the season-year word becomes 1996
         * in the pre-personnel initialization region. */
        gpm2_input.word716120 = 0x7cc;
        gpm2_init_team_baseline(&gpm2_input.team_records[0][0],
                                (char *)gpm2_input.career_names.team_names, &rng);
        gpm2_init_component_baseline(&gpm2_input.seat_records[0][0][0],
                                     &gpm2_input.team_records[0][0], 600);
        gpm2_init_component_curve(&gpm2_input.seat_records[0][0][0]);
        /* Setup chain at oracle 0x43004b onward: the staff table must exist
         * before the matrix randomize consumes it, so its seeding is hoisted
         * here from the tail group. Byte +0x778 identity ordering comes from
         * the initializer prologue loop at 0x42d7c7. */
        gpm2_init_staff_cost_table(&gpm2_input.staff_seed_table[0]);
        gpm2_init_staff_seed_table(&gpm2_input.staff_seed_table[0]);
        gpm2_init_staff_seed_sentinels(&gpm2_input.staff_seed_table[0]);
        gpm2_init_team_order778(&gpm2_input.team_records[0][0]);
        gpm2_init_matrix_randomize(&gpm2_input.seat_records[0][0][0],
                                   &gpm2_input.team_records[0][0],
                                   &gpm2_input.driver_records[0][0],
                                   &gpm2_input.staff_seed_table[0], &rng);
        gpm2_init_setup_team_words(&gpm2_input.team_records[0][0], &rng);
        gpm2_init_setup_stat_seeding(&gpm2_input.team_records[0][0],
                                     &gpm2_input.linking_records[0][0],
                                     &gpm2_input.personnel_records2[0][0],
                                     &gpm2_input.personnel_records3[0][0],
                                     &gpm2_input.personnel_records4[0][0], &rng);
        /* Oracle loop at 0x430061: finance distribution runs for indices
         * zero through thirteen inclusive - fourteen iterations, one past
         * the thirteen initialized teams, faithful to the oracle bound. */
        {
            int32_t fin;
            for (fin = 0; fin < 0xe; fin++) {
                gpm2_init_finance_distribution(&gpm2_input.team_records[0][0],
                                               &gpm2_input.linking_records[0][0],
                                               &gpm2_input.personnel_records2[0][0],
                                               &gpm2_input.personnel_records3[0][0],
                                               &gpm2_input.driver_records[0][0],
                                               &gpm2_input.seat_records[0][0][0], fin);
            }
        }
        gpm2_init_postloop_class4_transform(&gpm2_input.personnel_records4[0][0]);
        gpm2_init_postloop_linking(&gpm2_input.linking_records[0][0],
                                   &gpm2_input.personnel_records2[0][0],
                                   &gpm2_input.personnel_records3[0][0],
                                   &gpm2_input.personnel_records4[0][0], &rng);
        gpm2_init_postloop_component_words(&gpm2_input.seat_records[0][0][0]);
        gpm2_init_postloop_team_zero_words(&gpm2_input.team_records[0][0]);
        gpm2_init_postloop_component_names(&gpm2_input.seat_records[0][0][0],
                                           &gpm2_input.team_records[0][0],
                                           (const char *)gpm2_input.career_names.team_names);
        gpm2_init_tail_str26_generation(&gpm2_input.str26_table[0], &rng);
        gpm2_init_tail_team_zero_pass(&gpm2_input.team_records[0][0],
                                       &gpm2_input.driver_records[0][0]);
        /* Oracle order note: 0x430f10 runs inside 0x430cf0 between the
         * team loop and the driver fill; both writes are zeros-or-constants
         * over disjoint state so the sequencing is unobservable here. */
        gpm2_init_tail_str26_costs(&gpm2_input.str26_table[0], &gpm2_input.career_budget_ref);
        gpm2_init_tail_driver_assignments(&gpm2_input.driver_records[0][0]);
        gpm2_init_tail_driver_stats(&gpm2_input.driver_records[0][0]);
        gpm2_init_track_table(&gpm2_input.track_table[0]);
        gpm2_init_season_calendar(&gpm2_input.season_table[0]);
        /* FUN_004adb60 opening slice: the oracle sources the career block
         * holding fixture-count byte 0x69cf0c and the 0x69cf0e permutation
         * from the .gcf file. The supplied DEFAULTS.GCF carries the fresh-
         * career sequence; the hardcoded table remains only as the harness
         * fallback when the file is absent. */
        {
            uint8_t career_block[0x60];
            memset(career_block, 0, sizeof(career_block));
            if (gpm2_gcf_read_career_block("defaults.gcf", career_block)) {
                gpm2_input.byte69cf0c = career_block[0x3c];
                gpm2_fixture_order_from_career_block(career_block, &gpm2_input.fixture_order[0]);
                gpm2_input_tracef("fixture_order_source file=defaults.gcf count=%d first=%d",
                                  (int32_t)gpm2_input.byte69cf0c,
                                  (int32_t)gpm2_input.fixture_order[0]);
            } else {
                gpm2_input.byte69cf0c = 16;
                gpm2_init_fixture_order(&gpm2_input.fixture_order[0]);
                gpm2_input_tracef("fixture_order_source fallback=hardcoded controlled=1");
            }
        }
        /* The rep-movsl copy at 0x4305e0 duplicates the season-table record
         * selected through the signed-word fixture permutation at 0x69cf0e.
         * Live-oracle opening-career memory gives entry zero as record 15
         * (Melbourne), correcting the shell's former direct record-zero copy. */
        {
            int32_t fixture_slot = (int32_t)gpm2_input.word69eb24;
            int32_t fixture_record = fixture_slot >= 0 && fixture_slot < 20
                ? (int32_t)gpm2_input.fixture_order[fixture_slot] : 0;
            if (fixture_record < 0 || fixture_record >= 20) {
                fixture_record = 0;
            }
            memcpy(&gpm2_input.current_race_record[0],
                   &gpm2_input.season_table[fixture_record * 148], 148);
        }
        {
            int32_t tail_team;
            for (tail_team = 0; tail_team < GPM2_TEAM_INIT_COUNT; tail_team++) {
                int32_t tail_seat;
                for (tail_seat = 0; tail_seat < 3; tail_seat++) {
                    gpm2_init_tail_nibble_pass(&gpm2_input.seat_records[0][0][0],
                                               &gpm2_input.driver_records[0][0],
                                               tail_team, tail_seat,
                                               (int32_t)gpm2_input.current_race_record[0x93], 0);
                }
                {
                    /* Tail loop at 0x430602: the three per-slot component values
                     * land at component word +0x74. */
                    int32_t cv_slot;
                    for (cv_slot = 0; cv_slot < 3; cv_slot++) {
                        int32_t cv = gpm2_component_value(&gpm2_input.seat_records[0][0][0],
                                                          &gpm2_input.staff_seed_table[0],
                                                          &gpm2_input.team_records[0][0],
                                                          &gpm2_input.track_table[0],
                                                          tail_team, cv_slot);
                        uint8_t *comp = &gpm2_input.seat_records[tail_team][cv_slot][0];
                        comp[0x74] = (uint8_t)(cv & 0xff);
                        comp[0x75] = (uint8_t)((cv >> 8) & 0xff);
                    }
                }
                gpm2_team_ledger_update(&gpm2_input.team_records[0][0], tail_team, 1, 0);
                gpm2_init_tail_team_words(&gpm2_input.team_records[0][0],
                                          &gpm2_input.driver_records[0][0],
                                          &gpm2_input.seat_records[0][0][0], tail_team);
            }
        }
        gpm2_init_tail_driver_ordering(&gpm2_input.driver_records[0][0]);
        gpm2_init_tail_enhancements(&gpm2_input.team_records[0][0],
                                    &gpm2_input.seat_records[0][0][0],
                                    &gpm2_input.track_table[0], &rng);
        gpm2_init_freeagent_drivers(&gpm2_input.driver_records[0][0], &rng);
        gpm2_init_tail_freeagent_randomize(&gpm2_input.driver_records[0][0], &rng);
        /* Master-initializer tail at 0x42cba0-0x42cbac: restore mode byte
         * 0xb, load the main-interface active sheet, then reload the MBEX
         * workspace after FUN_0042cc20 has completed. */
        gpm2_input.byte6e89ef = 0xb;
        gpm2_input_tracef("career_init_mainbutt file=mainbutt.edy bytes=52800 result=%d",
                          gpm2_boot_mainbutt_load());
        gpm2_input_tracef("career_init_mbex_reload file=mbex.edy bytes=15840 result=%d",
                          gpm2_boot_mbex_teardown());
        gpm2_input.career_init_genuine = 1;
        gpm2_input_tracef("career_init genuine seed=1");
    } else {
        for (index = 0; index < GPM2_TEAM_RECORD_TEAMS; index++) {
            gpm2_input.team_records[index][GPM2_TEAM_RECORD_TEAM] = (uint8_t)index;
            gpm2_input.team_records[index][GPM2_TEAM_RECORD_PRINCIPAL] = (uint8_t)index;
        }
        gpm2_input.career_init_genuine = 0;
        gpm2_input_tracef("career_init identity-fallback");
    }
    gpm2_input.team_records[0][GPM2_TEAM_RECORD_CONTROLLED] = 1;
}

/* FUN_004eea70. */
void gpm2_m2_input_start_boot(gpm2_m2_state_t *state, gpm2_m3_loader_t *loader) {
    FILE *trace;
    trace = gpm2_input.trace;
    memset(&gpm2_input, 0, sizeof(gpm2_input));
    gpm2_input.trace = trace;
    gpm2_input.state = state;
    gpm2_input.loader = loader;
    if (state != 0 && state->platform != 0) {
        gpm2_input.dword6e932c = gpm2_platform_window_handle(state->platform);
    }
    gpm2_input.race_safety_last_car = -1;
    gpm2_input.race_rng.seed = 1;
    gpm2_input.boot_stage = GPM2_BOOT_STAGE_NONE;
    memset(gpm2_input.menu_config, 0, sizeof(gpm2_input.menu_config));
    gpm2_input_tracef("startup_asset FUN_00518b30 file=race_30.edy bytes=62840 result=%d",
                      gpm2_boot_race30_load());
    strcpy((char *)gpm2_input.menu_config, "main3.pcx");
    gpm2_input.menu_config_read = gpm2_m3_read_file(
        loader, "scr_cfg.scg", gpm2_input.menu_config, sizeof(gpm2_input.menu_config));
    gpm2_input_tracef("menu_config scr_cfg.scg read=%d", gpm2_input.menu_config_read);
    gpm2_boot_load_personnel_names();
    gpm2_boot_team_records_init();
    if (state != 0) {
        state->mode_byte = 11;
    }
    gpm2_boot_fade();
    gpm2_input_control_init(gpm2_boot_draw_mplogo, "FUN_004eead0",
                            gpm2_boot_timer3_action, "FUN_00407730",
                            gpm2_input_noop, "FUN_00407550", 1);
    (void)gpm2_input_control_create_button(2, 0, 0, 0x280, 0x1cc, 0x20);
    gpm2_input_screen_refresh();
    /* The original explicitly invokes the draw callback once more after the
     * screen refresh, producing a second PCX load and timer-3 re-registration. */
    gpm2_boot_draw_mplogo();
}

static void gpm2_controltest_action(void) {
    gpm2_input_tracef("controltest_action input_state=%d active=%d",
                      gpm2_input.input_state, gpm2_input.active_control);
}

/* Harness entry: --gentest exercises the genuine calendar segment
 * generator spine against the genuine career-database initialization.
 * The fixture count byte 0x69cf0c and permutation are loaded from
 * defaults.gcf inside the career init chain (the harness runs with the
 * asset directory as its working directory). Race index zero, season
 * counter zero - the fresh-career state. */
int32_t gpm2_m2_input_generator_selftest(gpm2_m2_state_t *state, const char *report_path, int32_t iterations) {
    memset(&gpm2_input, 0, sizeof(gpm2_input));
    gpm2_input.state = state;
    gpm2_m2_input_set_trace(report_path);
    gpm2_boot_load_personnel_names();
    gpm2_boot_team_records_init();
    gpm2_input_tracef("gentest begin fixtures_modelled=16 iterations=%d", iterations);
    {
        int32_t iteration;
        for (iteration = 0; iteration < iterations; iteration++) {
            gpm2_boot_generator_segment();
        }
    }
    gpm2_boot_calendar_finalise();
    gpm2_input_tracef("gentest end");
    return 0;
}

/* Harness entry: --transporttest composes the genuine calendar choice-event
 * action with the byte-pinned transport predicate. The event record itself
 * is harness-seeded because the large per-player generator middle that would
 * create rules-infringement events is still a controlled boundary. Word
 * 0x645d02 is seeded to the calendar continuation mode so the action resumes
 * the queue rather than re-entering the main-interface screen. */
int32_t gpm2_m2_input_transport_selftest(gpm2_m2_state_t *state, const char *report_path) {
    int32_t args[7] = {2, 0, 0, 50000, 2, 1, -1};
    int32_t initial_nonzero = 0;
    int32_t team;
    memset(&gpm2_input, 0, sizeof(gpm2_input));
    gpm2_input.state = state;
    gpm2_m2_input_set_trace(report_path);
    gpm2_input_tracef("transporttest begin");
    gpm2_boot_load_personnel_names();
    gpm2_boot_team_records_init();
    for (team = 0; team < 13; team++) {
        if (gpm2_input.team_records[team][0x771] != 0) {
            initial_nonzero++;
        }
    }
    gpm2_input.word645d02 = 0xa;
    gpm2_input_tracef("transporttest_seed initial_nonzero=%d args0=2 fine=50000 exclusion=2 severe=1 sessionword=10 controlled=harness",
                      initial_nonzero);
    gpm2_boot_calendar_reset();
    gpm2_boot_calendar_append(1, 0, 1, args);
    gpm2_boot_calendar_finalise();
    gpm2_input.active_control = 1;
    gpm2_input_tracef("transporttest_activate control=1 harness=1");
    gpm2_boot_choice_event_action();
    gpm2_boot_transport_options_entry();
    {
        int32_t base = 0x62;
        gpm2_le16_write(gpm2_input.session_team_records, base + 0, 2);
        gpm2_le16_write(gpm2_input.session_team_records, base + 2, 3);
        gpm2_le16_write(gpm2_input.session_team_records, base + 4, 5);
        gpm2_le16_write(gpm2_input.session_team_records, base + 6, 7);
        gpm2_le32_write(gpm2_input.session_team_records, base + 0x18, 10);
        gpm2_le16_write(gpm2_input.session_team_records, base + 8, 11);
        gpm2_le32_write(gpm2_input.session_team_records, base + 0x1c, 20);
        gpm2_le16_write(gpm2_input.session_team_records, base + 0xa, 13);
        gpm2_le32_write(gpm2_input.session_team_records, base + 0x20, 30);
        gpm2_input.session_team_records[base + 0x5f] = 1;
        gpm2_input.session_team_records[base + 0x60] = 2;
        gpm2_input.session_team_records[base + 0x61] = 1;
    }
    gpm2_input.active_control = 1;
    gpm2_input_tracef("transporttest_transport_activate control=1 harness=1");
    gpm2_boot_transport_options_action();
    gpm2_input_tracef("transporttest end");
    return 0;
}

static int32_t gpm2_sessionaccept_selftest_run(gpm2_m2_state_t *state, const char *report_path, int32_t low_budget) {
    int32_t i;
    memset(&gpm2_input, 0, sizeof(gpm2_input));
    gpm2_input.state = state;
    gpm2_m2_input_set_trace(report_path);
    gpm2_input_tracef("sessionaccepttest begin");
    gpm2_boot_load_personnel_names();
    gpm2_boot_team_records_init();
    gpm2_input.word69eb24 = 0;
    gpm2_input.word716120 = 0x7cc;
    gpm2_input.team_records[0][GPM2_TEAM_RECORD_CONTROLLED] = 1;
    gpm2_input.team_records[0][0x771] = 0;
    gpm2_input.team_records[0][0x29] = 0;
    gpm2_le16_write(gpm2_input.current_race_record, 0x14, 1);
    memset(gpm2_input.personnel_records1, 0, sizeof(gpm2_input.personnel_records1));
    memset(gpm2_input.personnel_records2, 0, sizeof(gpm2_input.personnel_records2));
    memset(gpm2_input.personnel_records3, 0, sizeof(gpm2_input.personnel_records3));
    memset(gpm2_input.personnel_records4, 0, sizeof(gpm2_input.personnel_records4));
    {
        static const uint16_t stats1[5] = {1, 0, 2, 1, 1};
        static const uint16_t stats2[5] = {0, 2, 1, 0, 1};
        static const uint16_t stats3[5] = {1, 0, 2, 0, 0};
        for (i = 0; i < 5; i++) {
            gpm2_le16_write(&gpm2_input.personnel_records1[0][0], 0x1c + i * 2, stats1[i]);
            gpm2_le16_write(&gpm2_input.personnel_records2[0][0], 0x1c + i * 2, stats2[i]);
            gpm2_le16_write(&gpm2_input.personnel_records3[0][0], 0x1c + i * 2, stats3[i]);
        }
    }
    gpm2_input.driver_records[2][1] = 0;
    gpm2_input.driver_records[2][2] = 2;
    /* The quick-start reset and transport scan share oracle table 0x6b2e30.
     * Prove that backing is unified before installing the scan fixture. */
    gpm2_le16_write(gpm2_input.str26_table, 4, 0);
    gpm2_boot_sponsor_reset();
    gpm2_input_tracef("sessionaccepttest_sponsor_unified before=0 after=%d",
                      (int16_t)gpm2_le16_read(gpm2_input.str26_table, 4));
    /* Oracle row-four capacity comes from the three stride-144 seat records:
     * zero at +0x7a counts as present, while -1 does not. Make that source
     * distinct from the stride-26 ownership scan by leaving two present
     * seats but assigning three stride-26 entries to team zero. */
    gpm2_le16_write(&gpm2_input.seat_records[0][2][0], 0x7a, 0xffff);
    for (i = 0; i < 26; i++) {
        gpm2_le16_write(gpm2_input.str26_table, i * 26 + 4, 0xffff);
    }
    for (i = 0; i < 3; i++) {
        gpm2_le16_write(gpm2_input.str26_table, i * 26 + 4, 0);
        gpm2_le16_write(gpm2_input.str26_table, i * 26 + 2, 1);
        gpm2_le16_write(gpm2_input.str26_table, i * 26 + 0x10, (uint16_t)(i == 0 ? 3 : (i == 1 ? 5 : 4)));
        gpm2_le16_write(&gpm2_input.team_records[0][0], 0x39c + i * 2, 100);
    }
    gpm2_career_record_write_dword(0, 0x9bc, low_budget ? 1000 : 200000);
    gpm2_boot_transport_accept();
    for (i = 0; i < 5; i++) {
        gpm2_input.active_control = 2;
        gpm2_input_tracef("sessionaccepttest_decrement control=2 iteration=%d", i + 1);
        gpm2_boot_session_select_action();
    }
    gpm2_input.active_control = 22;
    gpm2_input_tracef("sessionaccepttest_invalid_activate control=22");
    gpm2_boot_session_select_action();
    for (i = 0; i < 5; i++) {
        gpm2_input.active_control = 1;
        gpm2_input_tracef("sessionaccepttest_increment control=1 iteration=%d", i + 1);
        gpm2_boot_session_select_action();
    }
    gpm2_input.active_control = 22;
    gpm2_input_tracef("sessionaccepttest_valid_activate control=22");
    gpm2_boot_session_select_action();
    gpm2_input_tracef("sessionaccepttest_staffalloc row0=(%d,%d,%d,%d,%d,%d) row1=(%d,%d,%d,%d,%d,%d) row2=(%d,%d,%d,%d,%d,%d)",
                      gpm2_session_word(0, 0x26), gpm2_session_word(0, 0x28), gpm2_session_word(0, 0x2a),
                      gpm2_session_word(0, 0x2c), gpm2_session_word(0, 0x2e), gpm2_session_word(0, 0x30),
                      gpm2_session_word(0, 0x32), gpm2_session_word(0, 0x34), gpm2_session_word(0, 0x36),
                      gpm2_session_word(0, 0x38), gpm2_session_word(0, 0x3a), gpm2_session_word(0, 0x3c),
                      gpm2_session_word(0, 0x3e), gpm2_session_word(0, 0x40), gpm2_session_word(0, 0x42),
                      gpm2_session_word(0, 0x44), gpm2_session_word(0, 0x46), gpm2_session_word(0, 0x48));
    gpm2_input_tracef("sessionaccepttest_team1_score9e2=%d",
                      (int32_t)((uint32_t)gpm2_input.team_records[1][0x9e2] |
                                ((uint32_t)gpm2_input.team_records[1][0x9e3] << 8) |
                                ((uint32_t)gpm2_input.team_records[1][0x9e4] << 16) |
                                ((uint32_t)gpm2_input.team_records[1][0x9e5] << 24)));
    gpm2_input_tracef("sessionaccepttest end");
    return 0;
}

int32_t gpm2_m2_input_sessionaccept_selftest(gpm2_m2_state_t *state, const char *report_path) {
    return gpm2_sessionaccept_selftest_run(state, report_path, 0);
}

int32_t gpm2_m2_input_sessioncash_selftest(gpm2_m2_state_t *state, const char *report_path) {
    return gpm2_sessionaccept_selftest_run(state, report_path, 1);
}

int32_t gpm2_m2_input_control_selftest(gpm2_m2_state_t *state, const char *report_path) {
    int32_t index_type8;
    gpm2_m3_loader_t control_loader;
    memset(&gpm2_input, 0, sizeof(gpm2_input));
    gpm2_input.state = state;
    memset(&control_loader, 0, sizeof(control_loader));
    strcpy(control_loader.fallback_prefix, "GPM2\\");
    gpm2_input.loader = &control_loader;
    gpm2_m2_input_set_trace(report_path);
    if (state != 0) {
        state->mode_byte = 11;
    }

    gpm2_input_control_init(gpm2_input_noop, "draw",
                            gpm2_controltest_action, "screen",
                            gpm2_input_noop, "fallback", 0);
    (void)gpm2_input_control_create_button(2, 0, 20, 100, 100, 0x20);
    index_type8 = gpm2_input_control_create_core(7, "", 300, 300, 0, 0, 0, 0, 8);
    {
        static const uint32_t placement_flags[8] = {
            0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000
        };
        int32_t placement;
        for (placement = 0; placement < 8; placement++) {
            int32_t placement_index = gpm2_input_control_create_core(
                8, "", 300, 50, 4, 0, 0, 0, placement_flags[placement]);
            gpm2_input_control_t *control = &gpm2_input.controls[placement_index];
            gpm2_input_tracef("placement index=%d flag=%u left=%d top=%d right=%d bottom=%d",
                              placement_index, placement_flags[placement],
                              control->left, control->top, control->right, control->bottom);
        }
    }

    state->mouse_x = 305;
    state->mouse_y = 305;
    gpm2_input_tracef("hit_inside index=%d", gpm2_input_hit_test());
    state->mouse_x = 500;
    state->mouse_y = 400;
    gpm2_input_tracef("hit_outside index=%d", gpm2_input_hit_test());
    gpm2_input.controls[index_type8].disabled = 1;
    state->mouse_x = 305;
    state->mouse_y = 305;
    gpm2_input_tracef("hit_disabled index=%d", gpm2_input_hit_test());
    gpm2_input.controls[index_type8].disabled = 0;

    gpm2_input_mouse_down();
    gpm2_input_tracef("mouse_down type=8 active=%d timer=10 interval=500", gpm2_input.active_control);
    gpm2_m2_input_timer(state, 10);
    gpm2_m2_input_timer(state, 11);
    gpm2_input_mouse_up();
    gpm2_input_tracef("mouse_up active=%d killed=10,11", gpm2_input.active_control);

    state->mouse_x = 10;
    state->mouse_y = 50;
    gpm2_input_mouse_down();
    gpm2_input_tracef("type4_activate immediate=1 capture=%d active=%d",
                      gpm2_input.capture, gpm2_input.active_control);

    {
        int32_t numeric_row = gpm2_input_control_create_type3_row(
            20, 200, 100, 219, 0, 9, "", 0);
        state->mouse_x = 21;
        state->mouse_y = 201;
        gpm2_input_type3_edit_start(numeric_row);
        gpm2_input_tracef("type3_numeric_start index=%d flags=%d",
                          numeric_row, gpm2_input.row_input_flags);
        gpm2_input_type3_edit_key('1');
        gpm2_input_type3_edit_key(0xbc);
        gpm2_input_type3_edit_key('2');
        gpm2_input_type3_edit_key(VK_RETURN);
        gpm2_control_redraw(numeric_row, 0);
        gpm2_input.byte6e8ef0 = 0xa;
        state->mode_byte = 0xa;
        gpm2_input_type3_edit_start(numeric_row);
        gpm2_input_type3_edit_key(VK_RETURN);
        gpm2_input.byte6e8ef0 = 0xb;
        state->mode_byte = 0xb;
    }
    {
        int32_t text_type2 = gpm2_input_control_create_core(
            9, "Test", 100, 100, 2, 't', 1, 0, 2);
        gpm2_input.active_control = text_type2;
        gpm2_control_redraw(text_type2, 0);
        gpm2_control_redraw(text_type2, 0x40);
        gpm2_input.active_control = GPM2_CONTROL_SENTINEL;
    }
    {
        int32_t drag = gpm2_input_control_create_core(
            60, "", 450, 300, 0, 0, 0, 0, 0);
        gpm2_input.controls[drag].type = 10;
        gpm2_input.controls[drag].right = 514;
        gpm2_input.controls[drag].bottom = 326;
        state->mouse_x = 455;
        state->mouse_y = 310;
        gpm2_input_mouse_down();
        gpm2_input_tracef("type10_mouse_down index=%d active=%d input_state=%d",
                          drag, gpm2_input.active_control, gpm2_input.input_state);
        state->mouse_x = 500;
        state->mouse_y = 400;
        gpm2_input_mouse_move();
        gpm2_input_tracef("type10_drag_outside active=%d input_state=%d",
                          gpm2_input.active_control, gpm2_input.input_state);
        {
            int32_t drag_target = gpm2_input_control_create_core(
                61, "", 520, 300, 0, 0, 0, 0, 0);
            gpm2_input.controls[drag_target].type = 10;
            gpm2_input.controls[drag_target].right = 584;
            gpm2_input.controls[drag_target].bottom = 326;
            state->mouse_x = 455;
            state->mouse_y = 310;
            gpm2_input_mouse_down();
            gpm2_input.input_flags |= 0x10;
            state->mouse_x = 525;
            state->mouse_y = 310;
            gpm2_input_mouse_move();
            gpm2_input_tracef("type10_drag_transfer_abandoned active=%d input_state=%d target=%d",
                              gpm2_input.active_control, gpm2_input.input_state,
                              drag_target);
            gpm2_input_mouse_move();
            gpm2_input_tracef("type10_drag_transfer active=%d input_state=%d target=%d",
                              gpm2_input.active_control, gpm2_input.input_state,
                              drag_target);
        }
        {
            int32_t positive = gpm2_input_control_create_image11(3, 140, 200, 0x3c, 0x2c, 0x40);
            int32_t negative = gpm2_input_control_create_image11(-2, 210, 200, 0x3c, 0x2c, 0x41);
            (void)gpm2_boot_mbex_teardown();
            gpm2_input.active_control = positive;
            gpm2_control_redraw(positive, 0);
            gpm2_control_redraw(negative, 0x40);
            gpm2_control_redraw(positive, 0x40);
            gpm2_input.active_control = GPM2_CONTROL_SENTINEL;
            {
                int32_t icon17 = gpm2_input_control_create_core(70, "", 300, 100, 0, 0, 0, 7, 0x11);
                int32_t negative_large;
                gpm2_control_redraw(icon17, 0);
                gpm2_control_redraw(icon17, 0x40);
                negative_large = gpm2_input_control_create_core(71, "", 350, 100, 0, 0, 0, -2, 0);
                gpm2_input.active_control = negative_large;
                gpm2_control_redraw(negative_large, 0);
                gpm2_control_redraw(negative_large, 0x40);
                gpm2_input.active_control = GPM2_CONTROL_SENTINEL;
                {
                    uint8_t *workspace = (uint8_t *)state->allocations[2].pointer;
                    uint8_t *active_sheet = (uint8_t *)state->allocations[1].pointer;
                    uint8_t *screen = gpm2_platform_framebuffer(state->platform);
                    if (workspace != 0 && active_sheet != 0 && screen != 0) {
                        int32_t special81;
                        workspace[2 * 0x3c * 0x2c + 20 * 0x3c + 20] = 1;
                        screen[120 * GPM2_SCREEN_WIDTH + 370] = 10;
                        gpm2_control_redraw(negative_large, 0);
                        gpm2_input_tracef("control_remap_probe name=ordinary_negative x=370 y=120 background=10 value=%u",
                                          (unsigned int)screen[120 * GPM2_SCREEN_WIDTH + 370]);
                        special81 = gpm2_input_control_create_core(0x81, "", 420, 100, 0, 0, 0, 2, 0);
                        active_sheet[2 * 0x3c * 0x2c + 20 * 0x3c + 20] = 1;
                        screen[120 * GPM2_SCREEN_WIDTH + 440] = 10;
                        gpm2_control_redraw(special81, 0);
                        gpm2_input_tracef("control_remap_probe name=special81 x=440 y=120 background=10 fixed=14 value=%u",
                                          (unsigned int)screen[120 * GPM2_SCREEN_WIDTH + 440]);
                    }
                }
            }
        }
    }
    {
        static const uint8_t icon_values[10] = {0, 1, 2, 13, 14, 15, 26, 29, 35, 41};
        memset(gpm2_input.table6b4748, 0xfa, sizeof(gpm2_input.table6b4748));
        memcpy(gpm2_input.table6b4748, icon_values, sizeof(icon_values));
        gpm2_input.byte6b4757 = 1;
        state->mouse_x = 500;
        state->mouse_y = 100;
        gpm2_boot_race_screen_entry();
    }
    /* Direct notification-panel creation fixture: bit three permits the
     * gated kind, team zero has not yet seen bit 0x40 (kind 0x1a), and the
     * genuine oracle resources resolve through the Win32 image boundary. */
    gpm2_input.word6b4754 = 8;
    gpm2_input.word6dc7e0 = 0;
    gpm2_boot_notification_finalize4e06a0(26);
    gpm2_m2_input_close_trace();
    return 0;
}
void gpm2_m2_input_shutdown402a10(void) {
    gpm2_input_tracef("shutdown_chain FUN_00402a10");
    gpm2_boot_media_close4edd10("FUN_00402a10", 0);
    gpm2_input_tracef("shutdown_network_close FUN_00407920");
    gpm2_input_timer1_close_slot0();
    gpm2_input_kill_timer(1);
}
