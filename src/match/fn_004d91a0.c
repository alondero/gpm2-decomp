// MATCH: exact
// Oracle function at virtual address 0x004d91a0.

#include "team.h"

extern char DAT_005beb92[];
extern char DAT_005beb96[];
extern char DAT_005beb9a[];
extern char DAT_005beba2[];
extern char DAT_005beba6[];
extern char DAT_005bebaa[];
extern char DAT_005bebae[];
extern int page_choice_3;
extern char engineer_names[];
extern char designer_names[];
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern char title_buffer[];
extern int app_instance;
extern char component_names[];
extern char DAT_0071e6f8[];
extern int draw_text();
extern int draw_coloured_panel_text();
extern int find_designer();
extern int find_engineer();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004d91a0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_284;
        int local_280;
        int local_27c;
        int local_278;
        int local_274;
        int local_270;
        int local_26c;
        int local_268;
        int local_264;
        int local_260;
        int local_25c;
        int local_258;
        int local_254;
        int local_250;
        int local_24c;
        int local_248;
        int local_244;
        int local_240;
        int local_23c;
        int local_238;
        int local_234;
        int local_230;
        int local_22c;
        int local_228;
        int local_224;
        int local_220;
        int local_21c;
        int local_218;
        int local_214;
        int local_210;
        char local_20c[252];
        int local_110;
        int local_10c;
        int local_108;
        int local_104;
        char local_100[252];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10c = 0x8c;
    if (*(int *)(DAT_005beb92 + param_1 * 0xb7c + page_choice_3 * 0x2a) == 5) {
        LoadStringA(app_instance, 0x3b7f, (int)text_buffer, 0xff);
        _f.local_210 = (int)text_buffer;
        draw_text(_f.local_210, 0x78, 0x64, 0);
    }
    else {
        LoadStringA(app_instance, 0xbb8, (int)text_buffer, 0xff);
        _f.local_214 = (int)text_buffer;
        draw_text(_f.local_214, 0x78, 0x64, 0);
    }
    _f.local_110 = (int)(designer_names + find_designer(param_1) * 0x14);
    LoadStringA(app_instance, 0xbdc, (int)text_buffer, 0xff);
    _f.local_218 = (int)text_buffer;
    sprintf((int)_f.local_20c, _f.local_218, _f.local_110);
    switch (*(int *)(DAT_005beb92 + param_1 * 0xb7c + page_choice_3 * 0x2a)) {
    case 5:
        _f.local_108 = *(int *)(DAT_005beb9a + param_1 * 0xb7c + page_choice_3 * 0x2a);
        if (_f.local_108 != 0) {
            LoadStringA(app_instance, *(int *)(DAT_005beb96 + param_1 * 0xb7c + page_choice_3 * 0x2a) + 0x1cca, (int)title_buffer, 0xff);
            _f.local_21c = (int)title_buffer;
            LoadStringA(app_instance, 0x3b80, (int)text_buffer, 0xff);
            _f.local_220 = (int)text_buffer;
            sprintf((int)_f.local_100, _f.local_220, _f.local_21c, _f.local_108);
        }
        else {
            LoadStringA(app_instance, *(int *)(DAT_005beb96 + param_1 * 0xb7c + page_choice_3 * 0x2a) + 0x1cca, (int)title_buffer, 0xff);
            _f.local_224 = (int)title_buffer;
            LoadStringA(app_instance, 0x3b7e, (int)text_buffer, 0xff);
            _f.local_228 = (int)text_buffer;
            sprintf((int)_f.local_100, _f.local_228, _f.local_224);
        }
        draw_text((int)_f.local_100, 0x78, _f.local_10c, 0);
        break;
    case 0:
        LoadStringA(app_instance, 0xbb9, (int)text_buffer, 0xff);
        _f.local_22c = (int)text_buffer;
        sprintf((int)_f.local_100, _f.local_22c, *(int *)(DAT_0071e6f8 + *(int *)(DAT_005beb96 + param_1 * 0xb7c + page_choice_3 * 0x2a) * 4));
        draw_text((int)_f.local_100, 0x78, _f.local_10c, 0);
        _f.local_10c += 0x10;
        _f.local_108 = *(int *)(DAT_005beb9a + param_1 * 0xb7c + page_choice_3 * 0x2a);
        if ((_f.local_108 & 0x20) != 0) {
            LoadStringA(app_instance, 0xbbc, (int)text_buffer, 0xff);
            _f.local_230 = (int)text_buffer;
            draw_text(_f.local_230, 0x78, _f.local_10c, 0);
            _f.local_10c += 0x14;
        }
        else {
            _f.local_4 = (unsigned int)(*(int *)(DAT_005beba2 + param_1 * 0xb7c + page_choice_3 * 0x2a) * 0x64) / *(int *)(DAT_005bebae + param_1 * 0xb7c + page_choice_3 * 0x2a);
            if ((unsigned int)_f.local_4 >= 0x64) {
                _f.local_4 = 0x63;
            }
            if ((_f.local_108 & 2) != 0) {
                LoadStringA(app_instance, 0xbbd, (int)text_buffer, 0xff);
                _f.local_234 = (int)text_buffer;
                sprintf((int)_f.local_100, _f.local_234, _f.local_4);
                _f.local_10c += 0x10;
                draw_text((int)_f.local_100, 0x78, _f.local_10c, 0);
            }
            else {
                _f.local_10c += 0x10;
                LoadStringA(app_instance, 0xbbe, (int)text_buffer, 0xff);
                _f.local_238 = (int)text_buffer;
                draw_text(_f.local_238, 0x78, _f.local_10c, 0);
            }
            if ((unsigned int)_f.local_4 > 0x32) {
                _f.local_4 = (unsigned int)(*(int *)(DAT_005beba6 + param_1 * 0xb7c + page_choice_3 * 0x2a) * 0x64) / *(int *)(DAT_005bebae + param_1 * 0xb7c + page_choice_3 * 0x2a);
                if ((unsigned int)_f.local_4 >= 0x64) {
                    _f.local_4 = 0x63;
                }
                if ((_f.local_108 & 4) != 0) {
                    _f.local_10c += 0x10;
                    LoadStringA(app_instance, 0xbbf, (int)text_buffer, 0xff);
                    _f.local_23c = (int)text_buffer;
                    draw_text(_f.local_23c, 0x78, _f.local_10c, 0);
                }
                else {
                    if ((_f.local_108 & 8) != 0) {
                        LoadStringA(app_instance, 0xbc0, (int)text_buffer, 0xff);
                        _f.local_240 = (int)text_buffer;
                        sprintf((int)_f.local_100, _f.local_240, _f.local_4);
                        _f.local_10c += 0x10;
                        draw_text((int)_f.local_100, 0x78, _f.local_10c, 0);
                    }
                }
                _f.local_4 = (unsigned int)(*(int *)(DAT_005beba6 + param_1 * 0xb7c + page_choice_3 * 0x2a) * 0x64) / *(int *)(DAT_005bebae + param_1 * 0xb7c + page_choice_3 * 0x2a);
                if ((_f.local_108 & 0x10) == 0 && (_f.local_108 & 0x40) != 0 && (unsigned int)_f.local_4 > 0x32) {
                    _f.local_4 = (unsigned int)(*(int *)(DAT_005bebaa + param_1 * 0xb7c + page_choice_3 * 0x2a) * 0x190) / *(int *)(DAT_005bebae + param_1 * 0xb7c + page_choice_3 * 0x2a);
                    if ((unsigned int)_f.local_4 >= 0x64) {
                        _f.local_4 = 0x63;
                    }
                    LoadStringA(app_instance, 0xbc2, (int)text_buffer, 0xff);
                    _f.local_244 = (int)text_buffer;
                    sprintf((int)_f.local_100, _f.local_244, _f.local_4);
                    _f.local_10c += 0x10;
                    draw_text((int)_f.local_100, 0x78, _f.local_10c, 0);
                    _f.local_110 = (int)(engineer_names + find_engineer(param_1) * 0x14);
                    LoadStringA(app_instance, 0xbdc, (int)text_buffer, 0xff);
                    _f.local_248 = (int)text_buffer;
                    sprintf((int)_f.local_20c, _f.local_248, _f.local_110);
                }
            }
        }
        _f.local_10c += 0x10;
        if ((_f.local_108 & 0x380) != 0) {
            LoadStringA(app_instance, 0xbc3, (int)text_buffer, 0xff);
            _f.local_24c = (int)text_buffer;
            draw_text(_f.local_24c, 0x78, _f.local_10c, 0);
            _f.local_104 = 0x78;
            _f.local_10c += 0x10;
            switch ((unsigned int)(_f.local_108 & 0x380) >> 7) {
            case 1:
                LoadStringA(app_instance, 0xbc4, (int)text_buffer, 0xff);
                _f.local_250 = (int)text_buffer;
                _f.local_104 = draw_text(_f.local_250, _f.local_104, _f.local_10c, 0);
                break;
            case 2:
                LoadStringA(app_instance, 0xbc5, (int)text_buffer, 0xff);
                _f.local_254 = (int)text_buffer;
                _f.local_104 = draw_text(_f.local_254, _f.local_104, _f.local_10c, 0);
                break;
            case 3:
                LoadStringA(app_instance, 0xbc6, (int)text_buffer, 0xff);
                _f.local_258 = (int)text_buffer;
                _f.local_104 = draw_text(_f.local_258, _f.local_104, _f.local_10c, 0);
                break;
            case 4:
                LoadStringA(app_instance, 0xbc7, (int)text_buffer, 0xff);
                _f.local_25c = (int)text_buffer;
                _f.local_104 = draw_text(_f.local_25c, _f.local_104, _f.local_10c, 0);
                break;
            case 5:
                LoadStringA(app_instance, 0xbc8, (int)text_buffer, 0xff);
                _f.local_260 = (int)text_buffer;
                _f.local_104 = draw_text(_f.local_260, _f.local_104, _f.local_10c, 0);
                break;
            case 6:
                LoadStringA(app_instance, 0xbc9, (int)text_buffer, 0xff);
                _f.local_264 = (int)text_buffer;
                _f.local_104 = draw_text(_f.local_264, _f.local_104, _f.local_10c, 0);
                break;
            case 7:
                LoadStringA(app_instance, 0xbca, (int)text_buffer, 0xff);
                _f.local_268 = (int)text_buffer;
                _f.local_104 = draw_text(_f.local_268, _f.local_104, _f.local_10c, 0);
                break;
            }
            LoadStringA(app_instance, 0xbcb, (int)text_buffer, 0xff);
            _f.local_26c = (int)text_buffer;
            draw_text(_f.local_26c, _f.local_104, _f.local_10c, 0);
            _f.local_10c += 0x10;
        }
        if (teams[player_team].line_progress[*(int *)(DAT_005beb96 + param_1 * 0xb7c + page_choice_3 * 0x2a)] >= 0xa) {
            LoadStringA(app_instance, 0xbdb, (int)text_buffer, 0xff);
            _f.local_270 = (int)text_buffer;
            sprintf((int)_f.local_100, _f.local_270, teams[player_team].line_progress[*(int *)(DAT_005beb96 + param_1 * 0xb7c + page_choice_3 * 0x2a)] / 0xa);
            _f.local_10c += 0x10;
            draw_text((int)_f.local_100, 0x78, _f.local_10c, 0);
        }
        break;
    case 3:
        _f.local_108 = 0x20d0;
        if (*(int *)(DAT_005beb96 + param_1 * 0xb7c + page_choice_3 * 0x2a) == 0) {
            _f.local_108++;
        }
        LoadStringA(app_instance, _f.local_108, (int)text_buffer, 0xff);
        _f.local_274 = (int)text_buffer;
        draw_text(_f.local_274, 0x78, _f.local_10c, 0);
        _f.local_10c += 0x10;
        break;
    case 1:
        LoadStringA(app_instance, 0x20d2, (int)text_buffer, 0xff);
        _f.local_278 = (int)text_buffer;
        draw_text(_f.local_278, 0x78, _f.local_10c, 0);
        _f.local_10c += 0x10;
        break;
    case 2:
        LoadStringA(app_instance, 0x20d3, (int)text_buffer, 0xff);
        _f.local_27c = (int)text_buffer;
        sprintf((int)_f.local_100, _f.local_27c, *(int *)(DAT_005beb96 + param_1 * 0xb7c + page_choice_3 * 0x2a));
        _f.local_104 = draw_text((int)_f.local_100, 0x78, _f.local_10c, 0);
        _f.local_10c += 0x1e;
        LoadStringA(app_instance, 0x20d4, (int)text_buffer, 0xff);
        _f.local_280 = (int)text_buffer;
        draw_text(_f.local_280, 0x78, _f.local_10c, 0);
        break;
    case 4:
        LoadStringA(app_instance, 0x2359, (int)text_buffer, 0xff);
        _f.local_284 = (int)text_buffer;
        sprintf((int)_f.local_100, _f.local_284, *(int *)(component_names + *(int *)(DAT_005beb96 + param_1 * 0xb7c + page_choice_3 * 0x2a) * 4));
        draw_text((int)_f.local_100, 0x78, _f.local_10c, 0);
        break;
    }
    draw_text((int)_f.local_20c, 0x78, 0x57, 0);
    draw_coloured_panel_text(_f.local_110, 0x122, _f.local_10c + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(_f.local_110, 0x122, _f.local_10c + 0x32, 0);
}
