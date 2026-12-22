// MATCH: exact
// Oracle function at virtual address 0x0046f7d0.

#include "control.h"

extern unsigned char DAT_00692fac;
extern int mouse_x;
extern int mouse_y;
extern int pressed_key;
extern int active_control;
extern int DAT_00717ca4;
int FUN_0046f490(int param_1);

void FUN_0046f7d0(int param_1, int param_2)
{
    unsigned int uVar1;
    unsigned int uVar2;

    uVar1 = mouse_x;
    uVar2 = mouse_y;
    if (param_2 + 1 == DAT_00717ca4) {
        DAT_00717ca4 = param_1;
    }
    while (((&DAT_00692fac)[DAT_00717ca4 * 0x40] & 1) == 1) {
        DAT_00717ca4 = DAT_00717ca4 + 1;
        if (param_2 + 1 == DAT_00717ca4) {
            DAT_00717ca4 = param_1;
        }
    }
    active_control = DAT_00717ca4;
    mouse_x = page_controls[DAT_00717ca4].left + 2;
    mouse_y = page_controls[DAT_00717ca4].top + 2;
    FUN_0046f490(DAT_00717ca4);
    mouse_x = uVar1;
    mouse_y = uVar2;
    active_control = 9999;
    pressed_key = 0;
}
