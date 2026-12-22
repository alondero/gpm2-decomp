// MATCH: exact
// Oracle function at virtual address 0x004daca0.

#include "driver.h"

extern char DAT_005beb92[];
extern char DAT_005beb96[];
extern int page_choice_3;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_text();
extern int driver_name();
extern int draw_coloured_panel_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void FUN_004daca0(int param_1)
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
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    _f.local_d4 = 0x68;
    LoadStringA(app_instance, 0xfaa, (int)text_buffer, 0xff);
    _f.local_d8 = (int)text_buffer;
    sprintf((int)_f.local_c8, _f.local_d8);
    draw_text((int)_f.local_c8, 0x78, 0x57, 0);
    _f.local_d4 += 0x10;
    LoadStringA(app_instance, 0xfab, (int)text_buffer, 0xff);
    _f.local_dc = (int)text_buffer;
    _f.local_d0 = draw_text(_f.local_dc, 0x78, _f.local_d4, 0);
    _f.local_d4 += 0x10;
    switch (*(int *)(DAT_005beb96 + param_1 * 0xb7c + page_choice_3 * 0x2a)) {
    case 0:
        LoadStringA(app_instance, 0xfc1, (int)text_buffer, 0xff);
        _f.local_e0 = (int)text_buffer;
        sprintf((int)_f.local_c8, _f.local_e0, driver_name(*(int *)(DAT_005beb92 + param_1 * 0xb7c + page_choice_3 * 0x2a)));
        _f.local_d4 += 0x10;
        _f.local_d0 = draw_text((int)_f.local_c8, 0x78, _f.local_d4, 0);
        _f.local_cc = (char)drivers[*(int *)(DAT_005beb92 + param_1 * 0xb7c + page_choice_3 * 0x2a)].absence_races;
        LoadStringA(app_instance, 0xfc2, (int)text_buffer, 0xff);
        _f.local_e4 = (int)text_buffer;
        sprintf((int)_f.local_c8, _f.local_e4, _f.local_cc);
        _f.local_d4 += 0x10;
        _f.local_d0 = draw_text((int)_f.local_c8, 0x78, _f.local_d4, 0);
        break;
    default:
        if ((unsigned int)*(int *)(DAT_005beb96 + param_1 * 0xb7c + page_choice_3 * 0x2a) >= 0x64) {
            _f.local_d4 += 0x10;
            LoadStringA(app_instance, 0xc80, (int)text_buffer, 0xff);
            _f.local_e8 = (int)text_buffer;
            _f.local_d0 = draw_text(_f.local_e8, 0x78, _f.local_d4, 0);
            LoadStringA(app_instance, 0xc81, (int)text_buffer, 0xff);
            _f.local_ec = (int)text_buffer;
            sprintf((int)_f.local_c8, _f.local_ec, driver_name(*(int *)(DAT_005beb92 + param_1 * 0xb7c + page_choice_3 * 0x2a)));
            _f.local_d4 += 0x10;
            _f.local_d0 = draw_text((int)_f.local_c8, 0x78, _f.local_d4, 0);
            _f.local_d4 += 0x10;
            LoadStringA(app_instance, 0xc82, (int)text_buffer, 0xff);
            _f.local_f0 = (int)text_buffer;
            _f.local_d0 = draw_text(_f.local_f0, 0x78, _f.local_d4, 0);
        }
        else {
            _f.local_d4 += 0x10;
            LoadStringA(app_instance, 0xfac, (int)text_buffer, 0xff);
            _f.local_f4 = (int)text_buffer;
            _f.local_d0 = draw_text(_f.local_f4, 0x78, _f.local_d4, 0);
            LoadStringA(app_instance, 0xfad, (int)text_buffer, 0xff);
            _f.local_f8 = (int)text_buffer;
            sprintf((int)_f.local_c8, _f.local_f8, driver_name(*(int *)(DAT_005beb92 + param_1 * 0xb7c + page_choice_3 * 0x2a)));
            _f.local_d4 += 0x10;
            _f.local_d0 = draw_text((int)_f.local_c8, 0x78, _f.local_d4, 0);
            switch (*(int *)(DAT_005beb96 + param_1 * 0xb7c + page_choice_3 * 0x2a)) {
            case 1:
                LoadStringA(app_instance, 0xfae, (int)text_buffer, 0xff);
                _f.local_fc = (int)text_buffer;
                sprintf((int)_f.local_c8, _f.local_fc);
                break;
            case 2:
                LoadStringA(app_instance, 0xfaf, (int)text_buffer, 0xff);
                _f.local_100 = (int)text_buffer;
                sprintf((int)_f.local_c8, _f.local_100);
                break;
            case 3:
                LoadStringA(app_instance, 0xfb0, (int)text_buffer, 0xff);
                _f.local_104 = (int)text_buffer;
                sprintf((int)_f.local_c8, _f.local_104);
                break;
            case 4:
                LoadStringA(app_instance, 0xfb1, (int)text_buffer, 0xff);
                _f.local_108 = (int)text_buffer;
                sprintf((int)_f.local_c8, _f.local_108);
                break;
            case 5:
                LoadStringA(app_instance, 0xfbe, (int)text_buffer, 0xff);
                _f.local_10c = (int)text_buffer;
                sprintf((int)_f.local_c8, _f.local_10c);
                break;
            default:
                LoadStringA(app_instance, 0xfbf, (int)text_buffer, 0xff);
                _f.local_110 = (int)text_buffer;
                sprintf((int)_f.local_c8, _f.local_110);
                break;
            }
            _f.local_d0 = draw_text((int)_f.local_c8, _f.local_d0, _f.local_d4, 0);
        }
        break;
    }
    if (*(int *)(DAT_005beb96 + param_1 * 0xb7c + page_choice_3 * 0x2a) == 0x64) {
        LoadStringA(app_instance, 0xc83, (int)text_buffer, 0xff);
        _f.local_114 = (int)text_buffer;
        strcpy((int)_f.local_c8, _f.local_114);
    }
    else {
        LoadStringA(app_instance, 0xfc0, (int)text_buffer, 0xff);
        _f.local_118 = (int)text_buffer;
        strcpy((int)_f.local_c8, _f.local_118);
    }
    _f.local_d4 += 0x20;
    _f.local_d0 = draw_text((int)_f.local_c8, 0x78, _f.local_d4, 0);
    LoadStringA(app_instance, 0xfca, (int)text_buffer, 0xff);
    _f.local_11c = (int)text_buffer;
    draw_coloured_panel_text(_f.local_11c, 0x122, _f.local_d4 + 0x20, 0xb);
    text_colour = 0xb;
    LoadStringA(app_instance, 0xfca, (int)text_buffer, 0xff);
    _f.local_120 = (int)text_buffer;
    draw_text(_f.local_120, 0x122, _f.local_d4 + 0x32, 0);
}
