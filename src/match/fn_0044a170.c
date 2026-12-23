// MATCH: exact
// Oracle function at virtual address 0x0044a170.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern int unused_0;
extern int unused_1;
extern unsigned int toolbar_menu_first_picture;
extern int toolbar_menu_width;
extern unsigned int toolbar_menu_control;
extern unsigned int menu_chosen_call;
extern unsigned char drop_down_is_from_icon;
extern unsigned int toolbar_menu_was_pressed;
extern unsigned char menu_row;
extern unsigned short menu_left;
extern unsigned short menu_top;
extern unsigned char toolbar_menu_was_entered;
extern unsigned char drop_down_menu;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_flags;
extern unsigned int panel_control;
extern unsigned char toolbar_menu_lines;
extern unsigned char toolbar_menu_strings;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_hotspot_key(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int key);
int show_panel(unsigned char flags);
int add_panel_drag_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int text_width(int text, unsigned int font);
int draw_toolbar_menu_panel(void);
int toolbar_menu_panel_action(void);
int draw_toolbar_button(int control, unsigned char flags);

void show_toolbar_menu_panel(int control, unsigned char menu, unsigned int chosen_call)
{
    char *the_text;
    int i;
    int unread_a;
    int tt;
    int left_2;
    int ww;
    int jj;
    int unread_8;
    int right_9;

    i = 0;
    left_2 = page_controls[control].left;
    tt = page_controls[control].top;
    right_9 = page_controls[control].right;
    toolbar_menu_control = control;
    draw_toolbar_button(toolbar_menu_control, 0x42);
    toolbar_menu_width = 0x50;
    for (; i < (int)(unsigned int)(unsigned char)(&toolbar_menu_lines)[menu]; i = i + 1) {
        LoadStringA(app_instance, *(int *)(&toolbar_menu_strings + (unsigned int)menu * 4) + i, &text_buffer,
            0xff);
        the_text = &text_buffer;
        jj = text_width(the_text, 0) + 0x20;
        if (toolbar_menu_width < jj) {
            toolbar_menu_width = jj;
        }
    }
    toolbar_menu_first_picture = 0;
    for (i = 0; i < (int)(unsigned int)menu; i = i + 1) {
        toolbar_menu_first_picture = toolbar_menu_first_picture + (unsigned int)(unsigned char)(&toolbar_menu_lines)[i] * 2;
    }
    if (toolbar_menu_width + left_2 > 0x27e) {
        left_2 = right_9 - toolbar_menu_width;
    }
    if (left_2 < 0) {
        left_2 = 0;
    }
    ww = (unsigned int)(unsigned char)(&toolbar_menu_lines)[menu] * 0x10;
    if (0x1cb < page_controls[control].bottom + ww) {
        tt = page_controls[control].top - ww;
    }
    else {
        tt = page_controls[control].bottom;
    }
    if (tt < 0x15) {
        tt = 0x15;
    }
    unread_8 = toolbar_menu_width;
    drop_down_is_from_icon = 0;
    toolbar_menu_was_pressed = 0;
    drop_down_menu = menu;
    menu_row = 0xff;
    unread_a = *(int *)(&toolbar_menu_strings + (unsigned int)menu * 4);
    toolbar_menu_was_entered = 0;
    menu_chosen_call = chosen_call;
    open_panel("", 0, 0, 1, (void *)draw_toolbar_menu_panel, (void *)toolbar_menu_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_flags = panel_flags | 4;
    panel_x = 0;
    panel_y = 0;
    menu_left = (unsigned short)left_2;
    menu_top = (unsigned short)tt;
    for (i = 0; i < (int)(unsigned int)(unsigned char)(&toolbar_menu_lines)[menu]; i = i + 1)
    {
        add_panel_drag_hotspot(i, menu_left, tt, toolbar_menu_width, 0x10);
        tt = tt + 0x10;
    }
    add_panel_drag_hotspot(0xffffffff, 0, 0, 0x280, 0x1cc);
    add_panel_hotspot_key(0x15, 0, 0, 1, 1, 0x4026);
    add_panel_hotspot_key(0x16, 0, 0, 1, 1, 0x4028);
    add_panel_hotspot_key(0x17, 0, 0, 1, 1, 0x400d);
    add_panel_hotspot_key(0x17, 0, 0, 1, 1, 0x4020);
    add_panel_hotspot_key(0x18, 0, 0, 1, 1, 0x401b);
    show_panel(0);
    panel_control = (unsigned int)(unsigned char)(&toolbar_menu_lines)[menu];
}
