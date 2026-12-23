// MATCH: exact
// Oracle function at virtual address 0x004dd340.

#include "text.h"
#include "supplier.h"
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
extern char text_buffer[];
extern char text_colour;
extern char title_buffer[];
extern int app_instance;
extern int draw_text();
extern int draw_coloured_panel_text();
extern int find_engineer();
extern int trim_name();
extern int draw_money();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_supplier_mail(int team)
{
#pragma pack(push, 1)
    struct {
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
        draw_text(load_text(0x22b3), 0x78, 0x64, 0);
        sprintf((int)_f.text_20, load_text(0x22ae), (int)(parts_suppliers[mail[team][page_choice_3].values[1]].name));
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_20, 0x78, _f.y, 0);
        draw_text(load_text(0x22ab), _f.x, _f.y, 0);
        _f.y += 0x10;
        draw_text(load_text(0x22ac), 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        sprintf((int)_f.text_20, load_text(0x22a2), _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    case 1:
        draw_text(load_text(0x22b2), 0x78, 0x64, 0);
        sprintf((int)_f.text_20, load_text(0x22af), (int)(tyre_suppliers[mail[team][page_choice_3].values[1]].name));
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_20, 0x78, _f.y, 0);
        draw_text(load_text(0x22ab), _f.x, _f.y, 0);
        _f.y += 0x10;
        draw_text(load_text(0x22ac), 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        sprintf((int)_f.text_20, load_text(0x22a2), _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    case 4:
        draw_text(load_text(0x22b1), 0x78, 0x64, 0);
        sprintf((int)_f.text_20, load_text(0x22b0), (int)(fuel_suppliers[mail[team][page_choice_3].values[1]].name));
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_20, 0x78, _f.y, 0);
        draw_text(load_text(0x22ab), _f.x, _f.y, 0);
        _f.y += 0x10;
        draw_text(load_text(0x22ac), 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        sprintf((int)_f.text_20, load_text(0x22a2), _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    case 5:
        draw_text(load_text(0x22b3), 0x78, 0x64, 0);
        _f.y += 0x10;
        draw_text(load_text(0x238c), 0x78, _f.y, 0);
        sprintf((int)_f.text_20, load_text(0x22ad), (int)(parts_suppliers[mail[team][page_choice_3].values[1]].name));
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_20, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        sprintf((int)_f.text_20, load_text(0x22a2), _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    case 2:
        draw_text(load_text(0x22b2), 0x78, 0x64, 0);
        _f.y += 0x10;
        draw_text(load_text(0x22b4), 0x78, _f.y, 0);
        sprintf((int)_f.text_20, load_text(0x22ad), (int)(tyre_suppliers[mail[team][page_choice_3].values[1]].name));
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_20, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        sprintf((int)_f.text_20, load_text(0x22a2), _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    case 3:
        draw_text(load_text(0x22b1), 0x78, 0x64, 0);
        _f.y += 0x10;
        draw_text(load_text(0x22b5), 0x78, _f.y, 0);
        sprintf((int)_f.text_20, load_text(0x22ad), (int)(fuel_suppliers[mail[team][page_choice_3].values[1]].name));
        _f.y += 0x10;
        _f.x = draw_text((int)_f.text_20, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        sprintf((int)_f.text_20, load_text(0x22a2), _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    case 7:
        draw_text(load_text(0x2296), 0x78, 0x64, 0);
        trim_name((int)(manufacturer_names + mail[team][page_choice_3].values[1] * 0x14), (int)_f.trimmed);
        sprintf((int)_f.text_20, load_text(0x2297), (int)_f.trimmed);
        _f.y += 0x10;
        draw_text((int)_f.text_20, 0x78, _f.y, 0);
        _f.y += 0x10;
        draw_text(load_text(0x2298), 0x78, _f.y, 0);
        _f.title = (int)(engineer_names + engineers[find_engineer(team)].id * 0x14);
        sprintf((int)_f.text_20, load_text(0x242a), _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    case 6:
        draw_text(load_text(0x2299), 0x78, 0x64, 0);
        goto LAB_004de0e0;
        trim_name((int)(engine_names + mail[team][page_choice_3].values[1] * 0x14), (int)_f.trimmed);
        sprintf((int)_f.text_20, load_text(0x229a), (int)_f.trimmed);
        _f.y += 0x10;
        draw_text((int)_f.text_20, 0x78, _f.y, 0);
        _f.y += 0x14;
        draw_money(load_text(0x229b), engines[mail[team][page_choice_3].values[1]].price * 3, 0x78, _f.y, 0);
        goto LAB_004de1cd;
    LAB_004de0e0:
        ;
        trim_name((int)(engine_names + mail[team][page_choice_3].values[1] * 0x14), (int)_f.trimmed);
        sprintf((int)_f.text_20, load_text(0x229c), (int)_f.trimmed);
        _f.y += 0x10;
        draw_text((int)_f.text_20, 0x78, _f.y, 0);
        _f.y += 0x10;
        draw_text(load_text(0x229d), 0x78, _f.y, 0);
    LAB_004de1cd:
        ;
        _f.title = (int)(engineer_names + engineers[find_engineer(team)].id * 0x14);
        sprintf((int)_f.text_20, load_text(0x242a), _f.title);
        draw_text((int)_f.text_20, 0x78, 0x57, 0);
        break;
    }
    draw_coloured_panel_text(_f.title, 0x122, _f.y + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(_f.title, 0x122, _f.y + 0x32, 0);
}
