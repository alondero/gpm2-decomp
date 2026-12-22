// MATCH: exact
// Oracle function at virtual address 0x004dcd80.

#include "team.h"

extern char DAT_005beb92[];
extern char DAT_005beb96[];
extern int page_choice_3;
extern char text_buffer[];
extern char text_colour;
extern char DAT_006dfa30[];
extern char title_buffer[];
extern int app_instance;
extern char DAT_0071e648[];
extern int draw_text();
extern int draw_coloured_panel_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004dcd80(int team)
{
#pragma pack(push, 1)
    struct {
        int format;
        int text;
        int text_2;
        int text_3;
        int text_4;
        int format_2;
        int text_5;
        int text_6;
        int format_3;
        int text_7;
        int format_4;
        int format_5;
        int text_8;
        int text_9;
        int title;
        int y;
        char text_10[200];
        int x;
    } _f;
#pragma pack(pop)

    _f.y = 0x8c;
    switch (*(int *)(DAT_005beb92 + (team + 0) * 0xb7c + page_choice_3 * 0x2a)) {
    case 2:
        LoadStringA(app_instance, 0x1018, (int)text_buffer, 0xff);
        _f.text_9 = (int)text_buffer;
        draw_text(_f.text_9, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x238d, (int)text_buffer, 0xff);
        _f.text_8 = (int)text_buffer;
        draw_text(_f.text_8, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0x22ad, (int)text_buffer, 0xff);
        _f.format_5 = (int)text_buffer;
        sprintf((int)_f.text_10, _f.format_5, (int)(DAT_006dfa30 + *(int *)(DAT_005beb96 + (team + 0) * 0xb7c + page_choice_3 * 0x2a) * 0x24));
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_10, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.format_4 = (int)text_buffer;
        sprintf((int)_f.text_10, _f.format_4, _f.title);
        draw_text((int)_f.text_10, 0x78, 0x57, 0);
        break;
    case 0:
        LoadStringA(app_instance, 0x1018, (int)text_buffer, 0xff);
        _f.text_7 = (int)text_buffer;
        draw_text(_f.text_7, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x22a8, (int)text_buffer, 0xff);
        _f.format_3 = (int)text_buffer;
        sprintf((int)_f.text_10, _f.format_3, (int)(DAT_006dfa30 + *(int *)(DAT_005beb96 + (team + 0) * 0xb7c + page_choice_3 * 0x2a) * 0x24));
        _f.x = draw_text((int)_f.text_10, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0x22ab, (int)text_buffer, 0xff);
        _f.text_6 = (int)text_buffer;
        draw_text(_f.text_6, _f.x, _f.y, 0);
        _f.y += 0x10;
        LoadStringA(app_instance, 0x22ac, (int)text_buffer, 0xff);
        _f.text_5 = (int)text_buffer;
        draw_text(_f.text_5, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.format_2 = (int)text_buffer;
        sprintf((int)_f.text_10, _f.format_2, _f.title);
        draw_text((int)_f.text_10, 0x78, 0x57, 0);
        break;
    case 1:
        LoadStringA(app_instance, 0x1018, (int)text_buffer, 0xff);
        _f.text_4 = (int)text_buffer;
        draw_text(_f.text_4, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x1019, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        draw_text(_f.text_3, 0x78, _f.y - 0x10, 0);
        _f.y += 0x10;
        LoadStringA(app_instance, 0x101a, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        draw_text(_f.text_2, 0x78, _f.y, 0);
        _f.y += 0x10;
        LoadStringA(app_instance, 0x101b, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        draw_text(_f.text, 0x78, _f.y, 0);
        _f.title = *(int *)(DAT_0071e648 + teams[team].security_adviser * 4);
        LoadStringA(app_instance, 0x101c, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.text_10, _f.format, _f.title);
        draw_text((int)_f.text_10, 0x78, 0x57, 0);
        break;
    }
    draw_coloured_panel_text(_f.title, 0x122, _f.y + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(_f.title, 0x122, _f.y + 0x32, 0);
}
