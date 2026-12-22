// MATCH: exact
// Oracle function at virtual address 0x00445730.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern unsigned int panel_flags;
extern unsigned char DAT_007172c4;
extern unsigned char DAT_007172c8;
extern unsigned char DAT_007172cc;
extern char s_abort_edy_007172b8[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int add_panel_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_panel(unsigned char param_1);
int draw_swap_drivers_panel(void);
int swap_drivers_panel_action(void);
int disable_control(int param_1);

void show_swap_drivers_panel(void)
{
    struct {
        char *title_format;
        int loop;
        int top;
        int saved_type;
        int saved_control;
        int right;
        unsigned char *out;
    } frame;

    frame.loop = 0;
    frame.top = 0x7d;
    frame.right = frame.top + 0xd2;
    frame.out = (unsigned char *)scratch_buffer;
    page_choice_1 = 0;
    page_choice_2 = 0xffffffff;
    page_choice_3 = 0xffffffff;
    for (; frame.loop < 0x4e; frame.loop = frame.loop + 1) {
        *frame.out = drivers[frame.loop].team;
        frame.out = frame.out + 1;
        *frame.out = drivers[frame.loop].seat;
        frame.out = frame.out + 1;
    }
    control_pictures = page_button_pictures;
    load_file(s_abort_edy_007172b8, control_pictures, 0x3de0);
    LoadStringA(app_instance, 0x1249, &text_buffer, 0xff);
    frame.title_format = &text_buffer;
    open_panel(frame.title_format, 0x260, 0x168, 0, draw_swap_drivers_panel, swap_drivers_panel_action);
    panel_x = 0xf;
    panel_y = 0x22;
    panel_flags = panel_flags | 0x20;
    frame.saved_control = panel_x;
    frame.saved_type = panel_y;
    panel_y = 0;
    panel_x = panel_y;
    add_panel_control(0, &DAT_007172c4, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_panel_control(0, &DAT_007172c8, 500, 0x199, 2, 0x401b, 1, 3, 0);
    add_panel_control(0, &DAT_007172cc, 0x1ae, 0x199, 2, 0x61, 1, 5, 0);
    panel_x = frame.saved_control;
    panel_y = frame.saved_type;
    page_choice_2 = 0;
    page_choice_3 = 0;
    add_panel_area(1, 0xbe, frame.top, 0x145, frame.right);
    add_panel_area(2, 0x14a, frame.top, 0x1d1, frame.right);
    add_panel_area(3, 0x1d6, frame.top, 0x24a, frame.right);
    disable_control(2);
    show_panel(0);
}
