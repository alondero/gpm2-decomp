// MATCH: exact
// Oracle function at virtual address 0x00469d60.

extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned int active_control;
int advance_game(char param_1);
int show_main_page(void);
int FUN_004158a0(void);
int icon_bar_action(void);
int FUN_00469e30(void);
int FUN_004d0100(void);

void FUN_00469d60(void)
{
    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        show_main_page();
        break;
    case 2:
        FUN_004d0100();
        break;
    case 3:
    case 4:
    case 5:
        page_choice_2 = active_control - 3;
        page_choice_3 = page_choice_2;
        FUN_004158a0();
        break;
    case 6:
    case 7:
    case 8:
        page_choice_2 = active_control - 6;
        page_choice_3 = page_choice_2;
        FUN_00469e30();
        break;
    default:
        icon_bar_action();
        break;
    }
}
