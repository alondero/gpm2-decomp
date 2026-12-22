// MATCH: exact
// Oracle function at virtual address 0x0052c510.

#include "window.h"
#include "control.h"

extern int page_draw;
void draw_race_page();
int find_control();
int weather_button_picture();
void draw_control();

void draw_weather_button(int apply, unsigned int flags)
{
    int this_pair;
    int the_slot;

    if (page_draw == (int)draw_race_page) {
        the_slot = find_control(0x1f);
    } else {
        the_slot = find_control(0x25);
    }
    if (the_slot != -1) {
        this_pair = weather_button_picture();
        page_controls[the_slot].pressed_picture = this_pair - 1;
        page_controls[the_slot].picture = this_pair;
        windows[0].controls[the_slot].pressed_picture = page_controls[the_slot].pressed_picture;
        windows[0].controls[the_slot].picture = page_controls[the_slot].picture;
        if (apply != 0) {
            draw_control(the_slot, flags < 1 ? 4 : 0);
        }
    }
}
