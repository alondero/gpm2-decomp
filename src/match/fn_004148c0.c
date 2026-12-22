// MATCH: exact
// Oracle function at virtual address 0x004148c0.

#include "team.h"

extern short page_context;
extern unsigned int page_choice_2;
extern unsigned int page_subject;
extern unsigned int active_control;
int advance_game(char key);
int leave_staff_pages(void);
int FUN_004148b0(void);
int show_driver_options_panel(void);
int show_pick_driver_to_view_panel(void);
int set_team_drivers_buttons(void);
int show_page(unsigned int flags);
int show_contract_expired_panel(void);

void team_drivers_page_action(void)
{
    int bVar1;

    bVar1 = 1;
    switch(active_control) {
    case 0:
        bVar1 = 0;
        if (page_context == 10) {
        }
        else {
            advance_game(0);
        }
        break;
    case 1:
        do {
            page_subject++;

            if (page_subject == 0xd) {
                page_subject = 0;
            }
        } while (teams[page_subject].control == 2);
        FUN_004148b0();
        set_team_drivers_buttons();
        break;
    case 2:
        bVar1 = 0;
        show_pick_driver_to_view_panel();
        break;
    case 3:
        if (page_context == 10) {
            show_contract_expired_panel();
        }
        else {
            leave_staff_pages();
        }
        bVar1 = 0;
        break;
    case 4:
    case 5:
    case 6:
        page_choice_2 = active_control - 4;
        show_driver_options_panel();
        bVar1 = 0;
        break;
    }
    if (bVar1 == 1) {
        show_page(0);
    }
}
