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
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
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
