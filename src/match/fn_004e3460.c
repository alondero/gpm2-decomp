// MATCH: exact
// Oracle function at virtual address 0x004e3460.

extern int page_choice_1;
extern short player_team;
extern char DAT_0071aaa0;
extern char DAT_0071aaa4;
extern char DAT_0071aaa8;
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int add_icon_bar(void);
int draw_personnel_summary_page(void);
int personnel_summary_page_action(void);

void show_personnel_summary_page(void)
{
    page_choice_1 = (int)player_team;
    open_page(draw_personnel_summary_page, personnel_summary_page_action, ignore_key);
    add_control(0, &DAT_0071aaa0, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, &DAT_0071aaa4, 500, 0x199, 0, 0x4027, 0, 5, 0);
    add_control(0, &DAT_0071aaa8, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
    add_icon_bar();
    show_page(0);
}
