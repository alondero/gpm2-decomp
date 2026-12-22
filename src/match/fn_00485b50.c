// MATCH: exact
// Oracle function at virtual address 0x00485b50.

#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern short car_count;
extern int panel_control;
extern int active_control;
extern int shown_car;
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

    this_original = shown_car > 0 ? shown_car : 0;
    the_selection = 0;
    the_threshold = 0;
    push_window(0);
    close_panel(4);
    if (panel_control == 0) {
        shown_car = -1;
        active_control = 1;
        pick_car_with_mouse();
    }
    else if (panel_control == 0x3df) {
        the_baseline = car_number(this_original);
        the_threshold = -1;
        for (shown_car = 0; shown_car < car_count; shown_car = shown_car + 1) {
            if (car_is_drawn(shown_car) != 0) {
                if (car_number(shown_car) < the_baseline) {
                    if (the_threshold < car_number(shown_car)) {
                        the_selection = shown_car;
                        the_threshold = (int)cars[shown_car].position;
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
        for (shown_car = 0; shown_car < car_count; shown_car = shown_car + 1) {
            if (car_is_drawn(shown_car) != 0) {
                if (the_baseline < car_number(shown_car)) {
                    if (car_number(shown_car) < the_threshold) {
                        the_selection = shown_car;
                        the_threshold = (int)cars[shown_car].position;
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
        for (shown_car = 0; shown_car < car_count; shown_car = shown_car + 1) {
            if (((car_is_drawn(shown_car) != 0) &&
                ((cars[shown_car].position) <
                cars[this_original].position)) &&
                (the_threshold < cars[shown_car].position)) {
                the_selection = shown_car;
                the_threshold = cars[shown_car].position;
            }
        }
        if (the_threshold == -1) {
            the_selection = this_original;
        }
        show_car_details_panel(the_selection);
    }
    else if (panel_control == 4) {
        the_threshold = 9999;
        for (shown_car = 0; shown_car < car_count; shown_car = shown_car + 1) {
            if (((car_is_drawn(shown_car) != 0) &&
                (cars[this_original].position <
                (cars[shown_car].position))) &&
                (cars[shown_car].position < the_threshold)) {
                the_selection = shown_car;
                the_threshold = cars[shown_car].position;
            }
        }
        if (the_threshold == 9999) {
            the_selection = this_original;
        }
        show_car_details_panel(the_selection);
    }
    if (shown_car == -1) {
        show_area(0, 0, 0x280, 0x1cc);
        redraw_window(find_window(1));
    }
    pop_window();
}
