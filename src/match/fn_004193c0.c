// MATCH: exact
// Oracle function at virtual address 0x004193c0.

#include "control.h"

extern int DAT_0069c99c;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int FUN_00406e20(unsigned char param_1);
int FUN_00417370(unsigned char param_1);
int FUN_004174c0(unsigned char param_1);

void FUN_004193c0(void)
{
    switch (panel_control) {
    default:
        if (ui_mode == 10) {
            DAT_0069c99c = panel_controls[panel_control].value;
        }
        else {
            DAT_0069c99c = page_controls[active_control].value;
        }
    case 0:
        FUN_00406e20(0);
        FUN_00417370(0);
        FUN_004174c0(0);
        break;
    }
}
