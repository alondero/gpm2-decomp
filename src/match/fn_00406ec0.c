// MATCH: exact
// Oracle function at virtual address 0x00406ec0.

#include "control.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int (*panel_handler)();
extern char DAT_006e575c;
extern unsigned int pressed_key;
extern int panel_control_count;
extern unsigned int panel_flags;
extern int panel_control;
extern unsigned int panel_event;
int draw_panel_control(int control, unsigned char flags);
int panel_control_under_mouse(void);
int start_control_repeat(void);
int edit_panel_text_field(int control);

void panel_mouse_down(void)
{
    panel_flags = panel_flags | 4;
    if (((pressed_key == 0) && (panel_control == 9999)) ||
        (panel_controls[panel_control].type == 10)) {
        panel_control = panel_control_under_mouse();
        if (panel_control != 9999) {
            if (((((&DAT_006e575c)[panel_control * 0x40] & 1) == 1) == 0)) {
                if (panel_controls[panel_control].type == 4) {
                    (*panel_handler)();
                    panel_control = 9999;
                }
                else if (panel_controls[panel_control].type == 3) {
                    edit_panel_text_field(panel_control);
                }
                else if ((panel_controls[panel_control].type == 9) ||
                    (panel_controls[panel_control].type == 10)) {
                    panel_event = 5;
                    panel_flags = panel_flags | 1;
                    (*panel_handler)();
                    panel_flags = panel_flags & 0xfffffffe;
                }
                else {
                    if ((panel_controls[panel_control].type == 8) ||
                        (panel_controls[panel_control].type == 0x10)) {
                        start_control_repeat();
                    }
                    if (panel_control < panel_control_count) {
                        draw_panel_control(panel_control, 0x40);
                    }
                }
            }
        }
    }
epilogue:
    ;
}
