// MATCH: exact
// Oracle function at virtual address 0x004d7290.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char mail_count;
extern short player_team;
extern char DAT_00705cf0;
extern char DAT_0071a840;
extern char DAT_0071a844;
extern char s_handfont_edy_0071a830[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int add_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int add_icon_bar(void);
int draw_mail_list_page(void);
int mail_list_page_action(void);
int FUN_004d77a0(void);

void show_mail_list_page(void)
{
    int local_8;

    local_8 = 1;
    load_file(s_handfont_edy_0071a830, &DAT_00705cf0, 0xe000);
    FUN_004d77a0();
    open_page(draw_mail_list_page, mail_list_page_action, ignore_key);
    add_control(0, &DAT_0071a840, 0x23a, 0x167, 0, 0x402e, 0, 7, 0);
    add_control(0, &DAT_0071a844, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (; local_8 < 0xf; local_8 = local_8 + 1) {
        add_hotspot(0, 0x48, local_8 * 0x10 + 0x50, 0x181, 0x10);
    }
    if (*(short *)(&mail_count + player_team * 2) == 0) {
        disable_control(1);
    }
    add_icon_bar();
    show_page(0);
}
