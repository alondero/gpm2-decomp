// MATCH: exact
// Oracle function at virtual address 0x004ea670.

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int team_bar_shown;
extern unsigned int active_control;
extern unsigned char DAT_0071b0e4;
extern unsigned char DAT_0071b0e8;
int advance_game(char param_1);
int show_page(unsigned int param_1);
int dim_control(int param_1, int param_2);
int undim_control(int param_1, int param_2);
int FUN_00450380(int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6);
int icon_bar_action(void);
int FUN_004e8400(void);

void drivers_points_page_action(void)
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
        page_choice_1 = 1 - page_choice_1;
        if (page_choice_1 != 0) {
            FUN_00450380(2, &DAT_0071b0e4, 0x70, 0, 0xf, 0, 0);
        }
        else {
            FUN_00450380(2, &DAT_0071b0e8, 0x70, 0, 0xd, 0, 0);
        }
        show_page(0);
        break;
    case 3:
        page_choice_2 = 0x10;
        undim_control(4, 0);
        dim_control(3, 0);
        show_page(0);
        break;
    case 4:
        page_choice_2 = 0;
        undim_control(3, 0);
        dim_control(4, 0);
        show_page(0);
        break;
    default:
        icon_bar_action();
        break;
    }
}
