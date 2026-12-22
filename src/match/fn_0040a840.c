// MATCH: exact
// Oracle function at virtual address 0x0040a840.

extern short menu_area_left;
extern short menu_area_top;
extern short menu_area_right;
extern short menu_area_bottom;
extern char menus_are_on;
extern char menu_mode;
extern char ui_mode;
extern int pressed_key;
extern int menu_line_shown;
extern int _DAT_00715400;
int restore_menu_area(void);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void close_menu(void)
{
    restore_menu_area();
    refresh_area((int)menu_area_left, (int)menu_area_top, (int)menu_area_right - (int)menu_area_left,
        (int)menu_area_bottom - (int)menu_area_top);
    menu_area_left = 0xffff;
    menu_area_right = 0xffff;
    menu_area_top = 0xffff;
    menu_area_bottom = 0xffff;
    ui_mode = menu_mode;
    menus_are_on = 1;
    _DAT_00715400 = 1;
    menu_line_shown = 9999;
    pressed_key = 0;
}
