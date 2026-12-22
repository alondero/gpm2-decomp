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
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int add_icon_bar(void);
int show_advice_panel(int advice);
int draw_tyre_contract_page(void);
int tyre_contract_page_action(void);
unsigned int compare_unsigned(unsigned int *param_1, unsigned int *param_2);
int qsort();

void show_tyre_contract_page(void)
{
    int i;
    unsigned char abStack_24 [30];
    int this_y;

    for (i = 0; i < 5; i = i + 1) {
        abStack_24[i * 6 + 4] = (unsigned char)i;
        *(int *)(abStack_24 + i * 6) = 10 - *(short *)(&DAT_006bec2e + i * 0x24);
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
    this_y = 0x56;
    for (i = 0; i < 5; i = i + 1) {
        add_control(abStack_24[i * 6 + 4], &DAT_006bec10 + (unsigned int)abStack_24[i * 6 + 4] * 0x24, 0x1b
            , this_y, 5, 0, 0, 0, 0);
        this_y = this_y + 0x26;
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
