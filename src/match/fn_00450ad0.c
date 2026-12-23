// MATCH: exact
// Oracle function at virtual address 0x00450ad0.

#include "control.h"

extern int unused_0;
extern int unused_1;
extern char last_icon[];
extern int page_flags;
extern int icon_label_x;
extern int icon_label_y;
extern int icon_at_mouse;
extern int icon_label;
extern int page_event;
extern char ui_mode;
extern int main_window;
extern int icon_bar_pictures;
extern int panel_flags;
extern int panel_event;
extern char active_control[];
extern int icon_label_is_shown;
extern unsigned char last_icon_button;
extern char icon_button;
extern int draw_picture();
extern int show_area();
extern int icon_bar_choice();
extern int hide_control_label();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void icon_bar_action(void)
{
    int this_flag;
    int local_2;

    if (page_controls[*(int *)active_control].value > 0xc8) {
        if (ui_mode == 0xa ? panel_event == 4 : page_event == 4) {
            if (icon_at_mouse == icon_label && icon_at_mouse != -1) {
                this_flag = 1;
            }
            else {
                this_flag = 0;
            }
            hide_control_label();
            if (icon_at_mouse != -1) {
                draw_picture(page_controls[*(int *)last_icon].pressed_picture, page_controls[*(int *)last_icon].left, page_controls[*(int *)last_icon].top, 0x14, 0x14, icon_bar_pictures);
                show_area(page_controls[*(int *)last_icon].left, page_controls[*(int *)last_icon].top, 0x14, 0x14);
            }
            if (this_flag != 0) {
                *(int *)last_icon = icon_at_mouse + 1;
                if (*(int *)last_icon >= 0 && *(int *)last_icon <= 0x30) {
                    if (*(int *)last_icon == 0x2a) {
                        *(int *)last_icon = last_icon_button;
                        last_icon_button = icon_button;
                        icon_button = *(char *)last_icon;
                    }
                    else {
                        last_icon_button = icon_button;
                        icon_button = *(char *)last_icon;
                    }
                    icon_bar_choice(*(int *)last_icon);
                }
                icon_at_mouse = -1;
                return;
            }
            else {
                icon_at_mouse = -1;
            }
        }
        if (ui_mode == 0xa ? panel_event == 1 : page_event == 1) {
            local_2 = *(int *)active_control;
            hide_control_label();
            *(int *)active_control = local_2;
            SetTimer(main_window, 0xc, 0x1f4, 0);
            icon_label = page_controls[*(int *)active_control].value - 0xc9;
            icon_label_x = page_controls[*(int *)active_control].left;
            icon_label_y = page_controls[*(int *)active_control].top;
            icon_label_is_shown = 1;
        }
        if (ui_mode == 0xa ? panel_event == 5 : page_event == 5) {
            icon_at_mouse = page_controls[*(int *)active_control].value - 0xc9;
            icon_label = icon_at_mouse;
            *(int *)last_icon = *(int *)active_control;
            icon_label_x = page_controls[*(int *)active_control].left;
            icon_label_y = page_controls[*(int *)active_control].top;
            icon_label_is_shown = 1;
        }
        if (((ui_mode == 0xa ? panel_flags & 4 : page_flags & 4) || (ui_mode == 0xa ? panel_event == 5 : page_event == 5)) && icon_at_mouse != -1 && icon_at_mouse == icon_label && !(ui_mode == 0xa ? panel_event == 3 : page_event == 3)) {
            draw_picture(page_controls[*(int *)last_icon].picture, page_controls[*(int *)last_icon].left, page_controls[*(int *)last_icon].top, 0x14, 0x14, icon_bar_pictures);
            show_area(page_controls[*(int *)last_icon].left, page_controls[*(int *)last_icon].top, 0x14, 0x14);
        }
        if (ui_mode == 0xa ? panel_event == 3 : page_event == 3) {
            hide_control_label();
            if (icon_at_mouse != -1 && icon_at_mouse == icon_label) {
                draw_picture(page_controls[*(int *)last_icon].pressed_picture, page_controls[*(int *)last_icon].left, page_controls[*(int *)last_icon].top, 0x14, 0x14, icon_bar_pictures);
                show_area(page_controls[*(int *)last_icon].left, page_controls[*(int *)last_icon].top, 0x14, 0x14);
            }
        }
    }
    else {
        if (page_controls[*(int *)active_control].value > 0x64) {
            *(int *)active_control = page_controls[*(int *)active_control].value - 0x64;
            if (*(int *)active_control >= 0 && *(int *)active_control <= 0x30) {
                if (*(int *)active_control == 0x2a) {
                    *(int *)active_control = last_icon_button;
                    last_icon_button = icon_button;
                    icon_button = *(char *)active_control;
                }
                else {
                    last_icon_button = icon_button;
                    icon_button = *(char *)active_control;
                }
                icon_bar_choice(*(int *)active_control);
            }
        }
    }
}
