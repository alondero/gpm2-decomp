// MATCH: exact
// Oracle function at virtual address 0x00482880.

#include "car.h"

extern char draw_race_page[];
extern int DAT_00638ba8;
extern short focus_car;
extern char DAT_00651b80[];
extern unsigned char DAT_00661100;
extern short DAT_0066d1ac;
extern short DAT_0066d24e;
extern short DAT_0066d266;
extern unsigned char DAT_0066d3b2;
extern short race_view_on;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char DAT_00680420[];
extern char DAT_00692f74[];
extern char DAT_00692f78[];
extern char DAT_00692f7c[];
extern int page_draw;
extern char text_colour;
extern char ui_mode;
extern char DAT_00718840[];
extern char DAT_00718844[];
extern char DAT_0071884c[];
extern char DAT_00718858[];
extern char DAT_0071885c[];
extern char DAT_00718860[];
extern char DAT_00718864[];
extern int draw_number();
extern int draw_text();
extern int text_width();
extern int draw_bevel();
extern int driver_name();
extern int draw_picture();
extern int draw_shadowed_picture();
extern int show_area();
extern int draw_control();
extern int find_control();
extern int FUN_00451620();
extern int draw_bar();
extern int restore_area();
extern int car_is_running();
extern int FUN_00520f60();
extern int car_number();
extern int sprintf();

void draw_race_panel(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    _f.local_e0 = 0;
    if (focus_car >= 0 && car_is_running(focus_car) != 0) {
        _f.local_e0 = 1;
    }
    if (race_view_on == 0 || ui_mode != 0xb || page_draw != (int)draw_race_page) {
    }
    else {
        text_colour = 0xb;
        if ((param_1 & 2) != 0) {
            _f.local_dc = find_control(6);
            if (_f.local_dc != -1 && focus_car != -1) {
                _f.local_d8 = *(int *)(DAT_00692f78 + (_f.local_dc << 6)) + 7;
                _f.local_d0 = *(int *)(DAT_00692f74 + (_f.local_dc << 6));
                restore_area(_f.local_d0, _f.local_d8, 0x91, 0x10);
                _f.local_d4 = draw_text(driver_name(cars[focus_car].driver), _f.local_d0 + 4, _f.local_d8 + 2, 0);
                _f.local_d4 = draw_text((int)DAT_00718840, _f.local_d4, _f.local_d8 + 2, 0);
                text_colour = 0xdc;
                draw_number(car_number(focus_car), _f.local_d4, _f.local_d8 + 2, 0);
                text_colour = 0xb;
                if ((race_flags & 0x10) != 0) {
                    if (cars[focus_car].seat == 0) {
                        draw_bevel(*(int *)(DAT_00692f7c + (_f.local_dc << 6)) - 0x16, _f.local_d8 + 3, *(int *)(DAT_00692f7c + (_f.local_dc << 6)) - 0xc, _f.local_d8 + 0xd, 0xe0, 0xe0, 0);
                    }
                    else {
                        if (cars[focus_car].seat == 1) {
                            draw_bevel(*(int *)(DAT_00692f7c + (_f.local_dc << 6)) - 0x16, _f.local_d8 + 3, *(int *)(DAT_00692f7c + (_f.local_dc << 6)) - 0xc, _f.local_d8 + 0xd, 0xdc, 0xdc, 0);
                        }
                        else {
                            draw_bevel(*(int *)(DAT_00692f7c + (_f.local_dc << 6)) - 0x16, _f.local_d8 + 3, *(int *)(DAT_00692f7c + (_f.local_dc << 6)) - 0xc, _f.local_d8 + 0xd, 0xb, 0xb, 0);
                        }
                    }
                }
                if (param_2 != 0) {
                    show_area(_f.local_d0, _f.local_d8, 0xb1, 0x13);
                }
            }
        }
        if ((param_1 & 1) != 0) {
            _f.local_dc = find_control(0x26);
            if (_f.local_dc != -1 && focus_car != -1) {
                _f.local_d8 = *(int *)(DAT_00692f78 + (_f.local_dc << 6));
                _f.local_d0 = *(int *)(DAT_00692f74 + (_f.local_dc << 6)) - 4;
                restore_area(_f.local_d0, _f.local_d8, 0xb4, 0x1c);
                if (_f.local_e0 != 0) {
                    draw_picture(0, cars[focus_car].field_06e + *(int *)(DAT_00692f74 + (_f.local_dc << 6)), _f.local_d8 + 4, 5, 0x15, (int)DAT_00680420);
                    draw_picture(0, *(short *)((focus_car + 0) * 0x606 + DAT_00638ba8 + 0x70) + *(int *)(DAT_00692f74 + (_f.local_dc + 1 << 6)), _f.local_d8 + 4, 5, 0x15, (int)DAT_00680420);
                    draw_picture(0, *(short *)((focus_car + 0) * 0x606 + DAT_00638ba8 + 0x72) + *(int *)(DAT_00692f74 + (_f.local_dc + 2 << 6)), _f.local_d8 + 4, 5, 0x15, (int)DAT_00680420);
                }
                if (param_2 != 0) {
                    show_area(_f.local_d0, _f.local_d8, 0xb4, 0x1c);
                }
            }
        }
        if ((param_1 & 0x20) != 0) {
            _f.local_dc = find_control(7);
            if (_f.local_dc != -1) {
                restore_area(*(int *)(DAT_00692f74 + (_f.local_dc << 6)), *(int *)(DAT_00692f78 + (_f.local_dc << 6)) + 1, 0x3a, 0x1a);
                draw_picture(0, *(int *)(DAT_00692f74 + (_f.local_dc << 6)) + DAT_00661100 - 5, *(int *)(DAT_00692f78 + (_f.local_dc << 6)) + 5, 5, 0x15, (int)DAT_00680420);
                if (param_2 != 0) {
                    show_area(*(int *)(DAT_00692f74 + (_f.local_dc << 6)), *(int *)(DAT_00692f78 + (_f.local_dc << 6)) + 1, 0x3a, 0x1a);
                }
            }
        }
        if ((param_1 & 0x80) != 0) {
            _f.local_dc = find_control(0x37);
            if (_f.local_dc != -1) {
                _f.local_d0 = 0x1a6;
                _f.local_d8 = 0x195;
                for (_f.local_d4 = 0; _f.local_d4 < 4; _f.local_d4++) {
                    if (focus_car == -1 || cars[focus_car].pit_lap[_f.local_d4] == 0xff || _f.local_e0 == 0) {
                        FUN_00451620(_f.local_dc + _f.local_d4, 0);
                    }
                    else {
                        draw_control(_f.local_dc + _f.local_d4, 4);
                    }
                }
                if (param_2 != 0) {
                    show_area(_f.local_d0, _f.local_d8, 0xa0, 0x14);
                }
            }
        }
        if ((param_1 & 4) != 0) {
            _f.local_dc = find_control(0x26);
            if (_f.local_dc != -1 && focus_car != -1) {
                _f.local_d0 = *(int *)(DAT_00692f74 + (_f.local_dc << 6));
                _f.local_d8 = *(int *)(DAT_00692f78 + (_f.local_dc << 6)) - 0x16;
                _f.local_cc = cars[focus_car].lap_target > 1 ? cars[focus_car].lap_target : 1;
                _f.local_d4 = cars[focus_car].lap < _f.local_cc ? cars[focus_car].lap : _f.local_cc;
                sprintf((int)_f.local_c8, (int)DAT_00718844, _f.local_d4, cars[focus_car].lap_target);
                restore_area(_f.local_d0, _f.local_d8, 0x3c, 0x11);
                if (_f.local_e0 != 0) {
                    draw_bar(_f.local_d0 + 0x19, _f.local_d8, 0x1c, 0x11, _f.local_d4, _f.local_cc, 0x1c);
                    draw_text((int)_f.local_c8, _f.local_d0 + 0x35 - text_width((int)_f.local_c8, 0), _f.local_d8 + 3, 0);
                }
                if (param_2 != 0) {
                    show_area(_f.local_d0, _f.local_d8, 0x3c, 0x1e);
                }
            }
        }
        if ((param_1 & 0x10) != 0) {
            _f.local_dc = find_control(0x27);
            if (_f.local_dc != -1 && focus_car != -1) {
                _f.local_d0 = *(int *)(DAT_00692f74 + (_f.local_dc << 6));
                _f.local_d8 = *(int *)(DAT_00692f78 + (_f.local_dc << 6)) - 0x16;
                if (cars[focus_car].fuel_laps > cars[focus_car].fuel_capacity) {
                    cars[focus_car].fuel_laps = cars[focus_car].fuel_capacity;
                }
                _f.local_d4 = (cars[focus_car].fuel_laps < 0x64 ? cars[focus_car].fuel_laps : 0x64) > 0 ? (cars[focus_car].fuel_laps < 0x64 ? cars[focus_car].fuel_laps : 0x64) : 0;
                restore_area(_f.local_d0, _f.local_d8, 0x3c, 0x11);
                if (_f.local_e0 != 0) {
                    draw_bar(_f.local_d0 + 0x16, _f.local_d8, 0x1f, 0x11, _f.local_d4, cars[focus_car].fuel_capacity, 0x1c);
                    sprintf((int)_f.local_c8, (int)DAT_0071884c, _f.local_d4);
                    draw_text((int)_f.local_c8, _f.local_d0 + 0x35 - text_width((int)_f.local_c8, 0), _f.local_d8 + 3, 0);
                }
                if (param_2 != 0) {
                    show_area(_f.local_d0, _f.local_d8, 0x3c, 0x1e);
                }
            }
        }
        if ((param_1 & 8) != 0) {
            _f.local_dc = find_control(0x28);
            if (_f.local_dc != -1 && focus_car != -1) {
                _f.local_d0 = *(int *)(DAT_00692f74 + (_f.local_dc << 6));
                _f.local_d8 = *(int *)(DAT_00692f78 + (_f.local_dc << 6)) - 0x16;
                _f.local_d4 = (char)cars[focus_car].tyres[cars[focus_car].tyre_set].condition;
                _f.local_d4 = _f.local_d4 < 0x64 ? _f.local_d4 : 0x64;
                sprintf((int)_f.local_c8, "%d%%", _f.local_d4);
                restore_area(_f.local_d0, _f.local_d8, 0x3c, 0x11);
                if (_f.local_e0 != 0) {
                    draw_bar(_f.local_d0 + 0x14, _f.local_d8, 0x21, 0x11, _f.local_d4, 0x64, 0x1c);
                    draw_text((int)_f.local_c8, _f.local_d0 + 0x35 - text_width((int)_f.local_c8, 0), _f.local_d8 + 3, 0);
                }
                if (param_2 != 0) {
                    show_area(_f.local_d0, _f.local_d8, 0x3c, 0x1e);
                }
            }
        }
        if ((param_1 & 0x40) != 0) {
            _f.local_d8 = 0x192;
            restore_area(2, _f.local_d8, 0x14, 0x14);
            draw_shadowed_picture(0x27 - DAT_0066d3b2, 0, _f.local_d8, 0x1e, 0x1c, (int)DAT_00651b80);
            if (focus_car >= 0) {
                if (cars[focus_car].state == 0x8e || cars[focus_car].state == 0x82) {
                    draw_text((int)DAT_00718858, 8, _f.local_d8 + 6, 0);
                }
                else {
                    if (session_type < 4 || (race_flags & 8) != 0) {
                        draw_text((int)DAT_0071885c, 8, _f.local_d8 + 6, 0);
                    }
                    else {
                        if (cars[focus_car].state == 0x87) {
                            draw_text((int)DAT_00718860, 8, _f.local_d8 + 6, 0);
                        }
                        else {
                            if (cars[focus_car].state == 0x84 || cars[focus_car].state == 0x85 || cars[focus_car].state == 0x86) {
                                draw_text((int)DAT_00718864, 8, _f.local_d8 + 6, 0);
                            }
                            else {
                                _f.local_d4 = cars[focus_car].position + DAT_0066d24e;
                                if (_f.local_d4 < 9) {
                                    draw_number(_f.local_d4 + 1, 8, _f.local_d8 + 6, 0);
                                }
                                else {
                                    draw_number(_f.local_d4 + 1, 6, _f.local_d8 + 6, 0);
                                }
                            }
                        }
                    }
                }
            }
            if (param_2 != 0) {
                show_area(0, _f.local_d8, 0x20, 0x20);
            }
        }
        if ((*(int *)((char *)&param_1 + 1) & 2) != 0) {
            FUN_00520f60(DAT_0066d266, DAT_0066d1ac, param_2);
        }
    }
}
