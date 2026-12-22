// MATCH: exact
// Oracle function at virtual address 0x004070e0.

#include "control.h"

extern int (*panel_handler)();
extern int pressed_key;
extern int panel_control_count;
extern int panel_flags;
extern int panel_control;
extern int panel_event;
extern int DAT_00715098;
int draw_panel_control(int param_1, unsigned char param_2);
int FUN_004074b0(void);

void FUN_004070e0(void)
{
    int iVar1;

    iVar1 = FUN_004074b0();
    if (((panel_control < (&panel_control_count)[0]) && (panel_controls[panel_control].type == 10)) &&
        (panel_control != iVar1)) {
        panel_event = 3;
        (*panel_handler)();
        panel_control = 9999;
    }
    else if (((panel_control > (panel_control_count + 0)) && (iVar1 < panel_control_count)) &&
        (((panel_flags & 0x10) == 0x10) && (panel_controls[iVar1].type == 10))) {
        if ((panel_event == 3) || (panel_event == 0)) {
            panel_event = 1;
        }
        else {
            panel_event = 2;
        }
        panel_control = iVar1;
        (*panel_handler)();
    }
    else {
        if (!(((pressed_key == 0) && (panel_control != 0x270f)) && (panel_control != -1))) {
        }
        else {
            if (panel_control == iVar1) {
                if (panel_controls[panel_control].type == 9) {
                    panel_flags = panel_flags | 2;
                    panel_flags = panel_flags & 0xfe;
                    (*panel_handler)();
                }
                else if (DAT_00715098 != 0x40) {
                    DAT_00715098 = 0x40;
                    draw_panel_control(panel_control, DAT_00715098);
                }
            }
            else if (DAT_00715098 != 0) {
                DAT_00715098 = 0;
                draw_panel_control(panel_control, DAT_00715098);
            }
        }
    }
}
