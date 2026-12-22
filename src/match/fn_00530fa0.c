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

void FUN_00530fa0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_118;
        int local_114;
        int local_110;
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
        char local_d4[200];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_ec = param_1;
    _f.local_e4 = _f.local_ec;
    _f.local_dc = 0;
    _f.local_4 = 0x32;
    _f.local_8 = 0x9b;
    _f.local_c = 0xdc;
    _f.local_d8 = 0x122;
    draw_failed_to_qualify_page();
    FUN_004aae80();
    show_area(0, 0, 0x280, 0x1cc);
    return;
    draw_page_background(0x5e);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x26ce, (int)text_buffer, 0xff);
    _f.local_f8 = (int)text_buffer;
    draw_text(_f.local_f8, 0x32, 0x32, 6);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x26cf, (int)text_buffer, 0xff);
    _f.local_fc = (int)text_buffer;
    draw_text(_f.local_fc, 0x32, 0x46, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x26d0, (int)text_buffer, 0xff);
    _f.local_100 = (int)text_buffer;
    draw_text(_f.local_100, _f.local_4, 0x78, 0);
    LoadStringA(app_instance, 0x26d1, (int)text_buffer, 0xff);
    _f.local_104 = (int)text_buffer;
    draw_text(_f.local_104, _f.local_8, 0x78, 0);
    LoadStringA(app_instance, 0x26d2, (int)text_buffer, 0xff);
    _f.local_108 = (int)text_buffer;
    draw_text(_f.local_108, _f.local_c, 0x78, 0);
    LoadStringA(app_instance, 0x26d3, (int)text_buffer, 0xff);
    _f.local_10c = (int)text_buffer;
    draw_text(_f.local_10c, _f.local_d8, 0x78, 0);
    _f.local_e8 = 0;
    _f.local_e0 = *(unsigned char *)(_f.local_ec);
    qualifying_count = qualifying_count - _f.local_e0;
    _f.local_ec += 8;
    _f.local_ec += 8;
    for (_f.local_f4 = 0; _f.local_f4 < _f.local_e0; _f.local_f4++) {
        if (_f.local_f4 < 0x10) {
            _f.local_f0 = (_f.local_f4 << 4) + 0x8a;
            text_colour = *(char *)(_f.local_ec + 3);
            draw_text(driver_name(*(unsigned char *)(_f.local_ec)), _f.local_4, _f.local_f0, 0);
            draw_text((int)(team_names + teams[*(unsigned char *)(_f.local_ec + 1)].name * 0x14), _f.local_8, _f.local_f0, 0);
            if (*(unsigned char *)(_f.local_ec + 4) < 0 || *(unsigned char *)(_f.local_ec + 4) > 3) {
                LoadStringA(app_instance, 0x26d4, (int)text_buffer, 0xff);
                _f.local_110 = (int)text_buffer;
                draw_text(_f.local_110, _f.local_d8, _f.local_f0, 0);
            }
            else {
                sprintf((int)_f.local_d4, (int)DAT_0071c7d0, *(unsigned char *)(_f.local_ec + 4), *(unsigned char *)(_f.local_ec + 5), *(short *)(_f.local_ec + 6));
                draw_text((int)_f.local_d4, _f.local_d8, _f.local_f0, 0);
            }
            _f.local_ec += 8;
            sprintf((int)_f.local_d4, (int)DAT_0071c7e0, *(unsigned char *)(_f.local_ec + 4), *(unsigned char *)(_f.local_ec + 5), *(short *)(_f.local_ec + 6));
            draw_text((int)_f.local_d4, _f.local_c, _f.local_f0, 0);
            _f.local_ec += 8;
        }
    }
    _f.local_ec = _f.local_e4;
    text_colour = 0x64;
    LoadStringA(app_instance, 0x2670, (int)text_buffer, 0xff);
    _f.local_114 = (int)text_buffer;
    sprintf((int)_f.local_d4, _f.local_114, *(unsigned char *)(_f.local_ec + 4), *(unsigned char *)(_f.local_ec + 5), *(short *)(_f.local_ec + 6));
    draw_text((int)_f.local_d4, 0x32, _f.local_f0 + 0x20, 0);
    _f.local_ec += 8;
    LoadStringA(app_instance, 0x26d5, (int)text_buffer, 0xff);
    _f.local_118 = (int)text_buffer;
    sprintf((int)_f.local_d4, _f.local_118, *(unsigned char *)(_f.local_ec + 4), *(unsigned char *)(_f.local_ec + 5), *(short *)(_f.local_ec + 6));
    draw_text((int)_f.local_d4, 0x32, _f.local_f0 + 0x30, 0);
    show_area(0, 0, 0x280, 0x1cc);
}
