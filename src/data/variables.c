/* Every variable of the game that has no starting value, in the order of the original program.
 *
 * names.tsv in src/match/ says what each one holds. The sizes come from the space up to the next variable and from the
 * highest element the program reaches. Three marks:
 *   - "member" stands at an address that is no multiple of four, where the compiler never puts a variable of its own:
 *     it is a part of the record that the lines above and below it form.
 *   - unused_XXXXXXXX is space that no instruction refers to.
 *   - DAT_0054dfb4 and DAT_0054dfb8 belong to the serial port library, not to the game.
 *
 * There are no values here; see README.md in this folder for what the licence covers.
 *
 * python tools/match_data.py check proves that no two definitions overlap and that every address the program refers to
 * lies in one of them.
 */
#include "../match/car.h"
#include "../match/chassis.h"
#include "../match/control.h"
#include "../match/course.h"
#include "../match/coverage.h"
#include "../match/driver.h"
#include "../match/engine.h"
#include "../match/event.h"
#include "../match/kept_packet.h"
#include "../match/lap.h"
#include "../match/link_settings.h"
#include "../match/mail.h"
#include "../match/message_window.h"
#include "../match/movie.h"
#include "../match/network.h"
#include "../match/network_state.h"
#include "../match/news.h"
#include "../match/numbered_part.h"
#include "../match/packet.h"
#include "../match/part.h"
#include "../match/player_ready.h"
#include "../match/popup.h"
#include "../match/question.h"
#include "../match/rect.h"
#include "../match/result.h"
#include "../match/rules.h"
#include "../match/score.h"
#include "../match/settings.h"
#include "../match/speed.h"
#include "../match/sponsor.h"
#include "../match/staff.h"
#include "../match/supplier.h"
#include "../match/team.h"
#include "../match/testing.h"
#include "../match/text_field.h"
#include "../match/text_metrics.h"
#include "../match/track.h"
#include "../match/transport.h"
#include "../match/window.h"
#include "../match/window_place.h"

int activate_flag;
unsigned int saved_area_old_bitmap;
unsigned int saved_area_bitmap;
unsigned int saved_area_dc;
int kept_assistants[6];
unsigned int kept_assistant_salaries[5];
int input_dialog_proc;
char unused_0053e048[204];
int waiting_player_name_box;
char unused_0053e118[24];
int kept_system_colours[19];
int dragged_gear;
int dragged_gear_ratio;
int test_track_dialog_proc;
int file_dialog;
int file_dialog_owner;
int file_dialog_instance;
int file_dialog_filter;
int file_dialog_custom_filter;
int file_dialog_custom_filter_size;
int file_dialog_filter_index;
int file_dialog_name;
int file_dialog_name_size;
int file_dialog_short_name;
int file_dialog_short_name_size;
int file_dialog_folder;
int file_dialog_title;
int file_dialog_flags;
short file_dialog_name_offset;
short file_dialog_extension_offset;                     /* member */
int file_dialog_extension;
int file_dialog_custom_data;
int file_dialog_hook;
int file_dialog_template;
char file_filter_text[120];
char chosen_short_name[512];
int edit_dialog_proc;
char unused_0053e45c[1036];
int new_debug_list;
char unused_0053e86c[8];
int serial_dialog_kind;
struct rect message_text;
int new_chat_edit_box;
char incoming_packet[5];
char incoming_packet_data[1059];                        /* member */
int message_letter_width;
int message_text_width;
int dialog_units;
int message_window_old_mode;
int message_window_old_font;
unsigned char stored_packets[12704];
int modal_text_left;
int modal_text_top;
int modal_text_right;
int modal_text_bottom;
int message_window_button;
char unused_00541e84[20];
int message_button_width;
int message_window_dc;
int notice_dialog_parameter;
char outgoing_packet[4];
unsigned char outgoing_packet_kind[1028];
char message_window_paint[84];
int message_text_height;
int message_letter_height;
char packet_buffer[128];
int new_chat_send_button;
char unused_00542394[20];
int message_window_font;
int new_chat_log_list;
struct text_metrics message_window_metrics;
struct rect message_first_rectangle;
struct rect message_button;
char unused_00542408[8];
char join_dialog_master_name[104];
int join_dialog_name_box;
int host_dialog_name_box;
char unused_00542480[108];
int connection_window;
char host_dialog_name[100];
int master_answered;
char unused_00542558[100];
unsigned int dde_share_window;
int master_name_length;
int chosen_session_row;
int session_list_box;
int direct_play_message;
char unused_005425d4[24996];
int game_identifier;
char unused_0054877c[36];
int chosen_session[4];
int direct_play_options;
char unused_005487b4[12];
char chosen_game_identifier[16];
int direct_play_host_left;
char enough_players;
int session_details;
int own_direct_play_player;
char received_machines[280];
int dde_instance_handle;
int dde_queue[1000];
int game_is_hosted;
int dde_teams_data;
char unused_005498a8[8];
int dde_answer_was_empty;
int dde_waiting;
int dde_wait_is_over;
int master_name_dialog;
int join_dialog;
int dde_request;
int dde_message_window;
int here_we_go_data;
int difficulty_string;
int host_dialog_proc;
unsigned int dde_queue_place;
int slave_leaving_string;
int dde_topic;
char unused_005498e8[8];
int dde_queue_type[1000];
int team_names_used_string;
char unused_0054a894[12];
int dde_queue_machine[1000];
int master_name_dialog_proc;
int chat_list_window;
char unused_0054b848[8];
char master_name_title[256];
int team_name_string[4];
char master_computer_name[24];
int chat_type_window;
int network_dde_library;
int join_dialog_proc;
char unused_0054b984[12];
struct player_ready player_ready;
unsigned char typed_machine_name[128];
int teams_topic;
char unused_0054ba54[12];
int packet_topic_name;
char unused_0054ba64[252];
int dde_queue_data[1000];
int freed_team;
int network_dde_window;
char unused_0054cb08[8];
unsigned char dde_service_name[72];
int dde_queue_length;
int own_machine;
char unused_0054cb60[40];
int known_machine_count;
char computer_name[128];
int player_ready_string;
int joiner_string;
int chosen_team_row;
char unused_0054cc20[12];
int master_or_slave_dialog_proc;
char dde_dialog_result;
char unused_0054cc34[112];
int packet_topic;
int can_send_string;
int new_machine;
struct link_machine link_machines[4];
char unused_0054cdc8[172];
int host_dialog;
int send_list_row;
int test_connection_string;
int dde_topic_name[64];
int kept_cursor;
char unused_0054cf84[12];
int dde_queue_size[1000];
int here_we_go_topic;
int prefers_two_cars_page;
char unused_0054df38[8];
char shown_tv_text[100];
int tyre_set_before_stop;
int race_list_timer_argument;
int editor_left_position;
unsigned int car_is_stalled_on_grid;
int DAT_0054dfb4;
int DAT_0054dfb8;
int live_results_context;
int pit_stops_context;
int pit_stops_seat;
int editor_right_position;
int pit_stops_team;
int race_list_timer_proc;
char unused_0054dfd4[12];
struct race_event race_events[20];
unsigned char race_event_count;
char pit_choices_fixed[4];
int race_list_timer_id;
int pit_repair_time;
int orders_before;
unsigned int stalled_grid_car;
int pit_stop_choice;
int notice_stack[350];
int notice_stack_count;
struct link_settings link_settings;
char has_baton;                                         /* member */
char sent_file_name[200];
int outgoing_data;
char modal_text[208];
char unread_packet_bytes[16];
char outgoing_blocks[60000];
int packet_source;
char file_send_is_stored;
int unread_team_panel_flag;
int connecting_timer_proc;
int connecting_timer_id;
char unused_0055d428[8];
struct kept_packet kept_packets[5];
struct network_transfer outgoing_transfer;
char unused_0055d5b4[12];
char notice_dialog_call[4];
int notice_window;
int notice_was_cancelled;
int notice_kind;
int notice_shown;
char notice_text[200];
int (*notice_answer)(int);
char serial_input[1288];
int packet_write_point;
struct asked_question player_question;
int baton_wait_ticks;
unsigned char file_send_failures;
char unused_0055dbd4[12];
int sent_file_data;
int unread_transfer_30;
int unread_transfer_40;
int shown_transfer_bytes;
int unread_transfer_38;
int unread_transfer_4c;
int unread_transfer_size;
int unread_transfer_5a;
int transfer_was_cancelled;
char unused_0055dc04[8];
int input_is_held;
int cursor_before_wait;
char unused_0055dc14[12];
char file_being_sent[24];
int sent_file_kind;
int sent_file_target;
char incoming_blocks[60000];
int closing_dialog;
int closing_dialog_timer;
int closing_packet_number;
struct network_transfer arriving_transfer;
char unused_0056c734[12];
int modal_dialog_proc;
int modal_dialog_is_open;
char unused_0056c748[216];
char packet_reply[60020];
int packet_count;
char unused_0057b298[8];
struct packet_header outgoing_event;
char unused_0057b2b4[12];
struct network_state network;
char modal_title[200];
int baton_hold_ticks;
int ticks_without_baton;
struct message_window message_window;
char link_packet[60000];
struct link_player link_players[4];
char unused_00589f88[26];
unsigned char players_at_announcement;                  /* member */
int race_list_owner;
unsigned int loading_link_game;
unsigned char players_leaving;
int player_random_seeds;
int shared_random_seed;
char unused_00589fb8[8];
int shared_save_kind;
int players_connected;
unsigned char sent_save_kind;
char question_data[4];
int shared_saves_received;
unsigned int waiting_for_link_players;
unsigned char players_ready;
int setup_is_for_testing;
int weather_picture_step;
int tested_driver;
char unused_00589fe8[8];
struct car kept_test_car;
int testing_car;
int test_seat;
int test_team;
char unused_0058a604[12];
unsigned char cycling_colours[1024];
unsigned int main_framebuffer;
int debug_options_proc;
char unused_0058aa18[8];
int debug_kinds;
int debug_filter;
unsigned int debug_line_places[2];
int debug_window_options;
int debug_list;
int debug_window;
unsigned int debug_mouse_hook_handle;
unsigned int debug_mouse_hook_proc;
unsigned int debug_mouse_x;
unsigned int debug_mouse_y[38];
int window_stack[12];
int (*window_draw_calls[8])();
struct window_place window_places[7];
struct window windows[7];
int course_mark_y;
unsigned int window_stack_dc[12];
unsigned int window_stack_framebuffer[12];
unsigned int window_stack_saved_screen[12];
unsigned int window_stack_handle[10];
int course_mark_drawn;
unsigned int last_window_place;
int course_mark_x;
int window_place_count;
char unused_005b0208[8];
int main_window_x;
int main_window_y;
int main_window_width;
int main_window_height;
unsigned int supplier_kind;
char fuel_supplier_teams;
unsigned int credits_countdown;
int credits_page;
unsigned char credits_line;
int credits_pages;
int title_credits_wait;
int credits_page_lines[52];
int credits_page_first[50];
int movie_picture;
short movie_frame_time;
unsigned int movie_dc;
unsigned int movie_file;
int movie_script;
unsigned int movie_loops;
struct movie_header movie_header;
unsigned short unread_movie_number_1;
unsigned short unread_movie_number_2;                   /* member */
int (*movie_finished_call)();
unsigned int movie_pixels;
char unused_005b0484[12];
int movie_caption_starts[5];
int movie_caption_lines;
unsigned char movie_palette_shift;
int movie_frame;
int movie_x;
int movie_played_to_end;
int movie_screen_x;
char movie_flags;
unsigned int movie_bitmap;
int movie_screen_y;
char unused_005b04c8[8];
unsigned char movie_palette;
unsigned char movie_palette_green;                      /* member */
char movie_palette_red;                                 /* member */
unsigned char movie_palette_reserved[1021];             /* member */
int movie_width;
int movie_y;
int movie_script_frame;
unsigned int movie_last_frame;
char movie_caption_text[400];
int movie_caption_ends[5];
int movie_height;
char unused_005b0a88[8];
int movie_caption_colours[8];
unsigned char rolled_teams[48];
unsigned char roll_row;
char unused_005b0ae4[12];
unsigned char last_grand_prix[20];
int roll_y;
char unused_005b0b08[8];
unsigned char drivers_by_points[192];
unsigned char teams_by_points[192];
struct news_list news_flash;
int (*news_flash_finished_call)();
char unused_005b42f8[8];
struct news_list latest_news;
char unused_005b7964[28];
char news_page_stories;
unsigned char news_page_teams;                          /* member */
unsigned char news_page_values;                         /* member */
char unused_005b7984[172];
char waiting_page_stories;
char unused_005b7a34[172];
struct news_list race_news;
unsigned char news_flash_story;                         /* member */
struct news_list *shown_news;
unsigned int news_flash_amount;
char spare_news[13936];
struct high_score_table high_scores;
char unused_005beb84[12];
struct mail_message mail[13][70];
short mail_count[13];
unsigned char advice_number;                            /* member */
unsigned char text_file_buffer[5000];
unsigned char viewed_mail_message;
unsigned char viewed_mail_team;                         /* member */
unsigned char setup_error_found;                        /* member */
char advice_was_written;                                /* member */
int tag_timer_proc;
int tag_player_it;
char edited_track;
char edited_driver;                                     /* member */
char unused_005c9498[8];
struct tag_player tag_players[4];
int tag_timer_id;
char unused_005c94d4[12];
int stand_in_drivers;
char unused_005c94e4[128];
char career_was_lost;
char unused_005c9568[8];
int first_team_parts[676];
char raced_track;
int players_after_race;
unsigned char event_count;
int players_before_race;
int ended_contracts;
char unused_005ca014[128];
unsigned char event_index;
int events_to_run;
char car_was_punished[16];
char finished_track[160];
struct wealth_group wealth_groups[5];
char unused_005ca178[8];
struct event events[80];
char finished_race;
char unused_005caf44[12];
int wave_format;
char unused_005caf54[12];
int current_music;
char music_is_paused;
char unused_005caf68[8];
unsigned char commentary_text[100];
char speech_failed;
char unused_005cafd8[8];
char speech_file_name[252];
int speech_header;
char speech_wave[164000];
int appended_speech;
char unused_005f3184[12];
char mixer_wave[164000];
unsigned int sound_result;
int speech_length;
int wave_device;
int sound_is_playing;
char unused_0061b240[8];
unsigned int speech_time;
int speech_data_length;
int effect_repeats;
unsigned int music_wait;
int restart_sound[2];
unsigned char commentary_has_number;
short race_screen;                                      /* member */
int drive_before_save;
int packed_run_length;
char unread_race_flag_5[2];
short race_page_was_shown;                              /* member */
unsigned char loaded_file_header[200];
int drive_before_load;
short loaded_game_is_networked;
unsigned char file_input_buffer;
char packed_block[59999];                               /* member */
unsigned char file_output_buffer[60000];
unsigned short unread_race_number_1[8];
struct race_result last_lap_times[39];
char cars_off_track;                                    /* member */
char unread_race_flag_1[13];                            /* member */
struct best_lap best_laps[39];
char unused_00638b78[8];
unsigned char driver_message_first[39];
unsigned char pole_driver;                              /* member */
struct car *cars;
short grid_slots[160];
short race_team[2];
unsigned int race_clock_stopped;
char unused_00638cf8[8];
char car_pictures[53248];
short focus_car;
short page_context[7];                                  /* member */
char kept_car_x;
char kept_car_y;                                        /* member */
char kept_car_heading;                                  /* member */
char car_was_in_packet[153];                            /* member */
unsigned short unread_race_number_2[2];
unsigned char driver_message_shown[39];
unsigned char teams_received;                           /* member */
short car_ahead;
unsigned char roll_length[2];                           /* member */
short follow_colour;
char car_has_stalled[48];
unsigned char unread_driver_flags_1[48];
unsigned char driver_messages[390];
short leader_lap;                                       /* member */
unsigned short unread_race_number_3;
char weather_now[2];                                    /* member */
unsigned int shown_car;
unsigned char players_on_results;
char unused_00645fd4[12];
unsigned short view_follows_focus;
short view_car;                                         /* member */
unsigned short coverage_follows_focus;
short focus_choices[48];                                /* member */
short focus_choice_count;                               /* member */
short focus_choice;
unsigned short announced_fastest_car;                   /* member */
short lap_record_broken;
unsigned char race_button_set;                          /* member */
unsigned char lap_time_watchers[8];                     /* member */
char player_focus_cars[41];                             /* member */
char race_message_texts[1520];
char lap_positions[3520];
char car_was_stepped[39];
unsigned char unread_race_flag_2;                       /* member */
short track_path_points;
short running_seat;                                     /* member */
short first_finisher[2];
char car_incident[40];
unsigned int shown_tv_event;
int track_map_pixels[10000];
unsigned char tv_report;
char tv_queue_block;                                    /* member */
short running_team[7];                                  /* member */
unsigned char pit_queue[40];
unsigned int race_buttons_held;
char zone_colours[300];
int next_commentary_place;
unsigned char session_was_begun_early[16];
struct race_result race_times[39];
int session_over_ticks[3];
short cars_by_laps[39];
unsigned short car_speeds_shown;                        /* member */
unsigned short unread_race_number_4[8];
struct transport_plan transport_plans[13];
short ticks_between_cars[5];                            /* member */
char pit_is_busy[16];
struct transport team_transport[14];
short ticks_to_next_car[2];
char teams_to_run[16];
unsigned char unread_driver_flags_2[40];
short qualifying_is_over;
char car_incident_was_reported[40];
char pit_board_minutes[8];
char race_button_pictures[62840];
unsigned char scrutineer_picture_shown[4];
int start_lights_lit;
unsigned char race_speed[16];
char driver_incidents[39];
unsigned char grid_is_set;                              /* member */
int track_write_start;
char car_out_text[200];
unsigned short track_step_length;
short first_running_team[3];                            /* member */
char car_crash_pictures[6760];
short start_line_width[4];
struct lap_time race_time_at_lap[39][90];
unsigned int going_to_race;
struct track session_track;
int circuit_choice_from_setup;
unsigned int race_buttons_need_draw;
short teams_to_run_count[2];
int track_write_point;
unsigned char player_at_announcement[12];
unsigned char said_past_half_distance;
char said_near_half_distance;                           /* member */
char said_last_lap;                                     /* member */
char said_cars_left;                                    /* member */
char said_quarter_distance;
char said_early_laps;                                   /* member */
char said_formation_first;                              /* member */
char said_formation_second;                             /* member */
char said_formation_driver;
char said_formation_lap;                                /* member */
char said_qualifying_opening;                           /* member */
char qualifying_places_read;                            /* member */
char places_commentary_step;
char race_opening_said;                                 /* member */
char unused_0066d1d0[48];
short car_order[39];
short cars_finished;                                    /* member */
short test_track;
short laps_to_run;                                      /* member */
unsigned char baton_idle_steps;
int split_point_1;
int split_point_2;
unsigned char weather_steps;
char unread_race_flag_3;                                /* member */
short grid_from_file;                                   /* member */
short helicopter_view_on;
short teams_run;                                        /* member */
unsigned char car_setup_kept[2];
short car_count;                                        /* member */
char pit_board_seconds[4];
struct car_out cars_out[26];
int car_out_count;
int car_out_shown;
unsigned short unread_race_number_5;
unsigned char picking_car_on_track[2];                  /* member */
short track_points;
char target_weather[2];                                 /* member */
unsigned int race_clock_needs_start;
short race_ticks[2];
char tv_coverage_teams[12];
unsigned short default_car_data[2];
char weather_interval[16];
struct test_result test_results[4];
char pit_board_fraction[2];
short race_view_on;                                     /* member */
unsigned int fastest_lap_hundredths;
char flag_picture[2048];
char unread_driver_flags_3[39];
unsigned char session_type[9];                          /* member */
struct race_result race_results[39];
short unread_race_flag_4;                               /* member */
char unused_0066de64[12];
int announced_weather[12];
struct tv_event tv_events[100];
unsigned char coverage_flags[39];
char unread_race_flag_6;                                /* member */
unsigned short race_flags[2];
int coverage_queue_length;
unsigned char driver_message_next[40];
unsigned int allocated_track_picture;
int allocated_cars;
struct lap_time lap_times[39][90];
char unused_006789c8[8];
unsigned char unread_driver_flags_4[48];
short track_path;
short track_path_y[9999];                               /* member */
int track_picture;
unsigned int go_to_race_timer_number;
int pit_repair_changed;
unsigned short cars_on_track;
short race_step_count;                                  /* member */
short running_cars;
char unused_0067d834[12];
char unread_race_table[390];
unsigned char grid_page_was_shown[10];                  /* member */
short shown_cars[3];
short two_cars_view_on;                                 /* member */
short two_cars_first_place;
short two_cars_row_cars[39];                            /* member */
int two_cars_message_until;
short two_cars_message_count;
struct two_cars_message two_cars_messages[20];          /* member */
char unused_0067daf8[8];
char unread_driver_flags_5[40];
short kept_ticks_between_cars;
unsigned char race_page_open;                           /* member */
char session_started;                                   /* member */
short race_seat[2];
unsigned int shown_grid_slots[39];
unsigned char pit_queue_count;
int time_per_point;
short race_message_shown[6];
unsigned char last_driver_message[39];
unsigned char offered_sponsor;                          /* member */
unsigned int deal_amount;
unsigned char offer_races[16];
unsigned char zone_class_is_open[5];
unsigned char chosen_offer[11];                         /* member */
unsigned char offer_sponsors[12];
int sponsors_time_opened;
unsigned int offer_amounts[12];
unsigned char sponsor_zone_picture;
char unused_0067dc74[9996];
unsigned char goods_wanted[20];
unsigned char deal_races;
unsigned char offered_zone;                             /* member */
unsigned char seller_has_refused;                       /* member */
char insurance_before;
char insurance_before_2;                                /* member */
char insurance_before_3;                                /* member */
struct text_field text_field;
char text_field_text[52];
int reported_car;
unsigned int staff_time_line;
unsigned int kept_choice;
char wind_tunnel_target_drop;
char unused_00680414[12];
char slider_pictures[480];
char tunnel_points[2];
short tunnel_points_y[1199];                            /* member */
unsigned int ballast_marker_y;
char unused_00680f64[12];
int seat_page_drivers[3];
int wind_tunnel_corner_speed;
int wind_tunnel_straight_speed;
char unused_00680f84[12];
struct car_speeds corner_speeds[14][3];
unsigned char first_listed_component;
unsigned int brake_marker_x;
unsigned char report_from_design;
short tunnel_last_point;                                /* member */
unsigned char listed_components;
char unused_00681198[8];
struct course course;
char tunnel_point_count;                                /* member */
struct car_speeds straight_speeds[14][3];
char tunnel_opened_from_setup;
char wind_tunnel_ticks;                                 /* member */
unsigned char acquire_kind;                             /* member */
int wind_tunnel_state;
int marked_part;
unsigned short tunnel_point;
char wind_tunnel_was_used;                              /* member */
int horsepower_range;
int lowest_engine_weight;
int engine_weight_range;
int lowest_horsepower;
int last_icon;
int page_right_click;
int page_flags;
unsigned char page_has_icon_bar;
int page_width;
char page_text[50];
unsigned char unread_developer_flag;                    /* member */
char unused_00690a44[9452];
char kept_page_data;
char unused_00692f34[48];
unsigned int icon_label_x;
unsigned int icon_label_y;
int toolbar_pictures;
struct control page_controls[190];
int page_height;
int icon_at_mouse;
char unused_00695ef8[8];
int (*page_draw)();
int (*page_handler)();
int (*page_key_handler)();
unsigned int icon_label;
int page_x;
int focused_control;
int page_y;
int red_button_pictures;
char unused_00695f24[5276];
int page_event;
char unused_006973c4[8];
int message_box_window;
int message_box_proc;
int old_message_box_proc;
unsigned char chosen_circuit;
unsigned char chosen_country;                           /* member */
int link_service_count;
int difficulty_panel_kind;
char unused_006973e4[12];
int edited_calendar[16];
int chosen_value;
int team_to_play_kind;
char currency_symbol;
unsigned char new_game_is_open;                         /* member */
unsigned int toolbar_menu_first_picture;
int toolbar_menu_width;
int toolbar_menu_control;
char unused_00697448[8];
int toolbar_menu_pictures;
char unused_00697454[21500];
unsigned int panel_title_height;
char unused_0069c854[12];
char driver_name_before[20];
unsigned char currency_glyph;
char unused_0069c878[8];
unsigned short kept_button_x;
unsigned short kept_button_y[23];                       /* member */
char drop_down_was_pressed;
int link_teams_dialog_handle;
unsigned char team_to_select;
int (*menu_chosen_call)(char, char);
int link_dialog;
char test_movie_team;
int chosen_engine;
char test_movie_palette;
unsigned char drop_down_is_from_icon;                   /* member */
int link_service_ids[10];
unsigned int toolbar_menu_was_pressed;
unsigned int calendar_race;
unsigned char minutes_used;
char unused_0069c904[12];
unsigned char main_picture_file_before;
char unused_0069c914[12];
int contract_person_name;
char unused_0069c924[12];
unsigned char link_team_player[14];
char menu_row;                                          /* member */
int own_link_team;
unsigned short menu_left;
unsigned short menu_top;                                /* member */
unsigned char toolbar_menu_was_entered;
int difficulty_choice;
unsigned char kept_drop_down_control;
char unused_0069c954[60];
unsigned char drop_down_menu;
int page_choice_1;
int page_choice_2;
int page_choice_3;
int chosen_nationality;
char unused_0069c9a4[12];
char link_service_names[500];
unsigned char chosen_link_team;
int nationality_before;
struct finisher_list race_finishers;
unsigned int sponsor_money_share;
char unused_0069cec4[12];
struct rules rules;
struct finisher_list fastest_pit_times;
struct commercial_manager commercial_managers[33];
char mechanic_names[672];
struct engine engines[16];
char team_names[288];
unsigned char original_driver_names;
char unused_0069e214[1660];
char engine_names[320];
unsigned char original_team_names;
char unused_0069e9d4[284];
char money_text_buffer[32];
char money_text_buffer_2[20];
short race_index[6];
struct team teams[15];
char unused_006ac438[8];
struct track current_track;
char unused_006ac4d4[12];
struct chief engineers[33];
char engineer_names[672];
struct chief mechanics[33];
short invented_name_number;
unsigned char season_number[2];                         /* member */
struct driver drivers[78];
char unused_006b1024[188];
char designer_names[672];
unsigned char original_engineer_names;
char unused_006b1384[668];
char driver_names[1664];
struct finisher_list qualifying_times;
unsigned char original_mechanic_names;
char unused_006b1fb4[668];
struct part parts[304];
char unused_006b2970[864];
struct numbered_part numbered_parts[10];
char unused_006b2e24[12];
struct sponsor sponsors[26];
char unused_006b30d4[12];
char commercial_manager_names[672];
unsigned char spare_results[784];
unsigned char original_manager_names[320];
short points_for_place[20];
short points_for_fastest_lap;
short points_for_pole;                                  /* member */
unsigned char original_manufacturer_names;
char unused_006b3804[316];
char invented_names[1000];
char unsaved_changes;
struct chief designers[33];
struct settings settings;
char unused_006b4778[8];
struct chassis chassis[15][3];
char manufacturer_names[320];
unsigned char original_engine_names;
char unused_006b6214[316];
unsigned char original_designer_names;
char unused_006b6354[668];
struct track tracks[20];
unsigned char original_commercial_manager_names;
char unused_006b7184[656];
int asking_price;
char driver_offer_was_made;
int (*page_after_draw)();
int letter_staff_kind;
int offered_driver;
int marked_driver;
int letter_y;
int sponsor_order[78];
int replaced_driver;
unsigned char page_subject_before;
int page_subject_is_new;
char contract_age;
unsigned char marked_hire_seat;                         /* member */
int letter_subject;
int marked_driver_row;
int illegal_letter_number;
unsigned char chosen_seat;
char unused_006b758c[96];
int main_saved_screen;
int saved_screen;
char unused_006b75f4[12];
int picture_area[4];
int menu_strip_file[2000];
char unread_main_page_number;
int menu_last_line;
unsigned char left_out_icon_count;
char tick_cross_pictures[4320];
int sound_options_return;
unsigned char cheats_on;
unsigned char test_is_under_way;                        /* member */
unsigned int toolbar_first_control;
char unused_006ba64c[52];
unsigned char toolbar_choices;
unsigned char toolbar_choice_is_on[95];                 /* member */
unsigned char moved_icon;
unsigned char moved_icon_is_on;                         /* member */
unsigned char unread_credits_flag;                      /* member */
char secret_letters_typed;                              /* member */
int offer_control_count;
short menu_area_left;
short menu_area_top;                                    /* member */
short menu_area_right;
short menu_area_bottom;                                 /* member */
char unread_cheat_flag;
unsigned char icons_on_toolbar;                         /* member */
int picture_target;
char unused_006ba6f8[264];
char mixed_picture[12000];
char shading[4096];
int picture_target_start;
int larger_distance;
char unused_006be6e8[8];
int (*panel_draw)();
int (*panel_handler)();
int unread_panel_number;
unsigned int class_instance;
char file_name_buffer[48];
int mouse_x;
int mouse_y;
int common_button_pictures;
int main_button_pictures;
int thin_font;
int panel_y[3];
struct supplier parts_suppliers[5];
char unused_006be804[1036];
struct supplier tyre_suppliers[5];
char unused_006becc4[12];
int big_font[14336];
int font_15[14336];
unsigned int window_dc;
char unused_006dacd4[12];
char text_buffer[272];
char game_path[272];
char team_logo[1024];
char panel_buttons_20[2400];
int grouped_text[8];
int panel_buttons_16;
char unused_006dbc84[1532];
int panel_buttons_8;
char unused_006dc284[1148];
unsigned char menus_are_on[4];
int control_pictures;
char submenu_is_open;
unsigned int command_line_save;
unsigned int save_to_load;
char unused_006dc718[200];
short player_team[8];
unsigned char menu_box_tiles;
char unused_006dc7f4[3068];
char game_folder[260];
int framebuffer;
char text_colour;
char panel_text[9504];
int main_memory_dc;
char unused_006dfa24[12];
struct supplier security_firms[6];
int glyph_index;
char panel_pictures[23552];
int game_is_active;
int glyph_x;
int glyph_y;
struct control panel_controls[190];
unsigned int buffer_handles;
int main_button_pictures_handle;
int large_buttons_handle;
int page_button_pictures_handle;
int scratch_buffer_handle;
int graphics_buffer_handle;
int thin_font_handle;
int icon_bar_pictures_handle;
int control_sheet_mono_2_handle;
int control_sheet_colour_2_handle;
int common_button_pictures_handle;
int control_sheet_mono_handle;
int control_sheet_colour_handle;
char unused_006e86d4[795];
char menu_mode;                                         /* member */
int submenu_line_value;
char unused_006e89f4[12];
char title_buffer[256];
unsigned int kept_team_bar_shown;
int page_subject;
char unused_006e8b08[8];
struct supplier fuel_suppliers[5];
char unused_006e8bc4[12];
char game_colours[768];
int page_button_pictures;
char unused_006e8ed4[12];
unsigned int delayed_call;
int delayed_panel_call;
unsigned int game_drive;
int panel_x;
char ui_mode;
char unused_006e8ef4[12];
unsigned char screen_bitmap[1064];
char staff_kind;
int main_window;
unsigned int panel_height;
char unused_006e9334[12];
int regular_font[14336];
int submenu_parent_line;
int graphics_buffer;
int app_instance;
int panel_width;
int icon_bar_pictures;
char unused_006f7354[12];
int control_sheet_mono;
int control_sheet_colour;
int control_sheet_mono_2;
int control_sheet_colour_2;
int panel_large_pictures;
int large_buttons;
char mouse_is_in_submenu;
int memory_dc;
char unused_006f7384[12];
char small_pictures[2400];
int letter_font_2[14336];
unsigned char letter_font[57344];
int scratch_buffer;
int palette;
char unused_00713cf8[8];
unsigned char panel_title;
char unused_00713d04[52];
unsigned int page_timer_call;
int second_timer_call;
int window_handle;
char unused_00713d44[12];
struct menu_line menu_lines[15];
