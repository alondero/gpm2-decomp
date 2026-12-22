// MATCH: exact
// Oracle function at virtual address 0x004e7900.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_005bb144;
extern short page_context;
extern int page_choice_1;
extern int control_pictures;
extern int page_button_pictures;
extern char DAT_0071af8c;
extern char DAT_0071af90;
extern char DAT_0071af94;
extern char s_general_edy_0071af80[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int disable_control(int control);
int FUN_004508d0(void);
int random_music(void);
int FUN_004e7a80(void);
int draw_news_page(void);
int news_page_action(void);

void show_news_page(int param_1, int param_2)
{
    DAT_005bb144 = param_2;
    if (page_context != 10) {
        random_music();
    }
    page_choice_1 = param_1;
    control_pictures = page_button_pictures;
    load_file(s_general_edy_0071af80, control_pictures, 0x3de0);
    open_page(draw_news_page, news_page_action, FUN_004e7a80);
    add_control(1, &DAT_0071af8c, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    if (1 < *(short *)(DAT_005bb144 + 0x3660)) {
        add_control(2, &DAT_0071af90, 500, 0x199, 0, 0x4027, 0, 5, 0);
        add_control(3, &DAT_0071af94, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
        add_hotspot(4, 0x82, 0x28, 10, 10);
        if (param_1 == 0) {
            dim_control(3, 0);
        }
        else if (*(short *)(DAT_005bb144 + 0x3660) - 1 <= param_1) {
            dim_control(2, 0);
        }
    }
    add_hotspot(5, 10, 0x1b8, 10, 10);
    if (page_context != 10) {
        FUN_004508d0();
    }
    disable_control(0);
    show_page(0);
}
