// MATCH: exact
// Oracle function at virtual address 0x004680a0.

#include "track.h"
#include "chassis.h"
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
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern short page_context;
extern char weather_now;
extern int page_choice_1;
extern int page_choice_2;
extern unsigned char cheats_on;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
extern int draw_text();
extern int draw_line();
extern int text_width();
extern int draw_bevel();
extern int driver_name();
extern int draw_picture();
extern int draw_page_background();
extern int load_helmet();
extern int find_driver();
extern int draw_page_title();
extern int driver_can_report();
extern int is_setup_known();
extern int ideal_suspension();
extern int brake_balance_error();
extern int chassis_is_too_heavy();
extern int top_gear_is_wrong();
extern int gear_ratio_error();
extern int tyre_pressure_error();
extern int centre_of_gravity_error();
extern int wing_angle_for_weather();
extern int wing_reference_angle();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcat();
extern int strchr();
extern int strcpy();

void draw_drivers_report_page(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int text_3;
        int format;
        int format_2;
        int text_4;
        int text_5;
        int format_3;
        int text_6;
        int text_7;
        int text_8;
        int text_9;
        int text_10;
        int text_11;
        int text_12;
        int text_13;
        int text_14;
        int text_15;
        int text_16;
        int text_17;
        int text_18;
        int text_19;
        int text_20;
        int text_21;
        int text_22;
        int text_23;
        int text_24;
        int text_25;
        int text_26;
        int text_27;
        int text_28;
        int text_29;
        int text_30;
        int text_31;
        int text_32;
        int text_33;
        int text_34;
        int text_35;
        int text_36;
        int text_37;
        int text_38;
        int text_39;
        int text_40;
        char local_26c[40];
        char local_244[40];
        char local_21c[40];
        char local_1f4[40];
        int local_1cc[4];
        int count;
        int count_2;
        int local_1b4[4];
        char local_1a4[40];
        char local_17c[40];
        char local_154[40];
        char local_12c[40];
        int driver;
        int part;
        int local_fc;
        int quickness;
        int i;
        int text_41;
        int local_ec;
        int wing_angle;
        int count_3;
        int x;
        int local_dc;
        int y;
        int suspension;
        int local_d0;
        char text_42;
        char pad_1[199];
        int other_driver;
    } _f;
#pragma pack(pop)

    _f.x = 0xaa;
    _f.local_d0 = 0x190;
    _f.local_ec = 0x84;
    _f.local_dc = 0x10;
    _f.y = _f.local_ec;
    _f.part = (int)(chassis[page_choice_1][page_choice_2].part);
    draw_page_background(0x5b);
    draw_page_title();
    if (page_context == 7) {
        _f.driver = find_driver(page_choice_1, page_choice_2) - 1;
        if (_f.driver != -1) {
            load_helmet(_f.driver);
            draw_picture(0, 0x21f, 0x20, 0x40, 0x40, scratch_buffer);
            text_colour = 0xb;
            draw_text(driver_name(_f.driver), 0x212 - text_width(driver_name(_f.driver), 0), 0x2d, 0);
        }
        else {
            LoadStringA(app_instance, 0x19e8, (int)text_buffer, 0xff);
            _f.text_40 = (int)text_buffer;
            LoadStringA(app_instance, 0x19e8, (int)text_buffer, 0xff);
            _f.text_39 = (int)text_buffer;
            draw_text(_f.text_39, 0x212 - text_width(_f.text_40, 0), 0x2d, 0);
        }
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b2c, (int)text_buffer, 0xff);
    _f.text_38 = (int)text_buffer;
    draw_text(_f.text_38, 0x1e, 0x4a, 4);
    text_colour = 0xdc;
    for (_f.i = 0; _f.i < 6; _f.i++) {
        LoadStringA(app_instance, 0x3ab6, (int)text_buffer, 0xff);
        _f.text_37 = (int)text_buffer;
        strcpy((int)&_f.text_42, _f.text_37);
        switch (_f.i) {
        case 0:
            _f.local_fc = 0;
            _f.wing_angle = wing_angle_for_weather();
            if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                if (*(short *)(_f.part + 0x16) < _f.wing_angle) {
                    LoadStringA(app_instance, 0x2427, (int)text_buffer, 0xff);
                    _f.text_36 = (int)text_buffer;
                    strcpy((int)&_f.text_42, _f.text_36);
                    _f.local_fc = 1;
                }
                else {
                    if (*(short *)(_f.part + 0x16) > _f.wing_angle) {
                        LoadStringA(app_instance, 0x23ba, (int)text_buffer, 0xff);
                        _f.text_35 = (int)text_buffer;
                        strcpy((int)&_f.text_42, _f.text_35);
                        _f.local_fc = 1;
                    }
                }
            }
            else {
                if (*(short *)(_f.part + 0x16) == _f.wing_angle) {
                }
                else {
                    if (*(short *)(_f.part + 0x16) >= _f.wing_angle - 5 && *(short *)(_f.part + 0x16) <= _f.wing_angle + 5) {
                        LoadStringA(app_instance, 0x3b94, (int)text_buffer, 0xff);
                        _f.text_34 = (int)text_buffer;
                        strcpy((int)&_f.text_42, _f.text_34);
                        _f.local_fc = 2;
                    }
                    else {
                        if (*(short *)(_f.part + 0x16) < _f.wing_angle - 5) {
                            LoadStringA(app_instance, 0x2427, (int)text_buffer, 0xff);
                            _f.text_33 = (int)text_buffer;
                            strcpy((int)&_f.text_42, _f.text_33);
                            _f.local_fc = 1;
                        }
                        else {
                            if (*(short *)(_f.part + 0x16) > _f.wing_angle + 5) {
                                LoadStringA(app_instance, 0x23ba, (int)text_buffer, 0xff);
                                _f.text_32 = (int)text_buffer;
                                strcpy((int)&_f.text_42, _f.text_32);
                                _f.local_fc = 1;
                            }
                        }
                    }
                }
            }
            _f.wing_angle = wing_reference_angle();
            if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                if (*(short *)(_f.part + 0x18) < _f.wing_angle) {
                    LoadStringA(app_instance, 0x2426, (int)text_buffer, 0xff);
                    _f.text_31 = (int)text_buffer;
                    strcpy((int)&_f.text_42, _f.text_31);
                    _f.local_fc = 1;
                }
                else {
                    if (*(short *)(_f.part + 0x18) > _f.wing_angle) {
                        LoadStringA(app_instance, 0x23bb, (int)text_buffer, 0xff);
                        _f.text_30 = (int)text_buffer;
                        strcpy((int)&_f.text_42, _f.text_30);
                        _f.local_fc = 1;
                    }
                }
            }
            else {
                if (*(short *)(_f.part + 0x18) == _f.wing_angle) {
                }
                else {
                    if (*(short *)(_f.part + 0x18) >= _f.wing_angle - 5 && *(short *)(_f.part + 0x18) <= _f.wing_angle + 5 && _f.local_fc != 1) {
                        LoadStringA(app_instance, 0x3b94, (int)text_buffer, 0xff);
                        _f.text_29 = (int)text_buffer;
                        strcpy((int)&_f.text_42, _f.text_29);
                        _f.local_fc = 2;
                    }
                    else {
                        if (*(short *)(_f.part + 0x18) < _f.wing_angle - 5) {
                            LoadStringA(app_instance, 0x2426, (int)text_buffer, 0xff);
                            _f.text_28 = (int)text_buffer;
                            strcpy((int)&_f.text_42, _f.text_28);
                            _f.local_fc = 1;
                        }
                        else {
                            if (*(short *)(_f.part + 0x18) > _f.wing_angle + 5) {
                                LoadStringA(app_instance, 0x23bb, (int)text_buffer, 0xff);
                                _f.text_27 = (int)text_buffer;
                                strcpy((int)&_f.text_42, _f.text_27);
                                _f.local_fc = 1;
                            }
                        }
                    }
                }
            }
            if (_f.local_fc != 0 && weather_now >= 2) {
                LoadStringA(app_instance, 0x3b69, (int)text_buffer, 0xff);
                _f.text_26 = (int)text_buffer;
                strcat((int)&_f.text_42, _f.text_26);
            }
            break;
        case 1:
            if (top_gear_is_wrong(page_choice_1, page_choice_2) > 0) {
                if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                    switch (gear_ratio_error(page_choice_1, page_choice_2)) {
                    case 1:
                        LoadStringA(app_instance, 0x3b5a, (int)text_buffer, 0xff);
                        _f.text_25 = (int)text_buffer;
                        strcpy((int)&_f.text_42, _f.text_25);
                        break;
                    case 2:
                        LoadStringA(app_instance, 0x3b59, (int)text_buffer, 0xff);
                        _f.text_24 = (int)text_buffer;
                        strcpy((int)&_f.text_42, _f.text_24);
                        break;
                    case 3:
                        LoadStringA(app_instance, 0x3b5b, (int)text_buffer, 0xff);
                        _f.text_23 = (int)text_buffer;
                        strcpy((int)&_f.text_42, _f.text_23);
                        break;
                    default:
                        LoadStringA(app_instance, 0x242e, (int)text_buffer, 0xff);
                        _f.text_22 = (int)text_buffer;
                        strcpy((int)&_f.text_42, _f.text_22);
                        break;
                    }
                }
                else {
                    LoadStringA(app_instance, 0x242e, (int)text_buffer, 0xff);
                    _f.text_21 = (int)text_buffer;
                    strcpy((int)&_f.text_42, _f.text_21);
                }
            }
            break;
        case 2:
            if (chassis_is_too_heavy(page_choice_1, page_choice_2) == 1) {
                LoadStringA(app_instance, 0x23b5, (int)text_buffer, 0xff);
                _f.text_20 = (int)text_buffer;
                strcpy((int)&_f.text_42, _f.text_20);
            }
            else {
                switch (centre_of_gravity_error(page_choice_1, page_choice_2)) {
                case 1:
                    if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                        LoadStringA(app_instance, 0x23b8, (int)text_buffer, 0xff);
                        _f.text_19 = (int)text_buffer;
                        strcpy((int)&_f.text_42, _f.text_19);
                    }
                    else {
                        LoadStringA(app_instance, 0x3b8b, (int)text_buffer, 0xff);
                        _f.text_18 = (int)text_buffer;
                        strcpy((int)&_f.text_42, _f.text_18);
                    }
                    break;
                case 2:
                    if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                        LoadStringA(app_instance, 0x23b9, (int)text_buffer, 0xff);
                        _f.text_17 = (int)text_buffer;
                        strcpy((int)&_f.text_42, _f.text_17);
                    }
                    else {
                        LoadStringA(app_instance, 0x3b8b, (int)text_buffer, 0xff);
                        _f.text_16 = (int)text_buffer;
                        strcpy((int)&_f.text_42, _f.text_16);
                    }
                    break;
                }
            }
            break;
        case 3:
            switch (brake_balance_error(page_choice_1, page_choice_2)) {
            case 1:
                if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                    LoadStringA(app_instance, 0x23b6, (int)text_buffer, 0xff);
                    _f.text_15 = (int)text_buffer;
                    strcpy((int)&_f.text_42, _f.text_15);
                }
                else {
                    LoadStringA(app_instance, 0x3b8c, (int)text_buffer, 0xff);
                    _f.text_14 = (int)text_buffer;
                    strcpy((int)&_f.text_42, _f.text_14);
                }
                break;
            case 2:
                if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                    LoadStringA(app_instance, 0x23b7, (int)text_buffer, 0xff);
                    _f.text_13 = (int)text_buffer;
                    strcpy((int)&_f.text_42, _f.text_13);
                }
                else {
                    LoadStringA(app_instance, 0x3b8c, (int)text_buffer, 0xff);
                    _f.text_12 = (int)text_buffer;
                    strcpy((int)&_f.text_42, _f.text_12);
                }
                break;
            }
            break;
        case 4:
            _f.count_3 = tyre_pressure_error(page_choice_1, page_choice_2);
            switch (_f.count_3) {
            case 1:
                if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                    LoadStringA(app_instance, 0x2435, (int)text_buffer, 0xff);
                    _f.text_11 = (int)text_buffer;
                    strcpy((int)&_f.text_42, _f.text_11);
                }
                else {
                    LoadStringA(app_instance, 0x3b8d, (int)text_buffer, 0xff);
                    _f.text_10 = (int)text_buffer;
                    strcpy((int)&_f.text_42, _f.text_10);
                }
                break;
            case 2:
                if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                    LoadStringA(app_instance, 0x2434, (int)text_buffer, 0xff);
                    _f.text_9 = (int)text_buffer;
                    strcpy((int)&_f.text_42, _f.text_9);
                }
                else {
                    LoadStringA(app_instance, 0x3b8d, (int)text_buffer, 0xff);
                    _f.text_8 = (int)text_buffer;
                    strcpy((int)&_f.text_42, _f.text_8);
                }
                break;
            }
            if ((_f.count_3 == 1 || _f.count_3 == 2) && weather_now >= 2) {
                LoadStringA(app_instance, 0x3b69, (int)text_buffer, 0xff);
                _f.text_7 = (int)text_buffer;
                strcat((int)&_f.text_42, _f.text_7);
            }
            break;
        case 5:
            _f.count_3 = 0;
            _f.other_driver = find_driver(page_choice_1, page_choice_2) - 1;
            if (_f.other_driver != -1) {
                _f.quickness = drivers[_f.other_driver].quickness;
                for (_f.driver = 0; _f.driver < 4; _f.driver++) {
                    if (*(unsigned char *)(_f.driver + _f.part + 0x89) != ideal_suspension(current_track.suspension, _f.quickness, _f.driver)) {
                        _f.count_3++;
                    }
                }
            }
            if (_f.other_driver == -1) {
                LoadStringA(app_instance, 0x3acd, (int)text_buffer, 0xff);
                _f.text_6 = (int)text_buffer;
                strcpy((int)&_f.text_42, _f.text_6);
            }
            else {
                if (_f.count_3 != 0) {
                    _f.count_2 = 0;
                    _f.count = 0;
                    LoadStringA(app_instance, 0x3ac1, (int)text_buffer, 0xff);
                    _f.format_3 = (int)text_buffer;
                    sprintf((int)&_f.text_42, _f.format_3);
                    _f.wing_angle = 0;
                    for (_f.driver = 0; _f.driver < 4; _f.driver++) {
                        _f.suspension = ideal_suspension(current_track.suspension, _f.quickness, _f.driver);
                        if (*(unsigned char *)(_f.driver + _f.part + 0x89) > _f.suspension) {
                            LoadStringA(app_instance, _f.driver + 0x3ac4, (int)text_buffer, 0xff);
                            _f.text_5 = (int)text_buffer;
                            strcpy((int)(&((char *)&_f)[_f.count * 0x28 + 0xac]), _f.text_5);
                            _f.local_1b4[_f.count] = _f.driver;
                            _f.count++;
                        }
                        else {
                            if (*(unsigned char *)(_f.driver + _f.part + 0x89) < _f.suspension) {
                                LoadStringA(app_instance, _f.driver + 0x3ac4, (int)text_buffer, 0xff);
                                _f.text_4 = (int)text_buffer;
                                strcpy((int)(&((char *)&_f)[_f.count_2 * 0x28 + 0x174]), _f.text_4);
                                _f.local_1cc[_f.count_2] = _f.driver;
                                _f.count_2++;
                            }
                        }
                    }
                    if (_f.count != 0) {
                        LoadStringA(app_instance, _f.count + 0x3ba0, (int)text_buffer, 0xff);
                        _f.format_2 = (int)text_buffer;
                        sprintf((int)&_f.text_42, _f.format_2, (int)_f.local_26c, (int)_f.local_244, (int)_f.local_21c, (int)_f.local_1f4);
                        strcat((int)&_f.text_42, "~");
                    }
                    else {
                        _f.text_42 = 0;
                    }
                    if (_f.count_2 != 0) {
                        LoadStringA(app_instance, _f.count_2 + 0x3b9c, (int)text_buffer, 0xff);
                        _f.format = (int)text_buffer;
                        sprintf(strchr((int)&_f.text_42, 0), _f.format, (int)_f.local_1a4, (int)_f.local_17c, (int)_f.local_154, (int)_f.local_12c);
                        if (_f.count == 0) {
                            strcat((int)&_f.text_42, "~");
                        }
                    }
                    if (weather_now >= 2) {
                        LoadStringA(app_instance, 0x3b69, (int)text_buffer, 0xff);
                        _f.text_3 = (int)text_buffer;
                        strcat((int)&_f.text_42, _f.text_3);
                    }
                }
            }
            break;
        }
        if (cheats_on == 0 && is_setup_known(page_choice_1, page_choice_2, _f.i) == 0) {
            LoadStringA(app_instance, 0x3b92, (int)text_buffer, 0xff);
            _f.text_2 = (int)text_buffer;
            strcpy((int)&_f.text_42, _f.text_2);
        }
        _f.y = _f.local_ec;
        text_colour = 0xdc;
        LoadStringA(app_instance, _f.i + 0x3aad, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        draw_text(_f.text, 0x23, _f.y, 0);
        text_colour = 0xb;
        draw_text((int)&_f.text_42, _f.x, _f.y, 0);
        _f.text_41 = (int)&_f.text_42;
        while ((_f.text_41 = strchr(_f.text_41, 0x7e)) != 0) {
            _f.local_ec += 0x10;
            _f.text_41++;
        }
        _f.local_ec += 0x14;
        draw_bevel(0x19, _f.y - 5, 0x262, _f.local_ec - 5, 0xa, 0xa, 0);
        draw_line(_f.x - 5, _f.y - 5, _f.x - 5, _f.local_ec - 5, 0xa);
    }
}
