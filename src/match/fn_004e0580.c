// MATCH: exact
// Oracle function at virtual address 0x004e0580.

#include "team.h"

extern int page_choice_1;
extern int active_control;
int advance_game(char param_1);
int show_page(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_0044fe90(int param_1, int param_2);
int icon_bar_action(void);
int FUN_004d71a0(void);

void FUN_004e0580(void)
{
    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        FUN_004d71a0();
        break;
    case 2:
        if (teams[0].field_774 != 0) {
            page_choice_1 = page_choice_1 + 1;
            if (page_choice_1 == 3) {
                FUN_0044fe20(2, 0);
            }
            FUN_0044fe90(3, 0);
        }
        else {
            page_choice_1 = page_choice_1 + 1;
            if (page_choice_1 == 2) {
                FUN_0044fe20(2, 0);
            }
            FUN_0044fe90(3, 0);
        }
        show_page(0);
        break;
    case 3:
        page_choice_1 = page_choice_1 - 1;
        if (page_choice_1 == 0) {
            FUN_0044fe20(3, 0);
        }
        FUN_0044fe90(2, 0);
        show_page(0);
        break;
    default:
        icon_bar_action();
        break;
    }
}
