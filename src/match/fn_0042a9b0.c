// MATCH: exact
// Oracle function at virtual address 0x0042a9b0.

#include "control.h"

extern unsigned int page_choice_1;
extern unsigned int DAT_006b7428;
extern unsigned int DAT_006b7580;
extern unsigned int page_subject;
extern unsigned int panel_control;
int close_panel(unsigned char flags);
int show_pick_driver_to_hire_panel(void);
int FUN_00416e90(void);
int FUN_0042a4c0(int control, int redraw);
int FUN_0042a680(int redraw);

void FUN_0042a9b0(void)
{
    int control;

    switch (panel_control) {
    case 0:
        close_panel(4);
        show_pick_driver_to_hire_panel();
        break;
    case 1:
        close_panel(4);
        page_choice_1 = 0x4e;
        page_subject = 0xe;
        DAT_006b7428 = panel_controls[DAT_006b7580].value;
        page_choice_1 = DAT_006b7428;
        FUN_00416e90();
        break;
    default:
        control = DAT_006b7580;
        DAT_006b7580 = panel_control;
        FUN_0042a4c0(control, 1);
        FUN_0042a4c0(DAT_006b7580, 1);
        FUN_0042a680(1);
        break;
    }
}
