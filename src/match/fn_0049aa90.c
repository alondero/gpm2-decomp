// MATCH: exact
// Oracle function at virtual address 0x0049aa90.

#include "course.h"
#include "car.h"
#include "driver.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int network_mode;
extern short car_ahead;
extern char car_incident[];
extern short car_count;
extern short track_points;
extern short race_view_on;
extern unsigned char session_type;
extern short track_path;
extern int track_picture;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int points_are_close();
extern int driver_name();
extern int finish_lap();
extern int point_beside_car();
extern int play_commentary();
extern int report_incident();
extern int show_network_message();
extern int send_race_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();

int car_is_blocked(int car, int other_x, int other_y)
{
    int text_h;
    int text_8;
    int format_2;
    int car_a;
    int track_position_3;
    int track_position_2;
    struct {
        char local_70[2];
        short local_6e;
    } this_record;
    char local_2;
    char text_3[100];
    int local_1;

    for (car_a = 0; car_count > car_a; car_a++) {
        if (cars[car_a].status >= 8) {
            continue;
        }
        if (cars[car_a].state == 0xf) {
            continue;
        }
        if (cars[car_a].state == 0x87) {
            continue;
        }
        if (cars[car_a].state == 0x82) {
            continue;
        }
        if (cars[car_a].state == 0x8d) {
            continue;
        }
        if (cars[car_a].state == 0x85) {
            continue;
        }
        if (cars[car_a].state == 0x13) {
            continue;
        }
        if (cars[car_a].state == 0x8e) {
            continue;
        }
        if (car_a == car) {
            continue;
        }
        if (cars[car_a].hidden != 0) {
            continue;
        }
        if (points_are_close(cars[car_a].x, cars[car_a].y, other_x, other_y, 9) == 1) {
            if (cars[car_a].track_position > cars[car].track_position) {
                track_position_3 = cars[car_a].track_position - cars[car].track_position;
            }
            else {
                track_position_3 = cars[car].track_position - cars[car_a].track_position;
            }
            if (track_position_3 > 0x1f4 && cars[car].track_position > 0x32 && cars[car_a].track_position > 0x32) {
                continue;
            }
            if (session_type != 5 && race_view_on == 0) {
                return 0;
            }
            if (session_type == 5) {
                if (cars[car_a].position < cars[car].position) {
                    car_ahead = car_a;
                    return 1;
                }
            }
            else {
            }
            if (cars[car_a].track_position > cars[car].track_position) {
                if ((char)drivers[cars[car_a].driver].experience >= rand() * 0x39 / 0x7fff || cars[car_a].lap < 2 || cars[car_a].orders == 2 || track_position_3 <= 0x10) {
                    local_1 = 0;
                    if (race_view_on != 0) {
                        track_position_2 = cars[car_a].track_position;
                        cars[car_a].track_position = cars[car].track_position + 0x12;
                        if (cars[car_a].track_position < 0xc8 && track_points - 0x1f4 < track_position_2) {
                            finish_lap(car_a);
                        }
                        if (cars[car_a].track_position >= track_path * 2) {
                            cars[car_a].track_position = (cars[car_a].track_position - track_path * 2) + 2;
                        }
                        cars[car_a].x = course.points[cars[car_a].track_position >> 1].x;
                        cars[car_a].y = course.points[cars[car_a].track_position >> 1].y;
                        if (cars[car_a].lane_marker == 0x72 || cars[car_a].lane_marker == 0x71 || cars[car_a].lane_marker == 0x3e8) {
                            local_1 = 1;
                        }
                    }
                    if (local_1 != 0) {
                        *(int *)this_record.local_70 = point_beside_car(car_a, 7);
                        local_2 = 1;
                        track_position_3 = ((unsigned char (*)[640])(*(short *)this_record.local_70 + 3))[this_record.local_6e + 3][track_picture];
                        if (track_position_3 < 0x60 || track_position_3 > 0x75) {
                            local_2 = 0;
                        }
                        track_position_3 = ((unsigned char (*)[640])(*(short *)this_record.local_70 - 3))[this_record.local_6e - 3][track_picture];
                        if (track_position_3 < 0x60 || track_position_3 > 0x75) {
                            local_2 = 0;
                        }
                        if (local_2 == 0) {
                            *(int *)this_record.local_70 = point_beside_car(car_a, -7);
                            local_2 = 1;
                            track_position_3 = ((unsigned char (*)[640])(*(short *)this_record.local_70 + 3))[this_record.local_6e + 3][track_picture];
                            if (track_position_3 < 0x60 || track_position_3 > 0x75) {
                                local_2 = 0;
                            }
                            track_position_3 = ((unsigned char (*)[640])(*(short *)this_record.local_70 - 3))[this_record.local_6e - 3][track_picture];
                            if (track_position_3 < 0x60 || track_position_3 > 0x75) {
                                local_2 = 0;
                            }
                            if (local_2 == 0) {
                                car_ahead = car_a;
                                return 1;
                            }
                        }
                        if (cars[car_a].orders == 1) {
                            car_ahead = car_a;
                            play_commentary(0x3d, 0, 1, drivers[cars[car_ahead].driver].id, 0, 0, 0);
                            if (rand() * 0x64 / 0x7fff == 0) {
                                cars[car_a].pit_request = 3;
                                report_incident(0xa, car_a, -1);
                                LoadStringA(app_instance, 0x230a, (int)text_buffer, 0xff);
                                format_2 = (int)text_buffer;
                                sprintf((int)text_3, format_2, driver_name(cars[car_a].driver));
                                if (network_mode != 0) {
                                    LoadStringA(app_instance, 0x2308, (int)text_buffer, 0xff);
                                    text_8 = (int)text_buffer;
                                    send_race_text(1, 0xfb, main_window, (int)text_3, text_8, 0);
                                }
                                else {
                                    if (race_view_on != 0) {
                                        LoadStringA(app_instance, 0x2308, (int)text_buffer, 0xff);
                                        text_h = (int)text_buffer;
                                        show_network_message(main_window, (int)text_3, text_h, 0);
                                    }
                                }
                            }
                            return 1;
                        }
                        cars[car_a].x = *(short *)this_record.local_70;
                        cars[car_a].y = this_record.local_6e;
                        cars[car_a].lane_marker = 0x73;
                        if (cars[car_a].gear > 0) {
                            (cars[car_a].gear)--;
                        }
                        if (cars[car_ahead].position > 5 && *(char *)(car_incident + car_ahead) == 0 && rand() * 0x1f / 0x7fff == 0 && cars[car_ahead].state != 0x84 && cars[car_ahead].state != 0x85 && cars[car_ahead].lap > 0xa) {
                            play_commentary(0x3d, 0, 2, drivers[cars[car_ahead].driver].id, 0, 0, 0);
                        }
                    }
                    else {
                        if (session_type == 5 && rand() * 0x33 / 0x7fff == 0 && cars[car].lap > 0xa && *(char *)(car_incident + car) == 0 && *(char *)(car_incident + car_a) == 0) {
                            play_commentary(0x43, 0, 5, drivers[cars[car].driver].id, drivers[cars[car_a].driver].id, 0, 0);
                        }
                    }
                }
                else {
                    car_ahead = car_a;
                    return 1;
                }
            }
        }
    }
    return 0;
}
