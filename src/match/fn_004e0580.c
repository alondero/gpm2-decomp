// MATCH: exact
// Oracle function at virtual address 0x004e0580.

#include "team.h"

extern int page_choice_1;
extern int active_control;
int advance_game(char param_1);
int show_page(unsigned int param_1);
int dim_control(int param_1, int param_2);
int undim_control(int param_1, int param_2);
int icon_bar_action(void);
int FUN_004d71a0(void);

void rules_page_action(void)
{
    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        FUN_004d71a0();
        break;
    case 2:
        if (teams[0].scenario != 0) {
            page_choice_1 = page_choice_1 + 1;
            if (page_choice_1 == 3) {
                dim_control(2, 0);
            }
            undim_control(3, 0);
        }
        else {
            page_choice_1 = page_choice_1 + 1;
            if (page_choice_1 == 2) {
                dim_control(2, 0);
            }
            undim_control(3, 0);
        }
        show_page(0);
        break;
    case 3:
        page_choice_1 = page_choice_1 - 1;
        if (page_choice_1 == 0) {
            dim_control(3, 0);
        }
        undim_control(2, 0);
        show_page(0);
        break;
    default:
        icon_bar_action();
        break;
    }
}
