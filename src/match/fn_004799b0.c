// MATCH: exact
// Oracle function at virtual address 0x004799b0.

#include "team.h"

extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int icon_bar_pictures;
extern char page_background;
extern char DAT_007184e8[];
extern char DAT_007184f8[];
extern char DAT_0071850c[];
extern int draw_text();
extern int draw_picture();
extern int draw_page_background();
extern int draw_menu_titles();
extern int load_backdrop();
extern int save_screen();
extern int restore_screen();
extern int fill_area();
extern int draw_car_sponsors();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_sponsor_zones_page(void)
{
    int text_7;
    int text_6;
    int text_5;
    int text_4;
    int text_2;
    int the_text;
    int local_1;
    int y;
    int x;
    char this_name[32];

    local_1 = 0;
    y = 0x154;
    x = 0xfa;
    load_backdrop((int)DAT_007184e8, 0x34);
    draw_menu_titles();
    sprintf((int)this_name, (int)DAT_007184f8, teams[player_team].livery);
    load_backdrop((int)this_name, 0x34);
    sprintf((int)this_name, (int)DAT_0071850c, teams[player_team].livery);
    load_backdrop((int)this_name, 0x74);
    draw_car_sponsors(player_team, 0, 1);
    save_screen();
    page_background = 0xf;
    goto LAB_00479a92;
    restore_screen();
LAB_00479a92:
    ;
    draw_page_background(0xf);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1874, (int)text_buffer, 0xff);
    the_text = (int)text_buffer;
    draw_text(the_text, 0xeb, 0x13a, 0);
    draw_picture(0x5f, x, y, 0x14, 0x14, icon_bar_pictures);
    fill_area(x + 4, y + 4, 0xc, 0xc, 0xe2);
    draw_picture(0x61, x, y + 0x14, 0x14, 0x14, icon_bar_pictures);
    fill_area(x + 4, y + 0x18, 0xc, 0xc, 0x64);
    draw_picture(0x83, x, y + 0x28, 0x14, 0x14, icon_bar_pictures);
    fill_area(x + 4, y + 0x2c, 0xc, 0xc, 0xea);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x226c, (int)text_buffer, 0xff);
    text_2 = (int)text_buffer;
    draw_text(text_2, x + 0x18, y, 0);
    LoadStringA(app_instance, 0x226d, (int)text_buffer, 0xff);
    text_4 = (int)text_buffer;
    draw_text(text_4, x + 0x18, y + 0x16, 0);
    LoadStringA(app_instance, 0x226e, (int)text_buffer, 0xff);
    text_5 = (int)text_buffer;
    draw_text(text_5, x + 0x18, y + 0x2c, 0);
    draw_picture(0x77, 0x162, y, 0x14, 0x14, icon_bar_pictures);
    fill_area(0x166, y + 4, 0xc, 0xc, 0xdf);
    draw_picture(0x6b, 0x162, y + 0x14, 0x14, 0x14, icon_bar_pictures);
    fill_area(0x166, y + 0x18, 0xc, 0xc, 0x27);
    LoadStringA(app_instance, 0x226f, (int)text_buffer, 0xff);
    text_6 = (int)text_buffer;
    draw_text(text_6, 0x17a, y, 0);
    LoadStringA(app_instance, 0x2270, (int)text_buffer, 0xff);
    text_7 = (int)text_buffer;
    draw_text(text_7, 0x17a, y + 0x14, 0);
}
