// MATCH: exact
// Oracle function at virtual address 0x00462210.

#include "control.h"
#include "part.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char DAT_0069f16c[];
extern char unsaved_changes;
extern int mouse_x;
extern char text_buffer[];
extern short player_team;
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
        int title;
        int format;
        int text;
        int title_2;
        int text_2;
        int title_3;
        int control_value;
        int local_158;
        int local_154;
        int control_value_2;
        int amount;
        int local_148;
        int part_allocation;
        int local_140;
        int local_13c;
        int line_share;
        int local_134;
        int control;
        char text_3[300];
    } _f;
#pragma pack(pop)

    _f.local_148 = active_control - 5;
    _f.local_13c = _f.local_148 % 3;
    if (ui_mode == 0xa) {
        _f.control_value_2 = panel_controls[panel_control].value;
    }
    else {
        _f.control_value_2 = page_controls[active_control].value;
    }
    _f.local_134 = _f.control_value_2 + page_choice_1;
    _f.part_allocation = (int)(&teams[player_team].part_allocation[_f.local_134]);
    _f.line_share = (int)(&teams[player_team].line_share[1]);
    _f.local_140 = 0;
    _f.amount = 0;
    _f.control = active_control;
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
        if (*(short *)(_f.line_share) > 0) {
            (*(short *)(_f.line_share))--;
        }
        FUN_00461de0(1);
        return;
    case 4:
        if (*(short *)(_f.line_share) < 0x64) {
            (*(short *)(_f.line_share))++;
        }
        FUN_00461de0(1);
        return;
    default:
        if (ui_mode == 0xa) {
            _f.control_value = panel_controls[panel_control].value;
        }
        else {
            _f.control_value = page_controls[active_control].value;
        }
        if (_f.control_value >= 0x64) {
            icon_bar_action();
        }
        else {
            if (*(unsigned char *)(DAT_0069f16c + (int)((unsigned int)*(unsigned char *)(part_count + _f.local_134) - 1 + player_team * 0xe78) + _f.local_134 * 0x10) == *(unsigned char *)(part_count + _f.local_134) - 1) {
                FUN_00450770();
                active_control = 0x270f;
                LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
                _f.title_3 = (int)title_buffer;
                LoadStringA(app_instance, 0x1f2c, (int)text_buffer, 0xff);
                _f.text_2 = (int)text_buffer;
                show_message(main_window, _f.text_2, _f.title_3, 0);
                return;
            }
            else {
                if (teams[player_team].part_stage[_f.local_134] >= 0xa) {
                    FUN_00450770();
                    active_control = 0x270f;
                    LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
                    _f.title_2 = (int)title_buffer;
                    LoadStringA(app_instance, 0x23a6, (int)text_buffer, 0xff);
                    _f.text = (int)text_buffer;
                    show_message(main_window, _f.text, _f.title_2, 0);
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
                _f.amount = parts[(*(unsigned char *)(part_count + _f.local_134) + (_f.local_134 << 4)) - 1].cost * 2;
                if ((unsigned int)_f.amount < 0x3e8) {
                    _f.amount = 0x3e8;
                }
                LoadStringA(app_instance, 0x1d27, (int)text_buffer, 0xff);
                _f.format = (int)text_buffer;
                sprintf((int)_f.text_3, _f.format, money_text(_f.amount));
                _f.control = active_control;
                FUN_00450770();
                active_control = 0x270f;
                LoadStringA(app_instance, 0x1d28, (int)text_buffer, 0xff);
                _f.title = (int)text_buffer;
                if (show_message(main_window, (int)_f.text_3, _f.title, 4) == 6) {
                    book_payment(player_team, 0xf, _f.amount);
                    teams[player_team].part_facility_hired[_f.local_134] = 1;
                    draw_team_bar(1);
                    active_control = _f.control;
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
                    _f.local_158 = (mouse_x - page_controls[active_control].left) - 0x19;
                    _f.local_154 = FUN_00461fe0(player_team) + *(unsigned char *)(_f.part_allocation);
                    _f.local_158 = ((&_f.local_154)[0] < _f.local_158 ? (&_f.local_154)[0] : _f.local_158) > 0 ? ((&_f.local_154)[0] < _f.local_158 ? (&_f.local_154)[0] : _f.local_158) : 0;
                    if (_f.local_154 - _f.local_158 > 0) {
                        *(char *)(_f.part_allocation) = (char)_f.local_158;
                    }
                    else {
                        *(char *)(_f.part_allocation) = (char)_f.local_154;
                    }
                }
                else {
                    if (_f.local_13c == 0 && FUN_00461fe0(player_team) > 0) {
                        (*(char *)(_f.part_allocation))++;
                    }
                    else {
                        if (_f.local_13c == 1 && *(unsigned char *)(_f.part_allocation) > 0) {
                            (*(char *)(_f.part_allocation))--;
                        }
                    }
                }
                FUN_00462050(_f.control_value_2, 1);
                FUN_00461ed0(1);
                if (_f.local_140 == 2) {
                    FUN_00450770();
                }
            }
        }
        return;
    }
}
