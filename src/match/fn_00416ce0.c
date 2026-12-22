// MATCH: exact
// Oracle function at virtual address 0x00416ce0.

#include "control.h"

extern int network_mode;
extern unsigned char DAT_006b756c;
extern int page_subject;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int close_panel(unsigned char param_1);
int FUN_004148b0(void);
int FUN_00416b90(int param_1, int param_2);
int FUN_00416e20(void);
int show_page(unsigned int param_1);

void pick_driver_to_view_panel_action(void)
{
    unsigned int local_8;

    switch (panel_control) {
    case 0:
        close_panel(0);
        FUN_004148b0();
        FUN_00416e20();
        show_page(0);
        break;
    case 1:
        close_panel(0);
        page_subject = (unsigned int)DAT_006b756c;
        if (network_mode != 0) {
            show_page(0);
        }
        break;
    default:
        if (ui_mode == '\n') {
            local_8 = panel_controls[panel_control].value;
        }
        else {
            local_8 = page_controls[active_control].value;
        }
        if (page_subject != local_8) {
            FUN_00416b90(page_subject, 0);
            if (ui_mode == '\n') {
                page_subject = panel_controls[panel_control].value;
            }
            else {
                page_subject = page_controls[active_control].value;
            }
            FUN_00416b90(page_subject, 1);
        }
        break;
    }
}
