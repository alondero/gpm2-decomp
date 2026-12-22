// MATCH: exact
// Oracle function at virtual address 0x004dc5f0.

#include "team.h"

extern char DAT_005beb92[];
extern char DAT_005beb96[];
extern char DAT_005beb9a[];
extern char DAT_005beb9e[];
extern char DAT_005beba2[];
extern int page_choice_3;
extern char text_buffer[];
extern char text_colour;
extern char title_buffer[];
extern int app_instance;
extern char DAT_0071a8a0[];
extern char DAT_0071a8a4[];
extern char DAT_0071a8a8[];
extern char DAT_0071a8ac[];
extern char DAT_0071a8b0[];
extern char DAT_0071a8b4[];
extern char DAT_0071a8b8[];
extern char DAT_0071a8bc[];
extern char manager_names[];
extern int draw_text();
extern int draw_coloured_panel_text();
extern int trim_name();
extern int prefixed_money_text();
extern int FUN_004a6420();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004dc5f0(int team)
{
#pragma pack(push, 1)
    struct {
        int local_120;
        int text;
        int format;
        int format_2;
        int format_3;
        int text_2;
        int local_108;
        int format_4;
        int format_5;
        int format_6;
        int text_3;
        int format_7;
        char trimmed[32];
        int text_4;
        int y;
        char text_5[200];
    } _f;
#pragma pack(pop)

    _f.y = 0x7c;
    LoadStringA(app_instance, 0xfe8, (int)text_buffer, 0xff);
    _f.format_7 = (int)text_buffer;
    sprintf((int)_f.text_5, _f.format_7, trim_name(*(int *)(manager_names + teams[team].manager * 4), (int)_f.trimmed));
    draw_text((int)_f.text_5, 0x78, _f.y, 0);
    _f.y += 0x10;
    switch (((int (*)[735])(DAT_005beb92 + page_choice_3 * 0x2a))[team][0]) {
    case 0x14:
        LoadStringA(app_instance, 0x229e, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        draw_text(_f.text_3, 0x78, 0x64, 0);
        if ((unsigned int)teams[team].loan_races_left < 0x20) {
            LoadStringA(app_instance, 0x229f, (int)text_buffer, 0xff);
            _f.format_6 = (int)text_buffer;
            sprintf((int)_f.text_5, _f.format_6, prefixed_money_text((int)DAT_0071a8a0, ((int (*)[735])(DAT_005beb96 + page_choice_3 * 0x2a))[team][0]));
            _f.y += 0x10;
            draw_text((int)_f.text_5, 0x78, _f.y, 0);
        }
        else {
            LoadStringA(app_instance, 0x22a0, (int)text_buffer, 0xff);
            _f.format_5 = (int)text_buffer;
            sprintf((int)_f.text_5, _f.format_5, prefixed_money_text((int)DAT_0071a8a4, ((int (*)[735])(DAT_005beb96 + page_choice_3 * 0x2a))[team][0]));
            _f.y += 0x10;
            draw_text((int)_f.text_5, 0x78, _f.y, 0);
        }
        LoadStringA(app_instance, 0x22a1, (int)text_buffer, 0xff);
        _f.format_4 = (int)text_buffer;
        sprintf((int)_f.text_5, _f.format_4, prefixed_money_text((int)DAT_0071a8ac, ((int (*)[735])(DAT_005beb9a + page_choice_3 * 0x2a))[team][0]), ((int (*)[735])(DAT_005beb9e + page_choice_3 * 0x2a))[team][0], FUN_004a6420((int)DAT_0071a8a8, ((int (*)[735])(DAT_005beba2 + page_choice_3 * 0x2a))[team][0]));
        _f.y += 0x10;
        draw_text((int)_f.text_5, 0x78, _f.y, 0);
        LoadStringA(app_instance, 0xa18, (int)text_buffer, 0xff);
        _f.text_4 = (int)text_buffer;
        LoadStringA(app_instance, 0x22a2, (int)title_buffer, 0xff);
        _f.local_108 = (int)title_buffer;
        sprintf((int)_f.text_5, _f.local_108, _f.text_4);
        draw_text((int)_f.text_5, 0x78, 0x57, 0);
        break;
    case 0x15:
        LoadStringA(app_instance, 0x22a3, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        draw_text(_f.text_2, 0x78, 0x64, 0);
        if ((unsigned int)teams[team].loan_races_left > 0) {
            LoadStringA(app_instance, 0x22a4, (int)text_buffer, 0xff);
            _f.format_3 = (int)text_buffer;
            sprintf((int)_f.text_5, _f.format_3, prefixed_money_text((int)DAT_0071a8b0, ((int (*)[735])(DAT_005beb96 + page_choice_3 * 0x2a))[team][0]));
            _f.y += 0x10;
            draw_text((int)_f.text_5, 0x78, _f.y, 0);
            LoadStringA(app_instance, 0x22a5, (int)text_buffer, 0xff);
            _f.format_2 = (int)text_buffer;
            sprintf((int)_f.text_5, _f.format_2, prefixed_money_text((int)DAT_0071a8b8, ((int (*)[735])(DAT_005beb9a + page_choice_3 * 0x2a))[team][0]), ((int (*)[735])(DAT_005beba2 + page_choice_3 * 0x2a))[team][0], FUN_004a6420((int)DAT_0071a8b4, ((int (*)[735])(DAT_005beb9e + page_choice_3 * 0x2a))[team][0]));
            _f.y += 0x10;
            draw_text((int)_f.text_5, 0x78, _f.y, 0);
        }
        else {
            LoadStringA(app_instance, 0x22a6, (int)text_buffer, 0xff);
            _f.format = (int)text_buffer;
            sprintf((int)_f.text_5, _f.format, prefixed_money_text((int)DAT_0071a8bc, ((int (*)[735])(DAT_005beb96 + page_choice_3 * 0x2a))[team][0]));
            _f.y += 0x10;
            draw_text((int)_f.text_5, 0x78, _f.y, 0);
            _f.y += 0x10;
            LoadStringA(app_instance, 0x22a7, (int)text_buffer, 0xff);
            _f.text = (int)text_buffer;
            draw_text(_f.text, 0x78, _f.y, 0);
        }
        LoadStringA(app_instance, 0xa18, (int)text_buffer, 0xff);
        _f.text_4 = (int)text_buffer;
        LoadStringA(app_instance, 0x22a2, (int)title_buffer, 0xff);
        _f.local_120 = (int)title_buffer;
        sprintf((int)_f.text_5, _f.local_120, _f.text_4);
        draw_text((int)_f.text_5, 0x78, 0x57, 0);
        break;
    }
    draw_coloured_panel_text(_f.text_4, 0x122, _f.y + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(_f.text_4, 0x122, _f.y + 0x32, 0);
}
