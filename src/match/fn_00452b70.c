// MATCH: exact
// Oracle function at virtual address 0x00452b70.

#include "team.h"

extern unsigned int DAT_0068040c;
extern unsigned int page_choice_2;
extern unsigned int DAT_006e8b04;
extern unsigned int panel_control;
int close_panel(unsigned char param_1);
int show_page(unsigned int param_1);
int FUN_00452f10(unsigned int param_1, int param_2);

void FUN_00452b70(void)
{
    struct {
        int loop;
        int old;
    } f;

    switch(panel_control) {
    case 1:
        DAT_006e8b04 = DAT_0068040c;
        close_panel(0);
        break;
    case 0:
        close_panel(0);
        page_choice_2 = DAT_006e8b04;
        page_choice_2 = -1;
        for (f.loop = 0; f.loop < 0xd; f.loop = f.loop + 1) {
            if (((unsigned int)teams[f.loop].engine == DAT_006e8b04) &&
                ((unsigned int)teams[f.loop].control != 2)) {
                page_choice_2 = f.loop;
                break;
            }
        }
        show_page(0);
        break;
    default:
        f.old = DAT_006e8b04;
        DAT_006e8b04 = panel_control - 2;
        FUN_00452f10(f.old, 1);
        FUN_00452f10(DAT_006e8b04, 1);
        break;
    }
}
