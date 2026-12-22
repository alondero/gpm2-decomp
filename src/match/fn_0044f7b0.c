// MATCH: exact
// Oracle function at virtual address 0x0044f7b0.

#include "control.h"

extern unsigned int page_flags;
extern int (*page_handler)();
extern int page_event;
extern unsigned int pressed_key;
extern int control_count;
extern int active_control;
extern unsigned int drawn_control_state;
int draw_control(int control, unsigned int flags);
int control_under_mouse(void);
int control_under_mouse_from(int first);

void page_mouse_move(void)
{
    int the_control;
    int control;

    the_control = control_under_mouse();
    if ((active_control < (control_count + 0)) && (page_controls[active_control].type == 10)) {
        if (((the_control + 0) < control_count) && (page_controls[the_control].type != 10)) {
            control = control_under_mouse_from(the_control + 1);
            if (((control != 9999) && (control_count > (control + 0))) &&
                (100 < page_controls[control].value)) {
            }
        }
        if ((the_control + 0) != active_control) {
            page_event = 3;
            (*page_handler)();
            active_control = 9999;
            return;
        }
    }
    if ((control_count + 0) < active_control) {
        if (((the_control + 0) < control_count) && (page_controls[the_control].type != 10)) {
            control = control_under_mouse_from(the_control + 1);
            if (((control != 9999) && (control_count > (control + 0))) &&
                (100 < page_controls[control].value)) {
            }
        }
        if (((the_control + 0 < control_count) && ((page_flags & 0x10) != 0)) &&
            (page_controls[the_control].type == 10)) {
            if ((page_event == 3) || (page_event == 0)) {
                page_event = 1;
            }
            else {
                page_event = 2;
            }
            active_control = the_control;
            (*page_handler)();
            return;
        }
    }
    if ((pressed_key != 0) || (active_control == 9999)) {
    }
    else {
        if (the_control + 0 == active_control) {
            if (page_controls[active_control].type == 9) {
                page_flags |= 2;
                page_flags &= 0xfe;
                (*page_handler)();
            }
            else if (drawn_control_state != 0x40) {
                drawn_control_state = 0x40;
                draw_control(active_control, drawn_control_state);
            }
        }
        else if (drawn_control_state != 0) {
            drawn_control_state = 0;
            draw_control(active_control, drawn_control_state);
        }
    }
}
