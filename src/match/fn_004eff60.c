// MATCH: exact
// Oracle function at virtual address 0x004eff60.

extern short page_context;
extern int page_choice_1;
extern char DAT_006bec10;
extern char DAT_006bec2e;
extern short player_team;
extern char DAT_0071b2a4;
int no_key_action(void);
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int add_icon_bar(void);
int show_advice_panel(int param_1);
int draw_tyre_contract_page(void);
int tyre_contract_page_action(void);
unsigned int compare_unsigned(unsigned int *param_1, unsigned int *param_2);
int qsort();

void show_tyre_contract_page(void)
{
    int local_2c;
    unsigned char abStack_24 [30];
    int local_8;

    for (local_2c = 0; local_2c < 5; local_2c = local_2c + 1) {
        abStack_24[local_2c * 6 + 4] = (unsigned char)local_2c;
        *(int *)(abStack_24 + local_2c * 6) = 10 - *(short *)(&DAT_006bec2e + local_2c * 0x24);
    }
    qsort(abStack_24, 5, 6, compare_unsigned);
    page_choice_1 = (int)player_team;
    if (page_context == 10) {
        open_page(draw_tyre_contract_page, tyre_contract_page_action, no_key_action);
    }
    else {
        open_page(draw_tyre_contract_page, tyre_contract_page_action, ignore_key);
    }
    add_control(0, &DAT_0071b2a4, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    local_8 = 0x56;
    for (local_2c = 0; local_2c < 5; local_2c = local_2c + 1) {
        add_control(abStack_24[local_2c * 6 + 4], &DAT_006bec10 + (unsigned int)abStack_24[local_2c * 6 + 4] * 0x24, 0x1b
            , local_8, 5, 0, 0, 0, 0);
        local_8 = local_8 + 0x26;
    }
    if (page_context == 10) {
        disable_control(0);
    }
    else {
        add_icon_bar();
    }
    show_page(0);
    show_advice_panel(0x19);
}
