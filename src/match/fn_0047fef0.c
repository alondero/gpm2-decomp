// MATCH: exact
// Oracle function at virtual address 0x0047fef0.

extern unsigned int DAT_0067dc3c;
extern unsigned int page_choice_2;
extern unsigned int active_control;
int advance_game(char param_1);
int show_main_page(void);
int show_page(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_0044fe90(int param_1, int param_2);
int icon_bar_action(void);
int FUN_0047bb50(void);
int FUN_0047e8e0(void);

void FUN_0047fef0(void)
{
    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        if (DAT_0067dc3c == 1) {
            FUN_0047e8e0();
        }
        else {
            show_main_page();
        }
        break;
    case 4:
        FUN_0047bb50();
        break;
    case 2:
        page_choice_2 = page_choice_2 + 10;
        if (page_choice_2 + 10 >= 0x16) {
            FUN_0044fe20(active_control, 0);
        }
        FUN_0044fe90(3, 0);
        show_page(0);
        break;
    case 3:
        page_choice_2 = page_choice_2 - 10;
        if ((int)(page_choice_2 - 10) < 0) {
            FUN_0044fe20(active_control, 0);
        }
        FUN_0044fe90(2, 0);
        show_page(0);
        break;
    default:
        icon_bar_action();
        break;
    }
}
