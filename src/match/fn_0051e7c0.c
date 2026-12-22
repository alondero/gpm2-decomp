// MATCH: exact
// Oracle function at virtual address 0x0051e7c0.

#include "car.h"
#include "driver.h"

extern int DAT_0054e130;
extern int network_player;
extern int network_mode;
extern int DAT_00638ba8;
extern short focus_car;
extern short DAT_00645d02;
extern short DAT_0067d9d6;
extern char DAT_0067db2b;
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
extern int FUN_00472f60();
extern int FUN_00482840();
extern int resume_race_clock();
extern int FUN_004875c0();
extern int stop_race_clock();
extern int play_commentary();
extern int activate_window();
extern int FUN_00511840();
extern int FUN_00511b00();
extern int FUN_00523390();
extern int FUN_005270a0();
extern int FUN_0052c5d0();
extern int send_race_action();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();

void FUN_0051e7c0(void)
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
        FUN_005270a0();
        FUN_00523390();
        if (cars[focus_car].field_016 != DAT_0054e130) {
            switch (cars[focus_car].field_016) {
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
            send_race_action(0, focus_car, 4, cars[focus_car].field_016, 0);
        }
        if (DAT_00645d02 != 5) {
            if (DAT_0067db2b == 1) {
                resume_race_clock();
            }
            switch (cars[focus_car].field_016) {
            case 5:
            case 7:
            case 8:
                if (DAT_0067d9d6 != 0) {
                    FUN_0052c5d0(1, 1);
                    FUN_004875c0();
                }
                else {
                    FUN_00482840(1, 1);
                }
                break;
            }
        }
        return;
    case 1:
        FUN_00472f60(panel_control, 1);
        cars[focus_car].field_074 = cars[focus_car].field_074 ^ 0x200;
        draw_panel_control(panel_control, 0);
        return;
    case 0xb:
        stop_race_clock();
        LoadStringA(app_instance, 0x1bfb, (int)title_buffer, 0xff);
        _f.local_c = (int)title_buffer;
        LoadStringA(app_instance, 0x2304, (int)text_buffer, 0xff);
        _f.local_10 = (int)text_buffer;
        if (show_message(main_window, _f.local_10, _f.local_c, 0x34) == 6) {
            cars[focus_car].field_078 = 2;
            FUN_00511b00(7);
            if (network_mode != 0 && network_player != 0) {
                send_race_action(0, focus_car, 5, cars[focus_car].field_078, 0);
            }
        }
        return;
    default:
        cars[focus_car].field_016 = panel_control - 2;
        show_panel(0);
        return;
    }
}
