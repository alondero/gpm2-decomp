// MATCH: exact
// Oracle function at virtual address 0x0040f100.

#include "control.h"

extern int page_choice_1;
extern char icon_bar_icons[];
extern char toolbar_is_old_style;
extern int toolbar_first_control;
extern char toolbar_choices[];
extern char toolbar_choice_is_on[];
extern unsigned char icons_on_toolbar;
extern int mouse_y;
extern char text_buffer[];
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern char toolbar_old_style_choice;
extern int active_control;
extern int load_file();
extern int show_main_page();
extern int draw_toolbar_icon_row();
extern int move_toolbar_icon();
extern int show_message();
extern int show_page_busy();
extern int draw_control();
extern int toggle_control();
extern int set_controls_on();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memset();

void toolbar_options_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int control_value;
        char buffer[87];
        char local_5d;
        char pad_1[32];
        int i;
        char buffer_2[48];
        unsigned char count;
        char pad_2[3];
        int count_2;
    } _f;
#pragma pack(pop)

    _f.i = 0;
    if (ui_mode == 0xa) {
        _f.control_value = panel_controls[panel_control].value;
    }
    else {
        _f.control_value = page_controls[active_control].value;
    }
    switch (_f.control_value) {
    case 0xa:
        show_main_page();
        return;
    case 0xb:
        load_file("scr_cfg.scg", (int)_f.buffer, 0x76);
        icons_on_toolbar = 0;
        for (_f.i = 0; _f.i < 0x30; _f.i++) {
            *(char *)(toolbar_choice_is_on + _f.i * 2) = 0;
        }
        memset((int)_f.buffer_2, 0, 0x30);
        icons_on_toolbar = 0;
        _f.count_2 = 0;
        for (_f.i = 0; _f.i < 0x30; _f.i++) {
            if (*(unsigned char *)(_f.buffer_2 + _f.i) == 0) {
                set_controls_on(_f.count_2 + toolbar_first_control, _f.count_2 + toolbar_first_control, 0, 0);
                *(char *)(toolbar_choice_is_on + _f.count_2 * 2) = 0;
                _f.count_2++;
            }
        }
        toolbar_old_style_choice = _f.local_5d;
        show_page_busy(0);
        return;
    case 2:
        if (page_choice_1 == -1) {
            return;
        }
        if (page_choice_1 > 0) {
            move_toolbar_icon(-1);
            draw_toolbar_icon_row(page_choice_1, 1);
            draw_toolbar_icon_row(page_choice_1 + 1, 1);
            _f.i = page_controls[page_choice_1 + 11].pressed_picture;
            page_controls[page_choice_1 + 11].pressed_picture = page_controls[page_choice_1 + 10].pressed_picture;
            page_controls[page_choice_1 + 10].pressed_picture = _f.i;
            _f.i = page_controls[page_choice_1 + 11].picture;
            page_controls[page_choice_1 + 11].picture = page_controls[page_choice_1 + 10].picture;
            page_controls[page_choice_1 + 10].picture = _f.i;
            draw_control(page_choice_1 + 0xb, 0);
            draw_control(page_choice_1 + 0xa, 0);
        }
        return;
    case 3:
        if (page_choice_1 == -1) {
            return;
        }
        if (page_choice_1 < 0x29) {
            move_toolbar_icon(1);
            draw_toolbar_icon_row(page_choice_1, 1);
            draw_toolbar_icon_row(page_choice_1 - 1, 1);
            _f.i = page_controls[page_choice_1 + 10].pressed_picture;
            page_controls[page_choice_1 + 10].pressed_picture = page_controls[page_choice_1 + 9].pressed_picture;
            page_controls[page_choice_1 + 9].pressed_picture = _f.i;
            _f.i = page_controls[page_choice_1 + 10].picture;
            page_controls[page_choice_1 + 10].picture = page_controls[page_choice_1 + 9].picture;
            page_controls[page_choice_1 + 9].picture = _f.i;
            draw_control(page_choice_1 + 0xa, 0);
            draw_control(page_choice_1 + 9, 0);
        }
        return;
    case 1:
        _f.count = 0;
        for (_f.i = 0; _f.i < 0x30; _f.i++) {
            if (*(unsigned char *)(toolbar_choice_is_on + _f.i * 2) != 0) {
                *(char *)(icon_bar_icons + _f.count) = *(char *)(toolbar_choices + _f.i * 2);
                _f.count++;
            }
        }
        for (_f.i = _f.count; _f.i < 0xc; _f.i++) {
            *(char *)(icon_bar_icons + _f.i) = 0xfa;
        }
        toolbar_is_old_style = toolbar_old_style_choice;
        show_main_page();
        return;
    case 4:
        _f.count = (mouse_y - 0x42) / 0x14;
        _f.count = _f.count * 1 + (active_control - 7) * 0xe;
        if (_f.count < 0x2a && _f.count != page_choice_1) {
            _f.i = page_choice_1;
            page_choice_1 = -1;
            draw_toolbar_icon_row(_f.i, 1);
            page_choice_1 = _f.count;
            draw_toolbar_icon_row(page_choice_1, 1);
        }
        return;
    case 5:
        _f.count = active_control - 0xa;
        if (_f.count < 0x2a) {
            if (*(unsigned char *)(toolbar_choice_is_on + _f.count * 2) != 0) {
                *(char *)(toolbar_choice_is_on + _f.count * 2) = *(unsigned char *)(toolbar_choice_is_on + _f.count * 2) ^ 1;
                icons_on_toolbar--;
                toggle_control(active_control, 0);
                draw_control(active_control, 0);
            }
            else {
                if (icons_on_toolbar < 0xa) {
                    *(char *)(toolbar_choice_is_on + _f.count * 2) = *(unsigned char *)(toolbar_choice_is_on + _f.count * 2) ^ 1;
                    icons_on_toolbar++;
                    toggle_control(active_control, 0);
                    draw_control(active_control, 0);
                }
                else {
                    LoadStringA(app_instance, 0x21fb, (int)title_buffer, 0xff);
                    _f.title = (int)title_buffer;
                    LoadStringA(app_instance, 0x21fa, (int)text_buffer, 0xff);
                    _f.text = (int)text_buffer;
                    show_message(main_window, _f.text, _f.title, 0);
                    return;
                }
            }
        }
        return;
    case 6:
        toolbar_old_style_choice = (unsigned char)toolbar_old_style_choice ^ 1;
        toggle_control(active_control, 0);
        draw_control(active_control, 0);
        return;
    }
}
