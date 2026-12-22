// MATCH: exact
// Oracle function at virtual address 0x0052c5d0.

#include "control.h"
#include "car.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern char draw_two_cars_page[];
extern short focus_car;
extern char DAT_00662c80[];
extern short DAT_0066d24e;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char DAT_0067d9d0[];
extern short two_cars_view_on;
extern short DAT_0067d9d8;
extern char DAT_0067d9da[];
extern char DAT_00680420[];
extern int page_draw;
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern char ui_mode;
extern int app_instance;
extern char DAT_0071c5e8[];
extern char DAT_0071c5f0[];
extern char DAT_0071c5f4[];
extern char DAT_0071c5fc[];
extern char DAT_0071c600[];
extern char DAT_0071c604[];
extern char DAT_0071c608[];
extern char DAT_0071c60c[];
extern char DAT_0071c610[];
extern char DAT_0071c614[];
extern char DAT_0071c63c[];
extern char DAT_0071c640[];
extern char DAT_0071c644[];
struct block_12 { char bytes[12]; };
extern int draw_number();
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int draw_picture();
extern int show_area();
extern int find_control();
extern int draw_bar();
extern int restore_area();
extern int car_in_place();
extern int car_is_running();
extern int last_name();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_two_cars_panel(int mask, int now)
{
#pragma pack(push, 1)
    struct {
        int format;
        int text;
        int text_2;
        int text_3;
        int text_4;
        int local_b0;
        int text_5;
        int local_a8;
        int local_a4;
        int car;
        int local_9c;
        int i;
        int local_94;
        int other_car;
        char text_6[12];
        int y;
        int x;
        int local_78;
        int top;
        char local_70[2];
        short local_6e;
        short local_6c;
        short local_6a;
        short local_68;
        char pad_1[2];
        int car_3;
        int local_60;
        char local_5c[2];
        short local_5a;
        short local_58;
        short local_56;
        short local_54;
        char pad_2[2];
        int driver;
        char text_7[52];
        int x_2;
        int x_3;
        int x_4;
        int x_5;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.x_2 = 0xf;
    _f.x_3 = 0x23;
    _f.x_4 = 0x69;
    _f.x_5 = 0xa2;
    _f.local_8 = 0xd8;
    _f.local_a4 = 1;
    if (two_cars_view_on == 0) {
    }
    else {
        if (ui_mode != 0xb || page_draw != (int)draw_two_cars_page) {
        }
        else {
            for (_f.i = 0; _f.i < 2; _f.i++) {
                _f.car = *(short *)(DAT_0067d9d0 + _f.i * 2);
                if (_f.car != -1) {
                    focus_car = _f.car;
                    if (focus_car >= 0 && car_is_running(focus_car) != 0) {
                        _f.local_a4 = 1;
                    }
                    else {
                        _f.local_a4 = 0;
                    }
                    if ((mask & 1) != 0) {
                        _f.local_78 = find_control(0x3c);
                        _f.y = 0x148;
                        _f.x = (_f.i == 0 ? 0xfc : 0x1c2) - 1;
                        restore_area(_f.x - 2, _f.y, 0xb4, 0x19);
                        _f.top = page_controls[_f.local_78].bottom - page_controls[_f.local_78].top;
                        if (_f.local_a4 != 0) {
                            draw_picture(0, cars[_f.car].field_06e + _f.x, _f.y, 5, 0x15, (int)DAT_00680420);
                            draw_picture(0, cars[_f.car].fuel_mix + _f.x + 0x3c, _f.y, 5, 0x15, (int)DAT_00680420);
                            draw_picture(0, cars[_f.car].tyre_use + _f.x + 0x78, _f.y, 5, 0x15, (int)DAT_00680420);
                        }
                        if (now != 0) {
                            show_area(_f.x - 2, _f.y, 0xb4, 0x19);
                        }
                    }
                    _f.y = 0x130;
                    if (_f.i == 0) {
                        _f.x = 0xfc;
                    }
                    else {
                        _f.x = 0x1c2;
                    }
                    text_colour = 0xb;
                    if ((mask & 4) != 0) {
                        _f.driver = cars[focus_car].lap_target > 1 ? cars[focus_car].lap_target : 1;
                        _f.local_78 = cars[focus_car].lap < _f.driver ? cars[focus_car].lap : _f.driver;
                        sprintf((int)_f.text_7, (int)DAT_0071c5e8, _f.local_78, cars[focus_car].lap_target);
                        restore_area(_f.x, _f.y, 0x35, 0x11);
                        if (_f.local_a4 != 0) {
                            draw_bar(_f.x + 0x15, _f.y, 0x20, 0x11, _f.local_78, cars[focus_car].lap_target, 0x1c);
                            draw_text((int)_f.text_7, _f.x + 0x32 - text_width((int)_f.text_7, 0), _f.y + 3, 0);
                        }
                        if (now != 0) {
                            show_area(_f.x, _f.y, 0x35, 0x12);
                        }
                    }
                    _f.x += 0x3c;
                    if ((mask & 0x10) != 0) {
                        if (cars[focus_car].fuel_laps > cars[focus_car].fuel_capacity) {
                            cars[focus_car].fuel_laps = cars[focus_car].fuel_capacity;
                        }
                        _f.local_78 = (cars[focus_car].fuel_laps < 0x64 ? cars[focus_car].fuel_laps : 0x64) > 0 ? (cars[focus_car].fuel_laps < 0x64 ? cars[focus_car].fuel_laps : 0x64) : 0;
                        sprintf((int)_f.text_7, (int)DAT_0071c5f0, _f.local_78);
                        restore_area(_f.x, _f.y, 0x35, 0x11);
                        if (_f.local_a4 != 0) {
                            draw_bar(_f.x + 0x16, _f.y, 0x1d, 0x11, _f.local_78, cars[focus_car].fuel_capacity, 0x1c);
                            draw_text((int)_f.text_7, _f.x + 0x32 - text_width((int)_f.text_7, 0), _f.y + 3, 0);
                        }
                        if (now != 0) {
                            show_area(_f.x, _f.y, 0x35, 0x12);
                        }
                    }
                    _f.x += 0x3c;
                    if ((mask & 8) != 0) {
                        _f.local_78 = (char)cars[focus_car].tyres[cars[focus_car].tyre_set].condition;
                        _f.local_78 = _f.local_78 < 0x64 ? _f.local_78 : 0x64;
                        sprintf((int)_f.text_7, (int)DAT_0071c5f4, _f.local_78);
                        restore_area(_f.x, _f.y, 0x35, 0x11);
                        if (_f.local_a4 != 0) {
                            draw_bar(_f.x + 0x13, _f.y, 0x21, 0x11, _f.local_78, 0x64, 0x1c);
                            draw_text((int)_f.text_7, _f.x + 0x32 - text_width((int)_f.text_7, 0), _f.y + 3, 0);
                        }
                        if (now != 0) {
                            show_area(_f.x, _f.y, 0x35, 0x12);
                        }
                    }
                    if ((mask & 0x40) != 0) {
                        _f.y = 0x11d;
                        if (_f.i == 0) {
                            _f.x = 0x196;
                        }
                        else {
                            _f.x = 0x257;
                        }
                        text_colour = 0xb;
                        restore_area(_f.x - 2, _f.y, 0x14, 0x10);
                        if (cars[focus_car].state == 0x8e || cars[focus_car].state == 0x82) {
                            draw_text((int)DAT_0071c5fc, _f.x, _f.y, 0);
                        }
                        else {
                            if (session_type < 4 || (race_flags & 8) != 0) {
                                draw_text((int)DAT_0071c600, _f.x, _f.y, 0);
                            }
                            else {
                                if (cars[focus_car].state == 0x87) {
                                    draw_text((int)DAT_0071c604, _f.x, _f.y, 0);
                                }
                                else {
                                    if (cars[focus_car].state == 0x84 || cars[focus_car].state == 0x85 || cars[focus_car].state == 0x86) {
                                        draw_text((int)DAT_0071c608, _f.x, _f.y, 0);
                                    }
                                    else {
                                        _f.local_78 = cars[focus_car].position + DAT_0066d24e;
                                        if (_f.local_78 < 9) {
                                            draw_number(_f.local_78 + 1, _f.x + 2, _f.y, 0);
                                        }
                                        else {
                                            draw_number(_f.local_78 + 1, _f.x, _f.y, 0);
                                        }
                                    }
                                }
                            }
                        }
                        if (now != 0) {
                            show_area(_f.x - 2, _f.y, 0x14, 0x14);
                        }
                    }
                }
            }
            if ((*(int *)((char *)&mask + 1) & 1) != 0) {
                text_colour = 0xdc;
                _f.y = 0xf;
                for (_f.local_78 = 0; _f.local_78 < 5; _f.local_78++) {
                    LoadStringA(app_instance, _f.local_78 + 0x3ace, (int)text_buffer, 0xff);
                    _f.text_5 = (int)text_buffer;
                    draw_text(_f.text_5, *(int *)((char *)&_f.x_2 + _f.local_78 * 4), _f.y, 0);
                }
                if (now != 0) {
                    show_area(_f.x_2, _f.y, 0xc8, 0x10);
                }
            }
            if ((mask & 2) != 0) {
                restore_area(0xb, 0x20, 0xe6, 0x190);
                _f.local_78 = DAT_0067d9d8;
                _f.y = 0x1d;
                _f.other_car = car_in_place(0);
                if (cars[_f.other_car].lap != 0) {
                    *(struct block_12 *)_f.local_70 = *(struct block_12 *)(DAT_00662c80 + _f.other_car * 0x438 + (cars[_f.other_car].lap - 1) * 0xc);
                }
                else {
                    _f.local_68 = 0;
                    _f.local_6a = _f.local_68;
                    _f.local_6c = _f.local_6a;
                    _f.local_6e = _f.local_6c;
                }
                _f.local_9c = 0;
                for (; _f.local_9c < 0x1a; _f.local_9c++, _f.local_78++, _f.y += 0xf) {
                    _f.car_3 = car_in_place(_f.local_78);
                    if (cars[_f.car_3].position != _f.local_78 || !((_f.local_b0 = cars[_f.car_3].status == session_type || cars[_f.car_3].status == session_type + 0x14 ? 1 : 0) != 0)) {
                        break;
                    }
                    _f.driver = cars[_f.car_3].driver;
                    *(short *)(DAT_0067d9da + _f.local_9c * 2) = _f.car_3;
                    if (teams[drivers[_f.driver].team].control == 1) {
                        text_colour = 0xdc;
                    }
                    else {
                        if (cars[_f.car_3].state == 0x82) {
                            text_colour = 0x64;
                        }
                        else {
                            text_colour = 0xb;
                        }
                    }
                    draw_text(last_name(driver_name(_f.driver)), _f.x_3, _f.y, 0);
                    draw_text((int)(team_names + teams[cars[_f.car_3].team].name * 0x14), _f.x_4, _f.y, 0);
                    sprintf((int)_f.text_6, (int)DAT_0071c60c, cars[_f.car_3].lap);
                    if (cars[_f.car_3].state == 0x82) {
                        LoadStringA(app_instance, 0x1c00, (int)text_buffer, 0xff);
                        _f.text_4 = (int)text_buffer;
                        draw_text(_f.text_4, _f.x_2, _f.y, 0);
                        LoadStringA(app_instance, 0x1c01, (int)text_buffer, 0xff);
                        _f.text_3 = (int)text_buffer;
                        draw_text(_f.text_3, _f.x_5, _f.y, 0);
                    }
                    else {
                        draw_number(_f.local_78 + 1, _f.x_2, _f.y, 0);
                        if (cars[_f.car_3].lap != 0) {
                            *(struct block_12 *)_f.local_5c = *(struct block_12 *)(DAT_00662c80 + _f.car_3 * 0x438 + (cars[_f.car_3].lap - 1) * 0xc);
                        }
                        else {
                            _f.local_54 = 0;
                            _f.local_56 = _f.local_54;
                            _f.local_58 = _f.local_56;
                            _f.local_5a = _f.local_58;
                        }
                        if ((cars[_f.car_3].laps_since_pit < 0 && cars[_f.car_3].lap > 1) || cars[_f.car_3].state == 0x8d || cars[_f.car_3].state == 0x84 || cars[_f.car_3].state == 0x86 || cars[_f.car_3].state == 0x85) {
                            LoadStringA(app_instance, 0x1c01, (int)text_buffer, 0xff);
                            _f.text_2 = (int)text_buffer;
                            strcpy((int)_f.text_7, _f.text_2);
                            strcpy((int)_f.text_6, (int)DAT_0071c610);
                        }
                        else {
                            if (cars[_f.car_3].state == 0x87) {
                                sprintf((int)_f.text_7, (int)DAT_0071c614, cars[_f.car_3].race_hours, cars[_f.car_3].race_minutes, cars[_f.car_3].race_seconds, cars[_f.car_3].race_fraction);
                            }
                            else {
                                if (_f.local_78 == 0) {
                                    sprintf((int)_f.text_7, "%.1d:%.2d:%.2d.%.3d", _f.local_6e, _f.local_6c, _f.local_6a, _f.local_68);
                                }
                                else {
                                    if ((cars[_f.other_car].lap + 0) == cars[_f.car_3].lap) {
                                        _f.local_a8 = _f.local_5a - _f.local_6e;
                                        _f.local_94 = _f.local_58 - _f.local_6c;
                                        _f.local_4 = _f.local_56 - _f.local_6a;
                                        _f.local_60 = _f.local_54 - _f.local_68;
                                        while (_f.local_60 < 0) {
                                            _f.local_4--;
                                            _f.local_60 += 0x3e8;
                                        }
                                        while (_f.local_4 < 0) {
                                            _f.local_94--;
                                            _f.local_4 += 0x3c;
                                        }
                                        while (_f.local_94 < 0) {
                                            _f.local_94 += 0x3c;
                                            _f.local_a8--;
                                        }
                                        while (_f.local_a8 < 0) {
                                            _f.local_a8++;
                                        }
                                        if (_f.local_94 > 0x32) {
                                            LoadStringA(app_instance, 0x1c01, (int)text_buffer, 0xff);
                                            _f.text = (int)text_buffer;
                                            strcpy((int)_f.text_7, _f.text);
                                            strcpy((int)_f.text_6, (int)DAT_0071c63c);
                                        }
                                        else {
                                            draw_text((int)DAT_0071c640, _f.x_5 - 5, _f.y, 0);
                                            sprintf((int)_f.text_7, (int)DAT_0071c644, _f.local_94, _f.local_4, _f.local_60);
                                        }
                                    }
                                    else {
                                        LoadStringA(app_instance, 0x3adc, (int)text_buffer, 0xff);
                                        _f.format = (int)text_buffer;
                                        sprintf((int)_f.text_7, _f.format, cars[_f.other_car].lap - cars[_f.car_3].lap);
                                    }
                                }
                            }
                        }
                        draw_text((int)_f.text_7, _f.x_5, _f.y, 0);
                        draw_text((int)_f.text_6, _f.local_8 + 4, _f.y, 0);
                    }
                }
                if (now != 0) {
                    show_area(0xb, 0x20, 0xe8, 0x190);
                }
            }
        }
    }
}
