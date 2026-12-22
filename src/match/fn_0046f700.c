// MATCH: exact
// Oracle function at virtual address 0x0046f700.

#include "control.h"

extern int mouse_x;
extern int mouse_y;
extern char DAT_006e575c;
extern int panel_control;
extern int DAT_00717ca4;
int FUN_0046f430(int param_1);

void FUN_0046f700(int param_1, int param_2)
{
    unsigned int uVar1;
    unsigned int uVar2;

    uVar1 = mouse_x;
    uVar2 = mouse_y;
    if (param_2 + 1 == DAT_00717ca4) {
        DAT_00717ca4 = param_1;
    }
    while (((&DAT_006e575c)[DAT_00717ca4 * 0x40] & 1) == 1) {
        DAT_00717ca4 = DAT_00717ca4 + 1;
        if (param_2 + 1 == DAT_00717ca4) {
            DAT_00717ca4 = param_1;
        }
    }
    panel_control = DAT_00717ca4;
    mouse_x = panel_controls[DAT_00717ca4].left + 2;
    mouse_y = panel_controls[DAT_00717ca4].top + 2;
    FUN_0046f430(DAT_00717ca4);
    mouse_x = uVar1;
    mouse_y = uVar2;
}
