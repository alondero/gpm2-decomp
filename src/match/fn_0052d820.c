// MATCH: exact
// Oracle function at virtual address 0x0052d820.

#include "car.h"

extern int DAT_0054df34;
extern int network_player;
extern int network_mode;
extern int DAT_00638ba8;
extern short race_team;
extern short focus_car;
extern short page_context;
extern short DAT_00645fc6;
extern char DAT_0067d9d0[];
extern short two_cars_view_on;
extern char session_started;
extern char page_text[];
extern char DAT_00692f74[];
extern char DAT_00692f78[];
extern char DAT_00692f9c[];
extern int page_choice_1;
extern int mouse_x;
extern char text_buffer[];
extern char DAT_006e574c[];
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern char DAT_0071c658[];
extern int show_area();
extern int show_message();
extern int find_control();
extern int disable_control();
extern int enable_control();
extern int FUN_00451620();
extern int open_race_page();
extern int resume_race_clock();
extern int stop_race_clock();
extern int FUN_004a1eb0();
extern int store_window();
extern int FUN_0050bf00();
extern int FUN_00511840();
extern int FUN_00516750();
extern int show_driver_orders_panel();
extern int FUN_00523150();
extern int FUN_00525ac0();
extern int open_two_cars_page();
extern int draw_two_cars_panel();
extern int FUN_0052e550();
extern int FUN_0052e910();
extern int FUN_00532820();
extern int send_race_action();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int sprintf();

void two_cars_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if (active_control >= 0) {
        if (ui_mode == 0xa) {
            _f.local_4 = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_4 = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        _f.local_c = _f.local_4 & 1;
        if (_f.local_4 >= 0x28 && _f.local_4 <= 0x3c) {
            if (_f.local_4 % 0xa < 5) {
                _f.local_c = 0;
            }
            else {
                _f.local_c = 1;
            }
        }
        _f.local_1c = *(short *)(DAT_0067d9d0 + _f.local_c * 2);
        focus_car = _f.local_1c;
    }
    else {
        _f.local_4 = 0;
    }
    if (_f.local_1c != -1) {
        switch (_f.local_4) {
        case 0xa:
        case 0xb:
            if (cars[focus_car].state == 0x82 || cars[focus_car].status >= 8) {
                return;
            }
            if (cars[focus_car].pit_request == 0) {
                cars[focus_car].pit_request = 1;
                FUN_0052e550(0xf, _f.local_1c, cars[_f.local_1c].pit_request);
            }
            else {
                if (cars[focus_car].pit_request == 1) {
                    cars[focus_car].pit_request = 0;
                    FUN_0052e550(0xf, _f.local_1c, cars[_f.local_1c].pit_request);
                }
            }
            if (network_mode != 0 && network_player != 0) {
                send_race_action(0, focus_car, 5, cars[focus_car].pit_request, 0);
            }
            break;
        case 0xc:
        case 0xd:
            page_context = 1;
            show_driver_orders_panel();
            break;
        case 0xe:
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            page_choice_1 = (_f.local_4 - 0xe) / 2 + 4;
            FUN_00532820();
            break;
        case 0x1e:
            if (network_mode != 0) {
                break;
            }
            _f.local_10 = race_team;
            FUN_004a1eb0();
            if ((race_team + 0) != _f.local_10) {
                open_two_cars_page();
            }
            break;
        case 0x28:
        case 0x29:
        case 0x2a:
        case 0x2b:
        case 0x2d:
        case 0x2e:
        case 0x2f:
        case 0x30:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x35:
        case 0x37:
        case 0x38:
        case 0x39:
        case 0x3a:
            _f.local_14 = find_control(_f.local_c * 5 + 0x28);
            if (_f.local_4 < 0x32) {
                *(char *)((int)((unsigned int)((_f.local_4 + 0)) - 0x28) + _f.local_c * 5 + focus_car * 0x606 + DAT_00638ba8 + 0x5e) = atoi((int)(page_text + active_control * 0x32));
            }
            else {
                if (cars[focus_car].state == 0x82 || cars[focus_car].status >= 8) {
                    return;
                }
                _f.local_8 = 0;
                for (_f.local_18 = 0; _f.local_18 < 4; _f.local_18++) {
                    if (*(unsigned char *)(focus_car * 0x606 + _f.local_18 + DAT_00638ba8 + 0x5e) == 0xff) {
                        if (cars[focus_car].lap_target < _f.local_8 + 0xa) {
                            *(char *)(focus_car * 0x606 + _f.local_18 + DAT_00638ba8 + 0x5e) = *(char *)(focus_car * 0x606 + DAT_00638ba8 + 0x1e);
                        }
                        else {
                            *(char *)(focus_car * 0x606 + _f.local_18 + DAT_00638ba8 + 0x5e) = _f.local_8 + 0xa;
                        }
                        break;
                    }
                    else {
                        _f.local_8 = *(unsigned char *)(focus_car * 0x606 + _f.local_18 + DAT_00638ba8 + 0x5e);
                    }
                }
            }
            _f.local_8 = find_control(_f.local_c * 5 + 0x32);
            FUN_00516750(cars[focus_car].team);
            _f.local_18 = 0;
            _f.local_10 = _f.local_14;
            for (; _f.local_18 < 4; _f.local_10++, _f.local_18++, _f.local_8++) {
                sprintf((int)(page_text + _f.local_10 * 0x32), (int)DAT_0071c658, *(unsigned char *)(focus_car * 0x606 + _f.local_18 + DAT_00638ba8 + 0x5e));
                if (*(unsigned char *)(focus_car * 0x606 + _f.local_18 + DAT_00638ba8 + 0x5e) == 0xff) {
                    disable_control(_f.local_10);
                    enable_control(_f.local_8, 0);
                    FUN_00451620(_f.local_8, 0);
                }
                else {
                    disable_control(_f.local_8);
                    enable_control(_f.local_10, 0);
                }
            }
            show_area(*(int *)(DAT_00692f74 + (_f.local_14 << 6)), *(int *)(DAT_00692f78 + (_f.local_14 << 6)), 0x87, 0x14);
            store_window(0, main_window);
            if (network_mode != 0 && network_player != 0) {
                send_race_action(0, focus_car, 0xb, focus_car, 0);
            }
            if (session_started != 0) {
                resume_race_clock();
            }
            break;
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x41:
        case 0x50:
            _f.local_20 = 0;
            _f.local_10 = (_f.local_4 - 0x3c) / 2;
            _f.local_28 = ((short (*)[771])((int)&cars[0].field_06e))[((&focus_car)[0] + 0)][_f.local_10];
            _f.local_24 = (mouse_x - *(int *)(DAT_00692f74 + (active_control << 6))) - 2;
            if (network_mode != 0 && network_player != 0) {
                send_race_action(0, focus_car, _f.local_10 + 1, _f.local_24, 0);
            }
            FUN_00511840(_f.local_10, _f.local_24);
            if (_f.local_28 != _f.local_24) {
                draw_two_cars_panel(1, 1);
            }
            break;
        }
    }
    switch (_f.local_4) {
    case 2:
        stop_race_clock();
        LoadStringA(app_instance, 0x1bf0, (int)title_buffer, 0xff);
        _f.local_2c = (int)title_buffer;
        LoadStringA(app_instance, 0x1bef, (int)text_buffer, 0xff);
        _f.local_30 = (int)text_buffer;
        if (show_message(main_window, _f.local_30, _f.local_2c, 1) == 1) {
            FUN_0050bf00();
        }
        else {
            resume_race_clock();
        }
        break;
    case 1:
        send_race_action(0, 0, 0xe, 0, 0);
        two_cars_view_on = 0;
        DAT_0054df34 = 0;
        two_cars_view_on = 0;
        open_race_page();
        resume_race_clock();
        if (network_mode != 0) {
            FUN_00523150();
        }
        break;
    case 3:
        FUN_0052e550(0xe, 0xa, 1);
        break;
    case 5:
        FUN_0052e910();
        break;
    case 0x21:
        page_choice_1 = 9;
        FUN_00532820();
        break;
    case 0x1f:
        if (DAT_00645fc6 < 2) {
            LoadStringA(app_instance, 0x2303, (int)title_buffer, 0xff);
            _f.local_34 = (int)title_buffer;
            LoadStringA(app_instance, 0x2302, (int)text_buffer, 0xff);
            _f.local_38 = (int)text_buffer;
            show_message(main_window, _f.local_38, _f.local_34, 0);
        }
        else {
            page_choice_1 = 1;
            FUN_00532820();
        }
        break;
    case 0x20:
        if (DAT_00645fc6 < 2) {
            LoadStringA(app_instance, 0x2303, (int)title_buffer, 0xff);
            _f.local_3c = (int)title_buffer;
            LoadStringA(app_instance, 0x2302, (int)text_buffer, 0xff);
            _f.local_40 = (int)text_buffer;
            show_message(main_window, _f.local_40, _f.local_3c, 0);
        }
        else {
            page_choice_1 = 0;
            FUN_00532820();
        }
        break;
    case 0x22:
        page_context = 1;
        page_choice_1 = 2;
        FUN_00532820();
        break;
    case 0x23:
        page_choice_1 = 3;
        FUN_00532820();
        break;
    case 0x24:
        FUN_00525ac0();
        break;
    case 0x25:
        FUN_0052e550(0xb, -1, -1);
        break;
    }
    if (active_control == -2) {
        stop_race_clock();
    }
}
