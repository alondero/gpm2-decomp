// MATCH: exact
// Oracle function at virtual address 0x00472080.

extern short page_context;
extern int page_choice_1;
extern int active_control;
extern char DAT_00717d58;
extern char DAT_00717d5c;
int advance_game(char param_1);
int show_page(unsigned int param_1);
int FUN_00450380(int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6);
int icon_bar_action(void);
int FUN_004707d0(void);
int next_event(void);

void finance_page_action(void)
{
    switch (active_control) {
    case 0:
        if (page_context != 10) {
            advance_game(0);
        }
        break;
    case 1:
        if (page_context == 10) {
            next_event();
        }
        else {
            FUN_004707d0();
        }
        break;
    case 2:
        page_choice_1 = 1 - page_choice_1;
        if (page_choice_1 != 0) {
            FUN_00450380(2, &DAT_00717d58, 0x6f, 0, 3, 0, 0);
        }
        else {
            FUN_00450380(2, &DAT_00717d5c, 0x6f, 0, 5, 0, 0);
        }
        show_page(0);
        break;
    default:
        icon_bar_action();
        break;
    }
}
