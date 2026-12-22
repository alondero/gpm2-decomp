// MATCH: exact
// Oracle function at virtual address 0x00530fa0.

#include "team.h"

extern char team_names[];
extern short qualifying_count;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_0071c7d0[];
extern char DAT_0071c7e0[];
extern int draw_text();
extern int driver_name();
extern int draw_page_background();
extern int show_area();
extern int draw_failed_to_qualify_page();
extern int FUN_004aae80();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_00530fa0(int name)
{
#pragma pack(push, 1)
    struct {
        int format;
        int format_2;
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int i;
        int y;
        int name;
        int local_e8;
        int other_name;
        int local_e0;
        int local_dc;
        int x;
        char text_8[200];
        int x_2;
        int x_3;
        int x_4;
    } _f;
#pragma pack(pop)

    _f.name = name;
    _f.other_name = _f.name;
    _f.local_dc = 0;
    _f.x_4 = 0x32;
    _f.x_3 = 0x9b;
    _f.x_2 = 0xdc;
    _f.x = 0x122;
    draw_failed_to_qualify_page();
    FUN_004aae80();
    show_area(0, 0, 0x280, 0x1cc);
    return;
    draw_page_background(0x5e);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x26ce, (int)text_buffer, 0xff);
    _f.text_7 = (int)text_buffer;
    draw_text(_f.text_7, 0x32, 0x32, 6);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x26cf, (int)text_buffer, 0xff);
    _f.text_6 = (int)text_buffer;
    draw_text(_f.text_6, 0x32, 0x46, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x26d0, (int)text_buffer, 0xff);
    _f.text_5 = (int)text_buffer;
    draw_text(_f.text_5, _f.x_4, 0x78, 0);
    LoadStringA(app_instance, 0x26d1, (int)text_buffer, 0xff);
    _f.text_4 = (int)text_buffer;
    draw_text(_f.text_4, _f.x_3, 0x78, 0);
    LoadStringA(app_instance, 0x26d2, (int)text_buffer, 0xff);
    _f.text_3 = (int)text_buffer;
    draw_text(_f.text_3, _f.x_2, 0x78, 0);
    LoadStringA(app_instance, 0x26d3, (int)text_buffer, 0xff);
    _f.text_2 = (int)text_buffer;
    draw_text(_f.text_2, _f.x, 0x78, 0);
    _f.local_e8 = 0;
    _f.local_e0 = *(unsigned char *)(_f.name);
    qualifying_count = qualifying_count - _f.local_e0;
    _f.name += 8;
    _f.name += 8;
    for (_f.i = 0; _f.i < _f.local_e0; _f.i++) {
        if (_f.i < 0x10) {
            _f.y = (_f.i << 4) + 0x8a;
            text_colour = *(char *)(_f.name + 3);
            draw_text(driver_name(*(unsigned char *)(_f.name)), _f.x_4, _f.y, 0);
            draw_text((int)(team_names + teams[*(unsigned char *)(_f.name + 1)].name * 0x14), _f.x_3, _f.y, 0);
            if (*(unsigned char *)(_f.name + 4) < 0 || *(unsigned char *)(_f.name + 4) > 3) {
                LoadStringA(app_instance, 0x26d4, (int)text_buffer, 0xff);
                _f.text = (int)text_buffer;
                draw_text(_f.text, _f.x, _f.y, 0);
            }
            else {
                sprintf((int)_f.text_8, (int)DAT_0071c7d0, *(unsigned char *)(_f.name + 4), *(unsigned char *)(_f.name + 5), *(short *)(_f.name + 6));
                draw_text((int)_f.text_8, _f.x, _f.y, 0);
            }
            _f.name += 8;
            sprintf((int)_f.text_8, (int)DAT_0071c7e0, *(unsigned char *)(_f.name + 4), *(unsigned char *)(_f.name + 5), *(short *)(_f.name + 6));
            draw_text((int)_f.text_8, _f.x_2, _f.y, 0);
            _f.name += 8;
        }
    }
    _f.name = _f.other_name;
    text_colour = 0x64;
    LoadStringA(app_instance, 0x2670, (int)text_buffer, 0xff);
    _f.format_2 = (int)text_buffer;
    sprintf((int)_f.text_8, _f.format_2, *(unsigned char *)(_f.name + 4), *(unsigned char *)(_f.name + 5), *(short *)(_f.name + 6));
    draw_text((int)_f.text_8, 0x32, _f.y + 0x20, 0);
    _f.name += 8;
    LoadStringA(app_instance, 0x26d5, (int)text_buffer, 0xff);
    _f.format = (int)text_buffer;
    sprintf((int)_f.text_8, _f.format, *(unsigned char *)(_f.name + 4), *(unsigned char *)(_f.name + 5), *(short *)(_f.name + 6));
    draw_text((int)_f.text_8, 0x32, _f.y + 0x30, 0);
    show_area(0, 0, 0x280, 0x1cc);
}
