// MATCH: exact
// Oracle function at virtual address 0x0049aa90.

#include "course.h"
#include "car.h"
#include "driver.h"

extern int unused_0;
extern int unused_1;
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
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int format;
        int car;
        int track_position;
        int track_position_2;
        char local_70[2];
        short local_6e;
        char local_6c;
        char pad_1[3];
        char text_3[100];
        int local_4;
    } _f;
#pragma pack(pop)

    for (_f.car = 0; car_count > _f.car; _f.car++) {
        if (cars[_f.car].status >= 8) {
            continue;
        }
        if (cars[_f.car].state == 0xf) {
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
        if (cars[_f.car].state == 0x85) {
            continue;
        }
        if (cars[_f.car].state == 0x13) {
            continue;
        }
        if (cars[_f.car].state == 0x8e) {
            continue;
        }
        if (_f.car == car) {
            continue;
        }
        if (cars[_f.car].hidden != 0) {
            continue;
        }
        if (points_are_close(cars[_f.car].x, cars[_f.car].y, other_x, other_y, 9) == 1) {
            if (cars[_f.car].track_position > cars[car].track_position) {
                _f.track_position = cars[_f.car].track_position - cars[car].track_position;
            }
            else {
                _f.track_position = cars[car].track_position - cars[_f.car].track_position;
            }
            if (_f.track_position > 0x1f4 && cars[car].track_position > 0x32 && cars[_f.car].track_position > 0x32) {
                continue;
            }
            if (session_type != 5 && race_view_on == 0) {
                return 0;
            }
            if (session_type == 5) {
                if (cars[_f.car].position < cars[car].position) {
                    car_ahead = _f.car;
                    return 1;
                }
            }
            else {
            }
            if (cars[_f.car].track_position > cars[car].track_position) {
                if ((char)drivers[cars[_f.car].driver].experience >= rand() * 0x39 / 0x7fff || cars[_f.car].lap < 2 || cars[_f.car].orders == 2 || _f.track_position <= 0x10) {
                    _f.local_4 = 0;
                    if (race_view_on != 0) {
                        _f.track_position_2 = cars[_f.car].track_position;
                        cars[_f.car].track_position = cars[car].track_position + 0x12;
                        if (cars[_f.car].track_position < 0xc8 && track_points - 0x1f4 < _f.track_position_2) {
                            finish_lap(_f.car);
                        }
                        if (cars[_f.car].track_position >= track_path * 2) {
                            cars[_f.car].track_position = (cars[_f.car].track_position - track_path * 2) + 2;
                        }
                        cars[_f.car].x = course.points[cars[_f.car].track_position >> 1].x;
                        cars[_f.car].y = course.points[cars[_f.car].track_position >> 1].y;
                        if (cars[_f.car].lane_marker == 0x72 || cars[_f.car].lane_marker == 0x71 || cars[_f.car].lane_marker == 0x3e8) {
                            _f.local_4 = 1;
                        }
                    }
                    if (_f.local_4 != 0) {
                        *(int *)_f.local_70 = point_beside_car(_f.car, 7);
                        _f.local_6c = 1;
                        _f.track_position = ((unsigned char (*)[640])(*(short *)_f.local_70 + 3))[_f.local_6e + 3][track_picture];
                        if (_f.track_position < 0x60 || _f.track_position > 0x75) {
                            _f.local_6c = 0;
                        }
                        _f.track_position = ((unsigned char (*)[640])(*(short *)_f.local_70 - 3))[_f.local_6e - 3][track_picture];
                        if (_f.track_position < 0x60 || _f.track_position > 0x75) {
                            _f.local_6c = 0;
                        }
                        if (_f.local_6c == 0) {
                            *(int *)_f.local_70 = point_beside_car(_f.car, -7);
                            _f.local_6c = 1;
                            _f.track_position = ((unsigned char (*)[640])(*(short *)_f.local_70 + 3))[_f.local_6e + 3][track_picture];
                            if (_f.track_position < 0x60 || _f.track_position > 0x75) {
                                _f.local_6c = 0;
                            }
                            _f.track_position = ((unsigned char (*)[640])(*(short *)_f.local_70 - 3))[_f.local_6e - 3][track_picture];
                            if (_f.track_position < 0x60 || _f.track_position > 0x75) {
                                _f.local_6c = 0;
                            }
                            if (_f.local_6c == 0) {
                                car_ahead = _f.car;
                                return 1;
                            }
                        }
                        if (cars[_f.car].orders == 1) {
                            car_ahead = _f.car;
                            play_commentary(0x3d, 0, 1, (char)drivers[cars[car_ahead].driver].id, 0, 0, 0);
                            if (rand() * 0x64 / 0x7fff == 0) {
                                cars[_f.car].pit_request = 3;
                                report_incident(0xa, _f.car, -1);
                                LoadStringA(app_instance, 0x230a, (int)text_buffer, 0xff);
                                _f.format = (int)text_buffer;
                                sprintf((int)_f.text_3, _f.format, driver_name(cars[_f.car].driver));
                                if (network_mode != 0) {
                                    LoadStringA(app_instance, 0x2308, (int)text_buffer, 0xff);
                                    _f.text_2 = (int)text_buffer;
                                    send_race_text(1, 0xfb, main_window, (int)_f.text_3, _f.text_2, 0);
                                }
                                else {
                                    if (race_view_on != 0) {
                                        LoadStringA(app_instance, 0x2308, (int)text_buffer, 0xff);
                                        _f.text = (int)text_buffer;
                                        show_network_message(main_window, (int)_f.text_3, _f.text, 0);
                                    }
                                }
                            }
                            return 1;
                        }
                        cars[_f.car].x = *(short *)_f.local_70;
                        cars[_f.car].y = _f.local_6e;
                        cars[_f.car].lane_marker = 0x73;
                        if (cars[_f.car].gear > 0) {
                            (cars[_f.car].gear)--;
                        }
                        if (cars[car_ahead].position > 5 && *(char *)(car_incident + car_ahead) == 0 && rand() * 0x1f / 0x7fff == 0 && cars[car_ahead].state != 0x84 && cars[car_ahead].state != 0x85 && cars[car_ahead].lap > 0xa) {
                            play_commentary(0x3d, 0, 2, (char)drivers[cars[car_ahead].driver].id, 0, 0, 0);
                        }
                    }
                    else {
                        if (session_type == 5 && rand() * 0x33 / 0x7fff == 0 && cars[car].lap > 0xa && *(char *)(car_incident + car) == 0 && *(char *)(car_incident + _f.car) == 0) {
                            play_commentary(0x43, 0, 5, (char)drivers[cars[car].driver].id, (char)drivers[cars[_f.car].driver].id, 0, 0);
                        }
                    }
                }
                else {
                    car_ahead = _f.car;
                    return 1;
                }
            }
        }
    }
    return 0;
}
