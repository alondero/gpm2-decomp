// MATCH: exact
// Oracle function at virtual address 0x0044f7b0.

#include "control.h"

extern unsigned int DAT_00690a00;
extern int (*DAT_00695f04)();
extern int DAT_006973c0;
extern unsigned int pressed_key;
extern int control_count;
extern int active_control;
extern unsigned int DAT_00717618;
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0044fce0(void);
int FUN_0044fd80(int param_1);

void FUN_0044f7b0(void)
{
    int iVar2;
    int iVar1;

    iVar2 = FUN_0044fce0();
    if ((active_control < (control_count + 0)) && (page_controls[active_control].type == 10)) {
        if (((iVar2 + 0) < control_count) && (page_controls[iVar2].type != 10)) {
            iVar1 = FUN_0044fd80(iVar2 + 1);
            if (((iVar1 != 9999) && (control_count > (iVar1 + 0))) &&
                (100 < page_controls[iVar1].value)) {
            }
        }
        if ((iVar2 + 0) != active_control) {
            DAT_006973c0 = 3;
            (*DAT_00695f04)();
            active_control = 9999;
            return;
        }
    }
    if ((control_count + 0) < active_control) {
        if (((iVar2 + 0) < control_count) && (page_controls[iVar2].type != 10)) {
            iVar1 = FUN_0044fd80(iVar2 + 1);
            if (((iVar1 != 9999) && (control_count > (iVar1 + 0))) &&
                (100 < page_controls[iVar1].value)) {
            }
        }
        if (((iVar2 + 0 < control_count) && ((DAT_00690a00 & 0x10) != 0)) &&
            (page_controls[iVar2].type == 10)) {
            if ((DAT_006973c0 == 3) || (DAT_006973c0 == 0)) {
                DAT_006973c0 = 1;
            }
            else {
                DAT_006973c0 = 2;
            }
            active_control = iVar2;
            (*DAT_00695f04)();
            return;
        }
    }
    if ((pressed_key != 0) || (active_control == 9999)) {
    }
    else {
        if (iVar2 + 0 == active_control) {
            if (page_controls[active_control].type == 9) {
                DAT_00690a00 |= 2;
                DAT_00690a00 &= 0xfe;
                (*DAT_00695f04)();
            }
            else if (DAT_00717618 != 0x40) {
                DAT_00717618 = 0x40;
                FUN_0044eb90(active_control, DAT_00717618);
            }
        }
        else if (DAT_00717618 != 0) {
            DAT_00717618 = 0;
            FUN_0044eb90(active_control, DAT_00717618);
        }
    }
}
