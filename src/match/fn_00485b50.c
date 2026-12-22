// MATCH: exact
// Oracle function at virtual address 0x00485b50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"

extern short car_count;
extern int panel_control;
extern int active_control;
extern int _DAT_00645fcc;
int close_panel(unsigned char param_1);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00485500(void);
int show_car_details_panel(unsigned int param_1);
unsigned int FUN_00485fc0(int param_1);
int redraw_window(int param_1);
int find_window(int param_1);
int push_window(int param_1);
int pop_window(void);
int car_number(int param_1);

void car_details_panel_action(void)
{
    struct frame {
        int selection;
        int threshold;
        int baseline;
        int original;
    } f;

    f.original = _DAT_00645fcc > 0 ? _DAT_00645fcc : 0;
    f.selection = 0;
    f.threshold = 0;
    push_window(0);
    close_panel(4);
    if (panel_control == 0) {
        _DAT_00645fcc = -1;
        active_control = 1;
        FUN_00485500();
    }
    else if (panel_control == 0x3df) {
        f.baseline = car_number(f.original);
        f.threshold = -1;
        for (_DAT_00645fcc = 0; _DAT_00645fcc < car_count; _DAT_00645fcc = _DAT_00645fcc + 1) {
            if (FUN_00485fc0(_DAT_00645fcc) != 0) {
                if (car_number(_DAT_00645fcc) < f.baseline) {
                    if (f.threshold < car_number(_DAT_00645fcc)) {
                        f.selection = _DAT_00645fcc;
                        f.threshold = (int)cars[_DAT_00645fcc].position;
                    }
                }
            }
        }
        if (f.threshold == -1) {
            f.selection = f.original;
        }
        show_car_details_panel(f.selection);
    }
    else if (panel_control == 0x3e0) {
        f.threshold = 9999;
        f.baseline = car_number(f.original);
        for (_DAT_00645fcc = 0; _DAT_00645fcc < car_count; _DAT_00645fcc = _DAT_00645fcc + 1) {
            if (FUN_00485fc0(_DAT_00645fcc) != 0) {
                if (f.baseline < car_number(_DAT_00645fcc)) {
                    if (car_number(_DAT_00645fcc) < f.threshold) {
                        f.selection = _DAT_00645fcc;
                        f.threshold = (int)cars[_DAT_00645fcc].position;
                    }
                }
            }
        }
        if (f.threshold == 9999) {
            f.selection = f.original;
        }
        show_car_details_panel(f.selection);
    }
    else if (panel_control == 3) {
        f.threshold = -1;
        for (_DAT_00645fcc = 0; _DAT_00645fcc < car_count; _DAT_00645fcc = _DAT_00645fcc + 1) {
            if (((FUN_00485fc0(_DAT_00645fcc) != 0) &&
                (((cars[_DAT_00645fcc].position) | 0) <
                cars[f.original].position)) &&
                (f.threshold < cars[_DAT_00645fcc].position)) {
                f.selection = _DAT_00645fcc;
                f.threshold = cars[_DAT_00645fcc].position;
            }
        }
        if (f.threshold == -1) {
            f.selection = f.original;
        }
        show_car_details_panel(f.selection);
    }
    else if (panel_control == 4) {
        f.threshold = 9999;
        for (_DAT_00645fcc = 0; _DAT_00645fcc < car_count; _DAT_00645fcc = _DAT_00645fcc + 1) {
            if (((FUN_00485fc0(_DAT_00645fcc) != 0) &&
                (cars[f.original].position <
                ((cars[_DAT_00645fcc].position) | 0))) &&
                (cars[_DAT_00645fcc].position < f.threshold)) {
                f.selection = _DAT_00645fcc;
                f.threshold = cars[_DAT_00645fcc].position;
            }
        }
        if (f.threshold == 9999) {
            f.selection = f.original;
        }
        show_car_details_panel(f.selection);
    }
    if (_DAT_00645fcc == -1) {
        show_area(0, 0, 0x280, 0x1cc);
        redraw_window(find_window(1));
    }
    pop_window();
}
