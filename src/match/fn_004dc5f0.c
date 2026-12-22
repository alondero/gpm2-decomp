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

void FUN_004dc5f0(int param_1)
{
#pragma pack(push, 1)
    struct {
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
        char local_f0[32];
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    _f.local_cc = 0x7c;
    LoadStringA(app_instance, 0xfe8, (int)text_buffer, 0xff);
    _f.local_f4 = (int)text_buffer;
    sprintf((int)_f.local_c8, _f.local_f4, trim_name(*(int *)(manager_names + teams[param_1].manager * 4), (int)_f.local_f0));
    draw_text((int)_f.local_c8, 0x78, _f.local_cc, 0);
    _f.local_cc += 0x10;
    switch (((int (*)[735])(DAT_005beb92 + page_choice_3 * 0x2a))[param_1][0]) {
    case 0x14:
        LoadStringA(app_instance, 0x229e, (int)text_buffer, 0xff);
        _f.local_f8 = (int)text_buffer;
        draw_text(_f.local_f8, 0x78, 0x64, 0);
        if ((unsigned int)teams[param_1].loan_races_left < 0x20) {
            LoadStringA(app_instance, 0x229f, (int)text_buffer, 0xff);
            _f.local_fc = (int)text_buffer;
            sprintf((int)_f.local_c8, _f.local_fc, prefixed_money_text((int)DAT_0071a8a0, ((int (*)[735])(DAT_005beb96 + page_choice_3 * 0x2a))[param_1][0]));
            _f.local_cc += 0x10;
            draw_text((int)_f.local_c8, 0x78, _f.local_cc, 0);
        }
        else {
            LoadStringA(app_instance, 0x22a0, (int)text_buffer, 0xff);
            _f.local_100 = (int)text_buffer;
            sprintf((int)_f.local_c8, _f.local_100, prefixed_money_text((int)DAT_0071a8a4, ((int (*)[735])(DAT_005beb96 + page_choice_3 * 0x2a))[param_1][0]));
            _f.local_cc += 0x10;
            draw_text((int)_f.local_c8, 0x78, _f.local_cc, 0);
        }
        LoadStringA(app_instance, 0x22a1, (int)text_buffer, 0xff);
        _f.local_104 = (int)text_buffer;
        sprintf((int)_f.local_c8, _f.local_104, prefixed_money_text((int)DAT_0071a8ac, ((int (*)[735])(DAT_005beb9a + page_choice_3 * 0x2a))[param_1][0]), ((int (*)[735])(DAT_005beb9e + page_choice_3 * 0x2a))[param_1][0], FUN_004a6420((int)DAT_0071a8a8, ((int (*)[735])(DAT_005beba2 + page_choice_3 * 0x2a))[param_1][0]));
        _f.local_cc += 0x10;
        draw_text((int)_f.local_c8, 0x78, _f.local_cc, 0);
        LoadStringA(app_instance, 0xa18, (int)text_buffer, 0xff);
        _f.local_d0 = (int)text_buffer;
        LoadStringA(app_instance, 0x22a2, (int)title_buffer, 0xff);
        _f.local_108 = (int)title_buffer;
        sprintf((int)_f.local_c8, _f.local_108, _f.local_d0);
        draw_text((int)_f.local_c8, 0x78, 0x57, 0);
        break;
    case 0x15:
        LoadStringA(app_instance, 0x22a3, (int)text_buffer, 0xff);
        _f.local_10c = (int)text_buffer;
        draw_text(_f.local_10c, 0x78, 0x64, 0);
        if ((unsigned int)teams[param_1].loan_races_left > 0) {
            LoadStringA(app_instance, 0x22a4, (int)text_buffer, 0xff);
            _f.local_110 = (int)text_buffer;
            sprintf((int)_f.local_c8, _f.local_110, prefixed_money_text((int)DAT_0071a8b0, ((int (*)[735])(DAT_005beb96 + page_choice_3 * 0x2a))[param_1][0]));
            _f.local_cc += 0x10;
            draw_text((int)_f.local_c8, 0x78, _f.local_cc, 0);
            LoadStringA(app_instance, 0x22a5, (int)text_buffer, 0xff);
            _f.local_114 = (int)text_buffer;
            sprintf((int)_f.local_c8, _f.local_114, prefixed_money_text((int)DAT_0071a8b8, ((int (*)[735])(DAT_005beb9a + page_choice_3 * 0x2a))[param_1][0]), ((int (*)[735])(DAT_005beba2 + page_choice_3 * 0x2a))[param_1][0], FUN_004a6420((int)DAT_0071a8b4, ((int (*)[735])(DAT_005beb9e + page_choice_3 * 0x2a))[param_1][0]));
            _f.local_cc += 0x10;
            draw_text((int)_f.local_c8, 0x78, _f.local_cc, 0);
        }
        else {
            LoadStringA(app_instance, 0x22a6, (int)text_buffer, 0xff);
            _f.local_118 = (int)text_buffer;
            sprintf((int)_f.local_c8, _f.local_118, prefixed_money_text((int)DAT_0071a8bc, ((int (*)[735])(DAT_005beb96 + page_choice_3 * 0x2a))[param_1][0]));
            _f.local_cc += 0x10;
            draw_text((int)_f.local_c8, 0x78, _f.local_cc, 0);
            _f.local_cc += 0x10;
            LoadStringA(app_instance, 0x22a7, (int)text_buffer, 0xff);
            _f.local_11c = (int)text_buffer;
            draw_text(_f.local_11c, 0x78, _f.local_cc, 0);
        }
        LoadStringA(app_instance, 0xa18, (int)text_buffer, 0xff);
        _f.local_d0 = (int)text_buffer;
        LoadStringA(app_instance, 0x22a2, (int)title_buffer, 0xff);
        _f.local_120 = (int)title_buffer;
        sprintf((int)_f.local_c8, _f.local_120, _f.local_d0);
        draw_text((int)_f.local_c8, 0x78, 0x57, 0);
        break;
    }
    draw_coloured_panel_text(_f.local_d0, 0x122, _f.local_cc + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(_f.local_d0, 0x122, _f.local_cc + 0x32, 0);
}
