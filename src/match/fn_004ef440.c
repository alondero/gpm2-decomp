// MATCH: exact
// Oracle function at virtual address 0x004ef440.

extern short page_context;
extern int page_choice_1;
extern unsigned short game_options;
extern char DAT_006be750;
extern short player_team;
extern char DAT_0071b298;
int no_key_action(void);
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int add_icon_bar(void);
int show_advice_panel(int param_1);
int draw_spares_contract_page(void);
int spares_contract_page_action(void);

void show_spares_contract_page(void)
{
    int local_8;

    page_choice_1 = (int)player_team;
    if (page_context == 10) {
        open_page(draw_spares_contract_page, spares_contract_page_action, no_key_action);
    }
    else {
        open_page(draw_spares_contract_page, spares_contract_page_action, ignore_key);
    }
    add_control(0, &DAT_0071b298, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
        add_control(local_8, &DAT_006be750 + local_8 * 0x24, 0x1c, local_8 * 0x26 + 0x58, 5, 0, 0, 0, 0);
    }
    if (page_context == 10) {
        disable_control(0);
    }
    else {
        add_icon_bar();
    }
    show_page(0);
    if ((game_options & 8) != 0) {
        show_advice_panel(0x1a);
    }
}
