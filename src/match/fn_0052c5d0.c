// MATCH: exact
// Oracle function at virtual address 0x0052c5d0.

#include "car.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern char DAT_0052c400[];
extern short focus_car;
extern char DAT_00662c80[];
extern short DAT_0066d24e;
extern unsigned char session_type;
extern unsigned short DAT_0066e508;
extern char DAT_0067d9d0[];
extern short DAT_0067d9d6;
extern short DAT_0067d9d8;
extern char DAT_0067d9da[];
extern char DAT_00680420[];
extern char DAT_00692f78[];
extern char DAT_00692f80[];
extern int DAT_00695f00;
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
extern int FUN_0044ff50();
extern int FUN_00476150();
extern int restore_area();
extern int FUN_004a0a20();
extern int FUN_0051ef20();
extern int FUN_00520450();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void FUN_0052c5d0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_c4;
        int local_c0;
        int local_bc;
        int local_b8;
        int local_b4;
        int local_b0;
        int local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        int local_98;
        int local_94;
        int local_90;
        char local_8c[12];
        int local_80;
        int local_7c;
        int local_78;
        int local_74;
        char local_70[2];
        short local_6e;
        short local_6c;
        short local_6a;
        short local_68;
        char pad_1[2];
        int local_64;
        int local_60;
        char local_5c[2];
        short local_5a;
        short local_58;
        short local_56;
        short local_54;
        char pad_2[2];
        int local_50;
        char local_4c[52];
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_18 = 0xf;
    _f.local_14 = 0x23;
    _f.local_10 = 0x69;
    _f.local_c = 0xa2;
    _f.local_8 = 0xd8;
    _f.local_a4 = 1;
    if (DAT_0067d9d6 == 0) {
    }
    else {
        if (ui_mode != 0xb || DAT_00695f00 != (int)DAT_0052c400) {
        }
        else {
            for (_f.local_98 = 0; _f.local_98 < 2; _f.local_98++) {
                _f.local_a0 = *(short *)(DAT_0067d9d0 + _f.local_98 * 2);
                if (_f.local_a0 != -1) {
                    focus_car = _f.local_a0;
                    if (focus_car >= 0 && FUN_0051ef20(focus_car) != 0) {
                        _f.local_a4 = 1;
                    }
                    else {
                        _f.local_a4 = 0;
                    }
                    if ((param_1 & 1) != 0) {
                        _f.local_78 = FUN_0044ff50(0x3c);
                        _f.local_80 = 0x148;
                        _f.local_7c = (_f.local_98 == 0 ? 0xfc : 0x1c2) - 1;
                        restore_area(_f.local_7c - 2, _f.local_80, 0xb4, 0x19);
                        _f.local_74 = *(int *)(DAT_00692f80 + (_f.local_78 << 6)) - *(int *)(DAT_00692f78 + (_f.local_78 << 6));
                        if (_f.local_a4 != 0) {
                            draw_picture(0, cars[_f.local_a0].field_06e + _f.local_7c, _f.local_80, 5, 0x15, (int)DAT_00680420);
                            draw_picture(0, cars[_f.local_a0].field_070 + _f.local_7c + 0x3c, _f.local_80, 5, 0x15, (int)DAT_00680420);
                            draw_picture(0, cars[_f.local_a0].field_072 + _f.local_7c + 0x78, _f.local_80, 5, 0x15, (int)DAT_00680420);
                        }
                        if (param_2 != 0) {
                            show_area(_f.local_7c - 2, _f.local_80, 0xb4, 0x19);
                        }
                    }
                    _f.local_80 = 0x130;
                    if (_f.local_98 == 0) {
                        _f.local_7c = 0xfc;
                    }
                    else {
                        _f.local_7c = 0x1c2;
                    }
                    text_colour = 0xb;
                    if ((param_1 & 4) != 0) {
                        _f.local_50 = cars[focus_car].lap_target > 1 ? cars[focus_car].lap_target : 1;
                        _f.local_78 = cars[focus_car].lap < _f.local_50 ? cars[focus_car].lap : _f.local_50;
                        sprintf((int)_f.local_4c, (int)DAT_0071c5e8, _f.local_78, cars[focus_car].lap_target);
                        restore_area(_f.local_7c, _f.local_80, 0x35, 0x11);
                        if (_f.local_a4 != 0) {
                            FUN_00476150(_f.local_7c + 0x15, _f.local_80, 0x20, 0x11, _f.local_78, cars[focus_car].lap_target, 0x1c);
                            draw_text((int)_f.local_4c, _f.local_7c + 0x32 - text_width((int)_f.local_4c, 0), _f.local_80 + 3, 0);
                        }
                        if (param_2 != 0) {
                            show_area(_f.local_7c, _f.local_80, 0x35, 0x12);
                        }
                    }
                    _f.local_7c += 0x3c;
                    if ((param_1 & 0x10) != 0) {
                        if (cars[focus_car].fuel_laps > cars[focus_car].fuel_capacity) {
                            cars[focus_car].fuel_laps = cars[focus_car].fuel_capacity;
                        }
                        _f.local_78 = (cars[focus_car].fuel_laps < 0x64 ? cars[focus_car].fuel_laps : 0x64) > 0 ? (cars[focus_car].fuel_laps < 0x64 ? cars[focus_car].fuel_laps : 0x64) : 0;
                        sprintf((int)_f.local_4c, (int)DAT_0071c5f0, _f.local_78);
                        restore_area(_f.local_7c, _f.local_80, 0x35, 0x11);
                        if (_f.local_a4 != 0) {
                            FUN_00476150(_f.local_7c + 0x16, _f.local_80, 0x1d, 0x11, _f.local_78, cars[focus_car].fuel_capacity, 0x1c);
                            draw_text((int)_f.local_4c, _f.local_7c + 0x32 - text_width((int)_f.local_4c, 0), _f.local_80 + 3, 0);
                        }
                        if (param_2 != 0) {
                            show_area(_f.local_7c, _f.local_80, 0x35, 0x12);
                        }
                    }
                    _f.local_7c += 0x3c;
                    if ((param_1 & 8) != 0) {
                        _f.local_78 = (char)cars[focus_car].tyres[cars[focus_car].tyre_set].condition;
                        _f.local_78 = _f.local_78 < 0x64 ? _f.local_78 : 0x64;
                        sprintf((int)_f.local_4c, (int)DAT_0071c5f4, _f.local_78);
                        restore_area(_f.local_7c, _f.local_80, 0x35, 0x11);
                        if (_f.local_a4 != 0) {
                            FUN_00476150(_f.local_7c + 0x13, _f.local_80, 0x21, 0x11, _f.local_78, 0x64, 0x1c);
                            draw_text((int)_f.local_4c, _f.local_7c + 0x32 - text_width((int)_f.local_4c, 0), _f.local_80 + 3, 0);
                        }
                        if (param_2 != 0) {
                            show_area(_f.local_7c, _f.local_80, 0x35, 0x12);
                        }
                    }
                    if ((param_1 & 0x40) != 0) {
                        _f.local_80 = 0x11d;
                        if (_f.local_98 == 0) {
                            _f.local_7c = 0x196;
                        }
                        else {
                            _f.local_7c = 0x257;
                        }
                        text_colour = 0xb;
                        restore_area(_f.local_7c - 2, _f.local_80, 0x14, 0x10);
                        if (cars[focus_car].state == 0x8e || cars[focus_car].state == 0x82) {
                            draw_text((int)DAT_0071c5fc, _f.local_7c, _f.local_80, 0);
                        }
                        else {
                            if (session_type < 4 || (DAT_0066e508 & 8) != 0) {
                                draw_text((int)DAT_0071c600, _f.local_7c, _f.local_80, 0);
                            }
                            else {
                                if (cars[focus_car].state == 0x87) {
                                    draw_text((int)DAT_0071c604, _f.local_7c, _f.local_80, 0);
                                }
                                else {
                                    if (cars[focus_car].state == 0x84 || cars[focus_car].state == 0x85 || cars[focus_car].state == 0x86) {
                                        draw_text((int)DAT_0071c608, _f.local_7c, _f.local_80, 0);
                                    }
                                    else {
                                        _f.local_78 = cars[focus_car].position + DAT_0066d24e;
                                        if (_f.local_78 < 9) {
                                            draw_number(_f.local_78 + 1, _f.local_7c + 2, _f.local_80, 0);
                                        }
                                        else {
                                            draw_number(_f.local_78 + 1, _f.local_7c, _f.local_80, 0);
                                        }
                                    }
                                }
                            }
                        }
                        if (param_2 != 0) {
                            show_area(_f.local_7c - 2, _f.local_80, 0x14, 0x14);
                        }
                    }
                }
            }
            if ((*(int *)((char *)&param_1 + 1) & 1) != 0) {
                text_colour = 0xdc;
                _f.local_80 = 0xf;
                for (_f.local_78 = 0; _f.local_78 < 5; _f.local_78++) {
                    LoadStringA(app_instance, _f.local_78 + 0x3ace, (int)text_buffer, 0xff);
                    _f.local_ac = (int)text_buffer;
                    draw_text(_f.local_ac, *(int *)((char *)&_f.local_18 + _f.local_78 * 4), _f.local_80, 0);
                }
                if (param_2 != 0) {
                    show_area(_f.local_18, _f.local_80, 0xc8, 0x10);
                }
            }
            if ((param_1 & 2) != 0) {
                restore_area(0xb, 0x20, 0xe6, 0x190);
                _f.local_78 = DAT_0067d9d8;
                _f.local_80 = 0x1d;
                _f.local_90 = FUN_004a0a20(0);
                if (cars[_f.local_90].lap != 0) {
                    *(struct block_12 *)_f.local_70 = *(struct block_12 *)(DAT_00662c80 + _f.local_90 * 0x438 + (cars[_f.local_90].lap - 1) * 0xc);
                }
                else {
                    _f.local_68 = 0;
                    _f.local_6a = _f.local_68;
                    _f.local_6c = _f.local_6a;
                    _f.local_6e = _f.local_6c;
                }
                _f.local_9c = 0;
                for (; _f.local_9c < 0x1a; _f.local_9c++, _f.local_78++, _f.local_80 += 0xf) {
                    _f.local_64 = FUN_004a0a20(_f.local_78);
                    if (cars[_f.local_64].position != _f.local_78 || !((_f.local_b0 = cars[_f.local_64].status == session_type || cars[_f.local_64].status == session_type + 0x14 ? 1 : 0) != 0)) {
                        break;
                    }
                    _f.local_50 = cars[_f.local_64].driver;
                    *(short *)(DAT_0067d9da + _f.local_9c * 2) = _f.local_64;
                    if (teams[drivers[_f.local_50].team].control == 1) {
                        text_colour = 0xdc;
                    }
                    else {
                        if (cars[_f.local_64].state == 0x82) {
                            text_colour = 0x64;
                        }
                        else {
                            text_colour = 0xb;
                        }
                    }
                    draw_text(FUN_00520450(driver_name(_f.local_50)), _f.local_14, _f.local_80, 0);
                    draw_text((int)(team_names + teams[cars[_f.local_64].team].name * 0x14), _f.local_10, _f.local_80, 0);
                    sprintf((int)_f.local_8c, (int)DAT_0071c60c, cars[_f.local_64].lap);
                    if (cars[_f.local_64].state == 0x82) {
                        LoadStringA(app_instance, 0x1c00, (int)text_buffer, 0xff);
                        _f.local_b4 = (int)text_buffer;
                        draw_text(_f.local_b4, _f.local_18, _f.local_80, 0);
                        LoadStringA(app_instance, 0x1c01, (int)text_buffer, 0xff);
                        _f.local_b8 = (int)text_buffer;
                        draw_text(_f.local_b8, _f.local_c, _f.local_80, 0);
                    }
                    else {
                        draw_number(_f.local_78 + 1, _f.local_18, _f.local_80, 0);
                        if (cars[_f.local_64].lap != 0) {
                            *(struct block_12 *)_f.local_5c = *(struct block_12 *)(DAT_00662c80 + _f.local_64 * 0x438 + (cars[_f.local_64].lap - 1) * 0xc);
                        }
                        else {
                            _f.local_54 = 0;
                            _f.local_56 = _f.local_54;
                            _f.local_58 = _f.local_56;
                            _f.local_5a = _f.local_58;
                        }
                        if ((cars[_f.local_64].laps_since_pit < 0 && cars[_f.local_64].lap > 1) || cars[_f.local_64].state == 0x8d || cars[_f.local_64].state == 0x84 || cars[_f.local_64].state == 0x86 || cars[_f.local_64].state == 0x85) {
                            LoadStringA(app_instance, 0x1c01, (int)text_buffer, 0xff);
                            _f.local_bc = (int)text_buffer;
                            strcpy((int)_f.local_4c, _f.local_bc);
                            strcpy((int)_f.local_8c, (int)DAT_0071c610);
                        }
                        else {
                            if (cars[_f.local_64].state == 0x87) {
                                sprintf((int)_f.local_4c, (int)DAT_0071c614, cars[_f.local_64].race_hours, cars[_f.local_64].race_minutes, cars[_f.local_64].race_seconds, cars[_f.local_64].race_fraction);
                            }
                            else {
                                if (_f.local_78 == 0) {
                                    sprintf((int)_f.local_4c, "%.1d:%.2d:%.2d.%.3d", _f.local_6e, _f.local_6c, _f.local_6a, _f.local_68);
                                }
                                else {
                                    if ((cars[_f.local_90].lap + 0) == cars[_f.local_64].lap) {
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
                                            _f.local_c0 = (int)text_buffer;
                                            strcpy((int)_f.local_4c, _f.local_c0);
                                            strcpy((int)_f.local_8c, (int)DAT_0071c63c);
                                        }
                                        else {
                                            draw_text((int)DAT_0071c640, _f.local_c - 5, _f.local_80, 0);
                                            sprintf((int)_f.local_4c, (int)DAT_0071c644, _f.local_94, _f.local_4, _f.local_60);
                                        }
                                    }
                                    else {
                                        LoadStringA(app_instance, 0x3adc, (int)text_buffer, 0xff);
                                        _f.local_c4 = (int)text_buffer;
                                        sprintf((int)_f.local_4c, _f.local_c4, cars[_f.local_90].lap - cars[_f.local_64].lap);
                                    }
                                }
                            }
                        }
                        draw_text((int)_f.local_4c, _f.local_c, _f.local_80, 0);
                        draw_text((int)_f.local_8c, _f.local_8 + 4, _f.local_80, 0);
                    }
                }
                if (param_2 != 0) {
                    show_area(0xb, 0x20, 0xe8, 0x190);
                }
            }
        }
    }
}
