// MATCH: exact
// Oracle function at virtual address 0x00462210.

#include "part.h"
#include "team.h"

extern char DAT_00692f74[];
extern char DAT_00692f9c[];
extern int page_choice_1;
extern int page_choice_2;
extern char DAT_0069f16c[];
extern char unsaved_changes;
extern int mouse_x;
extern char text_buffer[];
extern short player_team;
extern char DAT_006e574c[];
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern char part_count[];
extern int active_control;
extern int advance_game();
extern int draw_team_bar();
extern int show_message();
extern int FUN_00450650();
extern int FUN_00450770();
extern int icon_bar_action();
extern int FUN_00453950();
extern int show_manufacturing_page();
extern int FUN_00461de0();
extern int FUN_00461ed0();
extern int FUN_00461fe0();
extern int FUN_00462050();
extern int book_payment();
extern int money_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void manufacturing_page_action(void)
{
#pragma pack(push, 1)
    struct {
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
        char local_12c[300];
    } _f;
#pragma pack(pop)

    _f.local_148 = active_control - 5;
    _f.local_13c = _f.local_148 % 3;
    if (ui_mode == 0xa) {
        _f.local_150 = *(int *)(DAT_006e574c + (panel_control << 6));
    }
    else {
        _f.local_150 = *(int *)(DAT_00692f9c + (active_control << 6));
    }
    _f.local_134 = _f.local_150 + page_choice_1;
    _f.local_144 = (int)(&teams[player_team].part_allocation[_f.local_134]);
    _f.local_138 = (int)(&teams[player_team].line_share[1]);
    _f.local_140 = 0;
    _f.local_14c = 0;
    _f.local_130 = active_control;
    switch (active_control) {
    case 0:
        advance_game(0);
        return;
    case 1:
        FUN_00453950();
        return;
    case 2:
        if (page_choice_1 == 0) {
            page_choice_1 = 0xb;
            page_choice_2 = 7;
        }
        else {
            page_choice_1 = 0;
            page_choice_2 = 9;
        }
        show_manufacturing_page();
        return;
    case 3:
        if (*(short *)(_f.local_138) > 0) {
            (*(short *)(_f.local_138))--;
        }
        FUN_00461de0(1);
        return;
    case 4:
        if (*(short *)(_f.local_138) < 0x64) {
            (*(short *)(_f.local_138))++;
        }
        FUN_00461de0(1);
        return;
    default:
        if (ui_mode == 0xa) {
            _f.local_15c = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_15c = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (_f.local_15c >= 0x64) {
            icon_bar_action();
        }
        else {
            if (*(unsigned char *)(DAT_0069f16c + (int)((unsigned int)*(unsigned char *)(part_count + _f.local_134) - 1 + player_team * 0xe78) + _f.local_134 * 0x10) == *(unsigned char *)(part_count + _f.local_134) - 1) {
                FUN_00450770();
                active_control = 0x270f;
                LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
                _f.local_160 = (int)title_buffer;
                LoadStringA(app_instance, 0x1f2c, (int)text_buffer, 0xff);
                _f.local_164 = (int)text_buffer;
                show_message(main_window, _f.local_164, _f.local_160, 0);
                return;
            }
            else {
                if (teams[player_team].part_stage[_f.local_134] >= 0xa) {
                    FUN_00450770();
                    active_control = 0x270f;
                    LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
                    _f.local_168 = (int)title_buffer;
                    LoadStringA(app_instance, 0x23a6, (int)text_buffer, 0xff);
                    _f.local_16c = (int)text_buffer;
                    show_message(main_window, _f.local_16c, _f.local_168, 0);
                    return;
                }
            }
            if (teams[player_team].part_facility_hired[_f.local_134] == 1) {
                _f.local_140 = 1;
            }
            else {
                if (_f.local_134 <= 7) {
                    if (teams[player_team].facility_state[4] != 2) {
                        _f.local_140 = 2;
                    }
                    else {
                        _f.local_140 = 1;
                    }
                }
                else {
                    if (teams[player_team].facility_state[2] != 2) {
                        _f.local_140 = 2;
                    }
                    else {
                        _f.local_140 = 1;
                    }
                }
            }
            if (_f.local_140 == 2) {
                _f.local_14c = parts[(*(unsigned char *)(part_count + _f.local_134) + (_f.local_134 << 4)) - 1].cost * 2;
                if ((unsigned int)_f.local_14c < 0x3e8) {
                    _f.local_14c = 0x3e8;
                }
                LoadStringA(app_instance, 0x1d27, (int)text_buffer, 0xff);
                _f.local_170 = (int)text_buffer;
                sprintf((int)_f.local_12c, _f.local_170, money_text(_f.local_14c));
                _f.local_130 = active_control;
                FUN_00450770();
                active_control = 0x270f;
                LoadStringA(app_instance, 0x1d28, (int)text_buffer, 0xff);
                _f.local_174 = (int)text_buffer;
                if (show_message(main_window, (int)_f.local_12c, _f.local_174, 4) == 6) {
                    book_payment(player_team, 0xf, _f.local_14c);
                    teams[player_team].part_facility_hired[_f.local_134] = 1;
                    draw_team_bar(1);
                    active_control = _f.local_130;
                    FUN_00450650();
                }
                else {
                    _f.local_140 = 0;
                    FUN_00450770();
                }
            }
            if (_f.local_140 != 0) {
                unsaved_changes = 1;
                if (_f.local_13c == 2) {
                    _f.local_158 = (mouse_x - *(int *)(DAT_00692f74 + (active_control << 6))) - 0x19;
                    _f.local_154 = FUN_00461fe0(player_team) + *(unsigned char *)(_f.local_144);
                    _f.local_158 = ((&_f.local_154)[0] < _f.local_158 ? (&_f.local_154)[0] : _f.local_158) > 0 ? ((&_f.local_154)[0] < _f.local_158 ? (&_f.local_154)[0] : _f.local_158) : 0;
                    if (_f.local_154 - _f.local_158 > 0) {
                        *(char *)(_f.local_144) = (char)_f.local_158;
                    }
                    else {
                        *(char *)(_f.local_144) = (char)_f.local_154;
                    }
                }
                else {
                    if (_f.local_13c == 0 && FUN_00461fe0(player_team) > 0) {
                        (*(char *)(_f.local_144))++;
                    }
                    else {
                        if (_f.local_13c == 1 && *(unsigned char *)(_f.local_144) > 0) {
                            (*(char *)(_f.local_144))--;
                        }
                    }
                }
                FUN_00462050(_f.local_150, 1);
                FUN_00461ed0(1);
                if (_f.local_140 == 2) {
                    FUN_00450770();
                }
            }
        }
        return;
    }
}
