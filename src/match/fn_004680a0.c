// MATCH: exact
// Oracle function at virtual address 0x004680a0.

#include "track.h"
#include "chassis.h"
#include "driver.h"

extern short page_context;
extern char weather_now;
extern int page_choice_1;
extern int page_choice_2;
extern unsigned char DAT_006ba644;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
extern char DAT_00717b40[];
extern char DAT_00717b44[];
extern int draw_text();
extern int draw_line();
extern int text_width();
extern int draw_bevel();
extern int driver_name();
extern int draw_picture();
extern int draw_page_background();
extern int load_helmet();
extern int find_driver();
extern int FUN_004654a0();
extern int FUN_00469520();
extern int FUN_0046ee70();
extern int FUN_004d1cb0();
extern int FUN_004e2630();
extern int FUN_004e2710();
extern int FUN_004e2760();
extern int FUN_004e2960();
extern int FUN_004e2aa0();
extern int FUN_004e2b20();
extern int FUN_004e2bd0();
extern int FUN_004e2c10();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcat();
extern int strchr();
extern int strcpy();

void draw_drivers_report_page(void)
{
#pragma pack(push, 1)
    struct {
        int local_318;
        int local_314;
        int local_310;
        int local_30c;
        int local_308;
        int local_304;
        int local_300;
        int local_2fc;
        int local_2f8;
        int local_2f4;
        int local_2f0;
        int local_2ec;
        int local_2e8;
        int local_2e4;
        int local_2e0;
        int local_2dc;
        int local_2d8;
        int local_2d4;
        int local_2d0;
        int local_2cc;
        int local_2c8;
        int local_2c4;
        int local_2c0;
        int local_2bc;
        int local_2b8;
        int local_2b4;
        int local_2b0;
        int local_2ac;
        int local_2a8;
        int local_2a4;
        int local_2a0;
        int local_29c;
        int local_298;
        int local_294;
        int local_290;
        int local_28c;
        int local_288;
        int local_284;
        int local_280;
        int local_27c;
        int local_278;
        int local_274;
        int local_270;
        char local_26c[40];
        char local_244[40];
        char local_21c[40];
        char local_1f4[40];
        char local_1cc[16];
        int local_1bc;
        int local_1b8;
        char local_1b4[16];
        char local_1a4[40];
        char local_17c[40];
        char local_154[40];
        char local_12c[40];
        int local_104;
        int local_100;
        int local_fc;
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        char local_cc;
        char pad_1[199];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_e0 = 0xaa;
    _f.local_d0 = 0x190;
    _f.local_ec = 0x84;
    _f.local_dc = 0x10;
    _f.local_d8 = _f.local_ec;
    _f.local_100 = (int)(chassis[page_choice_1][page_choice_2].part);
    draw_page_background(0x5b);
    FUN_004654a0();
    if (page_context == 7) {
        _f.local_104 = find_driver(page_choice_1, page_choice_2) - 1;
        if (_f.local_104 != -1) {
            load_helmet(_f.local_104);
            draw_picture(0, 0x21f, 0x20, 0x40, 0x40, scratch_buffer);
            text_colour = 0xb;
            draw_text(driver_name(_f.local_104), 0x212 - text_width(driver_name(_f.local_104), 0), 0x2d, 0);
        }
        else {
            LoadStringA(app_instance, 0x19e8, (int)text_buffer, 0xff);
            _f.local_270 = (int)text_buffer;
            LoadStringA(app_instance, 0x19e8, (int)text_buffer, 0xff);
            _f.local_274 = (int)text_buffer;
            draw_text(_f.local_274, 0x212 - text_width(_f.local_270, 0), 0x2d, 0);
        }
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b2c, (int)text_buffer, 0xff);
    _f.local_278 = (int)text_buffer;
    draw_text(_f.local_278, 0x1e, 0x4a, 4);
    text_colour = 0xdc;
    for (_f.local_f4 = 0; _f.local_f4 < 6; _f.local_f4++) {
        LoadStringA(app_instance, 0x3ab6, (int)text_buffer, 0xff);
        _f.local_27c = (int)text_buffer;
        strcpy((int)&_f.local_cc, _f.local_27c);
        switch (_f.local_f4) {
        case 0:
            _f.local_fc = 0;
            _f.local_e8 = FUN_004e2bd0();
            if (FUN_00469520(page_choice_1, page_choice_2) != 0) {
                if (*(short *)(_f.local_100 + 0x16) < _f.local_e8) {
                    LoadStringA(app_instance, 0x2427, (int)text_buffer, 0xff);
                    _f.local_280 = (int)text_buffer;
                    strcpy((int)&_f.local_cc, _f.local_280);
                    _f.local_fc = 1;
                }
                else {
                    if (*(short *)(_f.local_100 + 0x16) > _f.local_e8) {
                        LoadStringA(app_instance, 0x23ba, (int)text_buffer, 0xff);
                        _f.local_284 = (int)text_buffer;
                        strcpy((int)&_f.local_cc, _f.local_284);
                        _f.local_fc = 1;
                    }
                }
            }
            else {
                if (*(short *)(_f.local_100 + 0x16) == _f.local_e8) {
                }
                else {
                    if (*(short *)(_f.local_100 + 0x16) >= _f.local_e8 - 5 && *(short *)(_f.local_100 + 0x16) <= _f.local_e8 + 5) {
                        LoadStringA(app_instance, 0x3b94, (int)text_buffer, 0xff);
                        _f.local_288 = (int)text_buffer;
                        strcpy((int)&_f.local_cc, _f.local_288);
                        _f.local_fc = 2;
                    }
                    else {
                        if (*(short *)(_f.local_100 + 0x16) < _f.local_e8 - 5) {
                            LoadStringA(app_instance, 0x2427, (int)text_buffer, 0xff);
                            _f.local_28c = (int)text_buffer;
                            strcpy((int)&_f.local_cc, _f.local_28c);
                            _f.local_fc = 1;
                        }
                        else {
                            if (*(short *)(_f.local_100 + 0x16) > _f.local_e8 + 5) {
                                LoadStringA(app_instance, 0x23ba, (int)text_buffer, 0xff);
                                _f.local_290 = (int)text_buffer;
                                strcpy((int)&_f.local_cc, _f.local_290);
                                _f.local_fc = 1;
                            }
                        }
                    }
                }
            }
            _f.local_e8 = FUN_004e2c10();
            if (FUN_00469520(page_choice_1, page_choice_2) != 0) {
                if (*(short *)(_f.local_100 + 0x18) < _f.local_e8) {
                    LoadStringA(app_instance, 0x2426, (int)text_buffer, 0xff);
                    _f.local_294 = (int)text_buffer;
                    strcpy((int)&_f.local_cc, _f.local_294);
                    _f.local_fc = 1;
                }
                else {
                    if (*(short *)(_f.local_100 + 0x18) > _f.local_e8) {
                        LoadStringA(app_instance, 0x23bb, (int)text_buffer, 0xff);
                        _f.local_298 = (int)text_buffer;
                        strcpy((int)&_f.local_cc, _f.local_298);
                        _f.local_fc = 1;
                    }
                }
            }
            else {
                if (*(short *)(_f.local_100 + 0x18) == _f.local_e8) {
                }
                else {
                    if (*(short *)(_f.local_100 + 0x18) >= _f.local_e8 - 5 && *(short *)(_f.local_100 + 0x18) <= _f.local_e8 + 5 && _f.local_fc != 1) {
                        LoadStringA(app_instance, 0x3b94, (int)text_buffer, 0xff);
                        _f.local_29c = (int)text_buffer;
                        strcpy((int)&_f.local_cc, _f.local_29c);
                        _f.local_fc = 2;
                    }
                    else {
                        if (*(short *)(_f.local_100 + 0x18) < _f.local_e8 - 5) {
                            LoadStringA(app_instance, 0x2426, (int)text_buffer, 0xff);
                            _f.local_2a0 = (int)text_buffer;
                            strcpy((int)&_f.local_cc, _f.local_2a0);
                            _f.local_fc = 1;
                        }
                        else {
                            if (*(short *)(_f.local_100 + 0x18) > _f.local_e8 + 5) {
                                LoadStringA(app_instance, 0x23bb, (int)text_buffer, 0xff);
                                _f.local_2a4 = (int)text_buffer;
                                strcpy((int)&_f.local_cc, _f.local_2a4);
                                _f.local_fc = 1;
                            }
                        }
                    }
                }
            }
            if (_f.local_fc != 0 && weather_now >= 2) {
                LoadStringA(app_instance, 0x3b69, (int)text_buffer, 0xff);
                _f.local_2a8 = (int)text_buffer;
                strcat((int)&_f.local_cc, _f.local_2a8);
            }
            break;
        case 1:
            if (FUN_004e2760(page_choice_1, page_choice_2) > 0) {
                if (FUN_00469520(page_choice_1, page_choice_2) != 0) {
                    switch (FUN_004e2960(page_choice_1, page_choice_2)) {
                    case 1:
                        LoadStringA(app_instance, 0x3b5a, (int)text_buffer, 0xff);
                        _f.local_2ac = (int)text_buffer;
                        strcpy((int)&_f.local_cc, _f.local_2ac);
                        break;
                    case 2:
                        LoadStringA(app_instance, 0x3b59, (int)text_buffer, 0xff);
                        _f.local_2b0 = (int)text_buffer;
                        strcpy((int)&_f.local_cc, _f.local_2b0);
                        break;
                    case 3:
                        LoadStringA(app_instance, 0x3b5b, (int)text_buffer, 0xff);
                        _f.local_2b4 = (int)text_buffer;
                        strcpy((int)&_f.local_cc, _f.local_2b4);
                        break;
                    default:
                        LoadStringA(app_instance, 0x242e, (int)text_buffer, 0xff);
                        _f.local_2b8 = (int)text_buffer;
                        strcpy((int)&_f.local_cc, _f.local_2b8);
                        break;
                    }
                }
                else {
                    LoadStringA(app_instance, 0x242e, (int)text_buffer, 0xff);
                    _f.local_2bc = (int)text_buffer;
                    strcpy((int)&_f.local_cc, _f.local_2bc);
                }
            }
            break;
        case 2:
            if (FUN_004e2710(page_choice_1, page_choice_2) == 1) {
                LoadStringA(app_instance, 0x23b5, (int)text_buffer, 0xff);
                _f.local_2c0 = (int)text_buffer;
                strcpy((int)&_f.local_cc, _f.local_2c0);
            }
            else {
                switch (FUN_004e2b20(page_choice_1, page_choice_2)) {
                case 1:
                    if (FUN_00469520(page_choice_1, page_choice_2) != 0) {
                        LoadStringA(app_instance, 0x23b8, (int)text_buffer, 0xff);
                        _f.local_2c4 = (int)text_buffer;
                        strcpy((int)&_f.local_cc, _f.local_2c4);
                    }
                    else {
                        LoadStringA(app_instance, 0x3b8b, (int)text_buffer, 0xff);
                        _f.local_2c8 = (int)text_buffer;
                        strcpy((int)&_f.local_cc, _f.local_2c8);
                    }
                    break;
                case 2:
                    if (FUN_00469520(page_choice_1, page_choice_2) != 0) {
                        LoadStringA(app_instance, 0x23b9, (int)text_buffer, 0xff);
                        _f.local_2cc = (int)text_buffer;
                        strcpy((int)&_f.local_cc, _f.local_2cc);
                    }
                    else {
                        LoadStringA(app_instance, 0x3b8b, (int)text_buffer, 0xff);
                        _f.local_2d0 = (int)text_buffer;
                        strcpy((int)&_f.local_cc, _f.local_2d0);
                    }
                    break;
                }
            }
            break;
        case 3:
            switch (FUN_004e2630(page_choice_1, page_choice_2)) {
            case 1:
                if (FUN_00469520(page_choice_1, page_choice_2) != 0) {
                    LoadStringA(app_instance, 0x23b6, (int)text_buffer, 0xff);
                    _f.local_2d4 = (int)text_buffer;
                    strcpy((int)&_f.local_cc, _f.local_2d4);
                }
                else {
                    LoadStringA(app_instance, 0x3b8c, (int)text_buffer, 0xff);
                    _f.local_2d8 = (int)text_buffer;
                    strcpy((int)&_f.local_cc, _f.local_2d8);
                }
                break;
            case 2:
                if (FUN_00469520(page_choice_1, page_choice_2) != 0) {
                    LoadStringA(app_instance, 0x23b7, (int)text_buffer, 0xff);
                    _f.local_2dc = (int)text_buffer;
                    strcpy((int)&_f.local_cc, _f.local_2dc);
                }
                else {
                    LoadStringA(app_instance, 0x3b8c, (int)text_buffer, 0xff);
                    _f.local_2e0 = (int)text_buffer;
                    strcpy((int)&_f.local_cc, _f.local_2e0);
                }
                break;
            }
            break;
        case 4:
            _f.local_e4 = FUN_004e2aa0(page_choice_1, page_choice_2);
            switch (_f.local_e4) {
            case 1:
                if (FUN_00469520(page_choice_1, page_choice_2) != 0) {
                    LoadStringA(app_instance, 0x2435, (int)text_buffer, 0xff);
                    _f.local_2e4 = (int)text_buffer;
                    strcpy((int)&_f.local_cc, _f.local_2e4);
                }
                else {
                    LoadStringA(app_instance, 0x3b8d, (int)text_buffer, 0xff);
                    _f.local_2e8 = (int)text_buffer;
                    strcpy((int)&_f.local_cc, _f.local_2e8);
                }
                break;
            case 2:
                if (FUN_00469520(page_choice_1, page_choice_2) != 0) {
                    LoadStringA(app_instance, 0x2434, (int)text_buffer, 0xff);
                    _f.local_2ec = (int)text_buffer;
                    strcpy((int)&_f.local_cc, _f.local_2ec);
                }
                else {
                    LoadStringA(app_instance, 0x3b8d, (int)text_buffer, 0xff);
                    _f.local_2f0 = (int)text_buffer;
                    strcpy((int)&_f.local_cc, _f.local_2f0);
                }
                break;
            }
            if ((_f.local_e4 == 1 || _f.local_e4 == 2) && weather_now >= 2) {
                LoadStringA(app_instance, 0x3b69, (int)text_buffer, 0xff);
                _f.local_2f4 = (int)text_buffer;
                strcat((int)&_f.local_cc, _f.local_2f4);
            }
            break;
        case 5:
            _f.local_e4 = 0;
            _f.local_4 = find_driver(page_choice_1, page_choice_2) - 1;
            if (_f.local_4 != -1) {
                _f.local_f8 = (char)drivers[_f.local_4].quickness;
                for (_f.local_104 = 0; _f.local_104 < 4; _f.local_104++) {
                    if (*(unsigned char *)(_f.local_104 * 1 + _f.local_100 + 0x89) != FUN_004d1cb0(current_track.suspension, _f.local_f8, _f.local_104)) {
                        _f.local_e4++;
                    }
                }
            }
            if (_f.local_4 == -1) {
                LoadStringA(app_instance, 0x3acd, (int)text_buffer, 0xff);
                _f.local_2f8 = (int)text_buffer;
                strcpy((int)&_f.local_cc, _f.local_2f8);
            }
            else {
                if (_f.local_e4 != 0) {
                    _f.local_1b8 = 0;
                    _f.local_1bc = 0;
                    LoadStringA(app_instance, 0x3ac1, (int)text_buffer, 0xff);
                    _f.local_2fc = (int)text_buffer;
                    sprintf((int)&_f.local_cc, _f.local_2fc);
                    _f.local_e8 = 0;
                    for (_f.local_104 = 0; _f.local_104 < 4; _f.local_104++) {
                        _f.local_d4 = FUN_004d1cb0(current_track.suspension, _f.local_f8, _f.local_104);
                        if (*(unsigned char *)(_f.local_104 * 1 + _f.local_100 + 0x89) > _f.local_d4) {
                            LoadStringA(app_instance, _f.local_104 + 0x3ac4, (int)text_buffer, 0xff);
                            _f.local_300 = (int)text_buffer;
                            strcpy((int)(&((char *)&_f)[_f.local_1bc * 0x28 + 0xac]), _f.local_300);
                            *(int *)(_f.local_1b4 + _f.local_1bc * 4) = _f.local_104;
                            _f.local_1bc++;
                        }
                        else {
                            if (*(unsigned char *)(_f.local_104 * 1 + _f.local_100 + 0x89) < _f.local_d4) {
                                LoadStringA(app_instance, _f.local_104 + 0x3ac4, (int)text_buffer, 0xff);
                                _f.local_304 = (int)text_buffer;
                                strcpy((int)(&((char *)&_f)[_f.local_1b8 * 0x28 + 0x174]), _f.local_304);
                                *(int *)(_f.local_1cc + _f.local_1b8 * 4) = _f.local_104;
                                _f.local_1b8++;
                            }
                        }
                    }
                    if (_f.local_1bc != 0) {
                        LoadStringA(app_instance, _f.local_1bc + 0x3ba0, (int)text_buffer, 0xff);
                        _f.local_308 = (int)text_buffer;
                        sprintf((int)&_f.local_cc, _f.local_308, (int)_f.local_26c, (int)_f.local_244, (int)_f.local_21c, (int)_f.local_1f4);
                        strcat((int)&_f.local_cc, (int)DAT_00717b40);
                    }
                    else {
                        _f.local_cc = 0;
                    }
                    if (_f.local_1b8 != 0) {
                        LoadStringA(app_instance, _f.local_1b8 + 0x3b9c, (int)text_buffer, 0xff);
                        _f.local_30c = (int)text_buffer;
                        sprintf(strchr((int)&_f.local_cc, 0), _f.local_30c, (int)_f.local_1a4, (int)_f.local_17c, (int)_f.local_154, (int)_f.local_12c);
                        if (_f.local_1bc == 0) {
                            strcat((int)&_f.local_cc, (int)DAT_00717b44);
                        }
                    }
                    if (weather_now >= 2) {
                        LoadStringA(app_instance, 0x3b69, (int)text_buffer, 0xff);
                        _f.local_310 = (int)text_buffer;
                        strcat((int)&_f.local_cc, _f.local_310);
                    }
                }
            }
            break;
        }
        if (DAT_006ba644 == 0 && FUN_0046ee70(page_choice_1, page_choice_2, _f.local_f4) == 0) {
            LoadStringA(app_instance, 0x3b92, (int)text_buffer, 0xff);
            _f.local_314 = (int)text_buffer;
            strcpy((int)&_f.local_cc, _f.local_314);
        }
        _f.local_d8 = _f.local_ec;
        text_colour = 0xdc;
        LoadStringA(app_instance, _f.local_f4 + 0x3aad, (int)text_buffer, 0xff);
        _f.local_318 = (int)text_buffer;
        draw_text(_f.local_318, 0x23, _f.local_d8, 0);
        text_colour = 0xb;
        draw_text((int)&_f.local_cc, _f.local_e0, _f.local_d8, 0);
        _f.local_f0 = (int)&_f.local_cc;
        while ((_f.local_f0 = strchr(_f.local_f0, 0x7e)) != 0) {
            _f.local_ec += 0x10;
            _f.local_f0++;
        }
        _f.local_ec += 0x14;
        draw_bevel(0x19, _f.local_d8 - 5, 0x262, _f.local_ec - 5, 0xa, 0xa, 0);
        draw_line(_f.local_e0 - 5, _f.local_d8 - 5, _f.local_e0 - 5, _f.local_ec - 5, 0xa);
    }
}
