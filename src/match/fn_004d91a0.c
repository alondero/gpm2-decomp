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

void FUN_004d91a0(int team)
{
#pragma pack(push, 1)
    struct {
        int format;
        int text;
        int format_2;
        int text_2;
        int text_3;
        int format_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int text_9;
        int text_10;
        int text_11;
        int text_12;
        int format_4;
        int format_5;
        int format_6;
        int text_13;
        int text_14;
        int format_7;
        int text_15;
        int format_8;
        int format_9;
        int title;
        int format_10;
        int title_2;
        int format_11;
        int text_16;
        int text_17;
        char text_18[252];
        int text_19;
        int y;
        int string_id;
        int x;
        char text_20[252];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.y = 0x8c;
    if (*(int *)(DAT_005beb92 + team * 0xb7c + page_choice_3 * 0x2a) == 5) {
        LoadStringA(app_instance, 0x3b7f, (int)text_buffer, 0xff);
        _f.text_17 = (int)text_buffer;
        draw_text(_f.text_17, 0x78, 0x64, 0);
    }
    else {
        LoadStringA(app_instance, 0xbb8, (int)text_buffer, 0xff);
        _f.text_16 = (int)text_buffer;
        draw_text(_f.text_16, 0x78, 0x64, 0);
    }
    _f.text_19 = (int)(designer_names + find_designer(team) * 0x14);
    LoadStringA(app_instance, 0xbdc, (int)text_buffer, 0xff);
    _f.format_11 = (int)text_buffer;
    sprintf((int)_f.text_18, _f.format_11, _f.text_19);
    switch (*(int *)(DAT_005beb92 + team * 0xb7c + page_choice_3 * 0x2a)) {
    case 5:
        _f.string_id = *(int *)(DAT_005beb9a + team * 0xb7c + page_choice_3 * 0x2a);
        if (_f.string_id != 0) {
            LoadStringA(app_instance, *(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a) + 0x1cca, (int)title_buffer, 0xff);
            _f.title_2 = (int)title_buffer;
            LoadStringA(app_instance, 0x3b80, (int)text_buffer, 0xff);
            _f.format_10 = (int)text_buffer;
            sprintf((int)_f.text_20, _f.format_10, _f.title_2, _f.string_id);
        }
        else {
            LoadStringA(app_instance, *(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a) + 0x1cca, (int)title_buffer, 0xff);
            _f.title = (int)title_buffer;
            LoadStringA(app_instance, 0x3b7e, (int)text_buffer, 0xff);
            _f.format_9 = (int)text_buffer;
            sprintf((int)_f.text_20, _f.format_9, _f.title);
        }
        draw_text((int)_f.text_20, 0x78, _f.y, 0);
        break;
    case 0:
        LoadStringA(app_instance, 0xbb9, (int)text_buffer, 0xff);
        _f.format_8 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_8, *(int *)(DAT_0071e6f8 + *(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a) * 4));
        draw_text((int)_f.text_20, 0x78, _f.y, 0);
        _f.y += 0x10;
        _f.string_id = *(int *)(DAT_005beb9a + team * 0xb7c + page_choice_3 * 0x2a);
        if ((_f.string_id & 0x20) != 0) {
            LoadStringA(app_instance, 0xbbc, (int)text_buffer, 0xff);
            _f.text_15 = (int)text_buffer;
            draw_text(_f.text_15, 0x78, _f.y, 0);
            _f.y += 0x14;
        }
        else {
            _f.local_4 = (unsigned int)(*(int *)(DAT_005beba2 + team * 0xb7c + page_choice_3 * 0x2a) * 0x64) / *(int *)(DAT_005bebae + team * 0xb7c + page_choice_3 * 0x2a);
            if ((unsigned int)_f.local_4 >= 0x64) {
                _f.local_4 = 0x63;
            }
            if ((_f.string_id & 2) != 0) {
                LoadStringA(app_instance, 0xbbd, (int)text_buffer, 0xff);
                _f.format_7 = (int)text_buffer;
                sprintf((int)_f.text_20, _f.format_7, _f.local_4);
                _f.y += 0x10;
                draw_text((int)_f.text_20, 0x78, _f.y, 0);
            }
            else {
                _f.y += 0x10;
                LoadStringA(app_instance, 0xbbe, (int)text_buffer, 0xff);
                _f.text_14 = (int)text_buffer;
                draw_text(_f.text_14, 0x78, _f.y, 0);
            }
            if ((unsigned int)_f.local_4 > 0x32) {
                _f.local_4 = (unsigned int)(*(int *)(DAT_005beba6 + team * 0xb7c + page_choice_3 * 0x2a) * 0x64) / *(int *)(DAT_005bebae + team * 0xb7c + page_choice_3 * 0x2a);
                if ((unsigned int)_f.local_4 >= 0x64) {
                    _f.local_4 = 0x63;
                }
                if ((_f.string_id & 4) != 0) {
                    _f.y += 0x10;
                    LoadStringA(app_instance, 0xbbf, (int)text_buffer, 0xff);
                    _f.text_13 = (int)text_buffer;
                    draw_text(_f.text_13, 0x78, _f.y, 0);
                }
                else {
                    if ((_f.string_id & 8) != 0) {
                        LoadStringA(app_instance, 0xbc0, (int)text_buffer, 0xff);
                        _f.format_6 = (int)text_buffer;
                        sprintf((int)_f.text_20, _f.format_6, _f.local_4);
                        _f.y += 0x10;
                        draw_text((int)_f.text_20, 0x78, _f.y, 0);
                    }
                }
                _f.local_4 = (unsigned int)(*(int *)(DAT_005beba6 + team * 0xb7c + page_choice_3 * 0x2a) * 0x64) / *(int *)(DAT_005bebae + team * 0xb7c + page_choice_3 * 0x2a);
                if ((_f.string_id & 0x10) == 0 && (_f.string_id & 0x40) != 0 && (unsigned int)_f.local_4 > 0x32) {
                    _f.local_4 = (unsigned int)(*(int *)(DAT_005bebaa + team * 0xb7c + page_choice_3 * 0x2a) * 0x190) / *(int *)(DAT_005bebae + team * 0xb7c + page_choice_3 * 0x2a);
                    if ((unsigned int)_f.local_4 >= 0x64) {
                        _f.local_4 = 0x63;
                    }
                    LoadStringA(app_instance, 0xbc2, (int)text_buffer, 0xff);
                    _f.format_5 = (int)text_buffer;
                    sprintf((int)_f.text_20, _f.format_5, _f.local_4);
                    _f.y += 0x10;
                    draw_text((int)_f.text_20, 0x78, _f.y, 0);
                    _f.text_19 = (int)(engineer_names + find_engineer(team) * 0x14);
                    LoadStringA(app_instance, 0xbdc, (int)text_buffer, 0xff);
                    _f.format_4 = (int)text_buffer;
                    sprintf((int)_f.text_18, _f.format_4, _f.text_19);
                }
            }
        }
        _f.y += 0x10;
        if ((_f.string_id & 0x380) != 0) {
            LoadStringA(app_instance, 0xbc3, (int)text_buffer, 0xff);
            _f.text_12 = (int)text_buffer;
            draw_text(_f.text_12, 0x78, _f.y, 0);
            _f.x = 0x78;
            _f.y += 0x10;
            switch ((unsigned int)(_f.string_id & 0x380) >> 7) {
            case 1:
                LoadStringA(app_instance, 0xbc4, (int)text_buffer, 0xff);
                _f.text_11 = (int)text_buffer;
                _f.x = draw_text(_f.text_11, _f.x, _f.y, 0);
                break;
            case 2:
                LoadStringA(app_instance, 0xbc5, (int)text_buffer, 0xff);
                _f.text_10 = (int)text_buffer;
                _f.x = draw_text(_f.text_10, _f.x, _f.y, 0);
                break;
            case 3:
                LoadStringA(app_instance, 0xbc6, (int)text_buffer, 0xff);
                _f.text_9 = (int)text_buffer;
                _f.x = draw_text(_f.text_9, _f.x, _f.y, 0);
                break;
            case 4:
                LoadStringA(app_instance, 0xbc7, (int)text_buffer, 0xff);
                _f.text_8 = (int)text_buffer;
                _f.x = draw_text(_f.text_8, _f.x, _f.y, 0);
                break;
            case 5:
                LoadStringA(app_instance, 0xbc8, (int)text_buffer, 0xff);
                _f.text_7 = (int)text_buffer;
                _f.x = draw_text(_f.text_7, _f.x, _f.y, 0);
                break;
            case 6:
                LoadStringA(app_instance, 0xbc9, (int)text_buffer, 0xff);
                _f.text_6 = (int)text_buffer;
                _f.x = draw_text(_f.text_6, _f.x, _f.y, 0);
                break;
            case 7:
                LoadStringA(app_instance, 0xbca, (int)text_buffer, 0xff);
                _f.text_5 = (int)text_buffer;
                _f.x = draw_text(_f.text_5, _f.x, _f.y, 0);
                break;
            }
            LoadStringA(app_instance, 0xbcb, (int)text_buffer, 0xff);
            _f.text_4 = (int)text_buffer;
            draw_text(_f.text_4, _f.x, _f.y, 0);
            _f.y += 0x10;
        }
        if (teams[player_team].line_progress[*(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a)] >= 0xa) {
            LoadStringA(app_instance, 0xbdb, (int)text_buffer, 0xff);
            _f.format_3 = (int)text_buffer;
            sprintf((int)_f.text_20, _f.format_3, teams[player_team].line_progress[*(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a)] / 0xa);
            _f.y += 0x10;
            draw_text((int)_f.text_20, 0x78, _f.y, 0);
        }
        break;
    case 3:
        _f.string_id = 0x20d0;
        if (*(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a) == 0) {
            _f.string_id++;
        }
        LoadStringA(app_instance, _f.string_id, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        draw_text(_f.text_3, 0x78, _f.y, 0);
        _f.y += 0x10;
        break;
    case 1:
        LoadStringA(app_instance, 0x20d2, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        draw_text(_f.text_2, 0x78, _f.y, 0);
        _f.y += 0x10;
        break;
    case 2:
        LoadStringA(app_instance, 0x20d3, (int)text_buffer, 0xff);
        _f.format_2 = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format_2, *(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a));
        _f.x = draw_text((int)_f.text_20, 0x78, _f.y, 0);
        _f.y += 0x1e;
        LoadStringA(app_instance, 0x20d4, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        draw_text(_f.text, 0x78, _f.y, 0);
        break;
    case 4:
        LoadStringA(app_instance, 0x2359, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.text_20, _f.format, *(int *)(component_names + *(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a) * 4));
        draw_text((int)_f.text_20, 0x78, _f.y, 0);
        break;
    }
    draw_text((int)_f.text_18, 0x78, 0x57, 0);
    draw_coloured_panel_text(_f.text_19, 0x122, _f.y + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(_f.text_19, 0x122, _f.y + 0x32, 0);
}
