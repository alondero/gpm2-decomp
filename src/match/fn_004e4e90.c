// MATCH: exact
// Oracle function at virtual address 0x004e4e90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_005beb80;
extern short page_context;
extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern char team_bar_shown;
extern int control_count;
extern char DAT_0071aba8;
extern char DAT_0071abac;
extern char s_cfghots_edy_0071ab9c[];
extern char s_contcanc_edy_0071ab8c[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
unsigned int load_file_block(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int no_key_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int add_icon_bar(void);
int FUN_004b3d40(int param_1);
int draw_high_scores_page(void);
int high_scores_page_action(void);
int FUN_004e5490(void);

void show_high_scores_page(void)
{
    if (page_context != 0) {
        control_pictures = page_button_pictures;
        FUN_004b3d40((int)player_team);
        load_file(s_contcanc_edy_0071ab8c, control_pictures, 0x14a0);
    }
    load_file_block(s_cfghots_edy_0071ab9c, control_pictures + 0x14a0, 0x14a0, 2);
    FUN_004e5490();
    open_page((void *)draw_high_scores_page, (void *)high_scores_page_action, (void *)no_key_action);
    add_control(0, &DAT_0071aba8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, &DAT_0071abac, 500, 0x199, 0, 0x401b, 0, 3, 0);
    if (DAT_005beb80 == 0) {
        disable_control(control_count - 1);
    }
    if (page_context == 0) {
        add_icon_bar();
    }
    show_page(0);
    (*(unsigned char *)((char *)&team_bar_shown + 0)) = 0;
}
