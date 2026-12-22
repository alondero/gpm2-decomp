// MATCH: exact
// Oracle function at virtual address 0x0049aa90.

#include "car.h"
#include "driver.h"

extern int network_mode;
extern short DAT_00645dd8;
extern char car_incident[];
extern short car_count;
extern short track_points;
extern short race_view_on;
extern unsigned char session_type;
extern short track_path;
extern int DAT_0067d820;
extern char DAT_006811a2[];
extern char DAT_006811a4[];
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int FUN_00403710();
extern int driver_name();
extern int FUN_004972e0();
extern int FUN_004a1b80();
extern int play_commentary();
extern int FUN_0052e690();
extern int FUN_00531b00();
extern int FUN_00531b70();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();

int FUN_0049aa90(int car, int param_2, int param_3)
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

    for (_f.car = 0; (car_count + 0) > _f.car; _f.car++) {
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
        if (FUN_00403710(cars[_f.car].x, cars[_f.car].y, param_2, param_3, 9) == 1) {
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
                    DAT_00645dd8 = _f.car;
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
                            FUN_004972e0(_f.car);
                        }
                        if (cars[_f.car].track_position >= track_path * 2) {
                            cars[_f.car].track_position = (cars[_f.car].track_position - track_path * 2) + 2;
                        }
                        cars[_f.car].x = *(short *)(DAT_006811a2 + (cars[_f.car].track_position >> 1) * 0xe);
                        cars[_f.car].y = *(short *)(DAT_006811a4 + (cars[_f.car].track_position >> 1) * 0xe);
                        if (cars[_f.car].lane_marker == 0x72 || cars[_f.car].lane_marker == 0x71 || cars[_f.car].lane_marker == 0x3e8) {
                            _f.local_4 = 1;
                        }
                    }
                    if (_f.local_4 != 0) {
                        *(int *)_f.local_70 = FUN_004a1b80(_f.car, 7);
                        _f.local_6c = 1;
                        _f.track_position = ((unsigned char (*)[640])(*(short *)_f.local_70 + 3))[_f.local_6e + 3][DAT_0067d820];
                        if (_f.track_position < 0x60 || _f.track_position > 0x75) {
                            _f.local_6c = 0;
                        }
                        _f.track_position = ((unsigned char (*)[640])(*(short *)_f.local_70 - 3))[_f.local_6e - 3][DAT_0067d820];
                        if (_f.track_position < 0x60 || _f.track_position > 0x75) {
                            _f.local_6c = 0;
                        }
                        if (_f.local_6c == 0) {
                            *(int *)_f.local_70 = FUN_004a1b80(_f.car, -7);
                            _f.local_6c = 1;
                            _f.track_position = ((unsigned char (*)[640])(*(short *)_f.local_70 + 3))[_f.local_6e + 3][DAT_0067d820];
                            if (_f.track_position < 0x60 || _f.track_position > 0x75) {
                                _f.local_6c = 0;
                            }
                            _f.track_position = ((unsigned char (*)[640])(*(short *)_f.local_70 - 3))[_f.local_6e - 3][DAT_0067d820];
                            if (_f.track_position < 0x60 || _f.track_position > 0x75) {
                                _f.local_6c = 0;
                            }
                            if (_f.local_6c == 0) {
                                DAT_00645dd8 = _f.car;
                                return 1;
                            }
                        }
                        if (cars[_f.car].orders == 1) {
                            DAT_00645dd8 = _f.car;
                            play_commentary(0x3d, 0, 1, (char)drivers[cars[DAT_00645dd8].driver].id, 0, 0, 0);
                            if (rand() * 0x64 / 0x7fff == 0) {
                                cars[_f.car].pit_request = 3;
                                FUN_0052e690(0xa, _f.car, -1);
                                LoadStringA(app_instance, 0x230a, (int)text_buffer, 0xff);
                                _f.format = (int)text_buffer;
                                sprintf((int)_f.text_3, _f.format, driver_name(cars[_f.car].driver));
                                if (network_mode != 0) {
                                    LoadStringA(app_instance, 0x2308, (int)text_buffer, 0xff);
                                    _f.text_2 = (int)text_buffer;
                                    FUN_00531b70(1, 0xfb, main_window, (int)_f.text_3, _f.text_2, 0);
                                }
                                else {
                                    if (race_view_on != 0) {
                                        LoadStringA(app_instance, 0x2308, (int)text_buffer, 0xff);
                                        _f.text = (int)text_buffer;
                                        FUN_00531b00(main_window, (int)_f.text_3, _f.text, 0);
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
                        if (cars[DAT_00645dd8].position > 5 && *(char *)(car_incident + DAT_00645dd8) == 0 && rand() * 0x1f / 0x7fff == 0 && cars[DAT_00645dd8].state != 0x84 && cars[DAT_00645dd8].state != 0x85 && cars[DAT_00645dd8].lap > 0xa) {
                            play_commentary(0x3d, 0, 2, (char)drivers[cars[DAT_00645dd8].driver].id, 0, 0, 0);
                        }
                    }
                    else {
                        if (session_type == 5 && rand() * 0x33 / 0x7fff == 0 && cars[car].lap > 0xa && *(char *)(car_incident + car) == 0 && *(char *)(car_incident + _f.car) == 0) {
                            play_commentary(0x43, 0, 5, (char)drivers[cars[car].driver].id, (char)drivers[cars[_f.car].driver].id, 0, 0);
                        }
                    }
                }
                else {
                    DAT_00645dd8 = _f.car;
                    return 1;
                }
            }
        }
    }
    return 0;
}
