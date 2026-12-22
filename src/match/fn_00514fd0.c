// MATCH: exact
// Oracle function at virtual address 0x00514fd0.

#include "car.h"

extern char DAT_00516bb0[];
extern int DAT_0054dfa4;
extern int DAT_0054e12c;
extern int DAT_0054e138;
extern int network_player;
extern int network_mode;
extern int DAT_00589fdc;
extern char DAT_0058abc0[];
extern int DAT_00638ba8;
extern short focus_car;
extern short page_context;
extern unsigned char session_type;
extern int DAT_0067d828;
extern char session_started;
extern char page_text[];
extern char DAT_00692f7c[];
extern char DAT_00692f90[];
extern char DAT_00692f94[];
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int scratch_buffer;
extern int active_control;
extern char DAT_0071bfa8[];
extern char DAT_0071bfac[];
extern char DAT_0071bfb0[];
extern char DAT_0071bfb4[];
extern char DAT_0071bfb8[];
extern int show_drop_down_panel();
extern int show_message();
extern int FUN_0044d8a0();
extern int draw_control();
extern int shade_control();
extern int enable_control();
extern int FUN_00450620();
extern int load_internals_page();
extern int load_externals_page();
extern int load_driver_aids_page();
extern int load_car_setup_page();
extern int team_car();
extern int send_packet();
extern int FUN_0050bb50();
extern int FUN_005135d0();
extern int FUN_005144a0();
extern int FUN_005146b0();
extern int FUN_00514a50();
extern int FUN_00514b30();
extern int FUN_00516460();
extern int FUN_00516750();
extern int FUN_00516bb0();
extern int FUN_00516ca0();
extern int show_pit_repair_panel();
extern int show_driver_orders_panel();
extern int FUN_00523150();
extern int FUN_00528bb0();
extern int FUN_0052fd50();
extern int FUN_0052ffd0();
extern int FUN_00530560();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int memcpy();
extern int sprintf();
extern int strcat();
extern int strcpy();

void pit_stops_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_150;
        int local_14c;
        int local_148;
        int local_144;
        int local_140;
        int local_13c;
        int local_138;
        int local_134;
        int local_130;
        int local_12c;
        int local_128;
        int local_124;
        int local_120;
        int local_11c;
        int local_118;
        int local_114;
        int local_110;
        int local_10c;
        int local_108;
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
        char local_d4[200];
        int local_c;
        char local_8[2];
        short local_6;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0;
    switch (active_control) {
    case 0:
        return;
    case 1:
        cars[page_choice_3].fuel_to_add = atoi((int)(page_text + 0x96)) - cars[page_choice_3].fuel_laps;
        _f.local_dc = team_car(0, player_team);
        if (cars[_f.local_dc].tyres[cars[_f.local_dc].tyre_set].compound == 0) {
            LoadStringA(app_instance, 0x1cb6, (int)title_buffer, 0xff);
            _f.local_f8 = (int)title_buffer;
            LoadStringA(app_instance, 0x92e, (int)text_buffer, 0xff);
            _f.local_fc = (int)text_buffer;
            show_message(main_window, _f.local_fc, _f.local_f8, 0);
            return;
        }
        _f.local_dc = team_car(1, player_team);
        if (cars[_f.local_dc].tyres[cars[_f.local_dc].tyre_set].compound == 0) {
            LoadStringA(app_instance, 0x1cb6, (int)title_buffer, 0xff);
            _f.local_100 = (int)title_buffer;
            LoadStringA(app_instance, 0x92e, (int)text_buffer, 0xff);
            _f.local_104 = (int)text_buffer;
            show_message(main_window, _f.local_104, _f.local_100, 0);
            return;
        }
        *(int *)_f.local_8 = FUN_0052fd50(cars[page_choice_3].driver, cars[page_choice_3].tyre_set - DAT_0054dfa4 == 0 ? 0 : 1, cars[page_choice_3].fuel_to_add);
        cars[page_choice_3].stop_time = *(short *)_f.local_8;
        if (DAT_0067d828 != 0) {
            cars[page_choice_3].stop_time = (unsigned short)cars[page_choice_3].stop_time + (DAT_0054e12c * 0x64 & 0xffff);
        }
        cars[page_choice_3].fuel_laps = *(char *)(page_choice_3 * 0x606 + DAT_00638ba8 + 0x7e) + cars[page_choice_3].fuel_to_add;
        cars[page_choice_3].fuel_to_add = 0;
        FUN_00516750(page_choice_1);
    case 0x16:
        if (active_control == 0x16) {
            memcpy((int)&cars[page_choice_3], scratch_buffer + 0x7bc0, 0x606);
        }
        LoadStringA(app_instance, 0x1cb7, (int)text_buffer, 0xff);
        _f.local_108 = (int)text_buffer;
        sprintf((int)_f.local_d4, _f.local_108, (unsigned short)cars[page_choice_3].stop_time / 0x3e8, (unsigned short)cars[page_choice_3].stop_time % 0x3e8 / 0x64);
        if (active_control == 1 && session_started != 0 && session_type == 5) {
            if (_f.local_6 != 0) {
                strcat((int)_f.local_d4, (int)DAT_0071bfa8);
                LoadStringA(app_instance, _f.local_6 + 0x92f, (int)text_buffer, 0xff);
                _f.local_10c = (int)text_buffer;
                strcat((int)_f.local_d4, _f.local_10c);
            }
            if (active_control == 1) {
                FUN_0052ffd0(page_choice_3, *(short *)_f.local_8);
            }
            LoadStringA(app_instance, 0x1cb8, (int)text_buffer, 0xff);
            _f.local_110 = (int)text_buffer;
            FUN_0044d8a0(main_window, (int)_f.local_d4, _f.local_110, 0);
        }
        else {
            cars[page_choice_3].stop_time = 0;
        }
        cars[page_choice_3].stop_counter = FUN_00530560((unsigned short)cars[page_choice_3].stop_time);
        cars[page_choice_3].stop_time = 0;
        FUN_00528bb0(page_choice_3);
        if (network_mode != 0 && session_type == 5 && network_player != 0) {
            _f.local_f4 = active_control;
            _f.local_f0 = page_choice_3;
            _f.local_ec = *(short *)_f.local_8;
            _f.local_e8 = cars[page_choice_3].lap;
            _f.local_e4 = cars[page_choice_3].stop_counter;
            _f.local_e0 = (unsigned short)cars[page_choice_3].stop_time;
            send_packet(0x74, 0, 0xfc, 0, (int)&_f.local_f4, 0x18);
        }
        if (network_mode != 0) {
            FUN_00523150();
        }
        FUN_00516460();
        return;
    case 2:
        cars[page_choice_3].fuel_laps = atoi((int)(page_text + 0x96));
        cars[page_choice_3].fuel_to_add = 0;
        FUN_00516750(page_choice_1);
        FUN_005135d0(page_choice_1, FUN_0050bb50(page_choice_1, page_choice_2), page_choice_2 == 0 ? 1 : 0);
        return;
    case 3:
    case 4:
    case 5:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.local_114 = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            _f.local_118 = (int)text_buffer;
            show_message(main_window, _f.local_118, _f.local_114, 0);
        }
        else {
            _f.local_c = atoi((int)(page_text + 0x96));
            if (active_control == 4) {
                _f.local_c++;
            }
            else {
                if (active_control == 5) {
                    if (session_type != 5 || session_started == 0 || cars[page_choice_3].fuel_laps < _f.local_c) {
                        if (session_type == 5 || _f.local_c != 0) {
                            _f.local_c--;
                        }
                    }
                    else {
                        draw_control(active_control, 0);
                        FUN_00450620();
                        active_control = 0x270f;
                        LoadStringA(app_instance, 0x1cb8, (int)title_buffer, 0xff);
                        _f.local_11c = (int)title_buffer;
                        LoadStringA(app_instance, 0x277d, (int)text_buffer, 0xff);
                        _f.local_120 = (int)text_buffer;
                        show_message(main_window, _f.local_120, _f.local_11c, 0);
                    }
                }
                else {
                    if (session_type == 5 && session_started != 0 && cars[page_choice_3].fuel_laps > _f.local_c) {
                        LoadStringA(app_instance, 0x1cb8, (int)title_buffer, 0xff);
                        _f.local_124 = (int)title_buffer;
                        LoadStringA(app_instance, 0x277d, (int)text_buffer, 0xff);
                        _f.local_128 = (int)text_buffer;
                        show_message(main_window, _f.local_128, _f.local_124, 0);
                        _f.local_c = cars[page_choice_3].fuel_laps;
                        sprintf((int)(page_text + active_control * 0x32), (int)DAT_0071bfac, _f.local_c);
                        strcpy((int)(DAT_0058abc0 + active_control * 0x32 + 0x300e), (int)(page_text + active_control * 0x32));
                        draw_control(active_control, 0);
                    }
                }
            }
            _f.local_c = cars[page_choice_3].fuel_capacity < _f.local_c ? cars[page_choice_3].fuel_capacity : _f.local_c;
            sprintf((int)(page_text + 0x96), (int)DAT_0071bfb0, _f.local_c);
            draw_control(3, 0);
        }
        return;
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xa:
    case 0xb:
    case 0xc:
    case 0xd:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.local_12c = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            _f.local_130 = (int)text_buffer;
            show_message(main_window, _f.local_130, _f.local_12c, 0);
        }
        else {
            if (active_control == 0xd) {
                cars[page_choice_3].field_52c = 6;
                cars[page_choice_3].field_52d = 0;
                cars[page_choice_3].field_52e = 0x64;
                FUN_00516ca0(page_choice_3);
            }
            if ((*(unsigned char *)((active_control - 6) * 3 + page_choice_3 * 0x606 + DAT_00638ba8 + 0x517) == 0 || *(char *)((active_control - 6) * 3 + page_choice_3 * 0x606 + DAT_00638ba8 + 0x519) == 0x64) && active_control != 0xd) {
                DAT_0054e138 = active_control - 6;
                FUN_00516bb0(2, 0xe);
                goto LAB_00515cd1;
                DAT_0054e138 = active_control - 6;
                _f.local_dc = *(int *)(DAT_00692f7c + (active_control << 6));
                *(int *)(DAT_00692f7c + (active_control << 6)) = 0x104;
                show_drop_down_panel(active_control, 0xe, (int)DAT_00516bb0);
                *(int *)(DAT_00692f7c + (active_control << 6)) = _f.local_dc;
            LAB_00515cd1:
                ;
            }
            else {
                cars[page_choice_3].tyre_set = active_control - 6;
                FUN_00516ca0(page_choice_3);
                FUN_00514b30(1);
                FUN_005146b0(1);
            }
        }
        return;
    case 0x17:
        show_pit_repair_panel();
        return;
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.local_134 = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            _f.local_138 = (int)text_buffer;
            show_message(main_window, _f.local_138, _f.local_134, 0);
        }
        else {
            page_context = 5;
            player_team = page_choice_1;
            cars[page_choice_3].fuel_laps = atoi((int)(page_text + 0x96));
            cars[page_choice_3].fuel_to_add = 0;
            FUN_00516750(page_choice_1);
            switch (active_control) {
            case 0x18:
                load_internals_page();
                break;
            case 0x19:
                load_externals_page();
                break;
            case 0x1b:
                DAT_00589fdc = 0;
                load_car_setup_page();
                break;
            case 0x1a:
                load_driver_aids_page();
                break;
            }
        }
        return;
    case 0x1c:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.local_13c = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            _f.local_140 = (int)text_buffer;
            show_message(main_window, _f.local_140, _f.local_13c, 0);
        }
        else {
            page_context = 5;
            focus_car = page_choice_3;
            show_driver_orders_panel();
        }
        return;
    default:
        if (cars[page_choice_3].status >= 8) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.local_144 = (int)title_buffer;
            LoadStringA(app_instance, 0x2407, (int)text_buffer, 0xff);
            _f.local_148 = (int)text_buffer;
            show_message(main_window, _f.local_148, _f.local_144, 0);
        }
        else {
            if (active_control != -1) {
                if ((active_control & 1) != 0) {
                    *(char *)((active_control - 0xf >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) = atoi((int)(page_text + active_control * 0x32));
                }
                else {
                    _f.local_d8 = (active_control - 0xe >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e;
                    if (*(unsigned char *)(_f.local_d8) == 0xff) {
                        if (active_control < 0x10 || *(unsigned char *)((active_control - 0x10 >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) != 0xff) {
                            *(char *)(_f.local_d8) = (active_control - 0xe >> 1) * 0xa + 0xa;
                            if (*(unsigned char *)((active_control - 0x10 >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) > *(unsigned char *)(_f.local_d8)) {
                                *(char *)(_f.local_d8) = *(unsigned char *)((active_control - 0x10 >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) + 1;
                            }
                            sprintf((int)(page_text + (active_control + 1) * 0x32), (int)DAT_0071bfb4, *(unsigned char *)(_f.local_d8));
                            *(int *)(DAT_00692f90 + (active_control << 6)) = 0xc;
                            *(int *)(DAT_00692f94 + (active_control << 6)) = 0xd;
                            draw_control(active_control, 0);
                        }
                        else {
                            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                            _f.local_14c = (int)title_buffer;
                            LoadStringA(app_instance, 0x25ed, (int)text_buffer, 0xff);
                            _f.local_150 = (int)text_buffer;
                            show_message(main_window, _f.local_150, _f.local_14c, 0);
                        }
                    }
                    else {
                        if (active_control > 0x12 || *(unsigned char *)((active_control - 0xc >> 1) + page_choice_3 * 0x606 + DAT_00638ba8 + 0x5e) == 0xff) {
                            *(char *)(_f.local_d8) = 0xff;
                            *(int *)(DAT_00692f90 + (active_control << 6)) = 0xa;
                            *(int *)(DAT_00692f94 + (active_control << 6)) = 0xb;
                            draw_control(active_control, 0);
                        }
                    }
                }
            }
            FUN_00516750(page_choice_1);
            for (_f.local_dc = 0; _f.local_dc < 4; _f.local_dc++) {
                sprintf((int)(page_text + ((_f.local_dc * 2 + 0xf) * 5) * 0xa), (int)DAT_0071bfb8, cars[page_choice_3].pit_lap[_f.local_dc]);
                if (cars[page_choice_3].pit_lap[_f.local_dc] == 0xff) {
                    shade_control(_f.local_dc * 2 + 0xf, 0);
                }
                else {
                    enable_control(_f.local_dc * 2 + 0xf, 0);
                }
            }
            FUN_00514a50(1);
            FUN_005144a0(1);
            return;
        }
    }
}
