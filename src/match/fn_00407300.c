// MATCH: exact
// Oracle function at virtual address 0x00407300.

#include "control.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int (*panel_handler)();
extern char DAT_006e575c;
extern int pressed_key;
extern int panel_control_count;
extern int panel_control;
int draw_panel_control(int control, unsigned char flags);
unsigned int key_matches(unsigned int key, unsigned int shortcut);

void panel_key_down(void)
{
    int control;

    control = 0;
    if ((panel_control != 9999) && (panel_controls[panel_control].type != 10)) {
    }
    else {
        for (; control < panel_control_count; control = control + 1) {
            if (key_matches(panel_controls[control].key, pressed_key) == 1) {
                if (((((&DAT_006e575c)[control * 0x40] & 1) == 1) == 0)) {
                    if (panel_controls[control].type == 4) {
                        panel_control = control;
                        (*panel_handler)();
                        panel_control = 9999;
                        return;
                    }
                    panel_control = control;
                    draw_panel_control(panel_control, 0x40);
                    return;
                }
            }
        skip_hit_body:
            ;
        }
    }
}
