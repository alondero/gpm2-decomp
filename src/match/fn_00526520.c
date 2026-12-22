// MATCH: exact
// Oracle function at virtual address 0x00526520.

#include "control.h"
#include "car.h"

extern int network_mode;
extern short DAT_00645fe0;
extern char DAT_0066e4e0[];
extern short two_cars_view_on;
extern char session_started;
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
        int car;
        int team;
        int i;
        int picture;
        int control_value;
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
            _f.control_value = panel_controls[panel_control].value;
        }
        else {
            _f.control_value = page_controls[active_control].value;
        }
        switch (_f.control_value) {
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
            _f.car = _f.control_value / 0xff;
            _f.team = cars[_f.car].team;
            _f.local_4 = _f.control_value & 0xff;
            if (_f.local_4 == 3) {
                if (page_controls[active_control].picture == 0x63) {
                    _f.picture = 0xb;
                    *(char *)(DAT_0066e4e0 + _f.car) = 0;
                }
                else {
                    _f.picture = 0xd;
                    *(char *)(DAT_0066e4e0 + _f.car) = 0xff;
                }
                for (_f.i = 1; _f.i <= 3; _f.i++) {
                    page_controls[active_control - _f.i].pressed_picture = _f.picture - 1;
                    page_controls[active_control - _f.i].picture = _f.picture;
                    draw_control(active_control - _f.i, 0);
                }
            }
            else {
                *(char *)(DAT_0066e4e0 + _f.car) = *(unsigned char *)(DAT_0066e4e0 + _f.car) ^ 1 << (char)_f.local_4;
            }
            if ((_f.control_value & 0xff) == 3) {
                _f.picture += 0x56;
            }
            else {
                _f.picture = page_controls[active_control].picture;
                if (_f.picture == 0xb) {
                    _f.picture = 0xd;
                }
                else {
                    _f.picture = 0xb;
                }
            }
            page_controls[active_control].pressed_picture = _f.picture - 1;
            page_controls[active_control].picture = _f.picture;
            draw_control(active_control, 0);
            break;
        }
    case 0:
        ;
    }
}
