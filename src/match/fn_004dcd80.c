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

void FUN_004dcd80(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_10c;
        int local_108;
        int local_104;
        int local_100;
        int local_fc;
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        char local_cc[200];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_d0 = 0x8c;
    switch (*(int *)(DAT_005beb92 + (param_1 + 0) * 0xb7c + page_choice_3 * 0x2a)) {
    case 2:
        LoadStringA(app_instance, 0x1018, (int)text_buffer, 0xff);
        _f.local_d8 = (int)text_buffer;
        draw_text(_f.local_d8, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x238d, (int)text_buffer, 0xff);
        _f.local_dc = (int)text_buffer;
        draw_text(_f.local_dc, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0x22ad, (int)text_buffer, 0xff);
        _f.local_e0 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_e0, (int)(DAT_006dfa30 + *(int *)(DAT_005beb96 + (param_1 + 0) * 0xb7c + page_choice_3 * 0x2a) * 0x24));
        _f.local_d0 += 0x10;
        _f.local_4 = draw_text((int)_f.local_cc, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.local_d4 = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.local_e4 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_e4, _f.local_d4);
        draw_text((int)_f.local_cc, 0x78, 0x57, 0);
        break;
    case 0:
        LoadStringA(app_instance, 0x1018, (int)text_buffer, 0xff);
        _f.local_e8 = (int)text_buffer;
        draw_text(_f.local_e8, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x22a8, (int)text_buffer, 0xff);
        _f.local_ec = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_ec, (int)(DAT_006dfa30 + *(int *)(DAT_005beb96 + (param_1 + 0) * 0xb7c + page_choice_3 * 0x2a) * 0x24));
        _f.local_4 = draw_text((int)_f.local_cc, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0x22ab, (int)text_buffer, 0xff);
        _f.local_f0 = (int)text_buffer;
        draw_text(_f.local_f0, _f.local_4, _f.local_d0, 0);
        _f.local_d0 += 0x10;
        LoadStringA(app_instance, 0x22ac, (int)text_buffer, 0xff);
        _f.local_f4 = (int)text_buffer;
        draw_text(_f.local_f4, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.local_d4 = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.local_f8 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_f8, _f.local_d4);
        draw_text((int)_f.local_cc, 0x78, 0x57, 0);
        break;
    case 1:
        LoadStringA(app_instance, 0x1018, (int)text_buffer, 0xff);
        _f.local_fc = (int)text_buffer;
        draw_text(_f.local_fc, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x1019, (int)text_buffer, 0xff);
        _f.local_100 = (int)text_buffer;
        draw_text(_f.local_100, 0x78, _f.local_d0 - 0x10, 0);
        _f.local_d0 += 0x10;
        LoadStringA(app_instance, 0x101a, (int)text_buffer, 0xff);
        _f.local_104 = (int)text_buffer;
        draw_text(_f.local_104, 0x78, _f.local_d0, 0);
        _f.local_d0 += 0x10;
        LoadStringA(app_instance, 0x101b, (int)text_buffer, 0xff);
        _f.local_108 = (int)text_buffer;
        draw_text(_f.local_108, 0x78, _f.local_d0, 0);
        _f.local_d4 = *(int *)(DAT_0071e648 + teams[param_1].security_adviser * 4);
        LoadStringA(app_instance, 0x101c, (int)text_buffer, 0xff);
        _f.local_10c = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_10c, _f.local_d4);
        draw_text((int)_f.local_cc, 0x78, 0x57, 0);
        break;
    }
    draw_coloured_panel_text(_f.local_d4, 0x122, _f.local_d0 + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(_f.local_d4, 0x122, _f.local_d0 + 0x32, 0);
}
