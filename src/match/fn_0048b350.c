// MATCH: exact
// Oracle function at virtual address 0x0048b350.

#include "course.h"
#include "transport.h"
#include "part.h"
#include "result.h"
#include "track.h"
#include "window.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern char no_key_action[];
extern char draw_race_page[];
extern int network_player;
extern int network_mode;
extern char cars_off_track;
extern char unread_race_flag_1;
extern char grid_slots[];
extern short focus_car;
extern short car_ahead;
extern char car_has_stalled[];
extern char weather_now;
extern char car_was_stepped[];
extern short running_seat;
extern short first_finisher;
extern char car_incident[];
extern char tv_report;
extern short running_team;
extern char pit_queue[];
extern int next_commentary_place;
extern int session_over_ticks;
extern char cars_by_laps[];
extern short ticks_between_cars;
extern short ticks_to_next_car;
extern char teams_to_run[];
extern unsigned char race_speed;
extern short track_step_length;
extern char car_crash_pictures[];
extern short teams_to_run_count;
extern char said_past_half_distance;
extern char said_near_half_distance;
extern char said_last_lap;
extern char said_cars_left;
extern char said_quarter_distance;
extern char said_early_laps;
extern char said_formation_first;
extern char said_formation_second;
extern char said_formation_driver;
extern char said_formation_lap;
extern char said_qualifying_opening;
extern char qualifying_places_read;
extern char places_commentary_step;
extern char car_order[];
extern int split_point_1;
extern int split_point_2;
extern unsigned char weather_steps;
extern char unread_race_flag_3;
extern short teams_run;
extern short car_count;
extern short track_points;
extern char target_weather;
extern unsigned short race_ticks;
extern unsigned char weather_interval;
extern short race_view_on;
extern unsigned char session_type;
extern short unread_race_flag_4;
extern int announced_weather;
extern char coverage_flags[];
extern unsigned short race_flags;
extern char track_path[];
extern char track_path_y[];
extern int track_picture;
extern short cars_on_track;
extern short race_step_count;
extern short running_cars;
extern short two_cars_view_on;
extern char race_page_open;
extern short DAT_006b1cb2;
extern char points_for_place[];
extern short DAT_006b37dc;
extern unsigned char stages_to_play;
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern short track_number;
extern int held_up_car;
extern int held_up_ticks;
extern int wanted_music;
extern int points_are_close();
extern int driver_name();
extern int draw_picture();
extern int show_area();
extern int part_name();
extern int refresh_weather_button();
extern int clear_pit_queue();
extern int pit_queue_length();
extern int show_next_pit_stop();
extern int update_race_panel();
extern int prepare_session();
extern int stop_race_clock();
extern int set_grid_from_qualifying();
extern int limit_fuel();
extern int send_car_out();
extern int start_car_on_track();
extern int leave_qualifying_panel();
extern int draw_car_on_track();
extern int car_speed_now();
extern int pit_stop_step();
extern int finish_lap();
extern int record_split_time();
extern int car_is_blocked();
extern int find_car_in_front();
extern int restore_area();
extern int update_positions();
extern int car_in_place();
extern int record_lap_speed();
extern int draw_lap_time_bar();
extern int point_beside_car();
extern int team_car();
extern int hide_and_fade();
extern int end_qualifying();
extern int show_qualifying_times_page();
extern int mark_qualifiers();
extern int send_running_cars();
extern int send_qualifying_times();
extern int announce_retirements();
extern int announce_qualifying_places();
extern int announce_race_places();
extern int sort_cars_by_laps();
extern int save_or_load();
extern int play_commentary();
extern int driver_can_be_replaced();
extern int pass_on_redraw_window();
extern int redraw_window();
extern int find_window();
extern int redraw_whole_window();
extern int update_course_window();
extern int push_window();
extern int pop_window();
extern int lower_message_box_count();
extern int finish_test_run();
extern int next_session();
extern int end_race_session();
extern int put_car_before_line();
extern int part_can_fail();
extern int report_car_incident();
extern int send_pit_stops();
extern int show_tv_report_panel();
extern int keep_race_event();
extern int cause_collision();
extern int queue_tv_event();
extern int clear_tv_events();
extern int tv_events_waiting();
extern int car_is_on_track();
extern int set_car_speed();
extern int share_waiting_cars();
extern int clear_cars_out();
extern int cars_out_waiting();
extern int add_car_out();
extern int show_qualifying_news();
extern int report_incident();
extern int show_two_cars_message();
extern int send_car_places();
extern int show_network_message();
extern int send_race_action();
extern int send_car_action();
extern int send_view_5();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memcpy();
extern int memset();
extern int rand();
extern int sprintf();

void race_step(void)
{
#pragma pack(push, 1)
    struct {
        int local_814;
        int local_810;
        int format;
        int format_2;
        int format_3;
        int format_4;
        short lane_offset;
        char pad_1[2];
        int text;
        int title;
        int text_2;
        int title_2;
        int text_3;
        int title_3;
        short local_7e0;
        char pad_2[2];
        char local_7dc[4];
        int roll;
        char local_7d4[20];
        int local_7c0;
        int part;
        int roll_2;
        int roll_3;
        int y;
        int x;
        int local_7a8;
        int position;
        int local_7a0;
        int local_79c;
        int local_798;
        int roll_4;
        int local_790;
        char local_78c;
        char pad_3[3];
        int i;
        int car;
        int other_car;
        int local_77c;
        int local_778;
        int local_774;
        int j;
        char local_76c[2];
        short local_76a;
        int local_768;
        int local_764;
        int local_760;
        int local_75c;
        int y_2;
        int seat;
        int local_750;
        int x_2;
        int local_748;
        int local_744;
        int local_740;
        char local_73c[4];
        char local_738[4];
        char local_734[4];
        char local_730[4];
        char local_72c[4];
        char local_728[1420];
        int local_19c;
        int local_198;
        char local_194;
        char pad_4[3];
        int car_3;
        char text_4[200];
        int local_c4;
        int other_y;
        int local_bc;
        int speed;
        char local_b4;
        char pad_5[3];
        int local_b0;
        int local_ac;
        int local_a8;
        int other_x;
        char local_a0[156];
        int track_position;
    } _f;
#pragma pack(pop)

    _f.other_car = 0;
    _f.car_3 = 0;
    _f.local_a8 = car_count;
    _f.local_740 = 0;
    push_window(0);
    clear_cars_out();
    if (session_type == 5) {
        _f.local_b0 = 0x1a;
    }
    else {
        _f.local_b0 = car_count;
    }
    clear_pit_queue();
    clear_tv_events();
    if (race_view_on != 0) {
        _f.local_744 = race_speed - 3 >> 1;
    }
    else {
        if (two_cars_view_on != 0) {
            _f.local_744 = 0x14;
        }
        else {
            _f.local_744 = 0x1e;
        }
    }
    if (network_mode != 0 && session_type == 2 && race_view_on == 0) {
        goto LAB_0048b44c;
    }
LAB_0048b44c:
    ;
    (&tv_report)[1] = 0;
    unread_race_flag_1 = 0xff;
    unread_race_flag_3 = 0xff;
    _f.other_car = 0;
    _f.car_3 = _f.other_car;
    _f.local_a8 = car_count;
    update_course_window(focus_car, 1);
    if (race_view_on != 0) {
        _f.seat = 0;
        for (_f.other_car = 0; (car_count + 0) > _f.other_car; _f.other_car++) {
            *(int *)(_f.local_a0 + _f.other_car * 4) = cars[_f.other_car].track_position;
            *(int *)(_f.local_73c + _f.seat * 0x18) = cars[_f.other_car].x;
            _f.x_2 = *(int *)(_f.local_73c + _f.seat * 0x18);
            *(int *)(_f.local_738 + _f.seat * 0x18) = cars[_f.other_car].y;
            _f.y_2 = *(int *)(_f.local_738 + _f.seat * 0x18);
            *(int *)(_f.local_730 + _f.seat * 0x18) = _f.x_2 + 0xc;
            *(int *)(_f.local_72c + _f.seat * 0x18) = _f.y_2 + 0xc;
            if (_f.x_2 > 0 && _f.y_2 > 0 && _f.x_2 < 0x278 && _f.y_2 < 0x193) {
                restore_area(_f.x_2, _f.y_2, 8, 8);
            }
            _f.seat++;
        }
    }
    do {
        race_ticks++;
        if (session_type != 5 && session_type != 4 && ticks_between_cars != 0 && (cars_on_track < 8 || race_view_on == 0)) {
            _f.local_7e0 = ticks_to_next_car;
            ticks_to_next_car--;
            if (_f.local_7e0 <= 0) {
                ticks_to_next_car = ticks_between_cars;
                send_car_out(running_seat, running_team);
                start_car_on_track(running_seat, running_team);
                if (race_view_on == 0) {
                    _f.other_car = team_car(running_seat, running_team);
                    if ((focus_car + 0) != _f.other_car) {
                        put_car_before_line(_f.other_car, 0x14);
                    }
                }
                if (running_seat == 1) {
                    _f.local_79c = 0;
                    _f.local_7a8 = 0;
                    _f.local_7a0 = -1;
                    _f.local_798 = running_team;
                    _f.position = teams[running_team].position;
                    if (*(unsigned char *)(teams_to_run + teams_run) == running_team) {
                        teams_run++;
                    }
                    running_team = *(unsigned char *)(teams_to_run + teams_run);
                    teams_run++;
                    if ((teams_to_run_count + 0) < teams_run) {
                        if ((race_flags & 8) == 0 && race_view_on != 0 && session_type == 2) {
                            play_commentary(0x49, 0, 0xc, 0, 0, 0, 0);
                            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                            _f.title_3 = (int)title_buffer;
                            LoadStringA(app_instance, 0x2417, (int)text_buffer, 0xff);
                            _f.text_3 = (int)text_buffer;
                            show_network_message(main_window, _f.text_3, _f.title_3, 0);
                        }
                        session_over_ticks = 1;
                        ticks_between_cars = 0;
                        if (network_mode != 0 && session_type == 2 && network_player == 0) {
                            send_running_cars();
                        }
                    }
                    else {
                        running_seat = 0;
                        update_race_panel(0x200, 1);
                    }
                }
                else {
                    running_seat = 1;
                }
            }
        }
        running_cars = 0;
        cars_off_track = 0;
        if ((race_flags & 8) == 0 && session_over_ticks != 0 && ++session_over_ticks >= 0x1770) {
            stop_race_clock();
            leave_qualifying_panel();
            race_page_open = 0;
            if (network_mode != 0 && (network_mode == 0x63 || network_mode == 1)) {
            }
            else {
                LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                _f.title_2 = (int)title_buffer;
                LoadStringA(app_instance, 0x2418, (int)text_buffer, 0xff);
                _f.text_2 = (int)text_buffer;
                show_network_message(main_window, _f.text_2, _f.title_2, 0);
            }
            stop_race_clock();
            hide_and_fade((int)no_key_action, 0);
            lower_message_box_count();
            if (session_type == 2) {
                show_qualifying_times_page(0);
                end_qualifying();
            }
            else {
                next_session();
            }
            return;
        }
        if ((race_flags & 8) != 0 || session_type != 5) {
            for (_f.other_car = 0; (car_count + 0) > _f.other_car; _f.other_car++) {
                *(short *)(car_order + _f.other_car * 2) = (char)_f.other_car;
            }
        }
        for (_f.other_car = 0; (car_count + 0) > _f.other_car; _f.other_car++) {
            if (cars[_f.other_car].status >= 8) {
                continue;
            }
            if (cars[_f.other_car].state == 0x87) {
                continue;
            }
            if (cars[_f.other_car].state == 0x82) {
                continue;
            }
            if (cars[_f.other_car].state == 0x8d) {
                continue;
            }
            if (cars[_f.other_car].state == 0x13) {
                continue;
            }
            if (cars[_f.other_car].state == 0x8e) {
                continue;
            }
            if (cars[_f.other_car].lane_marker == 0x3e8) {
                cars_off_track++;
            }
            running_cars++;
        }
        cars_on_track = running_cars;
        if (running_cars == 0 && (race_flags & 8) != 0) {
            lower_message_box_count();
            finish_test_run(0);
            return;
        }
        if (running_cars == 0 && race_view_on == 0 && session_type == 2 && session_over_ticks > 0x3c) {
            stop_race_clock();
            race_page_open = 0;
            leave_qualifying_panel();
            if (network_mode != 0 && (network_mode == 0x63 || network_mode == 1)) {
            }
            else {
                LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                _f.title = (int)title_buffer;
                LoadStringA(app_instance, 0x2418, (int)text_buffer, 0xff);
                _f.text = (int)text_buffer;
                show_network_message(main_window, _f.text, _f.title, 0);
            }
            stop_race_clock();
            lower_message_box_count();
            end_qualifying();
            return;
        }
        if (session_type == 5 && (running_cars == 0 || first_finisher != -1)) {
            stop_race_clock();
            race_flags = race_flags | 0x20;
            lower_message_box_count();
            end_race_session();
            return;
        }
        if (running_cars == 0 && session_type == 4) {
            stop_race_clock();
            lower_message_box_count();
            hide_and_fade((int)next_session, 0);
            if (((unsigned int)stages_to_play >> 4 & 1) != 0) {
                prepare_session();
            }
            return;
        }
        if (session_type == 4) {
            announce_qualifying_places(0xf);
        }
        else {
            if (session_type == 2 && said_qualifying_opening == 0 && wanted_music == 0) {
                play_commentary(0x49, 0, 1, 0, 0, 0, 0);
                said_qualifying_opening = 1;
            }
        }
        if (session_type == 2 && teams_to_run_count >> 1 < teams_run && qualifying_places_read < 5) {
            if (next_commentary_place >= 6 && rand() * 0xc8 / 0x7fff == 0) {
                next_commentary_place = 0;
                qualifying_places_read++;
            }
            else {
                announce_qualifying_places(6);
            }
        }
        if (session_type == 5 && wanted_music == 0 && running_cars > 5 && places_commentary_step < 2) {
            _f.other_car = running_cars - 3;
            if (_f.other_car > 0xf) {
                _f.other_car = 0xf;
            }
            if (places_commentary_step == 0 && rand() * 0xc8 / 0x7fff == 0) {
                next_commentary_place = 0;
                places_commentary_step = 1;
            }
            else {
                if (places_commentary_step == 1) {
                    announce_race_places(_f.other_car);
                }
            }
        }
        memset((int)car_was_stepped, 0, 0x27);
        sort_cars_by_laps();
        if (session_type != 5) {
            for (_f.j = 0; _f.local_b0 > _f.j; _f.j++) {
                cars[_f.other_car].position = _f.j;
            }
        }
        for (_f.j = 0; _f.local_b0 > _f.j; _f.j++) {
            _f.other_car = *(short *)(cars_by_laps + _f.j * 2);
            if (_f.other_car >= 0x27 || _f.other_car < 0) {
                continue;
            }
            if (*(char *)(car_was_stepped + _f.other_car) == 1) {
                continue;
            }
            else {
                *(char *)(car_was_stepped + _f.other_car) = 1;
            }
            if (cars[_f.other_car].status >= 8) {
                continue;
            }
            if (cars[_f.other_car].state == 0x87) {
                continue;
            }
            if (cars[_f.other_car].state == 0x82) {
                continue;
            }
            if (cars[_f.other_car].state == 0x8d) {
                continue;
            }
            if (cars[_f.other_car].state == 0x13) {
                continue;
            }
            if (cars[_f.other_car].state == 0x8e) {
                continue;
            }
            if (_f.other_car == 0 && rand() * 0x4e20 / 0x7fff == 0) {
                announce_retirements();
            }
            set_car_speed(_f.other_car);
            _f.local_750 = (int)&cars[_f.other_car];
            _f.local_764 = (int)&cars[_f.other_car].y;
            _f.local_b4 = 0;
            cars[_f.other_car].lap_fraction = cars[_f.other_car].lap_fraction / 0x64;
            (cars[_f.other_car].lap_fraction)++;
            if (cars[_f.other_car].lap_fraction >= 0xa) {
                cars[_f.other_car].lap_fraction = 0;
                if (cars[_f.other_car].state == 0x8f && (cars[_f.other_car].lap_fraction >= 2 || cars[_f.other_car].lap_seconds != 0)) {
                    cars[_f.other_car].state = 0x82;
                    cars[_f.other_car].status = cars[_f.other_car].status + 0x14;
                    *(char *)(car_incident + _f.other_car) = 0xe;
                    report_car_incident(_f.other_car, _f.other_car, 0x67, 0);
                    if (network_mode != 0) {
                        send_race_action(1, _f.other_car, 0x70, cars[_f.other_car].state, cars[_f.other_car].status);
                    }
                    continue;
                }
                (cars[_f.other_car].lap_seconds)++;
                if (cars[_f.other_car].lap_seconds >= 0x3c) {
                    cars[_f.other_car].lap_seconds = 0;
                    (cars[_f.other_car].lap_minutes)++;
                    if (cars[_f.other_car].lap_minutes >= 0x3c) {
                        cars[_f.other_car].lap_minutes = 0;
                        (cars[_f.other_car].lap_hours)++;
                    }
                    if (cars[_f.other_car].lap_minutes > 0 && cars[_f.other_car].lap == 0 && session_type == 5) {
                        cars[_f.other_car].lap = 1;
                        race_times[_f.other_car].laps = cars[_f.other_car].lap;
                        race_times[_f.other_car].minutes = cars[_f.other_car].lap_minutes;
                        race_times[_f.other_car].seconds = cars[_f.other_car].lap_seconds;
                        race_times[_f.other_car].fraction = cars[_f.other_car].lap_fraction;
                        cars[_f.other_car].state = 0x82;
                        cars[_f.other_car].status = cars[_f.other_car].status + 0x14;
                        *(char *)(car_incident + _f.other_car) = 0x47;
                        report_car_incident(_f.other_car, _f.other_car, 0x67, 0);
                        if (network_mode != 0) {
                            send_race_action(1, _f.other_car, 0x70, cars[_f.other_car].state, cars[_f.other_car].status);
                        }
                        continue;
                    }
                    if (cars[_f.other_car].lap_minutes > 4) {
                        cars[_f.other_car].state = 0x82;
                        cars[_f.other_car].status = cars[_f.other_car].status + 0x14;
                        *(char *)(car_incident + _f.other_car) = 1;
                        report_car_incident(_f.other_car, _f.other_car, 0x67, 0);
                        if (network_mode != 0) {
                            send_race_action(1, _f.other_car, 0x70, cars[_f.other_car].state, cars[_f.other_car].status);
                        }
                        continue;
                    }
                }
            }
            else {
                if (cars[_f.other_car].lap_fraction == 5) {
                    _f.local_b4 = 1;
                }
            }
            _f.roll_4 = rand() * 0x5a / 0x7fff;
            cars[_f.other_car].lap_fraction = cars[_f.other_car].lap_fraction * 0x64 + _f.roll_4;
            cars[_f.other_car].race_fraction = cars[_f.other_car].race_fraction / 0x64;
            (cars[_f.other_car].race_fraction)++;
            if (cars[_f.other_car].race_fraction >= 0xa) {
                cars[_f.other_car].race_fraction = 0;
                (cars[_f.other_car].race_seconds)++;
                if (cars[_f.other_car].race_seconds >= 0x3c) {
                    cars[_f.other_car].race_seconds = 0;
                    (cars[_f.other_car].race_minutes)++;
                    if (cars[_f.other_car].race_minutes >= 0x3c) {
                        cars[_f.other_car].race_minutes = 0;
                        (cars[_f.other_car].race_hours)++;
                        if (cars[_f.other_car].race_hours >= 2) {
                            first_finisher = _f.other_car;
                            for (_f.car = 0; _f.car < 0x27; _f.car++) {
                                if (cars[_f.car].status >= 8) {
                                    continue;
                                }
                                if (cars[_f.car].state == 0x87) {
                                    continue;
                                }
                                if (cars[_f.car].state == 0x82) {
                                    continue;
                                }
                                if (cars[_f.car].state == 0x8d) {
                                    continue;
                                }
                                if (cars[_f.car].state == 0x13) {
                                    continue;
                                }
                                if (cars[_f.car].state == 0x8e) {
                                    continue;
                                }
                                cars[_f.car].previous_state = cars[_f.car].state;
                                cars[_f.car].state = 0x87;
                            }
                        }
                    }
                }
            }
            cars[_f.other_car].race_fraction = cars[_f.other_car].race_fraction * 0x64 + _f.roll_4;
            if (session_type == 4) {
                if (cars[_f.other_car].state == 0x85) {
                    continue;
                }
                if (*(char *)(car_has_stalled + _f.other_car) == 0 && cars[_f.other_car].laps_since_pit == 0 && said_formation_driver == 0 && rand() * 0x93 / 0x7fff == 0 && wanted_music == 0) {
                    play_commentary(0x48, 0, 1, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                    said_formation_driver = 1;
                }
                if (cars[_f.other_car].track_position > 0x2bc && cars[_f.other_car].laps_since_pit > 0 && rand() * 0xb / 0x7fff == 1) {
                    *(int *)_f.local_76c = point_beside_car(_f.other_car, 4);
                    _f.local_194 = 1;
                    _f.local_77c = ((unsigned char (*)[640])(*(short *)_f.local_76c + 3))[_f.local_76a + 3][track_picture];
                    if (_f.local_77c < 0x60 || _f.local_77c > 0x75) {
                        _f.local_194 = 0;
                    }
                    _f.local_77c = ((unsigned char (*)[640])(*(short *)_f.local_76c - 3))[_f.local_76a - 3][track_picture];
                    if (_f.local_77c < 0x60 || _f.local_77c > 0x75) {
                        _f.local_194 = 0;
                    }
                    if (_f.local_194 == 0) {
                        *(int *)_f.local_76c = point_beside_car(_f.other_car, -4);
                    }
                    cars[_f.other_car].x = *(short *)_f.local_76c;
                    cars[_f.other_car].y = _f.local_76a;
                    cars[_f.other_car].lane_marker = 0x73;
                    if (said_formation_first == 0 && rand() * 0x2f / 0x7fff == 0 && wanted_music == 0) {
                        play_commentary(0x48, 0, 8, 0, 0, 0, 0);
                        said_formation_first = 1;
                    }
                    else {
                        if (said_formation_second == 0 && rand() * 0x93 / 0x7fff == 0 && wanted_music == 0) {
                            play_commentary(0x48, 0, 0xa, 0, 0, 0, 0);
                            said_formation_second = 1;
                        }
                    }
                }
            }
            if (cars[_f.other_car].state == 0x8f) {
                continue;
            }
            if (cars[_f.other_car].pit_wish == 0x64 && (unsigned int)cars[_f.other_car].track_position >= (unsigned short)cars[_f.other_car].incident_point && cars[_f.other_car].state != 0x8c && cars[_f.other_car].state != 0x80) {
                cars[_f.other_car].spin_ticks = 0;
                cars[_f.other_car].state = 0x80;
                cars[_f.other_car].lane_offset = cars[_f.other_car].heading;
                report_car_incident(_f.other_car, _f.other_car, 0x67, 0);
                if (*(char *)(car_incident + _f.other_car) == 0) {
                    *(char *)(car_incident + _f.other_car) = 0xc;
                }
                if (teams[cars[_f.other_car].team].control == 1) {
                    add_car_out(_f.other_car, *(char *)(car_incident + _f.other_car), 0);
                }
                if ((char)cars[_f.other_car].tyres[cars[_f.other_car].tyre_set].condition < 1 || *(char *)(car_incident + _f.other_car) == 3 || *(char *)(car_incident + _f.other_car) == 6) {
                    queue_tv_event(_f.other_car, -1, 5);
                }
                else {
                    if (*(char *)(car_incident + _f.other_car) == 0x47) {
                        queue_tv_event(_f.other_car, -1, 4);
                    }
                    else {
                        queue_tv_event(_f.other_car, -1, 2);
                    }
                }
                update_race_panel(0xffff, 1);
            }
            if (cars[_f.other_car].state == 0x84 || cars[_f.other_car].state == 0x85) {
                pit_stop_step(_f.other_car);
                continue;
            }
            if (cars[_f.other_car].state == 0x83) {
                (cars[_f.other_car].heading)++;
                if (cars[_f.other_car].heading >= 0x10) {
                    cars[_f.other_car].heading = 0;
                }
                _f.local_19c = cars[_f.other_car].heading;
                cars[_f.other_car].heading = _f.local_19c;
                (cars[_f.other_car].spin_ticks)++;
                if (cars[_f.other_car].spin_ticks > 0xb) {
                    cars[_f.other_car].state = 8;
                    cars[_f.other_car].lane_offset = 0;
                    cars[_f.other_car].spin_ticks = 0;
                    cars[_f.other_car].heading = course.points[cars[_f.other_car].track_position >> 1].heading;
                    cars[_f.other_car].x = course.points[cars[_f.other_car].track_position >> 1].x;
                    cars[_f.other_car].y = course.points[cars[_f.other_car].track_position >> 1].y;
                    if ((char)find_car_in_front(_f.other_car, cars[_f.other_car].x, cars[_f.other_car].y) == 1) {
                        cars[_f.other_car].state = 0x8c;
                        cars[_f.other_car].lane_offset = 0;
                        cars[_f.other_car].spin_ticks = 0;
                    }
                }
                continue;
            }
            if (cars[_f.other_car].state == 0x80) {
                (cars[_f.other_car].heading)++;
                if (cars[_f.other_car].heading >= 0x10) {
                    cars[_f.other_car].heading = 0;
                }
                _f.local_19c = cars[_f.other_car].heading;
                cars[_f.other_car].heading = cars[_f.other_car].lane_offset;
                *(int *)_f.local_76c = point_beside_car(_f.other_car, 1);
                cars[_f.other_car].heading = _f.local_19c;
                (cars[_f.other_car].spin_ticks)++;
                *(short *)(_f.local_750) = *(short *)_f.local_76c;
                *(short *)(_f.local_764) = _f.local_76a;
                if (*(short *)(_f.local_764) < 5 || *(short *)(_f.local_764) > 0x1c2 || *(short *)(_f.local_750) < 5 || *(short *)(_f.local_750) > 0x276 || *(unsigned char *)((*(short *)(_f.local_764) + 3) * 0x280 + (int)((unsigned int)*(short *)(_f.local_750) + 3) + track_picture) < 0x60 || *(unsigned char *)((*(short *)(_f.local_764) - 3) * 0x280 + (int)((unsigned int)*(short *)(_f.local_750) - 3) + track_picture) > 0x75 || cars[_f.other_car].spin_ticks >= 0x14) {
                    cars[_f.other_car].state = 0x8c;
                    cars[_f.other_car].lane_offset = 0;
                    cars[_f.other_car].spin_ticks = 0;
                }
                continue;
            }
            if (cars[_f.other_car].state == 0x8c) {
                _f.lane_offset = cars[_f.other_car].lane_offset;
                (cars[_f.other_car].lane_offset)++;
                if (_f.lane_offset >= 9) {
                    _f.x = *(short *)(_f.local_750) - 9;
                    _f.y = *(short *)(_f.local_764) - 9;
                    cars[_f.other_car].state = 0x82;
                    if (*(char *)(car_incident + _f.other_car) == 0) {
                        *(char *)(car_incident + _f.other_car) = 0xc;
                        queue_tv_event(_f.other_car, -1, 2);
                    }
                    teams[cars[_f.other_car].team].test_went_wrong = 1;
                    if (race_view_on != 0) {
                        if (_f.y > 0x179) {
                            _f.y = 0x179;
                        }
                        if (_f.x < 0xa) {
                            _f.x = 0xa;
                        }
                        if (_f.y < 8) {
                            _f.y = 9;
                        }
                        restore_area(_f.x, _f.y, 0x1a, 0x1a);
                        _f.x = _f.x - 6 > _f.x ? _f.x - 6 : _f.x;
                        _f.y = _f.y - 6 > _f.y ? _f.y - 6 : _f.y;
                        show_area(_f.x, _f.y, 0x20, 0x20);
                    }
                    if (0xa - (char)drivers[cars[_f.other_car].driver].luck * 2 > rand() * 0x12c / 0x7fff && driver_can_be_replaced(cars[_f.other_car].driver) == 1 && session_type == 5) {
                        _f.seat = rand() * 7 / 0x7fff + 1;
                        _f.roll_3 = rand() * _f.seat / 0x7fff + rand() * _f.seat / 0x7fff + 2;
                        if (rand() * 0x64 / 0x7fff == 1 && teams[cars[_f.other_car].team].control == 1) {
                            _f.roll_3 = 0x64;
                            _f.seat = _f.roll_3;
                        }
                        drivers[cars[_f.other_car].driver].absence_cause = (char)_f.seat;
                        drivers[cars[_f.other_car].driver].absence_races = (char)_f.roll_3;
                        keep_race_event(1, cars[_f.other_car].driver, _f.seat, _f.roll_3 - 1);
                        cars[_f.other_car].status = cars[_f.other_car].status + 0x14;
                        cars[_f.other_car].state = 0x82;
                        if (session_type != 5) {
                            cars[_f.other_car].state = 0x8e;
                        }
                        LoadStringA(app_instance, 0x2305, (int)text_buffer, 0xff);
                        _f.format_4 = (int)text_buffer;
                        sprintf((int)_f.text_4, _f.format_4, driver_name(cars[_f.other_car].driver));
                        report_car_incident(_f.other_car, _f.other_car, 0x71, 0);
                        if ((race_flags & 8) == 0 && teams[cars[_f.other_car].team].control == 1) {
                            add_car_out(_f.other_car, 0x17, 0);
                        }
                    }
                    else {
                        if (rand() * 6 / 0x7fff == 1 && (race_flags & 8) == 0 && session_type != 4) {
                            chassis[cars[_f.other_car].team][cars[_f.other_car].seat].season_built = 0xffff;
                            if (team_transport[cars[_f.other_car].team].taken[4] == 3) {
                                _f.seat = -1;
                                for (_f.car = 0; _f.car < 3; _f.car++) {
                                    if (cars[cars[_f.other_car].team * 3 + _f.car].status > 8 && chassis[cars[_f.other_car].team][_f.car].season_built >= 0 && chassis[cars[_f.other_car].team][_f.car].season_built < 0xff) {
                                        _f.seat = _f.car;
                                    }
                                }
                                if (_f.seat == -1) {
                                    cars[_f.other_car].state = 0x82;
                                    cars[_f.other_car].status = cars[_f.other_car].status + 0x14;
                                    if (session_type != 5) {
                                        cars[_f.other_car].state = 0x8e;
                                    }
                                    report_car_incident(_f.other_car, _f.other_car, 0x67, 0);
                                    if (teams[cars[_f.other_car].team].control == 1 && session_type != 5 && (race_flags & 8) == 0) {
                                        add_car_out(_f.other_car, 0x19, 0);
                                    }
                                }
                                else {
                                    (team_transport[cars[_f.other_car].team].taken[4])--;
                                    memcpy((int)(chassis[cars[_f.other_car].team][cars[_f.other_car].seat].part), (int)(chassis[cars[_f.other_car].team][_f.seat].part), 0x90);
                                    chassis[cars[_f.other_car].team][_f.seat].season_built = 0xffff;
                                    limit_fuel(_f.other_car);
                                    cars[_f.other_car].fuel_laps = 0;
                                    LoadStringA(app_instance, 0x240c, (int)text_buffer, 0xff);
                                    _f.format_3 = (int)text_buffer;
                                    sprintf((int)_f.text_4, _f.format_3, driver_name(cars[_f.other_car].driver));
                                    report_car_incident(_f.other_car, _f.other_car, 0x67, 0);
                                    if (teams[cars[_f.other_car].team].control == 1 && session_type != 5 && (race_flags & 8) == 0) {
                                        add_car_out(_f.other_car, 0x18, 0);
                                    }
                                }
                                keep_race_event(2, cars[_f.other_car].team, 0, 0);
                            }
                            else {
                                LoadStringA(app_instance, 0x2306, (int)text_buffer, 0xff);
                                _f.format_2 = (int)text_buffer;
                                sprintf((int)_f.text_4, _f.format_2, driver_name(cars[_f.other_car].driver));
                                report_car_incident(_f.other_car, _f.other_car, 0x67, 0);
                                if (teams[cars[_f.other_car].team].control == 1 && session_type != 5 && (race_flags & 8) == 0) {
                                    add_car_out(_f.other_car, 0xa, 0);
                                }
                                cars[_f.other_car].state = 0x82;
                                cars[_f.other_car].status = cars[_f.other_car].status + 0x14;
                                if (session_type != 5) {
                                    cars[_f.other_car].state = 0x8e;
                                }
                            }
                        }
                        else {
                            if ((race_flags & 8) == 0) {
                                _f.roll_2 = rand() * 3 / 0x7fff + 1;
                                for (_f.seat = 0; (_f.roll_2 + 0) > _f.seat; _f.seat++) {
                                    do {
                                        _f.roll = rand() * 0x13 / 0x7fff;
                                    } while (part_can_fail(cars[_f.other_car].team, cars[_f.other_car].seat, _f.roll) == 0);
                                    *(int *)(_f.local_7d4 + _f.seat * 4) = _f.roll;
                                }
                                for (_f.seat = 0; (_f.roll_2 + 0) > _f.seat; _f.seat++) {
                                    part_name(cars[_f.other_car].team, cars[_f.other_car].seat, *(int *)(_f.local_7d4 + _f.seat * 4), 0, (int)&_f.part);
                                    _f.local_7c0 = parts[(*(int *)(_f.local_7d4 + _f.seat * 4) << 4) + _f.part].score / 4;
                                    if (team_transport[cars[_f.other_car].team].taken[5] - _f.local_7c0 < 0) {
                                        do {
                                            chassis[cars[_f.other_car].team][cars[_f.other_car].seat].condition[*(int *)(_f.local_7d4 + _f.seat * 4)] = 0;
                                            _f.seat++;
                                        } while ((_f.roll_2 + 0) > _f.seat);
                                        cars[_f.other_car].state = 0x82;
                                        cars[_f.other_car].status = cars[_f.other_car].status + 0x14;
                                        if (session_type != 5) {
                                            cars[_f.other_car].state = 0x8e;
                                        }
                                        report_car_incident(_f.other_car, _f.other_car, 0x67, 0);
                                        LoadStringA(app_instance, 0x2307, (int)text_buffer, 0xff);
                                        _f.format = (int)text_buffer;
                                        sprintf((int)_f.text_4, _f.format, driver_name(cars[_f.other_car].driver));
                                        if (teams[cars[_f.other_car].team].control == 1 && session_type != 5 && (race_flags & 8) == 0) {
                                            add_car_out(_f.other_car, 0x1a, 0);
                                        }
                                    }
                                    else {
                                        team_transport[cars[_f.other_car].team].taken[5] = team_transport[cars[_f.other_car].team].taken[5] - _f.local_7c0;
                                        if (session_type != 5) {
                                            chassis[cars[_f.other_car].team][cars[_f.other_car].seat].condition[*(int *)(_f.local_7d4 + _f.seat * 4)] = 0x64;
                                        }
                                    }
                                }
                                if (session_type == 5 && cars[_f.other_car].status < 8) {
                                    cars[_f.other_car].status = cars[_f.other_car].status + 0x14;
                                    if (network_mode != 0) {
                                        send_race_action(1, _f.other_car, 0x70, cars[_f.other_car].state, cars[_f.other_car].status);
                                    }
                                }
                            }
                        }
                    }
                }
                continue;
            }
            _f.speed = car_speed_now(_f.other_car, 1);
            _f.local_790 = _f.speed * 0x6e0 / 0x36ee80;
            cars[_f.other_car].speed_step = cars[_f.other_car].speed_step + _f.speed * 0x6e0 / 0x8ca0;
            if (cars[_f.other_car].speed_step < 0) {
                cars[_f.other_car].speed_step = 0;
            }
            while (cars[_f.other_car].speed_step >= track_step_length) {
                _f.local_198 = *(short *)(track_path + cars[_f.other_car].track_position * 2) - 4;
                _f.local_760 = *(short *)(track_path_y + cars[_f.other_car].track_position * 2) - 4;
                _f.track_position = cars[_f.other_car].track_position;
                cars[_f.other_car].speed_step = cars[_f.other_car].speed_step - track_step_length;
                _f.seat = course.points[cars[_f.other_car].track_position >> 1].speed;
                cars[_f.other_car].track_position = cars[_f.other_car].track_position + 2;
                if (cars[_f.other_car].track_position == split_point_1) {
                    record_split_time(_f.other_car, 1);
                }
                else {
                    if (cars[_f.other_car].track_position == split_point_2) {
                        record_split_time(_f.other_car, 2);
                    }
                }
                if (cars[_f.other_car].track_position < track_points) {
                    cars[_f.other_car].speed_class = course.points[cars[_f.other_car].track_position >> 1].speed;
                    if (cars[_f.other_car].speed_class < _f.seat) {
                        cars[_f.other_car].braking = 1;
                    }
                    else {
                        cars[_f.other_car].braking = 0;
                        if (cars[_f.other_car].laps_since_pit > 0) {
                            cars[_f.other_car].field_02a = 4 - (char)drivers[cars[_f.other_car].driver].quickness << 2;
                        }
                    }
                }
                if (session_type == 4 && cars[_f.other_car].laps_since_pit > 0) {
                    _f.local_19c = cars[_f.other_car].grid_slot * 5;
                    _f.local_810 = _f.local_19c;
                    _f.local_19c++;
                    if (*(short *)(grid_slots + _f.local_810 * 2) - 4 <= cars[_f.other_car].track_position || cars[_f.other_car].laps_since_pit > 1) {
                        cars[_f.other_car].x = *(short *)(grid_slots + _f.local_19c * 2);
                        _f.local_19c++;
                        cars[_f.other_car].y = *(short *)(grid_slots + _f.local_19c * 2);
                        _f.local_19c++;
                        cars[_f.other_car].heading = *(short *)(grid_slots + _f.local_19c * 2) * 2;
                        cars[_f.other_car].state = 0x13;
                        if (cars[_f.other_car].fuel_laps > 0) {
                            (cars[_f.other_car].fuel_laps)--;
                        }
                        if ((char)cars[_f.other_car].tyres[cars[_f.other_car].tyre_set].condition > 3) {
                            cars[_f.other_car].tyres[cars[_f.other_car].tyre_set].condition = (char)cars[_f.other_car].tyres[cars[_f.other_car].tyre_set].condition - 3;
                            (cars[_f.other_car].tyres[cars[_f.other_car].tyre_set].laps)++;
                        }
                        if ((focus_car + 0) == _f.other_car) {
                            update_race_panel(0x18, 1);
                        }
                        if (said_formation_lap == 0 && wanted_music == 0) {
                            if (rand() * 2 / 0x7fff == 0) {
                                play_commentary(0x48, 0, 9, 0, 0, 0, 0);
                            }
                            else {
                                play_commentary(0x48, 0, 7, 0, 0, 0, 0);
                            }
                            said_formation_lap = 1;
                        }
                        continue;
                    }
                }
                _f.local_78c = 0;
                if (cars[_f.other_car].track_position >= track_points) {
                    cars[_f.other_car].track_position = cars[_f.other_car].track_position - track_points;
                    cars[_f.other_car].track_position = cars[_f.other_car].track_position + 2;
                    _f.local_78c = 1;
                }
                _f.local_778 = *(short *)(_f.local_750) - _f.local_198;
                _f.local_774 = *(short *)(_f.local_764) - _f.local_760;
                _f.other_x = *(short *)(track_path + cars[_f.other_car].track_position * 2) - 4;
                _f.other_y = *(short *)(track_path_y + cars[_f.other_car].track_position * 2) - 4;
                if (cars[_f.other_car].lane_marker != 0x3e8) {
                    cars[_f.other_car].heading = course.points[cars[_f.other_car].track_position >> 1].heading;
                    if (cars[_f.other_car].blocked_ticks < 5 && car_is_blocked(_f.other_car, _f.other_x, _f.other_y) == 1) {
                        cars[_f.other_car].track_position = _f.track_position;
                        (cars[_f.other_car].blocked_ticks)++;
                        if (cars[_f.other_car].blocked_ticks >= 5) {
                            cars[_f.other_car].blocked_ticks = 0;
                            if ((cars[car_ahead].position + 0) >= cars[_f.other_car].position && session_type == 5) {
                                _f.local_19c = cars[car_ahead].track_position;
                                cars[car_ahead].track_position = cars[_f.other_car].track_position;
                                cars[_f.other_car].track_position = _f.local_19c;
                                _f.local_19c = cars[car_ahead].state;
                                cars[car_ahead].state = cars[_f.other_car].state;
                                cars[_f.other_car].state = _f.local_19c;
                                _f.local_19c = cars[car_ahead].hidden;
                                cars[car_ahead].hidden = cars[_f.other_car].hidden;
                                cars[_f.other_car].hidden = (char)_f.local_19c;
                                _f.local_19c = cars[car_ahead].x;
                                cars[car_ahead].x = cars[_f.other_car].x;
                                cars[_f.other_car].x = _f.local_19c;
                                _f.local_19c = cars[car_ahead].y;
                                cars[car_ahead].y = cars[_f.other_car].y;
                                cars[_f.other_car].y = _f.local_19c;
                                cars[car_ahead].blocked_ticks = 0;
                                break;
                            }
                        }
                        if (cars[_f.other_car].orders == 6 && (cars[car_ahead].position + 0) > cars[_f.other_car].position) {
                            if (rand() * 0x83 / 0x7fff == 0) {
                                play_commentary(0x3d, 0, 7, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                            }
                            if (cars[_f.other_car].lane_marker != 0x73 && cars_off_track == 0 && session_type != 4) {
                                goto LAB_0048f9ff;
                            }
                        }
                        if (cars[_f.other_car].lane_marker != 0x73 && cars_off_track == 0 && session_type != 4 && cars[_f.other_car].orders != 6) {
                        LAB_0048f9ff:
                            ;
                            if (car_speed_now(car_ahead, 0) < _f.speed) {
                                if (session_type == 5 && rand() * 3 / 0x7fff == 0 && cars[_f.other_car].position > 0) {
                                    play_commentary(0x43, 0, 1, (char)drivers[cars[_f.other_car].driver].id, (char)drivers[cars[car_ahead].driver].id, cars[_f.other_car].position, 0);
                                }
                                switch (cars[_f.other_car].lane_marker) {
                                case 0x71:
                                    *(int *)_f.local_76c = point_beside_car(_f.other_car, 9);
                                    cars[_f.other_car].x = *(short *)_f.local_76c;
                                    cars[_f.other_car].y = _f.local_76a;
                                    cars[_f.other_car].lane_marker = 0x3e8;
                                    cars_off_track++;
                                    cars[_f.other_car].speed_step = 0;
                                    if (4 - (char)drivers[cars[_f.other_car].driver].intelligence > rand() * 0xfa / 0x7fff) {
                                        cars[_f.other_car].state = 0x80;
                                        cars[_f.other_car].spin_ticks = 0;
                                        cars[_f.other_car].lane_offset = cars[_f.other_car].heading;
                                        *(char *)(car_incident + _f.other_car) = rand() * 3 / 0x7fff + 0xa;
                                        report_car_incident(_f.other_car, _f.other_car, 0x67, 0);
                                        if (rand() * 3 / 0x7fff == 0) {
                                            cars[car_ahead].state = 0x80;
                                            cars[car_ahead].spin_ticks = 0;
                                            cars[car_ahead].lane_offset = cars[car_ahead].heading;
                                            *(char *)(car_incident + car_ahead) = rand() * 3 / 0x7fff + 0xa;
                                            *(char *)(car_incident + _f.other_car) = rand() * 3 / 0x7fff + 0xa;
                                            report_car_incident(_f.other_car, car_ahead, 0x67, 0);
                                            queue_tv_event(car_ahead, _f.other_car, 6);
                                        }
                                        else {
                                            queue_tv_event(_f.other_car, -1, 2);
                                        }
                                    }
                                    else {
                                        if (cars[_f.other_car].orders == 4) {
                                            cause_collision(_f.other_car, car_ahead);
                                            if (rand() * 0x1f / 0x7fff == 0) {
                                                play_commentary(0x3d, 0, 5, (char)drivers[cars[car_ahead].driver].id, 0, 0, 0);
                                            }
                                        }
                                        else {
                                            if (cars[car_ahead].orders == 1) {
                                                cause_collision(car_ahead, _f.other_car);
                                                if (rand() * 0x1f / 0x7fff == 0) {
                                                    play_commentary(0x3d, 0, 1, (char)drivers[cars[car_ahead].driver].id, 0, 0, 0);
                                                }
                                            }
                                        }
                                    }
                                    break;
                                case 0x72:
                                    *(int *)_f.local_76c = point_beside_car(_f.other_car, -9);
                                    cars[_f.other_car].x = *(short *)_f.local_76c;
                                    cars[_f.other_car].y = _f.local_76a;
                                    cars[_f.other_car].lane_marker = 0x3e8;
                                    cars_off_track++;
                                    cars[_f.other_car].speed_step = 0;
                                    if (4 - (char)drivers[cars[_f.other_car].driver].experience > rand() * 0xfa / 0x7fff) {
                                        cars[_f.other_car].state = 0x80;
                                        cars[_f.other_car].spin_ticks = 0;
                                        cars[_f.other_car].lane_offset = cars[_f.other_car].heading;
                                        *(char *)(car_incident + _f.other_car) = rand() * 3 / 0x7fff + 0xa;
                                        report_car_incident(_f.other_car, _f.other_car, 0x67, 0);
                                        if (rand() * 3 / 0x7fff == 0) {
                                            cars[car_ahead].spin_ticks = 0;
                                            cars[car_ahead].state = 0x80;
                                            cars[car_ahead].lane_offset = cars[car_ahead].heading;
                                            *(char *)(car_incident + car_ahead) = rand() * 3 / 0x7fff + 0xa;
                                            *(char *)(car_incident + _f.other_car) = rand() * 3 / 0x7fff + 0xa;
                                            report_car_incident(_f.other_car, car_ahead, 0x67, 0);
                                            queue_tv_event(car_ahead, _f.other_car, 6);
                                        }
                                        else {
                                            queue_tv_event(_f.other_car, -1, 2);
                                        }
                                    }
                                    else {
                                        if (cars[_f.other_car].orders == 4) {
                                            cause_collision(_f.other_car, car_ahead);
                                            if (rand() * 0x1f / 0x7fff == 0) {
                                                play_commentary(0x3d, 0, 5, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                            }
                                        }
                                        else {
                                            if (cars[car_ahead].orders == 1) {
                                                cause_collision(car_ahead, _f.other_car);
                                                if (rand() * 0x1f / 0x7fff == 0) {
                                                    play_commentary(0x3d, 0, 1, (char)drivers[cars[car_ahead].driver].id, 0, 0, 0);
                                                }
                                            }
                                        }
                                    }
                                    break;
                                }
                            }
                            else {
                                if (cars[_f.other_car].speed_step > track_step_length * 2) {
                                    cars[_f.other_car].speed_step = track_step_length - 0x1e;
                                    if (cars[_f.other_car].speed_step < 0) {
                                        cars[_f.other_car].speed_step = 0;
                                    }
                                }
                            }
                        }
                        cars[_f.other_car].track_position = _f.track_position;
                        break;
                    }
                    else {
                        cars[_f.other_car].blocked_ticks = 0;
                    }
                }
                switch (cars[_f.other_car].state) {
                case 0xf:
                    break;
                default:
                    if (cars[_f.other_car].lane_marker == 0x3e8) {
                        break;
                    }
                    if (session_type == 5 && cars[_f.other_car].lap < 1 && (char)car_is_on_track(_f.other_car) == 1) {
                        break;
                    }
                    if (_f.local_778 != 0) {
                        if (_f.local_778 > 0) {
                            _f.local_778--;
                        }
                        else {
                            _f.local_778++;
                        }
                    }
                    if (_f.local_774 != 0) {
                        if (_f.local_774 > 0) {
                            _f.local_774--;
                        }
                        else {
                            _f.local_774++;
                        }
                    }
                    break;
                }
                if (race_view_on != 0 && (char)find_car_in_front(_f.other_car, _f.other_x + _f.local_778, ((&_f.other_y)[0] + 0) + _f.local_774) == 1) {
                    if (_f.local_78c == 1 && session_type != 4) {
                        finish_lap(_f.other_car);
                    }
                    if (held_up_car > 3) {
                        goto LAB_0049082a;
                    }
                    cars[_f.other_car].track_position = _f.track_position;
                    if (_f.other_car == held_up_car) {
                        _f.local_814 = held_up_ticks;
                        held_up_ticks++;
                        if (_f.local_814 >= 7) {
                            cars[_f.other_car].state = 0x83;
                            cars[_f.other_car].spin_ticks = 0;
                            cars[_f.other_car].lane_offset = cars[_f.other_car].heading;
                        }
                    }
                    else {
                        held_up_car = _f.other_car;
                        held_up_ticks = 0;
                        if (points_are_close(cars[_f.other_car].x, cars[_f.other_car].y, cars[car_ahead].x, cars[car_ahead].y, 3) == 1) {
                            cars[_f.other_car].state = 0x83;
                            cars[_f.other_car].spin_ticks = 0;
                            cars[_f.other_car].lane_offset = cars[_f.other_car].heading;
                        }
                    }
                    break;
                }
                if (_f.other_car == held_up_car) {
                    held_up_car = 0x63;
                    held_up_ticks = 0;
                }
            LAB_0049082a:
                ;
                *(short *)(_f.local_750) = _f.other_x + _f.local_778;
                *(short *)(_f.local_764) = ((&_f.other_y)[0] + 0) + _f.local_774;
                if (*(short *)(_f.local_750) < 0 || *(short *)(_f.local_764) < 0) {
                    *(short *)(_f.local_750) = _f.local_198;
                    *(short *)(_f.local_764) = _f.local_760;
                }
                _f.local_194 = 1;
                _f.local_77c = ((unsigned char (*)[640])(*(short *)(_f.local_750) + 3))[*(short *)(_f.local_764) + 3][track_picture];
                if (_f.local_77c < 0x60 || _f.local_77c > 0x75) {
                    _f.local_194 = 0;
                }
                _f.local_77c = ((unsigned char (*)[640])(*(short *)(_f.local_750) - 3))[*(short *)(_f.local_764) - 3][track_picture];
                if (_f.local_77c < 0x60 || _f.local_77c > 0x75) {
                    _f.local_194 = 0;
                }
                if (_f.local_194 == 0) {
                    if (cars[_f.other_car].state == 0xf) {
                        cars[_f.other_car].state = 8;
                    }
                    cars[_f.other_car].lane_marker = 0x73;
                }
                if (_f.local_b4 == 1) {
                    record_lap_speed(_f.other_car, _f.speed);
                    if (cars[_f.other_car].sample_count < 0xdb) {
                        (cars[_f.other_car].sample_count)++;
                    }
                }
                if (_f.local_78c == 1) {
                    cars[_f.other_car].speed_step = 0;
                    if (session_type == 4) {
                        switch (cars[_f.other_car].laps_since_pit) {
                        case 0:
                            (cars[_f.other_car].laps_since_pit)++;
                            break;
                        case 1:
                            if (cars[_f.other_car].race_minutes > 0) {
                                (cars[_f.other_car].laps_since_pit)++;
                            }
                            break;
                        default:
                            if (cars[_f.other_car].race_minutes < 1) {
                                cars[_f.other_car].laps_since_pit = 1;
                            }
                            break;
                        }
                    }
                    else {
                        if ((char)finish_lap(_f.other_car) == 1) {
                            if ((race_flags & 8) != 0) {
                                lower_message_box_count();
                                return;
                            }
                            else {
                                continue;
                            }
                        }
                        else {
                            if (cars[_f.other_car].position == 0) {
                                report_incident(1, _f.other_car, -1);
                            }
                            else {
                                if (teams[cars[_f.other_car].team].control == 1) {
                                    report_incident(2, _f.other_car, -1);
                                }
                            }
                        }
                    }
                }
                _f.local_77c = *(unsigned char *)(*(short *)(track_path_y + cars[_f.other_car].track_position * 2) * 0x280 + *(short *)(track_path + cars[_f.other_car].track_position * 2) + track_picture);
                if (_f.local_77c <= 0x75 && _f.local_77c > 0x60) {
                    (cars[_f.other_car].field_5a6)++;
                }
                cars[_f.other_car].heading = course.points[cars[_f.other_car].track_position >> 1].heading;
                if (_f.local_77c >= 0x69 && _f.local_77c <= 0x6d) {
                    _f.seat = cars[_f.other_car].speed_class;
                    cars[_f.other_car].speed_class = _f.local_77c - 0x69;
                    if (cars[_f.other_car].speed_class < _f.seat) {
                        cars[_f.other_car].braking = 1;
                    }
                    else {
                        cars[_f.other_car].braking = 0;
                        if (cars[_f.other_car].laps_since_pit > 0) {
                            cars[_f.other_car].field_02a = 4 - (char)drivers[cars[_f.other_car].driver].quickness << 2;
                        }
                    }
                }
                switch (_f.local_77c) {
                case 0x71:
                case 0x72:
                    cars[_f.other_car].lane_marker = _f.local_77c;
                    break;
                case 0x73:
                    if (session_type == 4 && cars[_f.other_car].laps_since_pit == 0) {
                        break;
                    }
                    if (session_type == 5 && cars[_f.other_car].lap == 0) {
                        break;
                    }
                    cars[_f.other_car].lane_marker = _f.local_77c;
                    if (cars[_f.other_car].state == 0xf) {
                        cars[_f.other_car].state = 8;
                    }
                    break;
                case 0x70:
                    cars[_f.other_car].pit_position = 0;
                    cars[_f.other_car].pit_progress = 0;
                    if (session_type == 4 || (session_type == 5 && cars[_f.other_car].lap == cars[_f.other_car].lap_target)) {
                        break;
                    }
                    for (_f.i = 0; _f.i < 4; _f.i++) {
                        if (((unsigned char (*)[1542])((int)cars[0].pit_lap))[_f.other_car][_f.i] == cars[_f.other_car].lap) {
                            cars[_f.other_car].state = 0x84;
                            cars[_f.other_car].pit_x = *(short *)(_f.local_750);
                            cars[_f.other_car].pit_y = *(short *)(_f.local_764);
                            cars[_f.other_car].speed_step = 0;
                            cars[_f.other_car].lane_marker = 0x73;
                            *(short *)(_f.local_750) = *(short *)(track_path + cars[_f.other_car].track_position * 2) - 4;
                            *(short *)(_f.local_764) = *(short *)(track_path_y + cars[_f.other_car].track_position * 2) - 4;
                            if (session_type == 5) {
                                queue_tv_event(_f.other_car, -1, 7);
                                if (wanted_music == 0 && (*(unsigned char *)(coverage_flags + _f.other_car) & 2) == 0) {
                                    switch (_f.i) {
                                    case 1:
                                        play_commentary(0x3e, 0, 0xb, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                        break;
                                    case 2:
                                        play_commentary(0x3e, 0, 0xc, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                        break;
                                    case 3:
                                        play_commentary(0x3e, 0, 0xd, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                        break;
                                    }
                                }
                            }
                            break;
                        }
                    }
                    if (cars[_f.other_car].pit_request >= 1) {
                        cars[_f.other_car].state = 0x84;
                        cars[_f.other_car].pit_x = *(short *)(_f.local_750);
                        cars[_f.other_car].pit_y = *(short *)(_f.local_764);
                        cars[_f.other_car].speed_step = 0;
                        cars[_f.other_car].lane_marker = 0x73;
                        *(short *)(_f.local_750) = *(short *)(track_path + cars[_f.other_car].track_position * 2) - 4;
                        *(short *)(_f.local_764) = *(short *)(track_path_y + cars[_f.other_car].track_position * 2) - 4;
                        if (session_type == 5) {
                            queue_tv_event(_f.other_car, -1, 7);
                        }
                    }
                    break;
                default:
                    break;
                }
            }
            if (session_type == 5 && _f.j == 0 && rand() * 0x1e / 0x7fff == 0 && cars[_f.other_car].lap > 2) {
                _f.car = current_track.laps - (cars[_f.other_car].lap - 1);
                if (said_past_half_distance == 0 && cars[_f.other_car].lap - 3 == current_track.laps >> 1) {
                    play_commentary(0x41, 0, 0xa, 0, 0, 0, 0);
                    said_past_half_distance = 1;
                }
                if (said_near_half_distance == 0 && cars[_f.other_car].lap == current_track.laps - 6 >> 1) {
                    play_commentary(0x41, 0, 0xb, 0, 0, 0, 0);
                    said_near_half_distance = 1;
                }
                if (said_last_lap == 0 && cars[_f.other_car].lap == current_track.laps) {
                    play_commentary(0x41, 0, 0xc, 0, 0, 0, 0);
                    said_last_lap = 1;
                }
                if (said_cars_left == 0 && _f.car > 2 && _f.car < 0xa) {
                    play_commentary(0x41, 0, 0xd, _f.car, 0, 0, 0);
                    said_cars_left = 1;
                }
                if (said_quarter_distance == 0 && cars[_f.other_car].lap == current_track.laps >> 2) {
                    play_commentary(0x41, 0, 0x13, 0, 0, 0, 0);
                    said_quarter_distance = 1;
                }
                if (said_early_laps == 0 && cars[_f.other_car].lap < 0xa) {
                    if (target_weather == 0) {
                        play_commentary(0x44, 0, 1, 0, 0, 0, 0);
                        said_early_laps = 1;
                    }
                    else {
                        if (target_weather > 2) {
                            play_commentary(0x44, 0, 2, 0, 0, 0, 0);
                            said_early_laps = 1;
                        }
                    }
                }
            }
            else {
                if (session_type == 5 && rand() * 0x4e20 / 0x7fff == 0 && cars[_f.other_car].position < 6) {
                    _f.local_19c = rand() * 0xa / 0x7fff;
                    _f.car = current_track.laps - (cars[_f.other_car].lap - 1);
                    if (_f.car < 0xa) {
                        switch (_f.local_19c) {
                        case 0:
                            if (rand() * 2 / 0x7fff == 0) {
                                play_commentary(0x41, 0, 0x15, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                            }
                            else {
                                play_commentary(0x46, 0, 4, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                            }
                            break;
                        case 1:
                            if (rand() * 2 / 0x7fff == 0) {
                                play_commentary(0x41, 0, 0x16, (char)drivers[cars[_f.other_car].driver].id, *(short *)(points_for_place + cars[_f.other_car].position * 2), 0, 0);
                            }
                            else {
                                play_commentary(0x46, 0, 9, current_track.country, 0, 0, 0);
                            }
                            break;
                        case 2:
                            if (rand() * 2 / 0x7fff == 0) {
                                play_commentary(0x41, 0, 0x18, (char)drivers[cars[_f.other_car].driver].id, cars[_f.other_car].position, 0, 0);
                            }
                            else {
                                if (drivers[cars[_f.other_car].driver].races < 0x10 && drivers[cars[_f.other_car].driver].races > 1) {
                                    play_commentary(0x45, 0, 4, drivers[cars[_f.other_car].driver].races - 1, (char)drivers[cars[_f.other_car].driver].id, 0, 0);
                                }
                                else {
                                    if (drivers[cars[_f.other_car].driver].races > 0x29) {
                                        play_commentary(0x45, 0, 5, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                    }
                                    else {
                                        play_commentary(0x45, 0, 6, 0, 0, 0, 0);
                                    }
                                }
                            }
                            break;
                        case 3:
                            if (cars[_f.other_car].position == 5) {
                                play_commentary(0x41, 0, 0x19, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                            }
                            else {
                                if (drivers[cars[_f.other_car].driver].contract_races_left < 4) {
                                    play_commentary(0x46, 0, 1, (char)drivers[cars[_f.other_car].driver].id, teams[cars[_f.other_car].team].name, 0, 0);
                                }
                            }
                            break;
                        case 4:
                            if (cars[_f.other_car].position == 0) {
                                if (rand() * 2 / 0x7fff == 0) {
                                    play_commentary(0x41, 0, 0x1b, (char)drivers[cars[_f.other_car].driver].id, teams[cars[_f.other_car].team].name, 0, 0);
                                }
                                else {
                                    play_commentary(0x46, 0, 6, (char)drivers[cars[_f.other_car].driver].id, teams[cars[_f.other_car].team].name, 0, 0);
                                }
                            }
                            break;
                        case 5:
                            _f.local_19c = rand() * 5 / 0x7fff;
                            switch (_f.local_19c) {
                            case 0:
                                play_commentary(0x41, 0, 0x1d, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                break;
                            case 1:
                                if (drivers[cars[_f.other_car].driver].points == 0) {
                                    play_commentary(0x46, 0, 0x14, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                }
                                break;
                            case 2:
                                if (drivers[cars[_f.other_car].driver].season_points == 0) {
                                    play_commentary(0x46, 0, 0x13, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                }
                                break;
                            case 3:
                                play_commentary(0x46, 0, 0x15, (char)drivers[cars[_f.other_car].driver].id, *(short *)(points_for_place + cars[_f.other_car].position * 2), 0, 0);
                                break;
                            case 4:
                                play_commentary(0x46, 0, 0x16, (char)drivers[cars[_f.other_car].driver].id, ((&drivers[cars[_f.other_car].driver].season_points)[0] + 0) + *(short *)(points_for_place + cars[_f.other_car].position * 2), 0, 0);
                                break;
                            }
                            break;
                        case 6:
                            if (cars[_f.other_car].position == 0) {
                                if (drivers[cars[_f.other_car].driver].wins > 0) {
                                    play_commentary(0x41, 0, 0x1e, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                }
                                else {
                                    play_commentary(0x41, 0, 0x24, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                }
                            }
                            break;
                        case 7:
                            if (cars[_f.other_car].position == 0) {
                                play_commentary(0x44, 0, 7, teams[cars[_f.other_car].team].name, 0, 0, 0);
                            }
                            break;
                        case 8:
                            _f.local_19c = car_in_place(0);
                            _f.car = car_in_place(1);
                            if (cars[_f.car].team == cars[_f.local_19c].team) {
                                play_commentary(0x46, 0, 1, teams[cars[_f.other_car].team].name, 0, 0, 0);
                            }
                            break;
                        case 9:
                            if (cars[_f.other_car].position == 0 && cars[_f.other_car].lap > 0x3c) {
                                play_commentary(0x46, 0, 2, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                            }
                            break;
                        }
                    }
                    else {
                        if (session_type == 5) {
                            switch (_f.local_19c) {
                            case 1:
                                play_commentary(0x41, 0, 7, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                break;
                            case 2:
                                play_commentary(0x33, 0, 3, (char)drivers[cars[_f.other_car].driver].id, cars[_f.other_car].position, 0, 0);
                                break;
                            case 3:
                                if (DAT_006b37dc == 0 && cars[_f.other_car].position > 5) {
                                    play_commentary(0x41, 0, 0x1a, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                }
                                break;
                            case 4:
                                if (target_weather > 2) {
                                    play_commentary(0x44, 0, 3, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                }
                                else {
                                    if (cars[_f.other_car].position > 7) {
                                        if (rand() * 2 / 0x7fff == 0) {
                                            play_commentary(0x45, 0, 0xe, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                        }
                                        else {
                                            play_commentary(0x46, 0, 0xd, (char)drivers[cars[_f.other_car].driver].id, current_track.country, 0, 0);
                                        }
                                    }
                                }
                                break;
                            case 5:
                                if (cars[_f.other_car].fuel_laps < 0xa) {
                                    play_commentary(0x44, 0, 6, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                }
                                else {
                                    if (cars[_f.other_car].position < 2) {
                                        play_commentary(0x46, 0, 0x11, teams[cars[_f.other_car].team].name, 0, 0, 0);
                                    }
                                }
                                break;
                            case 6:
                                _f.car = rand() * 3 / 0x7fff;
                                switch (_f.car) {
                                case 0:
                                    play_commentary(0x46, 0, 3, (char)drivers[cars[_f.other_car].driver].id, cars[_f.other_car].position, 0, 0);
                                    break;
                                case 1:
                                    play_commentary(0x46, 0, 5, (char)drivers[cars[_f.other_car].driver].id, cars[_f.other_car].position, 0, 0);
                                    break;
                                case 2:
                                    play_commentary(0x45, 0, 3, (char)drivers[cars[_f.other_car].driver].id, cars[_f.other_car].position, 0, 0);
                                    break;
                                }
                                break;
                            case 7:
                                play_commentary(0x45, 0, 2, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                break;
                            case 8:
                                if (cars[_f.other_car].position > 9) {
                                    play_commentary(0x45, 0, 7, (char)drivers[cars[_f.other_car].driver].id, 0, 0, 0);
                                }
                                else {
                                    play_commentary(0x45, 0, 0xd, 0, 0, 0, 0);
                                }
                                break;
                            }
                        }
                    }
                }
            }
        }
        _f.local_744--;
    } while (_f.local_744 > 0 && tv_events_waiting() == 0);
LAB_00492b09:
    ;
    update_positions();
    _f.seat = 0;
    if (race_view_on == 0) {
        for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
            if (cars[_f.other_car].status < 8) {
                cars[_f.other_car].hidden = 0;
                if (track_number == 5 || track_number == 0xf) {
                    if (track_number == 5) {
                        if (cars[_f.other_car].track_position >= 0x77c && cars[_f.other_car].track_position <= 0x8b8) {
                            cars[_f.other_car].hidden = 1;
                        }
                    }
                    else {
                        if (cars[_f.other_car].track_position >= 0x59e && cars[_f.other_car].track_position <= 0x5e8) {
                            cars[_f.other_car].hidden = 1;
                        }
                    }
                }
            }
        }
    }
    else {
        if (race_view_on != 0 && windows[0].page_draw == (int)draw_race_page) {
            for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
                if (cars[_f.other_car].status < 8) {
                    *(int *)(_f.local_730 + _f.other_car * 0x18) = cars[_f.other_car].x;
                    *(int *)(_f.local_72c + _f.other_car * 0x18) = cars[_f.other_car].y;
                    *(int *)(_f.local_728 + _f.other_car * 0x18) = 0;
                    *(int *)(_f.local_734 + _f.other_car * 0x18) = *(int *)(_f.local_728 + _f.other_car * 0x18);
                    cars[_f.other_car].hidden = 0;
                    if (track_number == 5 || track_number == 0xf) {
                        if (track_number == 5) {
                            if (cars[_f.other_car].track_position >= 0x77c && cars[_f.other_car].track_position <= 0x8b8) {
                                cars[_f.other_car].hidden = 1;
                            }
                        }
                        else {
                            if (cars[_f.other_car].track_position >= 0x59e && cars[_f.other_car].track_position <= 0x5e8) {
                                cars[_f.other_car].hidden = 1;
                            }
                        }
                    }
                }
                else {
                    *(int *)(_f.local_728 + _f.other_car * 0x18) = 1;
                    *(int *)(_f.local_734 + _f.other_car * 0x18) = *(int *)(_f.local_728 + _f.other_car * 0x18);
                }
            }
            for (_f.other_car = _f.car_3; (_f.local_a8 + 0) > _f.other_car; _f.other_car++) {
                if (cars[_f.other_car].state == 0x8c) {
                    _f.local_748 = cars[_f.other_car].lane_offset;
                    _f.local_c4 = 0x4000;
                    *(int *)(_f.local_730 + _f.seat * 0x18) = (cars[_f.other_car].x - 9 < 0x265 ? cars[_f.other_car].x - 9 : 0x265) > 1 ? (cars[_f.other_car].x - 9 < 0x265 ? cars[_f.other_car].x - 9 : 0x265) : 1;
                    *(int *)(_f.local_72c + _f.seat * 0x18) = (cars[_f.other_car].y - 9 < 0x179 ? cars[_f.other_car].y - 9 : 0x179) > 1 ? (cars[_f.other_car].y - 9 < 0x179 ? cars[_f.other_car].y - 9 : 0x179) : 1;
                    restore_area(*(int *)(_f.local_730 + _f.seat * 0x18), *(int *)(_f.local_72c + _f.seat * 0x18), 0x1a, 0x1a);
                    draw_picture(_f.local_748, *(int *)(_f.local_730 + _f.seat * 0x18), *(int *)(_f.local_72c + _f.seat * 0x18), 0x1a, 0x1a, (int)car_crash_pictures);
                    show_area(*(int *)(_f.local_730 + _f.seat * 0x18), *(int *)(_f.local_72c + _f.seat * 0x18), 0x1a, 0x1a);
                }
                else {
                    draw_car_on_track(_f.other_car);
                }
            }
            _f.seat = 0;
            for (_f.other_car = 0; _f.other_car < 0x26; _f.other_car++) {
                if (*(int *)(_f.local_734 + _f.other_car * 0x18) == 0) {
                    _f.local_ac = *(int *)(_f.local_730 + _f.other_car * 0x18) < *(int *)(_f.local_73c + _f.other_car * 0x18) ? *(int *)(_f.local_730 + _f.other_car * 0x18) : *(int *)(_f.local_73c + _f.other_car * 0x18);
                    _f.local_75c = (*(int *)(_f.local_730 + _f.other_car * 0x18) > *(int *)(_f.local_73c + _f.other_car * 0x18) ? *(int *)(_f.local_730 + _f.other_car * 0x18) : *(int *)(_f.local_73c + _f.other_car * 0x18)) + 0xc;
                    _f.local_bc = ((&*(int *)(_f.local_738 + _f.other_car * 0x18))[0] + 0) < *(int *)(_f.local_72c + _f.other_car * 0x18) ? ((&*(int *)(_f.local_738 + _f.other_car * 0x18))[0] + 0) : *(int *)(_f.local_72c + _f.other_car * 0x18);
                    _f.local_768 = (((&*(int *)(_f.local_738 + _f.other_car * 0x18))[0] + 0) > *(int *)(_f.local_72c + _f.other_car * 0x18) ? ((&*(int *)(_f.local_738 + _f.other_car * 0x18))[0] + 0) : *(int *)(_f.local_72c + _f.other_car * 0x18)) + 0xc;
                    *(int *)(_f.local_734 + _f.other_car * 0x18) = 1;
                    for (_f.seat = _f.other_car + 1; _f.seat < 0x27; _f.seat++) {
                        if ((*(int *)(_f.local_734 + _f.seat * 0x18) == 0 && *(int *)(_f.local_73c + _f.seat * 0x18) > _f.local_ac && *(int *)(_f.local_73c + _f.seat * 0x18) < _f.local_75c && *(int *)(_f.local_738 + _f.seat * 0x18) > _f.local_bc && *(int *)(_f.local_738 + _f.seat * 0x18) < _f.local_768) || (*(int *)(_f.local_73c + _f.seat * 0x18) > _f.local_ac && *(int *)(_f.local_73c + _f.seat * 0x18) < _f.local_75c && *(int *)(_f.local_738 + _f.seat * 0x18) + 0xc > _f.local_bc && *(int *)(_f.local_738 + _f.seat * 0x18) + 0xc < _f.local_768) || (*(int *)(_f.local_73c + _f.seat * 0x18) + 0xc > _f.local_ac && *(int *)(_f.local_73c + _f.seat * 0x18) + 0xc < _f.local_75c && *(int *)(_f.local_738 + _f.seat * 0x18) + 0xc > _f.local_bc && *(int *)(_f.local_738 + _f.seat * 0x18) + 0xc < _f.local_768) || (*(int *)(_f.local_73c + _f.seat * 0x18) + 0xc > _f.local_ac && *(int *)(_f.local_73c + _f.seat * 0x18) + 0xc < _f.local_75c && *(int *)(_f.local_738 + _f.seat * 0x18) > _f.local_bc && *(int *)(_f.local_738 + _f.seat * 0x18) < _f.local_768)) {
                            _f.local_ac = *(int *)(_f.local_73c + _f.seat * 0x18) < _f.local_ac ? *(int *)(_f.local_73c + _f.seat * 0x18) : _f.local_ac;
                            _f.local_75c = *(int *)(_f.local_73c + _f.seat * 0x18) + 0xc > _f.local_75c ? *(int *)(_f.local_73c + _f.seat * 0x18) + 0xc : _f.local_75c;
                            _f.local_bc = *(int *)(_f.local_738 + _f.seat * 0x18) < _f.local_bc ? *(int *)(_f.local_738 + _f.seat * 0x18) : _f.local_bc;
                            _f.local_768 = *(int *)(_f.local_738 + _f.seat * 0x18) + 0xc > _f.local_768 ? *(int *)(_f.local_738 + _f.seat * 0x18) + 0xc : _f.local_768;
                            *(int *)(_f.local_734 + _f.seat * 0x18) = 1;
                        }
                        if (*(int *)(_f.local_728 + _f.seat * 0x18) == 0 && ((*(int *)(_f.local_730 + _f.seat * 0x18) > _f.local_ac && *(int *)(_f.local_730 + _f.seat * 0x18) < _f.local_75c && *(int *)(_f.local_72c + _f.seat * 0x18) > _f.local_bc && *(int *)(_f.local_72c + _f.seat * 0x18) < _f.local_768) || (*(int *)(_f.local_730 + _f.seat * 0x18) > _f.local_ac && *(int *)(_f.local_730 + _f.seat * 0x18) < _f.local_75c && *(int *)(_f.local_72c + _f.seat * 0x18) + 0xc > _f.local_bc && *(int *)(_f.local_72c + _f.seat * 0x18) + 0xc < _f.local_768) || (*(int *)(_f.local_730 + _f.seat * 0x18) + 0xc > _f.local_ac && *(int *)(_f.local_730 + _f.seat * 0x18) + 0xc < _f.local_75c && *(int *)(_f.local_72c + _f.seat * 0x18) + 0xc > _f.local_bc && *(int *)(_f.local_72c + _f.seat * 0x18) + 0xc < _f.local_768) || (*(int *)(_f.local_730 + _f.seat * 0x18) + 0xc > _f.local_ac && *(int *)(_f.local_730 + _f.seat * 0x18) + 0xc < _f.local_75c && *(int *)(_f.local_72c + _f.seat * 0x18) > _f.local_bc && *(int *)(_f.local_72c + _f.seat * 0x18) < _f.local_768))) {
                            _f.local_ac = *(int *)(_f.local_730 + _f.seat * 0x18) < _f.local_ac ? *(int *)(_f.local_730 + _f.seat * 0x18) : _f.local_ac;
                            _f.local_75c = *(int *)(_f.local_730 + _f.seat * 0x18) + 0xc > _f.local_75c ? *(int *)(_f.local_730 + _f.seat * 0x18) + 0xc : _f.local_75c;
                            _f.local_bc = *(int *)(_f.local_72c + _f.seat * 0x18) < _f.local_bc ? *(int *)(_f.local_72c + _f.seat * 0x18) : _f.local_bc;
                            _f.local_768 = *(int *)(_f.local_72c + _f.seat * 0x18) + 0xc > _f.local_768 ? *(int *)(_f.local_72c + _f.seat * 0x18) + 0xc : _f.local_768;
                            *(int *)(_f.local_728 + _f.seat * 0x18) = 1;
                        }
                    }
                    show_area((_f.local_ac < 0x280 ? _f.local_ac : 0x280) > 0 ? (_f.local_ac < 0x280 ? _f.local_ac : 0x280) : 0, (_f.local_bc < 0x1cc ? _f.local_bc : 0x1cc) > 0 ? (_f.local_bc < 0x1cc ? _f.local_bc : 0x1cc) : 0, (_f.local_75c - _f.local_ac < 0x280 ? _f.local_75c - _f.local_ac : 0x280) > 1 ? (_f.local_75c - _f.local_ac < 0x280 ? _f.local_75c - _f.local_ac : 0x280) : 1, (_f.local_768 - _f.local_bc < 0x1cc ? _f.local_768 - _f.local_bc : 0x1cc) > 1 ? (_f.local_768 - _f.local_bc < 0x1cc ? _f.local_768 - _f.local_bc : 0x1cc) : 1);
                }
            }
            for (_f.other_car = 0; (car_count + 0) > _f.other_car; _f.other_car++) {
                if (*(int *)(_f.local_728 + _f.other_car * 0x18) == 0) {
                    show_area(*(int *)(_f.local_730 + _f.other_car * 0x18), *(int *)(_f.local_72c + _f.other_car * 0x18), 0xc, 0xc);
                }
                if (*(int *)(_f.local_734 + _f.other_car * 0x18) == 0) {
                    show_area(*(int *)(_f.local_73c + _f.other_car * 0x18), *(int *)(_f.local_738 + _f.other_car * 0x18), 0xc, 0xc);
                }
            }
            if (push_window(find_window(3)) != -1) {
                draw_lap_time_bar();
                redraw_whole_window();
                pop_window();
            }
            if (push_window(find_window(5)) != -1) {
                draw_lap_time_bar();
                redraw_whole_window();
                pop_window();
            }
            redraw_window(find_window(6));
        }
    }
    if (network_mode != 0 && network_player == 0 && (race_view_on != 0 || session_type == 5)) {
        send_car_places(0, 0xfe, 0);
    }
    pop_window();
    if (network_mode != 0) {
    }
    goto LAB_004939dc;
    add_car_out(1, 0x17, 0);
    add_car_out(0, 0x19, 0);
    add_car_out(0, 0x1a, 0);
    add_car_out(0, 0x18, 0);
    add_car_out(0, 0xa, 0);
    queue_tv_event(0, -1, 2);
LAB_004939dc:
    ;
    if (session_type == 2) {
        set_grid_from_qualifying();
        mark_qualifiers();
        show_qualifying_news();
        if (network_mode != 0 && network_mode == 2 && race_view_on == 0 && race_step_count % 2 == 0 && DAT_006b1cb2 == 1) {
            send_qualifying_times();
        }
    }
    if (race_ticks % 0x32 == 0) {
        show_two_cars_message();
    }
    if (race_ticks >= 0x258) {
        race_ticks = 0;
        unread_race_flag_4 = 0;
        race_step_count++;
        if (race_step_count % 5 == 0) {
            if (network_mode != 0 && network_player == 0) {
                save_or_load(0x80, "Backup.Gps");
            }
            if (session_type == 5 && places_commentary_step == 2) {
                places_commentary_step = 0;
            }
            if (network_mode != 0 && network_player != 0) {
            }
            else {
                if (weather_now < target_weather) {
                    weather_now++;
                    if (weather_now > 3) {
                        play_commentary(0x47, 0, 5, 0, 0, 0, 0);
                    }
                }
                else {
                    if (weather_now > target_weather) {
                        weather_now--;
                    }
                }
                refresh_weather_button(1);
                if (network_mode != 0 && network_player == 0 && (race_flags & 8) == 0) {
                    send_car_action(1, 0, 0x66, target_weather, weather_now);
                }
            }
        }
        if (network_mode != 0 && network_player != 0) {
        }
        else {
            weather_steps++;
            if (weather_steps >= weather_interval) {
                weather_steps = 0;
                if (target_weather > 0) {
                    _f.other_car = 0;
                    if (rand() * 3 / 0x7fff == 1) {
                        target_weather++;
                        if (target_weather > 4) {
                            target_weather = 1;
                        }
                        _f.other_car = 1;
                    }
                    else {
                        if (rand() * 3 / 0x7fff == 1) {
                            target_weather--;
                            if (target_weather < 1) {
                                target_weather = 4;
                            }
                            _f.other_car = 1;
                        }
                    }
                    if (_f.other_car == 1) {
                        if (network_mode != 0 && network_player == 0 && (race_flags & 8) == 0) {
                            send_car_action(1, 0, 0x66, target_weather, weather_now);
                        }
                        announced_weather = target_weather;
                        queue_tv_event(-1, -1, 0x14);
                        switch (target_weather) {
                        case 0:
                            break;
                        case 1:
                            play_commentary(0x47, 0, 2, 0, 0, 0, 0);
                            break;
                        default:
                            if (weather_now < 2) {
                                play_commentary(0x47, 0, 1, 0, 0, 0, 0);
                                break;
                            }
                            if (weather_now > target_weather) {
                                play_commentary(0x47, 0, 4, 0, 0, 0, 0);
                            }
                            else {
                                play_commentary(0x47, 0, 3, 0, 0, 0, 0);
                            }
                            break;
                        }
                        refresh_weather_button(1);
                    }
                }
            }
        }
    }
    if (pit_queue_length() > 0) {
        if (race_view_on != 0 || two_cars_view_on != 0) {
            stop_race_clock();
            if (network_mode != 0) {
                for (_f.other_car = 0; _f.other_car < 4; _f.other_car++) {
                    *(char *)(_f.local_7dc + _f.other_car) = 0;
                }
                _f.seat = pit_queue_length();
                for (_f.other_car = 0; _f.seat > _f.other_car; _f.other_car++) {
                    if (*(unsigned char *)(_f.local_7dc + cars[*(unsigned char *)(pit_queue + _f.other_car)].team) == 0) {
                        send_view_5(cars[*(unsigned char *)(pit_queue + _f.other_car)].team);
                        send_pit_stops(cars[*(unsigned char *)(pit_queue + _f.other_car)].team, cars[*(unsigned char *)(pit_queue + _f.other_car)].seat, 1);
                        *(char *)(_f.local_7dc + *(unsigned char *)(pit_queue + _f.other_car)) = 1;
                    }
                    return;
                }
            }
            show_next_pit_stop();
        }
        return;
    }
    else {
        if (cars_out_waiting() > 0) {
            share_waiting_cars();
        }
        else {
            show_tv_report_panel();
        }
    }
    if (race_view_on == 0) {
        if (two_cars_view_on != 0) {
        }
        else {
            leave_qualifying_panel();
        }
    }
    else {
        pass_on_redraw_window(find_window(1));
        update_course_window(focus_car, 0);
    }
}
