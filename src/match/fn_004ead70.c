// MATCH: exact
// Oracle function at virtual address 0x004ead70.

extern int page_choice_1;
extern unsigned char season_number;
extern int team_bar_shown;
extern int active_control;
int advance_game(char param_1);
int show_page(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_0044fe90(int param_1, int param_2);
int icon_bar_action(void);
int FUN_004e4e90(void);
int FUN_004e8400(void);

void FUN_004ead70(void)
{
    switch(active_control) {
    case 0:
        if (team_bar_shown != 0) {
            advance_game(0);
        }
        break;
    case 1:
        FUN_004e8400();
        break;
    case 2:
        FUN_004e4e90();
        break;
    case 3:
        page_choice_1 = page_choice_1 + 0x10;
        if ((int)(season_number - 1) <= page_choice_1) {
            page_choice_1 = season_number - 1;
            FUN_0044fe20(3, 0);
        }
        FUN_0044fe90(4, 0);
        show_page(0);
        break;
    case 4:
        page_choice_1 = page_choice_1 - 0x10;
        if (page_choice_1 <= 0) {
            FUN_0044fe20(4, 0);
            page_choice_1 = 0;
        }
        FUN_0044fe90(3, 0);
        show_page(0);
        break;
    default:
        icon_bar_action();
        break;
    }
}
