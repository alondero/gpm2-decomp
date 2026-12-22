// MATCH: exact
// Oracle function at virtual address 0x0044f7b0.

#include "control.h"

extern unsigned int page_flags;
extern int (*page_handler)();
extern int page_event;
extern unsigned int pressed_key;
extern int control_count;
extern int active_control;
extern unsigned int DAT_00717618;
int draw_control(int param_1, unsigned int param_2);
int control_under_mouse(void);
int FUN_0044fd80(int param_1);

void FUN_0044f7b0(void)
{
    int iVar2;
    int iVar1;

    iVar2 = control_under_mouse();
    if ((active_control < (control_count + 0)) && (page_controls[active_control].type == 10)) {
        if (((iVar2 + 0) < control_count) && (page_controls[iVar2].type != 10)) {
            iVar1 = FUN_0044fd80(iVar2 + 1);
            if (((iVar1 != 9999) && (control_count > (iVar1 + 0))) &&
                (100 < page_controls[iVar1].value)) {
            }
        }
        if ((iVar2 + 0) != active_control) {
            page_event = 3;
            (*page_handler)();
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
        if (((iVar2 + 0 < control_count) && ((page_flags & 0x10) != 0)) &&
            (page_controls[iVar2].type == 10)) {
            if ((page_event == 3) || (page_event == 0)) {
                page_event = 1;
            }
            else {
                page_event = 2;
            }
            active_control = iVar2;
            (*page_handler)();
            return;
        }
    }
    if ((pressed_key != 0) || (active_control == 9999)) {
    }
    else {
        if (iVar2 + 0 == active_control) {
            if (page_controls[active_control].type == 9) {
                page_flags |= 2;
                page_flags &= 0xfe;
                (*page_handler)();
            }
            else if (DAT_00717618 != 0x40) {
                DAT_00717618 = 0x40;
                draw_control(active_control, DAT_00717618);
            }
        }
        else if (DAT_00717618 != 0) {
            DAT_00717618 = 0;
            draw_control(active_control, DAT_00717618);
        }
    }
}
