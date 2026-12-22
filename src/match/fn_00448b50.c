// MATCH: exact
// Oracle function at virtual address 0x00448b50.

#include "control.h"

extern char DAT_0069c8b0;
extern int DAT_0069c8bc;
extern unsigned char DAT_0069c8cd;
extern char DAT_0069c93e;
extern unsigned short DAT_0069c944;
extern short DAT_0069c946;
extern char DAT_0069c948;
extern char drop_down_menu;
extern char panel_pictures;
extern char ui_mode;
extern int panel_flags;
extern int panel_control;
extern char DAT_00716850;
extern char DAT_00717378;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int show_panel(unsigned char flags);
int close_panel(unsigned char flags);
int FUN_00407420(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int draw_drop_down_panel(void);
int drop_down_panel_action(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void show_drop_down_panel(int control, unsigned char param_2, unsigned int param_3)
{
    int i;
    int the_width;
    int loop_l;
    int j;
    int the_dead;

    loop_l = 0;
    i = page_controls[control].left;
    j = page_controls[control].top;
    the_width = page_controls[control].right - i;
    DAT_0069c8cd = 0;
    if (ui_mode == '\n') {
        i = panel_controls[control].left;
        j = panel_controls[control].top;
        the_width = panel_controls[control].right - i;
        if (panel_controls[control].bottom - panel_controls[control].top == 0x20) {
            DAT_0069c8cd = 1;
        }
        close_panel(4);
    }
    else if (page_controls[control].bottom - page_controls[control].top ==
        0x20) {
        DAT_0069c8cd = 1;
    }
    drop_down_menu = param_2;
    DAT_0069c93e = 0xff;
    the_dead = 0x12f0;
    DAT_0069c948 = 1;
    DAT_0069c8b0 = 0;
    DAT_0069c8bc = param_3;
    if (DAT_0069c8cd == 1) {
        draw_shadowed_picture(0x15, i, j, 0x20, 0x20, &panel_pictures);
        show_area(i, j, 0x20, 0x20);
    }
    open_panel(&DAT_00717378, 0, 0, 1, draw_drop_down_panel, drop_down_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_flags = panel_flags | 0x20;
    panel_flags = panel_flags | 4;
    DAT_0069c944 = (unsigned short)i;
    if (DAT_0069c8cd == 1) {
        DAT_0069c946 = (short)0x1c + j;
        j = j - 4;
    }
    else {
        DAT_0069c946 = (short)(j + 0x14);
        j = j - 0xc;
    }
    for (; loop_l < (int)(unsigned int)*(unsigned short *)(&DAT_00716850 + (unsigned int)param_2 * 2);
        loop_l = loop_l + 1) {
        FUN_00407420(loop_l, DAT_0069c944 - 0x10, j, the_width, 0x10);
        j = j + 0x10;
    }
    FUN_00407420(0xffffffff, 0, 0, 0x280, 0x1cc);
    show_panel(0);
    panel_control = (unsigned int)*(unsigned short *)(&DAT_00716850 + (unsigned int)param_2 * 2);
}
