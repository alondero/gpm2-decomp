// MATCH: exact
// Oracle function at virtual address 0x0051e7c0.

#include "car.h"
#include "driver.h"

extern int DAT_0054e130;
extern int network_player;
extern int network_mode;
extern int DAT_00638ba8;
extern short focus_car;
extern short page_context;
extern short two_cars_view_on;
extern char session_started;
extern char DAT_006adb2c[];
extern char DAT_006adb34[];
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int show_panel();
extern int draw_panel_control();
extern int close_panel();
extern int show_message();
extern int toggle_control();
extern int update_race_panel();
extern int resume_race_clock();
extern int start_race_clock();
extern int stop_race_clock();
extern int play_commentary();
extern int activate_window();
extern int FUN_00511840();
extern int FUN_00511b00();
extern int enable_race_menus();
extern int show_race_windows();
extern int draw_two_cars_panel();
extern int send_race_action();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();

void driver_orders_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = panel_control;
    activate_window(0);
    switch (_f.local_4) {
    case 0:
        close_panel(0);
        show_race_windows();
        enable_race_menus();
        if (cars[focus_car].orders != DAT_0054e130) {
            switch (cars[focus_car].orders) {
            case 5:
                FUN_00511840(0, 2);
                FUN_00511840(1, 2);
                FUN_00511840(2, 2);
                if (rand() * 0x64 / 0x7fff == 0) {
                    play_commentary(0x3d, 0, 6, (char)drivers[cars[focus_car].driver].id, 0, 0, 0);
                }
                break;
            case 8:
                FUN_00511840(0, 0x17);
                FUN_00511840(1, 0x17);
                FUN_00511840(2, 0x17);
                if (rand() * 0x64 / 0x7fff == 0) {
                    play_commentary(0x3d, 0, 9, (char)drivers[cars[focus_car].driver].id, 0, 0, 0);
                }
                break;
            case 7:
                _f.local_8 = *(char *)(DAT_006adb34 + *(short *)(focus_car * 0x606 + DAT_00638ba8 + 0x22) * 0xae) < *(char *)(DAT_006adb2c + *(short *)(focus_car * 0x606 + DAT_00638ba8 + 0x22) * 0xae) ? *(char *)(DAT_006adb34 + *(short *)(focus_car * 0x606 + DAT_00638ba8 + 0x22) * 0xae) : *(char *)(DAT_006adb2c + *(short *)(focus_car * 0x606 + DAT_00638ba8 + 0x22) * 0xae);
                _f.local_8 = _f.local_8 * 3;
                _f.local_8 += 0x17;
                FUN_00511840(0, _f.local_8);
                FUN_00511840(1, _f.local_8);
                FUN_00511840(2, _f.local_8);
                if (rand() * 0x64 / 0x7fff == 0) {
                    play_commentary(0x3d, 0, 9, (char)drivers[cars[focus_car].driver].id, 0, 0, 0);
                }
                break;
            default:
                break;
            }
        }
        if (network_mode != 0 && network_player != 0) {
            send_race_action(0, focus_car, 4, cars[focus_car].orders, 0);
        }
        if (page_context != 5) {
            if (session_started == 1) {
                resume_race_clock();
            }
            switch (cars[focus_car].orders) {
            case 5:
            case 7:
            case 8:
                if (two_cars_view_on != 0) {
                    draw_two_cars_panel(1, 1);
                    start_race_clock();
                }
                else {
                    update_race_panel(1, 1);
                }
                break;
            }
        }
        return;
    case 1:
        toggle_control(panel_control, 1);
        cars[focus_car].flags = cars[focus_car].flags ^ 0x200;
        draw_panel_control(panel_control, 0);
        return;
    case 0xb:
        stop_race_clock();
        LoadStringA(app_instance, 0x1bfb, (int)title_buffer, 0xff);
        _f.local_c = (int)title_buffer;
        LoadStringA(app_instance, 0x2304, (int)text_buffer, 0xff);
        _f.local_10 = (int)text_buffer;
        if (show_message(main_window, _f.local_10, _f.local_c, 0x34) == 6) {
            cars[focus_car].pit_request = 2;
            FUN_00511b00(7);
            if (network_mode != 0 && network_player != 0) {
                send_race_action(0, focus_car, 5, cars[focus_car].pit_request, 0);
            }
        }
        return;
    default:
        cars[focus_car].orders = panel_control - 2;
        show_panel(0);
        return;
    }
}
