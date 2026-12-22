// MATCH: exact
// Oracle function at virtual address 0x00446e70.

#include "team.h"

extern int page_choice_1;
extern int panel_y;
extern int panel_x;
extern int panel_control;
int close_panel(unsigned char param_1);
int show_main_page(void);
int show_career_options_page(void);
int FUN_0043c3a0(void);
int FUN_00446ac0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int FUN_00446d90(int param_1);

void scenarios_panel_action(void)
{
    int old;

    switch (panel_control) {
    case 0:
        teams[0].scenario = (char)(page_choice_1 + 1);
        close_panel(4);
        FUN_0043c3a0();
        show_main_page();
        break;
    case 1:
        close_panel(4);
        show_career_options_page();
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        if (panel_control - 2 != page_choice_1) {
            old = page_choice_1;
            page_choice_1 = panel_control - 2;
            FUN_00446ac0(panel_x + 0x14, old * 0x23 + panel_y + 0x37, 3, 0, 1, old, 1);
            FUN_00446ac0(panel_x + 0x14, page_choice_1 * 0x23 + panel_y + 0x37, 3, 1, 1, page_choice_1,
                1);
            FUN_00446d90(1);
        }
        break;
    case 7:
        panel_control = page_choice_1 + 2;
        panel_control++;
        if (6 < panel_control) {
            panel_control = 2;
        }
        scenarios_panel_action();
        break;
    }
}
