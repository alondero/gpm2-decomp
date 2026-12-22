// MATCH: exact
// Oracle function at virtual address 0x00532e50.

#include "result.h"
#include "car.h"
#include "chassis.h"

extern char draw_internals_page[];
extern char draw_externals_page[];
extern char draw_driver_aids_page[];
extern char draw_car_setup_page[];
extern char draw_start_lights_page[];
extern char DAT_0050b920[];
extern int network_player;
extern short focus_car;
extern short DAT_00645fc6;
extern char weather_now;
extern char DAT_0064604f[];
extern char DAT_00646057[];
extern char DAT_00661100;
extern short DAT_0066d1ac;
extern short DAT_0066d266;
extern char target_weather;
extern char session_type;
extern short two_cars_view_on;
extern char session_started;
extern int page_draw;
extern int page_choice_1;
extern int page_choice_2;
extern char stages_to_play;
extern char ui_mode;
extern int main_window;
extern int start_page_timer();
extern int show_page();
extern int FUN_00453a20();
extern int FUN_00453b20();
extern int part_name();
extern int FUN_0045bae0();
extern int FUN_0045c0a0();
extern int FUN_0046aad0();
extern int FUN_0046d0f0();
extern int open_race_page();
extern int FUN_00481230();
extern int draw_race_buttons();
extern int update_race_panel();
extern int FUN_00484bc0();
extern int stop_race_clock();
extern int FUN_004a4af0();
extern int redraw_window();
extern int find_window();
extern int store_window();
extern int FUN_0050a390();
extern int FUN_00513300();
extern int FUN_0052e2d0();
extern int FUN_0052e550();
extern int FUN_0052e690();
extern int FUN_00533bf0();

void FUN_00532e50(int param_1)
{
#pragma pack(push, 1)
    struct {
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
        char local_8[4];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_18 = *(int *)(param_1);
    param_1 += 4;
    _f.local_10 = *(int *)(param_1);
    param_1 += 4;
    if (_f.local_18 < 0) {
    }
    else {
        switch (_f.local_10) {
        case 2:
            cars[_f.local_18].fuel_mix = *(int *)(param_1);
            param_1 += 4;
            return;
        case 3:
            cars[_f.local_18].tyre_use = *(int *)(param_1);
            param_1 += 4;
            return;
        case 1:
            cars[_f.local_18].field_06e = *(int *)(param_1);
            param_1 += 4;
            return;
        case 0x69:
            cars[_f.local_18].fuel_laps = *(char *)(param_1);
            param_1 += 4;
            cars[_f.local_18].lap = *(char *)(param_1);
            param_1 += 4;
            cars[_f.local_18].tyres[cars[_f.local_18].tyre_set].condition = *(char *)(param_1);
            param_1 += 4;
            update_race_panel(0x1c, 1);
            return;
        case 0x70:
            cars[_f.local_18].state = *(int *)(param_1);
            param_1 += 4;
            cars[_f.local_18].status = *(char *)(param_1);
            param_1 += 4;
            if ((focus_car + 0) == _f.local_18) {
                update_race_panel(0xffff, 1);
                draw_race_buttons(0, 1);
            }
            return;
        case 0x74:
            cars[*(int *)(param_1)].pit_request = 0;
            if (focus_car == *(int *)(param_1)) {
                FUN_00484bc0(focus_car);
                update_race_panel(0x80, 1);
                store_window(0, main_window);
            }
            return;
        case 4:
            cars[_f.local_18].orders = *(char *)(param_1);
            param_1 += 4;
            cars[_f.local_18].field_06e = *(int *)(param_1);
            param_1 += 4;
            cars[_f.local_18].fuel_mix = *(int *)(param_1);
            param_1 += 4;
            cars[_f.local_18].tyre_use = *(int *)(param_1);
            param_1 += 4;
            return;
        case 0x68:
            session_started = *(char *)(param_1);
            if (session_started != 0 && page_draw == (int)draw_start_lights_page) {
                open_race_page();
            }
            return;
        case 0x6d:
            DAT_00661100 = *(char *)(param_1);
            update_race_panel(0x20, 1);
            return;
        case 0x65:
            DAT_00645fc6 = *(int *)(param_1);
            update_race_panel(1, 1);
            return;
        case 5:
            cars[_f.local_18].pit_request = *(int *)(param_1);
            return;
        case 8:
            if (two_cars_view_on != 0) {
            }
            else {
                cars[_f.local_18].position = *(int *)(param_1);
                update_race_panel(0x40, 1);
            }
            return;
        case 0x66:
            target_weather = *(char *)(param_1);
            param_1 += 4;
            weather_now = *(char *)(param_1);
            param_1 += 4;
            FUN_00481230(1);
            return;
        case 0x67:
            DAT_0066d266 = *(int *)(param_1);
            param_1 += 4;
            DAT_0066d1ac = *(int *)(param_1);
            param_1 += 4;
            update_race_panel(0x200, 1);
            return;
        case 0xca:
            _f.local_20 = _f.local_18 / 3;
            _f.local_1c = _f.local_18 % 3;
            chassis[_f.local_20][_f.local_1c].driver_aids = *(int *)(param_1);
            if (((&page_choice_1)[0] + 0) == _f.local_20 && ((&page_choice_2)[0] + 0) == _f.local_1c && page_draw == (int)draw_driver_aids_page) {
                show_page(0);
            }
            return;
        case 0xc9:
            _f.local_28 = _f.local_18 / 3;
            _f.local_24 = _f.local_18 % 3;
            _f.local_14 = *(int *)(param_1);
            param_1 += 4;
            _f.local_c = *(int *)(param_1);
            param_1 += 4;
            part_name(_f.local_28, _f.local_24, _f.local_14, 0, (int)_f.local_8);
            if (FUN_0045bae0(_f.local_28, _f.local_24, _f.local_14, _f.local_c, 0) != 0 && ui_mode == 0xb) {
                if (_f.local_14 <= 7 || _f.local_14 == 0xa) {
                    if (_f.local_28 == page_choice_1 && _f.local_24 == page_choice_2 && page_draw == (int)draw_internals_page) {
                        FUN_00453b20();
                        show_page(0);
                    }
                }
                else {
                    if (_f.local_14 >= 0xb && _f.local_28 == page_choice_1 && _f.local_24 == page_choice_2 && page_draw == (int)draw_externals_page) {
                        FUN_00453a20();
                        show_page(0);
                    }
                }
                goto LAB_005333d8;
            }
        LAB_005333d8:
            ;
            return;
        case 6:
            _f.local_14 = *(int *)(param_1);
            param_1 += 4;
            _f.local_c = *(int *)(param_1);
            param_1 += 4;
            part_name(cars[_f.local_18].team, cars[_f.local_18].seat, _f.local_14, 0, (int)_f.local_8);
            if (FUN_0045bae0(cars[_f.local_18].team, cars[_f.local_18].seat, _f.local_14, _f.local_c, 0) != 0) {
                goto LAB_0053349a;
            }
        LAB_0053349a:
            ;
            FUN_0045c0a0(1);
            return;
        case 0x6c:
        case 0x72:
            stages_to_play = *(char *)(param_1);
            param_1 += 4;
            session_type = *(char *)(param_1);
            param_1 += 4;
            if (_f.local_10 == 0x72 && page_choice_1 == 0) {
                FUN_004a4af0(1);
            }
            return;
        case 7:
            _f.local_30 = param_1;
            _f.local_c = *(int *)(_f.local_30);
            _f.local_30 += 4;
            _f.local_2c = *(int *)(_f.local_30);
            _f.local_30 += 4;
            _f.local_34 = (int)(chassis[_f.local_c][_f.local_2c].part);
            FUN_0046d0f0(_f.local_30);
            if (page_draw == (int)draw_car_setup_page && _f.local_c == page_choice_1 && _f.local_2c == page_choice_2) {
                FUN_0046aad0();
                show_page(0);
            }
            FUN_0045c0a0(1);
            return;
        case 9:
            chassis[cars[_f.local_18].team][cars[_f.local_18].seat].driver_aids = *(int *)(param_1);
            FUN_0045c0a0(1);
            return;
        case 0xa:
            stop_race_clock();
            FUN_00533bf0(cars[_f.local_18].team);
            FUN_00513300(cars[_f.local_18].team, cars[_f.local_18].seat, 1);
            return;
        case 0xb:
            cars[_f.local_18].pit_lap[0] = *(char *)(param_1);
            param_1 += 4;
            cars[_f.local_18].pit_lap[1] = *(char *)(param_1);
            param_1 += 4;
            cars[_f.local_18].pit_lap[2] = *(char *)(param_1);
            param_1 += 4;
            cars[_f.local_18].pit_lap[3] = *(char *)(param_1);
            param_1 += 4;
            return;
        case 0x6a:
            cars[_f.local_18].sample_count = *(int *)(param_1);
            param_1 += 4;
            cars[_f.local_18].best_speed[cars[_f.local_18].sample_count] = *(char *)(param_1);
            param_1 += 4;
            cars[_f.local_18].lap_speed[cars[_f.local_18].sample_count] = *(char *)(param_1);
            param_1 += 4;
            cars[_f.local_18].track_position = *(unsigned char *)(param_1);
            param_1 += 4;
            _f.local_c = find_window(3);
            if (_f.local_c != -1) {
                redraw_window(_f.local_c);
            }
            _f.local_c = find_window(7);
            if (_f.local_c != -1) {
                redraw_window(_f.local_c);
            }
            return;
        case 0x6b:
            cars[_f.local_18].position = *(int *)(param_1);
            param_1 += 4;
            last_lap_times[_f.local_18].minutes = *(int *)(param_1);
            param_1 += 4;
            last_lap_times[_f.local_18].seconds = *(int *)(param_1);
            param_1 += 4;
            last_lap_times[_f.local_18].fraction = *(int *)(param_1);
            param_1 += 4;
            if (cars[_f.local_18].team == network_player) {
            }
            return;
        case 0x6f:
            _f.local_c = *(int *)(param_1);
            param_1 += 4;
            _f.local_4 = *(int *)(param_1);
            param_1 += 4;
            FUN_0052e550(_f.local_18, _f.local_c, _f.local_4);
            return;
        case 0x6e:
            _f.local_c = *(int *)(param_1);
            param_1 += 4;
            _f.local_4 = *(int *)(param_1);
            param_1 += 4;
            FUN_0052e690(_f.local_18, _f.local_c, _f.local_4);
            return;
        case 0xc:
            _f.local_c = *(int *)(param_1);
            param_1 += 4;
            _f.local_4 = *(int *)(param_1);
            param_1 += 4;
            *(char *)(DAT_0064604f + _f.local_c) = *(unsigned char *)(DAT_0064604f + _f.local_c) | 1 << (char)_f.local_4;
            if (_f.local_c == 0 && network_player == 0) {
                FUN_0052e2d0();
            }
            return;
        case 0xe:
            _f.local_c = *(int *)(param_1);
            param_1 += 4;
            _f.local_4 = *(int *)(param_1);
            param_1 += 4;
            *(char *)(DAT_0064604f + _f.local_c) = *(unsigned char *)(DAT_0064604f + _f.local_c) & ~(1 << (char)_f.local_4);
            if (_f.local_c == 0) {
                FUN_0050a390();
            }
            return;
        case 0xf:
            *(char *)(DAT_00646057 + *(int *)(param_1)) = (char)_f.local_18;
            return;
        case 0x73:
            start_page_timer((int)DAT_0050b920, 8);
            return;
        }
    }
}
