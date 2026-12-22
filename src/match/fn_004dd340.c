// MATCH: exact
// Oracle function at virtual address 0x004dd340.

#include "engine.h"
#include "mail.h"
#include "staff.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int page_choice_3;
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

void FUN_004dd340(int team)
{
#pragma pack(push, 1)
    struct {
        int format;
        int text;
        int format_2;
        int prefix;
        int format_3;
        int text_2;
        int format_4;
        int text_3;
        int format_5;
        int text_4;
        int format_6;
        int format_7;
        int text_5;
        int text_6;
        int format_8;
        int format_9;
        int text_7;
        int text_8;
        int format_10;
        int format_11;
        int text_9;
        int text_10;
        int format_12;
        int text_11;
        int text_12;
        int format_13;
        int text_13;
        int format_14;
        int text_14;
        int text_15;
        int format_15;
        int text_16;
        int format_16;
        int text_17;
        int text_18;
        int format_17;
        int text_19;
        char trimmed[20];
        int title;
        int y;
        char text_20[200];
        int x;
    } _f;
#pragma pack(pop)

    _f.y = 0x7c;
    switch (mail[team][page_choice_3].values[0]) {
    case 0:
        LoadStringA(app_instance, 0x22b3, (int)text_buffer, 0xff);
        _f.text_19 = (int)text_buffer;
        draw_text(_f.text_19, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x22ae, (int)text_buffer, 0xff);
        _f.format_17 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_17, (int)(DAT_006be750 + mail[team][page_choice_3].values[1] * 0x24));
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_20, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0x22ab, (int)text_buffer, 0xff);
        _f.text_18 = (int)text_buffer;
        draw_text(_f.text_18, _f.x, _f.y, 0);
        _f.y += 0x10;
        LoadStringA(app_instance, 0x22ac, (int)text_buffer, 0xff);
        _f.text_17 = (int)text_buffer;
        draw_text(_f.text_17, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.format_16 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_16, _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    case 1:
        LoadStringA(app_instance, 0x22b2, (int)text_buffer, 0xff);
        _f.text_16 = (int)text_buffer;
        draw_text(_f.text_16, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x22af, (int)text_buffer, 0xff);
        _f.format_15 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_15, (int)(DAT_006bec10 + mail[team][page_choice_3].values[1] * 0x24));
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_20, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0x22ab, (int)text_buffer, 0xff);
        _f.text_15 = (int)text_buffer;
        draw_text(_f.text_15, _f.x, _f.y, 0);
        _f.y += 0x10;
        LoadStringA(app_instance, 0x22ac, (int)text_buffer, 0xff);
        _f.text_14 = (int)text_buffer;
        draw_text(_f.text_14, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.format_14 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_14, _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    case 4:
        LoadStringA(app_instance, 0x22b1, (int)text_buffer, 0xff);
        _f.text_13 = (int)text_buffer;
        draw_text(_f.text_13, 0x78, 0x64, 0);
        LoadStringA(app_instance, 0x22b0, (int)text_buffer, 0xff);
        _f.format_13 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_13, (int)(DAT_006e8b10 + mail[team][page_choice_3].values[1] * 0x24));
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_20, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0x22ab, (int)text_buffer, 0xff);
        _f.text_12 = (int)text_buffer;
        draw_text(_f.text_12, _f.x, _f.y, 0);
        _f.y += 0x10;
        LoadStringA(app_instance, 0x22ac, (int)text_buffer, 0xff);
        _f.text_11 = (int)text_buffer;
        draw_text(_f.text_11, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.format_12 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_12, _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    case 5:
        LoadStringA(app_instance, 0x22b3, (int)text_buffer, 0xff);
        _f.text_10 = (int)text_buffer;
        draw_text(_f.text_10, 0x78, 0x64, 0);
        _f.y += 0x10;
        LoadStringA(app_instance, 0x238c, (int)text_buffer, 0xff);
        _f.text_9 = (int)text_buffer;
        draw_text(_f.text_9, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0x22ad, (int)text_buffer, 0xff);
        _f.format_11 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_11, (int)(DAT_006be750 + mail[team][page_choice_3].values[1] * 0x24));
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_20, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.format_10 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_10, _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    case 2:
        LoadStringA(app_instance, 0x22b2, (int)text_buffer, 0xff);
        _f.text_8 = (int)text_buffer;
        draw_text(_f.text_8, 0x78, 0x64, 0);
        _f.y += 0x10;
        LoadStringA(app_instance, 0x22b4, (int)text_buffer, 0xff);
        _f.text_7 = (int)text_buffer;
        draw_text(_f.text_7, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0x22ad, (int)text_buffer, 0xff);
        _f.format_9 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_9, (int)(DAT_006bec10 + mail[team][page_choice_3].values[1] * 0x24));
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_20, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.format_8 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_8, _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    case 3:
        LoadStringA(app_instance, 0x22b1, (int)text_buffer, 0xff);
        _f.text_6 = (int)text_buffer;
        draw_text(_f.text_6, 0x78, 0x64, 0);
        _f.y += 0x10;
        LoadStringA(app_instance, 0x22b5, (int)text_buffer, 0xff);
        _f.text_5 = (int)text_buffer;
        draw_text(_f.text_5, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0x22ad, (int)text_buffer, 0xff);
        _f.format_7 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_7, (int)(DAT_006e8b10 + mail[team][page_choice_3].values[1] * 0x24));
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_20, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        LoadStringA(app_instance, 0x22a2, (int)text_buffer, 0xff);
        _f.format_6 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_6, _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    case 7:
        LoadStringA(app_instance, 0x2296, (int)text_buffer, 0xff);
        _f.text_4 = (int)text_buffer;
        draw_text(_f.text_4, 0x78, 0x64, 0);
        trim_name((int)(manufacturer_names + mail[team][page_choice_3].values[1] * 0x14), (int)_f.trimmed);
        LoadStringA(app_instance, 0x2297, (int)text_buffer, 0xff);
        _f.format_5 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_5, (int)_f.trimmed);
        _f.y += 0x10;
        draw_text((int)_f.text_20, 0x78, _f.y, 0);
        _f.y += 0x10;
        LoadStringA(app_instance, 0x2298, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        draw_text(_f.text_3, 0x78, _f.y, 0);
        _f.title = (int)(engineer_names + (char)engineers[find_engineer(team)].id * 0x14);
        LoadStringA(app_instance, 0x242a, (int)text_buffer, 0xff);
        _f.format_4 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_4, _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    case 6:
        LoadStringA(app_instance, 0x2299, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        draw_text(_f.text_2, 0x78, 0x64, 0);
        goto LAB_004de0e0;
        trim_name((int)(engine_names + mail[team][page_choice_3].values[1] * 0x14), (int)_f.trimmed);
        LoadStringA(app_instance, 0x229a, (int)text_buffer, 0xff);
        _f.format_3 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_3, (int)_f.trimmed);
        _f.y += 0x10;
        draw_text((int)_f.text_20, 0x78, _f.y, 0);
        _f.y += 0x14;
        LoadStringA(app_instance, 0x229b, (int)text_buffer, 0xff);
        _f.prefix = (int)text_buffer;
        draw_money(_f.prefix, engines[mail[team][page_choice_3].values[1]].price * 3, 0x78, _f.y, 0);
        goto LAB_004de1cd;
    LAB_004de0e0:
        ;
        trim_name((int)(engine_names + mail[team][page_choice_3].values[1] * 0x14), (int)_f.trimmed);
        LoadStringA(app_instance, 0x229c, (int)text_buffer, 0xff);
        _f.format_2 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_2, (int)_f.trimmed);
        _f.y += 0x10;
        draw_text((int)_f.text_20, 0x78, _f.y, 0);
        _f.y += 0x10;
        LoadStringA(app_instance, 0x229d, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        draw_text(_f.text, 0x78, _f.y, 0);
    LAB_004de1cd:
        ;
        _f.title = (int)(engineer_names + (char)engineers[find_engineer(team)].id * 0x14);
        LoadStringA(app_instance, 0x242a, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format, _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    }
    draw_coloured_panel_text(_f.title, 0x122, _f.y + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(_f.title, 0x122, _f.y + 0x32, 0);
}
