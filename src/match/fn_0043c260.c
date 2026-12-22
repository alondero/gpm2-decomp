// MATCH: exact
// Oracle function at virtual address 0x0043c260.

#include "control.h"
#include "team.h"

extern int DAT_0069c994;
extern char DAT_0069eb3b;
extern char ui_mode;
extern int panel_control;
extern char DAT_00716256;
extern int active_control;
extern short _DAT_00716254;
int FUN_00406e20(unsigned char param_1);
int FUN_0043b8a0(void);
int FUN_0043c0e0(int param_1, int param_2);
int FUN_0043c3a0(void);
int FUN_0043cc80(void);

void FUN_0043c260(void)
{
    struct {
        int value;
        int old;
    } f;

    switch(panel_control) {
    case 0:
        FUN_00406e20(4);
        DAT_0069eb3b = 0;
        teams[DAT_0069c994].control = 1;
        _DAT_00716254 = 10;
        teams[DAT_0069c994].difficulty = DAT_00716256;
        FUN_0043c3a0();
        FUN_0043cc80();
        break;
    case 1:
        FUN_00406e20(4);
        FUN_0043b8a0();
        break;
    default:
        f.old = DAT_0069c994;
        if ((int)(char)ui_mode == 10) {
            f.value = panel_controls[panel_control].value;
        }
        else {
            f.value = page_controls[active_control].value;
        }
        DAT_0069c994 = f.value - 2;
        if (f.old != ((&DAT_0069c994)[0] + 0)) {
            FUN_0043c0e0(f.old, 1);
            FUN_0043c0e0(DAT_0069c994, 1);
        }
        break;
    }
}
