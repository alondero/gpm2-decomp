// MATCH: exact
// Oracle function at virtual address 0x0047c680.

extern unsigned int page_choice_3;
extern unsigned int DAT_00718150;
extern unsigned int DAT_007181a0;
extern unsigned char DAT_00718690;
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e9c0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_page(unsigned int param_1);
int add_icon_bar(void);
int FUN_0047c780(void);
int draw_merchandise_page(void);
int merchandise_page_action(void);
int show_advice_panel(int param_1);

void show_merchandise_page(void)
{
    int local_8;

    local_8 = 0;
    page_choice_3 = 0xffffffff;
    open_page(draw_merchandise_page, merchandise_page_action, ignore_key);
    add_control(0, &DAT_00718690, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (; local_8 < 0x14; local_8 = local_8 + 1) {
        FUN_0044e9c0(local_8, (&DAT_00718150)[local_8] - 8, (&DAT_007181a0)[local_8] - 8, 0x30, 0x30);
    }
    FUN_0047c780();
    for (local_8 = 0; local_8 < 0x14; local_8 = local_8 + 1) {
        FUN_0044e9c0(local_8, 0x14, local_8 * 0x10 + 0x50, 0xf5, 0x10);
    }
    add_icon_bar();
    show_page(0);
    show_advice_panel(0x1c);
}
