// MATCH: exact
// Oracle function at virtual address 0x004799b0.

#include "team.h"

extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int icon_bar_pictures;
extern char DAT_00715080;
extern char DAT_007184e8[];
extern char DAT_007184f8[];
extern char DAT_0071850c[];
extern int draw_text();
extern int draw_picture();
extern int draw_page_background();
extern int FUN_0040d500();
extern int load_backdrop();
extern int save_screen();
extern int restore_screen();
extern int fill_area();
extern int FUN_00479d40();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_sponsor_zones_page(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int local_2c;
        int y;
        int x;
        char name[32];
    } _f;
#pragma pack(pop)

    _f.local_2c = 0;
    _f.y = 0x154;
    _f.x = 0xfa;
    load_backdrop((int)DAT_007184e8, 0x34);
    FUN_0040d500();
    sprintf((int)_f.name, (int)DAT_007184f8, teams[player_team].livery);
    load_backdrop((int)_f.name, 0x34);
    sprintf((int)_f.name, (int)DAT_0071850c, teams[player_team].livery);
    load_backdrop((int)_f.name, 0x74);
    FUN_00479d40(player_team, 0, 1);
    save_screen();
    DAT_00715080 = 0xf;
    goto LAB_00479a92;
    restore_screen();
LAB_00479a92:
    ;
    draw_page_background(0xf);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1874, (int)text_buffer, 0xff);
    _f.text_6 = (int)text_buffer;
    draw_text(_f.text_6, 0xeb, 0x13a, 0);
    draw_picture(0x5f, _f.x, _f.y, 0x14, 0x14, icon_bar_pictures);
    fill_area(_f.x + 4, _f.y + 4, 0xc, 0xc, 0xe2);
    draw_picture(0x61, _f.x, _f.y + 0x14, 0x14, 0x14, icon_bar_pictures);
    fill_area(_f.x + 4, _f.y + 0x18, 0xc, 0xc, 0x64);
    draw_picture(0x83, _f.x, _f.y + 0x28, 0x14, 0x14, icon_bar_pictures);
    fill_area(_f.x + 4, _f.y + 0x2c, 0xc, 0xc, 0xea);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x226c, (int)text_buffer, 0xff);
    _f.text_5 = (int)text_buffer;
    draw_text(_f.text_5, _f.x + 0x18, _f.y, 0);
    LoadStringA(app_instance, 0x226d, (int)text_buffer, 0xff);
    _f.text_4 = (int)text_buffer;
    draw_text(_f.text_4, _f.x + 0x18, _f.y + 0x16, 0);
    LoadStringA(app_instance, 0x226e, (int)text_buffer, 0xff);
    _f.text_3 = (int)text_buffer;
    draw_text(_f.text_3, _f.x + 0x18, _f.y + 0x2c, 0);
    draw_picture(0x77, 0x162, _f.y, 0x14, 0x14, icon_bar_pictures);
    fill_area(0x166, _f.y + 4, 0xc, 0xc, 0xdf);
    draw_picture(0x6b, 0x162, _f.y + 0x14, 0x14, 0x14, icon_bar_pictures);
    fill_area(0x166, _f.y + 0x18, 0xc, 0xc, 0x27);
    LoadStringA(app_instance, 0x226f, (int)text_buffer, 0xff);
    _f.text_2 = (int)text_buffer;
    draw_text(_f.text_2, 0x17a, _f.y, 0);
    LoadStringA(app_instance, 0x2270, (int)text_buffer, 0xff);
    _f.text = (int)text_buffer;
    draw_text(_f.text, 0x17a, _f.y + 0x14, 0);
}
