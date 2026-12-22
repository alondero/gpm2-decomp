// MATCH: exact
// Oracle function at virtual address 0x00485b50.

#include "car.h"

extern short car_count;
extern int panel_control;
extern int active_control;
extern int _DAT_00645fcc;
int close_panel(unsigned char flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int pick_car_with_mouse(void);
int show_car_details_panel(unsigned int car);
unsigned int car_is_drawn(int car);
int redraw_window(int window);
int find_window(int kind);
int push_window(int window);
int pop_window(void);
int car_number(int car);

void car_details_panel_action(void)
{
    int this_original;
    int the_baseline;
    int the_threshold;
    int the_selection;

    this_original = _DAT_00645fcc > 0 ? _DAT_00645fcc : 0;
    the_selection = 0;
    the_threshold = 0;
    push_window(0);
    close_panel(4);
    if (panel_control == 0) {
        _DAT_00645fcc = -1;
        active_control = 1;
        pick_car_with_mouse();
    }
    else if (panel_control == 0x3df) {
        the_baseline = car_number(this_original);
        the_threshold = -1;
        for (_DAT_00645fcc = 0; _DAT_00645fcc < car_count; _DAT_00645fcc = _DAT_00645fcc + 1) {
            if (car_is_drawn(_DAT_00645fcc) != 0) {
                if (car_number(_DAT_00645fcc) < the_baseline) {
                    if (the_threshold < car_number(_DAT_00645fcc)) {
                        the_selection = _DAT_00645fcc;
                        the_threshold = (int)cars[_DAT_00645fcc].position;
                    }
                }
            }
        }
        if (the_threshold == -1) {
            the_selection = this_original;
        }
        show_car_details_panel(the_selection);
    }
    else if (panel_control == 0x3e0) {
        the_threshold = 9999;
        the_baseline = car_number(this_original);
        for (_DAT_00645fcc = 0; _DAT_00645fcc < car_count; _DAT_00645fcc = _DAT_00645fcc + 1) {
            if (car_is_drawn(_DAT_00645fcc) != 0) {
                if (the_baseline < car_number(_DAT_00645fcc)) {
                    if (car_number(_DAT_00645fcc) < the_threshold) {
                        the_selection = _DAT_00645fcc;
                        the_threshold = (int)cars[_DAT_00645fcc].position;
                    }
                }
            }
        }
        if (the_threshold == 9999) {
            the_selection = this_original;
        }
        show_car_details_panel(the_selection);
    }
    else if (panel_control == 3) {
        the_threshold = -1;
        for (_DAT_00645fcc = 0; _DAT_00645fcc < car_count; _DAT_00645fcc = _DAT_00645fcc + 1) {
            if (((car_is_drawn(_DAT_00645fcc) != 0) &&
                (((cars[_DAT_00645fcc].position) | 0) <
                cars[this_original].position)) &&
                (the_threshold < cars[_DAT_00645fcc].position)) {
                the_selection = _DAT_00645fcc;
                the_threshold = cars[_DAT_00645fcc].position;
            }
        }
        if (the_threshold == -1) {
            the_selection = this_original;
        }
        show_car_details_panel(the_selection);
    }
    else if (panel_control == 4) {
        the_threshold = 9999;
        for (_DAT_00645fcc = 0; _DAT_00645fcc < car_count; _DAT_00645fcc = _DAT_00645fcc + 1) {
            if (((car_is_drawn(_DAT_00645fcc) != 0) &&
                (cars[this_original].position <
                ((cars[_DAT_00645fcc].position) | 0))) &&
                (cars[_DAT_00645fcc].position < the_threshold)) {
                the_selection = _DAT_00645fcc;
                the_threshold = cars[_DAT_00645fcc].position;
            }
        }
        if (the_threshold == 9999) {
            the_selection = this_original;
        }
        show_car_details_panel(the_selection);
    }
    if (_DAT_00645fcc == -1) {
        show_area(0, 0, 0x280, 0x1cc);
        redraw_window(find_window(1));
    }
    pop_window();
}
