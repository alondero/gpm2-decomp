// MATCH: exact
// Oracle function at virtual address 0x00407030.

#include "control.h"

extern int (*DAT_006be6f4)();
extern unsigned int pressed_key;
extern unsigned int panel_flags;
extern unsigned int panel_control;
extern unsigned int DAT_00715094;
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_004074b0(void);
int FUN_00450620(void);

void FUN_00407030(void)
{
    panel_flags = panel_flags & 0xfffffffb;
    if ((pressed_key != 0) || (panel_control == 9999)) {
    }
    else {
        FUN_00406830(panel_control, 0);
        if ((FUN_004074b0() == panel_control) &&
            ((panel_controls[panel_control].type != 8 &&
            (panel_controls[panel_control].type != 0x10)))) {
            DAT_00715094 = 4;
            (*DAT_006be6f4)();
        }
        FUN_00450620();
        panel_control = 9999;
        panel_flags = panel_flags & 0xfd;
    }
}
