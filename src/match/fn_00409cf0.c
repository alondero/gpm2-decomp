// MATCH: exact
// Oracle function at virtual address 0x00409cf0.

extern unsigned char DAT_00692fac;
extern unsigned char menus_are_on;
extern unsigned char menu_mode;
extern char ui_mode;
extern char DAT_00715074;
extern int menu_line_shown;
extern int highlighted_line;
unsigned int menu_title_at_mouse(void);
int draw_open_menu(void);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int hide_control_label(void);

void open_menu(char menu)
{
    if (!(((ui_mode == 11) || (ui_mode == 2)) && ((DAT_00692fac & 1) != 1))) {
    }
    else {
        menus_are_on = 0;
        hide_control_label();
        if (menu == 0) {
            DAT_00715074 = menu_title_at_mouse();
        }
        else {
            DAT_00715074 = menu;
        }
        if (DAT_00715074 == 0) {
        }
        else {
            menu_line_shown = 9999;
            highlighted_line = 9999;
            if (ui_mode != 2) {
                menu_mode = ui_mode;
            }
            ui_mode = 2;
            draw_open_menu();
            refresh_area(0, 0x14, 0x280, 0xdc);
        }
    }
}
