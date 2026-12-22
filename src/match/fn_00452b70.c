// MATCH: exact
// Oracle function at virtual address 0x00452b70.

#include "team.h"

extern unsigned int DAT_0068040c;
extern unsigned int page_choice_2;
extern unsigned int page_subject;
extern unsigned int panel_control;
int close_panel(unsigned char flags);
int show_page(unsigned int flags);
int FUN_00452f10(unsigned int engine, int redraw);

void engine_suppliers_panel_action(void)
{
    int the_loop;
    int old_3;

    switch(panel_control) {
    case 1:
        page_subject = DAT_0068040c;
        close_panel(0);
        break;
    case 0:
        close_panel(0);
        page_choice_2 = page_subject;
        page_choice_2 = -1;
        for (the_loop = 0; the_loop < 0xd; the_loop = the_loop + 1) {
            if (((unsigned int)teams[the_loop].engine == page_subject) &&
                ((unsigned int)teams[the_loop].control != 2)) {
                page_choice_2 = the_loop;
                break;
            }
        }
        show_page(0);
        break;
    default:
        old_3 = page_subject;
        page_subject = panel_control - 2;
        FUN_00452f10(old_3, 1);
        FUN_00452f10(page_subject, 1);
        break;
    }
}
