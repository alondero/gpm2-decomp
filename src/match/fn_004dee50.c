// MATCH: exact
// Oracle function at virtual address 0x004dee50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern unsigned int page_choice_1;
extern unsigned char season_number;
extern int control_pictures;
extern int control_count;
extern unsigned char DAT_0071a8e8;
extern unsigned char DAT_0071a8ec;
extern unsigned char DAT_0071a8f0;
extern unsigned char DAT_0071a8f4;
extern char s_achieve_edy_0071a8d0[];
extern char s_ptspos_edy_0071a8dc[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int dim_control(int param_1, int param_2);
int draw_achievement_page(void);
int achievement_page_action(void);

void show_achievement_page(void)
{
    load_file(s_achieve_edy_0071a8d0, control_pictures, 0x5280);
    load_file(s_ptspos_edy_0071a8dc, control_pictures + 0x5280, 0x2940);
    page_choice_1 = season_number - 1;
    if (page_context == 10) {
        page_choice_1 = page_choice_1 + 1;
    }
    open_page(draw_achievement_page, achievement_page_action, no_key_action);
    add_control(0, &DAT_0071a8e8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    add_control(0, &DAT_0071a8ec, 0x23a, 0x167, 0, 0x67, 0, 7, 0);
    if (1 < season_number) {
        add_control(0, &DAT_0071a8f0, 500, 0x199, 0, 0x4027, 0, 5, 0);
        add_control(0, &DAT_0071a8f4, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
        dim_control(control_count - 2, 0);
    }
    show_page(0);
}
