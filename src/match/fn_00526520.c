// MATCH: exact
// Oracle function at virtual address 0x00526520.

#include "car.h"

extern int network_mode;
extern short DAT_00645fe0;
extern char DAT_0066e4e0[];
extern short two_cars_view_on;
extern char session_started;
extern char DAT_00692f90[];
extern char DAT_00692f94[];
extern char DAT_00692f9c[];
extern char DAT_006e574c[];
extern char ui_mode;
extern int panel_control;
extern int active_control;
extern int draw_control();
extern int dim_control();
extern int set_controls_on();
extern int open_race_page();
extern int resume_race_clock();
extern int send_packet();
extern int set_cursor();
extern int FUN_00526450();
extern int show_pick_focus_car_panel();
extern int open_two_cars_page();
extern int FUN_00533b50();

void tv_coverage_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (active_control) {
        return;
    case 1:
        FUN_00533b50();
        if (network_mode != 0) {
            send_packet(0x3d, 0, 0xfc, 0, (int)DAT_0066e4e0, 0x27);
            dim_control(1, 1);
            set_cursor(0x7f02);
        }
        if (two_cars_view_on != 0) {
            open_two_cars_page();
        }
        else {
            open_race_page();
            if (session_started == 1) {
                resume_race_clock();
            }
        }
        return;
    default:
        if (ui_mode == 0xa) {
            _f.local_8 = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_8 = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        switch (_f.local_8) {
        case -2:
            DAT_00645fe0 = 1;
            set_controls_on(active_control, active_control, 1, 1);
            set_controls_on(active_control + 1, active_control + 1, 0, 1);
            draw_control(active_control, 0);
            draw_control(active_control + 1, 0);
            FUN_00526450(1);
            break;
        case -3:
            DAT_00645fe0 = 0;
            set_controls_on(active_control - 1, active_control - 1, 0, 1);
            set_controls_on(active_control, active_control, 1, 1);
            draw_control(active_control, 0);
            draw_control(active_control - 1, 0);
            FUN_00526450(1);
            break;
        case -4:
            show_pick_focus_car_panel();
            break;
        default:
            _f.local_18 = _f.local_8 / 0xff;
            _f.local_14 = cars[_f.local_18].team;
            _f.local_4 = _f.local_8 & 0xff;
            if (_f.local_4 == 3) {
                if (*(int *)(DAT_00692f94 + (active_control << 6)) == 0x63) {
                    _f.local_c = 0xb;
                    *(char *)(DAT_0066e4e0 + _f.local_18) = 0;
                }
                else {
                    _f.local_c = 0xd;
                    *(char *)(DAT_0066e4e0 + _f.local_18) = 0xff;
                }
                for (_f.local_10 = 1; _f.local_10 <= 3; _f.local_10++) {
                    *(int *)(DAT_00692f90 + (active_control - _f.local_10 << 6)) = _f.local_c - 1;
                    *(int *)(DAT_00692f94 + (active_control - _f.local_10 << 6)) = _f.local_c;
                    draw_control(active_control - _f.local_10, 0);
                }
            }
            else {
                *(char *)(DAT_0066e4e0 + _f.local_18) = *(unsigned char *)(DAT_0066e4e0 + _f.local_18) ^ 1 << (char)_f.local_4;
            }
            if ((_f.local_8 & 0xff) == 3) {
                _f.local_c += 0x56;
            }
            else {
                _f.local_c = *(int *)(DAT_00692f94 + (active_control << 6));
                if (_f.local_c == 0xb) {
                    _f.local_c = 0xd;
                }
                else {
                    _f.local_c = 0xb;
                }
            }
            *(int *)(DAT_00692f90 + (active_control << 6)) = _f.local_c - 1;
            *(int *)(DAT_00692f94 + (active_control << 6)) = _f.local_c;
            draw_control(active_control, 0);
            break;
        }
    case 0:
        ;
    }
}
