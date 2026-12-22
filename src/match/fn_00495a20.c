// MATCH: exact
// Oracle function at virtual address 0x00495a20.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "course.h"
#include "track.h"
#include "car.h"
#include "driver.h"
#include "team.h"

extern unsigned int network_player;
extern unsigned int network_mode;
extern short focus_car;
extern short car_ahead;
extern char car_incident;
extern char pit_is_busy;
extern short race_view_on;
extern unsigned char session_type;
extern unsigned short race_flags;
extern int DAT_0068ec62;
extern unsigned char text_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned char * driver_name(int driver);
int add_to_pit_queue(unsigned char car);
int pit_queue_length(void);
int update_race_panel(unsigned int mask, unsigned int now);
unsigned int compound_for_weather(void);
unsigned int finish_lap(int car);
char find_car_in_front(int car, int other_x, int other_y);
int update_positions(void);
unsigned int point_beside_car(int car, int offset);
int play_commentary(int kind, unsigned int flags, int phrase, int value_1, int value_2, int value_3, int value_4);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int report_car_incident(int car, unsigned int other_car, unsigned int incident, int component);
int drop_passed_pit_lap(int car);
int refuel_computer_car(int car);
int queue_tv_event(int car, int other_car, int event);
int find_course_point(int x, int y);
int raise_stop_counter(int car);
int report_incident(unsigned int incident, int car, int other_car);
unsigned int pit_stop_time(int driver, int change_tyres, int fuel_to_add);
int record_pit_time(int car, int milliseconds);
int pit_time_to_ticks(int value);
int show_network_message(unsigned int handle, unsigned int text, unsigned int title, unsigned int flags);
int send_race_text(unsigned char kind, unsigned int target, unsigned int unused_window, char *first, char *second, unsigned char extra);
int send_car_action(int must_be_kept, int car, int action, unsigned int param_4, unsigned int param_5);
int rand();
int sprintf();

void pit_stop_step(int car)
{
    struct frame {
        char *local_str3;
        char *local_str2;
        char *local_str1;
        char data[2];
        int local_b8;
        union { unsigned int dword; unsigned short word[2]; } local_b4;
        union { unsigned int dword; short word[2]; } local_b0;
        unsigned char *local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        char local_9c[152];
    } f;

    if (cars[car].stop_counter == 0) {
        ++cars[car].pit_progress;
        f.local_a8 = (int)cars[car].pit_position;
        cars[car].pit_position =
            (short)(((int)(int)cars[car].pit_progress *
            (int)DAT_0068ec62 & 0xffffffffU) / 0xbe);
        if ((race_view_on != 0) &&
            (find_car_in_front(car, course.pit_points[cars[car].pit_position].x
            - 4,
            course.pit_points[cars[car].pit_position].y - 4) == 1) &&
            (cars[car].state == 0x85)) {
            if (cars[car].track_position <
                cars[car_ahead].track_position) {
                --cars[car].pit_progress;
                cars[car].pit_position = (short)f.local_a8;
                goto LAB_00495e91;
            }
            if ((cars[car_ahead].track_position ==
                cars[car].track_position) && (car_ahead < car)) {
                --cars[car].pit_progress;
                cars[car].pit_position = (short)f.local_a8;
                goto LAB_00495e91;
            }
        }
        if (cars[car].pit_position < DAT_0068ec62) {
            cars[car].x =
                course.pit_points[cars[car].pit_position].x - 4;
            cars[car].y =
                course.pit_points[cars[car].pit_position].y - 4;
            cars[car].heading =
                course.pit_points[cars[car].pit_position].heading;
        }
        if ((session_type == 5) && (cars[car].state == 0x84) &&
            ((rand() * 300) / 0x7fff == 0) &&
            (cars[car].position < 6)) {
            play_commentary(0x3e, 0, 0x13,
                (int)(char)drivers[cars[car].driver].id,
                teams[cars[car].team].name, 0, 0);
        }
    }
LAB_00495e91:
    f.local_a0 = (int)cars[car].x;
    f.local_a4 = (int)cars[car].y;
    if ((cars[car].state == 0x85) &&
        (0 < cars[car].stop_counter)) {
        --cars[car].stop_counter;
        if (cars[car].stop_counter <= 0) {
            if ((rand() * 100) / 0x7fff <
                4 - (int)(char)drivers[cars[car].driver].reliability) {
                cars[car].stop_counter = 0x32;
                return;
            }
            {
                if (cars[car].pit_request == 3) {
                    report_incident(0x10, car, 0);
                    queue_tv_event(car, 0, 8);
                }
                cars[car].stop_counter = 0;
                (&pit_is_busy)[cars[car].team] = 0;
                cars[car].field_506 = 0;
                cars[car].pit_request = 0;
                cars[car].x =
                    course.pit_points[cars[car].pit_position].x - 4;
                cars[car].y =
                    course.pit_points[cars[car].pit_position].y - 4;
                if (focus_car == car) {
                    update_race_panel(0x18, 1);
                }
                if (cars[car].fuel_laps <= 0) {
                    cars[car].fuel_laps = 0;
                    cars[car].state = 0x82;
                    (&car_incident)[car] = 2;
                    if ((cars[car].status < 8) && (session_type == 5)) {
                        cars[car].status =
                            cars[car].status + 0x14;
                    }
                    if (focus_car == car) {
                        update_race_panel(0xffff, 1);
                    }
                    if ((network_mode != 0) &&
                        (teams[cars[car].team].control == 1))
                    {
                        send_car_action(1, car, 0x70, (int)cars[car].state,
                            cars[car].status);
                    }
                    report_car_incident(car, car, 0x6a, 0);
                }
            }
        }
        return;
    }
    if ((cars[car].state == 0x84) &&
        (course.pit_places[cars[car].team] <=
        cars[car].pit_position)) {
        finish_lap(car);
        if ((&pit_is_busy)[cars[car].team] == 1) {
            cars[car].state = 0x85;
            cars[car].field_506 = 0;
            (&pit_is_busy)[cars[car].team] = 0;
            cars[car].laps_since_pit = 0xffff;
            if (session_type == 5) {
                play_commentary(0x3e, 0, 0x18,
                    (int)(char)drivers[cars[car].driver].id, 0, 0, 0);
            }
            return;
        }
        {
            if (session_type == 5) {
                if (cars[car].pit_request == 2) {
                    cars[car].state = 0x82;
                    (&car_incident)[car] = 0xd;
                    report_car_incident(car, car, 0x69, 0);
                    play_commentary(0x3d, 0, 0xb,
                        (int)(char)drivers[cars[car].driver].id, 0, 0, 0);
                    return;
                }
                report_car_incident(car, car, 0x6c, 0);
                (&pit_is_busy)[cars[car].team] = 1;
                cars[car].state = 0x85;
                if (cars[car].pit_request == 3) {
                    cars[car].stop_counter = 0x23;
                    report_incident(0x10, car, 0);
                }
                else {
                    cars[car].stop_counter = 0;
                }
                if ((session_type == 5) && ((rand() * 3) / 0x7fff == 0)) {
                    play_commentary(0x3e, 0, 0xe,
                        (int)(char)drivers[cars[car].driver].id, 0, 0, 0);
                }
                else if (session_type == 2) {
                    play_commentary(0x3e, 0, 0xe,
                        (int)(char)drivers[cars[car].driver].id, 0, 0, 0);
                }
            }
            else {
                cars[car].state = 0x8d;
                if (((network_mode != 0) && (network_player == 0)) && ((race_flags & 8) == 0)) {
                    f.data[0] = (char)car;
                    f.data[1] = 0x8d;
                    send_packet(0x6b, 0, 0xfe, 0, &f.data, 2);
                }
            }
            f.local_b4.dword = point_beside_car(car, (int)session_track.pit_box_side_step);
            cars[car].pit_x = f.local_b4.word[0];
            cars[car].x =
                cars[car].pit_x;
            cars[car].pit_y = f.local_b4.word[1];
            cars[car].y =
                cars[car].pit_y;
            if (teams[cars[car].team].control == 1) {
                if (cars[car].pit_request != 3) {
                    if ((network_mode != 0) && (network_player == 0) && (pit_queue_length() != 0))
                    {
                        --cars[car].pit_progress;
                        cars[car].pit_position =
                            (short)(((int)(int)cars[car].pit_progress *
                            (int)DAT_0068ec62 & 0xffffffffU) / 0xbe);
                        cars[car].pit_x =
                            course.pit_points[cars[car].pit_position].x - 4;
                        cars[car].x =
                            cars[car].pit_x;
                        cars[car].pit_y =
                            course.pit_points[cars[car].pit_position].y - 4;
                        cars[car].y =
                            cars[car].pit_y;
                        (&pit_is_busy)[cars[car].team] = 0;
                        cars[car].state = 0x84;
                        cars[car].stop_counter = 0;
                    }
                    else {
                        add_to_pit_queue(car);
                        cars[car].stop_counter = 0x96;
                    }
                }
            }
            else {
                f.local_ac = (unsigned char *)((int)&cars[car].tyres[(unsigned int)cars[car].tyre_set]);
                f.local_ac[2] = 100;
                cars[car].stop_counter = 0x96;
                if (session_type == 5) {
                    f.local_a8 = (int)cars[car].fuel_laps;
                    drop_passed_pit_lap(car);
                    refuel_computer_car(car);
                    f.local_b0.dword = pit_stop_time((int)cars[car].driver, 1,
                        cars[car].fuel_laps - f.local_a8);
                    cars[car].stop_time = f.local_b0.word[0];
                    cars[car].stop_counter =
                        (unsigned short)pit_time_to_ticks((int)f.local_b0.word[0]);
                    raise_stop_counter(car);
                    if (cars[car].pit_request != 3) {
                        record_pit_time(car, (int)f.local_b0.word[0]);
                    }
                }
                else {
                    cars[car].fuel_laps = 0x1e;
                }
                *f.local_ac = compound_for_weather();
            }
        }
        return;
    }
    if (cars[car].pit_position >= DAT_0068ec62) {
        cars[car].x = (short)f.local_a0;
        cars[car].y = (short)f.local_a4;
        f.local_a0 = (int)course.pit_points[DAT_0068ec62 - 1].x - 4;
        f.local_a4 = (int)course.pit_points[DAT_0068ec62 - 1].y - 4;
        cars[car].state = 8;
        cars[car].speed_step = 0;
        cars[car].track_position =
            (short)(find_course_point(f.local_a0 + 4, f.local_a4 + 4) * 2);
        cars[car].laps_since_pit = 0xffff;
        if ((cars[car].lap < 1) && (session_type < 4)) {
            cars[car].lap_minutes = 0;
            cars[car].lap_seconds = 0;
            cars[car].lap_fraction = 0;
            cars[car].lap_hours = 0;
        }
        cars[car].speed = 7000;
        cars[car].revs = 16000;
        cars[car].sample_count =
            (short)((cars[car].track_position * 0xdc) / (int)course.point_count);
        if (cars[car].fuel_laps <= 0) {
            if (((session_type == 5) &&
                ((short)(unsigned short)cars[car].lap <
                cars[car].lap_target)) || (session_type != 5)) {
                cars[car].fuel_laps = 0;
                cars[car].state = 0x82;
                (&car_incident)[car] = 2;
                report_car_incident(car, car, 0x6a, 0);
            }
        }
        else {
            if (((&car_incident)[car] == 2) &&
                (0 < cars[car].fuel_laps)) goto LAB_00496fcd;
            if ((&car_incident)[car] != 0) {
                cars[car].pit_wish = 99;
            }
        LAB_00496fcd:
            (&car_incident)[car] = 0;
            f.local_b8 = (char)drivers[cars[car].driver].reliability *
                0x14 + 0xb;
            if (((rand() * f.local_b8) / 0x7fff == 0) && (session_type == 5)) {
                cars[car].pit_request = 3;
                play_commentary(0x3e, 0, 1, (int)(char)drivers[cars[car].driver].id,
                    0, 0, 0);
                report_incident(7, car, 0xffffffff);
                LoadStringA(app_instance, 0x238f, &text_buffer, 0xff);
                f.local_str1 = &text_buffer;
                sprintf(f.local_9c, f.local_str1, driver_name((int)cars[car].driver));
                if (network_mode != 0) {
                    LoadStringA(app_instance, 0x2308, &text_buffer, 0xff);
                    f.local_str2 = &text_buffer;
                    send_race_text(1, 0xfb, main_window, f.local_9c, f.local_str2, 0);
                }
                else if (race_view_on != 0) {
                    LoadStringA(app_instance, 0x2308, &text_buffer, 0xff);
                    f.local_str3 = &text_buffer;
                    show_network_message(main_window, f.local_9c, f.local_str3, 0);
                }
            }
        }
        if ((session_type == 5) && ((rand() * 3) / 0x7fff == 0)) {
            play_commentary(0x3e, 0, 0x11,
                (int)(char)drivers[cars[car].driver].id, 0, 0, 0);
        }
        update_positions();
        if ((network_mode != 0) &&
            (teams[cars[car].team].control == 1)) {
            send_car_action(1, car, 0x70, (int)cars[car].state,
                cars[car].status);
        }
        return;
    }
}
