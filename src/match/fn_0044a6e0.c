// MATCH: exact
// Oracle function at virtual address 0x0044a6e0.

#include "control.h"

extern int page_flags;
extern char DAT_00692f9c[];
extern int page_event;
extern int toolbar_menu_control;
extern int menu_chosen_call;
extern int toolbar_menu_was_pressed;
extern char menu_row;
extern unsigned char toolbar_menu_was_entered;
extern unsigned char drop_down_menu;
extern char DAT_006e574c[];
extern char ui_mode;
extern int panel_flags;
extern int panel_control;
extern int panel_event;
extern char toolbar_menu_lines[];
extern int active_control;
extern int close_panel();
extern int panel_control_under_mouse();
extern int draw_toolbar_menu_row();
extern int close_toolbar_menu();
extern int draw_toolbar_button();

void toolbar_menu_panel_action(void)
{
    int row_a;
    int control_value_2;
    int the_control_value;

    row_a = menu_row;
    if (ui_mode == 0xa) {
        control_value_2 = panel_controls[panel_control].value;
    }
    else {
        control_value_2 = page_controls[active_control].value;
    }
    if (control_value_2 > 0x14) {
        if (ui_mode == 0xa) {
            the_control_value = panel_controls[panel_control].value;
        }
        else {
            the_control_value = page_controls[active_control].value;
        }
        switch (the_control_value) {
        case 0x15:
            if (menu_row == -1) {
                menu_row = *(unsigned char *)(toolbar_menu_lines + drop_down_menu) - 1;
            }
            else {
                if (menu_row > 0) {
                    menu_row--;
                }
            }
            break;
        case 0x16:
            if (menu_row == -1) {
                menu_row = 0;
            }
            else {
                if (*(unsigned char *)(toolbar_menu_lines + drop_down_menu) - 1 > menu_row) {
                    menu_row++;
                }
            }
            break;
        case 0x18:
            menu_row = 0xff;
        case 0x17:
            close_panel(0);
            draw_toolbar_button(toolbar_menu_control, 2);
            (*(int (*)(char, char))menu_chosen_call)(menu_row, (char)drop_down_menu);
            return;
        }
        toolbar_menu_was_pressed = 1;
        if (menu_row != row_a) {
            menu_row = (*(unsigned char *)(toolbar_menu_lines + drop_down_menu) - 1 < menu_row ? *(unsigned char *)(toolbar_menu_lines + drop_down_menu) - 1 : menu_row) > -1 ? (*(unsigned char *)(toolbar_menu_lines + drop_down_menu) - 1 < menu_row ? *(unsigned char *)(toolbar_menu_lines + drop_down_menu) - 1 : menu_row) : -1;
            if (row_a != -1) {
                draw_toolbar_menu_row(row_a, 1);
            }
            if (menu_row != -1) {
                draw_toolbar_menu_row(menu_row, 1);
            }
        }
    }
    else {
        if (ui_mode == 0xa ? panel_event == 1 : page_event == 1) {
            panel_control = panel_control_under_mouse();
            if (*(unsigned char *)(toolbar_menu_lines + drop_down_menu) > panel_control) {
                if (ui_mode == 0xa) {
                    menu_row = *(char *)(DAT_006e574c + (panel_control << 6));
                }
                else {
                    menu_row = *(char *)(DAT_00692f9c + (active_control << 6));
                }
                toolbar_menu_was_entered = 1;
            }
            else {
                menu_row = 0xff;
                toolbar_menu_was_entered = 1;
            }
            if (ui_mode == 0xa ? panel_flags & 4 : page_flags & 4) {
                toolbar_menu_was_pressed = 1;
            }
        }
        else {
            if (ui_mode == 0xa ? panel_event == 3 : page_event == 3) {
                menu_row = 0xff;
            }
        }
        if (ui_mode == 0xa ? panel_event == 5 : page_event == 5) {
            toolbar_menu_was_pressed = 1;
            if (menu_row == -1) {
                close_toolbar_menu();
                (*(int (*)(char, char))menu_chosen_call)(menu_row, (char)drop_down_menu);
                return;
            }
        }
        if (row_a != -1) {
            draw_toolbar_menu_row(row_a, 1);
        }
        if (menu_row != -1) {
            draw_toolbar_menu_row(menu_row, 1);
        }
        if ((ui_mode == 0xa ? panel_event == 4 : page_event == 4) && toolbar_menu_was_entered == 1 && toolbar_menu_was_pressed != 0) {
            close_toolbar_menu();
            (*(int (*)(char, char))menu_chosen_call)(menu_row, (char)drop_down_menu);
        }
    }
}
