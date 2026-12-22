// MATCH: exact
// Oracle function at virtual address 0x004070e0.

#include "control.h"

extern int (*DAT_006be6f4)();
extern int pressed_key;
extern int panel_control_count;
extern int panel_flags;
extern int panel_control;
extern int DAT_00715094;
extern int DAT_00715098;
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_004074b0(void);

void FUN_004070e0(void)
{
    int iVar1;

    iVar1 = FUN_004074b0();
    if (((panel_control < (&panel_control_count)[0]) && (panel_controls[panel_control].type == 10)) &&
        (panel_control != iVar1)) {
        DAT_00715094 = 3;
        (*DAT_006be6f4)();
        panel_control = 9999;
    }
    else if (((panel_control > (panel_control_count + 0)) && (iVar1 < panel_control_count)) &&
        (((panel_flags & 0x10) == 0x10) && (panel_controls[iVar1].type == 10))) {
        if ((DAT_00715094 == 3) || (DAT_00715094 == 0)) {
            DAT_00715094 = 1;
        }
        else {
            DAT_00715094 = 2;
        }
        panel_control = iVar1;
        (*DAT_006be6f4)();
    }
    else {
        if (!(((pressed_key == 0) && (panel_control != 0x270f)) && (panel_control != -1))) {
        }
        else {
            if (panel_control == iVar1) {
                if (panel_controls[panel_control].type == 9) {
                    panel_flags = panel_flags | 2;
                    panel_flags = panel_flags & 0xfe;
                    (*DAT_006be6f4)();
                }
                else if (DAT_00715098 != 0x40) {
                    DAT_00715098 = 0x40;
                    FUN_00406830(panel_control, DAT_00715098);
                }
            }
            else if (DAT_00715098 != 0) {
                DAT_00715098 = 0;
                FUN_00406830(panel_control, DAT_00715098);
            }
        }
    }
}
