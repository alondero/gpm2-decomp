// MATCH: exact
// Oracle function at virtual address 0x00478620.

#include "control.h"

extern int DAT_0069c998;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int FUN_00409dc0(char param_1);
int FUN_0040b0a0(void);
int FUN_00450ad0(void);
int FUN_00464f30(int param_1);
int FUN_00478710(void);

void FUN_00478620(void)
{
    int local_8;

    switch(active_control) {
    case 0:
        FUN_00409dc0(0);
        break;
    case 1:
        FUN_0040b0a0();
        break;
    case 2:
        FUN_00464f30(0);
        break;
    case 3:
        FUN_00464f30(2);
        break;
    case 4:
        FUN_00464f30(1);
        break;
    default:
        if (ui_mode == '\n') {
            local_8 = panel_controls[panel_control].value;
        }
        else {
            local_8 = page_controls[active_control].value;
        }
        if (local_8 >= 100) {
            FUN_00450ad0();
        }
        else {
            DAT_0069c998 = active_control - 5;
            FUN_00478710();
        }
        break;
    }
}
