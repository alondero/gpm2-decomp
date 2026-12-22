// MATCH: exact
// Oracle function at virtual address 0x004dd340.

#include "mail.h"
#include "staff.h"

extern int page_choice_3;
extern char DAT_0069def6[];
extern char engine_names[];
extern char engineer_names[];
extern char manufacturer_names[];
extern char DAT_006be750[];
extern char DAT_006bec10[];
extern char text_buffer[];
extern char text_colour;
extern char title_buffer[];
extern char DAT_006e8b10[];
extern int app_instance;
extern int draw_text();
extern int draw_coloured_panel_text();
extern int find_engineer();
extern int trim_name();
extern int draw_money();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004dd340(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_17c;
        int local_178;
        int local_174;
        int local_170;
        int local_16c;
        int local_168;
        int local_164;
        int local_160;
        int local_15c;
        int local_158;
        int local_154;
        int local_150;
        int local_14c;
        int local_148;
        int local_144;
        int local_140;
        int local_13c;
        int local_138;
        int local_134;
        int local_130;
        int local_12c;
        int local_128;
        int local_124;
        int local_120;
        int local_11c;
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
        char local_e8[20];
        int local_d4;
        int local_d0;
        char local_cc[200];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_d0 = 0x7c;
    switch (mail[param_1][page_choice_3].values[0]) {
    case 0:
        LoadStringA(app_instance, 0x22b3, (int)text_buffer, 0xff);
        _f.local_ec = (int)text_buffer;
        draw_text(_f.local_ec, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x22ae, (int)text_buffer, 0xff);
        _f.local_f0 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_f0, (int)(DAT_006be750 + mail[param_1][page_choice_3].values[1] * 0x24));
        _f.local_d0 += 0x10;
        _f.local_4 = draw_text((int)_f.local_cc, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0x22ab, (int)text_buffer, 0xff);
        _f.local_f4 = (int)text_buffer;
        draw_text(_f.local_f4, _f.local_4, _f.local_d0, 0);
        _f.local_d0 += 0x10;
        LoadStringA(app_instance, 0x22ac, (int)text_buffer, 0xff);
        _f.local_f8 = (int)text_buffer;
        draw_text(_f.local_f8, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.local_d4 = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.local_fc = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_fc, _f.local_d4);
        draw_text((int)_f.local_cc, 0x78, 0x57, 0);
        break;
    case 1:
        LoadStringA(app_instance, 0x22b2, (int)text_buffer, 0xff);
        _f.local_100 = (int)text_buffer;
        draw_text(_f.local_100, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x22af, (int)text_buffer, 0xff);
        _f.local_104 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_104, (int)(DAT_006bec10 + mail[param_1][page_choice_3].values[1] * 0x24));
        _f.local_d0 += 0x10;
        _f.local_4 = draw_text((int)_f.local_cc, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0x22ab, (int)text_buffer, 0xff);
        _f.local_108 = (int)text_buffer;
        draw_text(_f.local_108, _f.local_4, _f.local_d0, 0);
        _f.local_d0 += 0x10;
        LoadStringA(app_instance, 0x22ac, (int)text_buffer, 0xff);
        _f.local_10c = (int)text_buffer;
        draw_text(_f.local_10c, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.local_d4 = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.local_110 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_110, _f.local_d4);
        draw_text((int)_f.local_cc, 0x78, 0x57, 0);
        break;
    case 4:
        LoadStringA(app_instance, 0x22b1, (int)text_buffer, 0xff);
        _f.local_114 = (int)text_buffer;
        draw_text(_f.local_114, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x22b0, (int)text_buffer, 0xff);
        _f.local_118 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_118, (int)(DAT_006e8b10 + mail[param_1][page_choice_3].values[1] * 0x24));
        _f.local_d0 += 0x10;
        _f.local_4 = draw_text((int)_f.local_cc, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0x22ab, (int)text_buffer, 0xff);
        _f.local_11c = (int)text_buffer;
        draw_text(_f.local_11c, _f.local_4, _f.local_d0, 0);
        _f.local_d0 += 0x10;
        LoadStringA(app_instance, 0x22ac, (int)text_buffer, 0xff);
        _f.local_120 = (int)text_buffer;
        draw_text(_f.local_120, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.local_d4 = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.local_124 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_124, _f.local_d4);
        draw_text((int)_f.local_cc, 0x78, 0x57, 0);
        break;
    case 5:
        LoadStringA(app_instance, 0x22b3, (int)text_buffer, 0xff);
        _f.local_128 = (int)text_buffer;
        draw_text(_f.local_128, 0x78, 0x64, 0);
        _f.local_d0 += 0x10;
        LoadStringA(app_instance, 0x238c, (int)text_buffer, 0xff);
        _f.local_12c = (int)text_buffer;
        draw_text(_f.local_12c, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0x22ad, (int)text_buffer, 0xff);
        _f.local_130 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_130, (int)(DAT_006be750 + mail[param_1][page_choice_3].values[1] * 0x24));
        _f.local_d0 += 0x10;
        _f.local_4 = draw_text((int)_f.local_cc, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.local_d4 = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.local_134 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_134, _f.local_d4);
        draw_text((int)_f.local_cc, 0x78, 0x57, 0);
        break;
    case 2:
        LoadStringA(app_instance, 0x22b2, (int)text_buffer, 0xff);
        _f.local_138 = (int)text_buffer;
        draw_text(_f.local_138, 0x78, 0x64, 0);
        _f.local_d0 += 0x10;
        LoadStringA(app_instance, 0x22b4, (int)text_buffer, 0xff);
        _f.local_13c = (int)text_buffer;
        draw_text(_f.local_13c, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0x22ad, (int)text_buffer, 0xff);
        _f.local_140 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_140, (int)(DAT_006bec10 + mail[param_1][page_choice_3].values[1] * 0x24));
        _f.local_d0 += 0x10;
        _f.local_4 = draw_text((int)_f.local_cc, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.local_d4 = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.local_144 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_144, _f.local_d4);
        draw_text((int)_f.local_cc, 0x78, 0x57, 0);
        break;
    case 3:
        LoadStringA(app_instance, 0x22b1, (int)text_buffer, 0xff);
        _f.local_148 = (int)text_buffer;
        draw_text(_f.local_148, 0x78, 0x64, 0);
        _f.local_d0 += 0x10;
        LoadStringA(app_instance, 0x22b5, (int)text_buffer, 0xff);
        _f.local_14c = (int)text_buffer;
        draw_text(_f.local_14c, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0x22ad, (int)text_buffer, 0xff);
        _f.local_150 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_150, (int)(DAT_006e8b10 + mail[param_1][page_choice_3].values[1] * 0x24));
        _f.local_d0 += 0x10;
        _f.local_4 = draw_text((int)_f.local_cc, 0x78, _f.local_d0, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.local_d4 = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.local_154 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_154, _f.local_d4);
        draw_text((int)_f.local_cc, 0x78, 0x57, 0);
        break;
    case 7:
        LoadStringA(app_instance, 0x2296, (int)text_buffer, 0xff);
        _f.local_158 = (int)text_buffer;
        draw_text(_f.local_158, 0x78, 0x64, 0);
        trim_name((int)(manufacturer_names + mail[param_1][page_choice_3].values[1] * 0x14), (int)_f.local_e8);
        LoadStringA(app_instance, 0x2297, (int)text_buffer, 0xff);
        _f.local_15c = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_15c, (int)_f.local_e8);
        _f.local_d0 += 0x10;
        draw_text((int)_f.local_cc, 0x78, _f.local_d0, 0);
        _f.local_d0 += 0x10;
        LoadStringA(app_instance, 0x2298, (int)text_buffer, 0xff);
        _f.local_160 = (int)text_buffer;
        draw_text(_f.local_160, 0x78, _f.local_d0, 0);
        _f.local_d4 = (int)(engineer_names + (char)engineers[find_engineer(param_1)].id * 0x14);
        LoadStringA(app_instance, 0x242a, (int)text_buffer, 0xff);
        _f.local_164 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_164, _f.local_d4);
        draw_text((int)_f.local_cc, 0x78, 0x57, 0);
        break;
    case 6:
        LoadStringA(app_instance, 0x2299, (int)text_buffer, 0xff);
        _f.local_168 = (int)text_buffer;
        draw_text(_f.local_168, 0x78, 0x64, 0);
        goto LAB_004de0e0;
        trim_name((int)(engine_names + mail[param_1][page_choice_3].values[1] * 0x14), (int)_f.local_e8);
        LoadStringA(app_instance, 0x229a, (int)text_buffer, 0xff);
        _f.local_16c = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_16c, (int)_f.local_e8);
        _f.local_d0 += 0x10;
        draw_text((int)_f.local_cc, 0x78, _f.local_d0, 0);
        _f.local_d0 += 0x14;
        LoadStringA(app_instance, 0x229b, (int)text_buffer, 0xff);
        _f.local_170 = (int)text_buffer;
        draw_money(_f.local_170, *(int *)(DAT_0069def6 + (mail[param_1][page_choice_3].values[1] << 5)) * 3, 0x78, _f.local_d0, 0);
        goto LAB_004de1cd;
    LAB_004de0e0:
        ;
        trim_name((int)(engine_names + mail[param_1][page_choice_3].values[1] * 0x14), (int)_f.local_e8);
        LoadStringA(app_instance, 0x229c, (int)text_buffer, 0xff);
        _f.local_174 = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_174, (int)_f.local_e8);
        _f.local_d0 += 0x10;
        draw_text((int)_f.local_cc, 0x78, _f.local_d0, 0);
        _f.local_d0 += 0x10;
        LoadStringA(app_instance, 0x229d, (int)text_buffer, 0xff);
        _f.local_178 = (int)text_buffer;
        draw_text(_f.local_178, 0x78, _f.local_d0, 0);
    LAB_004de1cd:
        ;
        _f.local_d4 = (int)(engineer_names + (char)engineers[find_engineer(param_1)].id * 0x14);
        LoadStringA(app_instance, 0x242a, (int)text_buffer, 0xff);
        _f.local_17c = (int)text_buffer;
        sprintf((int)_f.local_cc, _f.local_17c, _f.local_d4);
        draw_text((int)_f.local_cc, 0x78, 0x57, 0);
        break;
    }
    draw_coloured_panel_text(_f.local_d4, 0x122, _f.local_d0 + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(_f.local_d4, 0x122, _f.local_d0 + 0x32, 0);
}
