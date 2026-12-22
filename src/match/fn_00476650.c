// MATCH: exact
// Oracle function at virtual address 0x00476650.

#include "control.h"
#include "team.h"

extern int page_choice_1;
extern char DAT_0069eea0[];
extern int mouse_x;
extern short player_team;
extern int active_control;
extern int advance_game();
extern int show_page();
extern int icon_bar_action();
extern int FUN_004757b0();
extern int FUN_00476520();
extern int unshared_line_percent();

void design_spending_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (active_control) {
    case 0:
        advance_game(0);
        return;
    case 1:
        if (page_choice_1 > 0) {
            page_choice_1--;
        }
        else {
            page_choice_1 = 2;
        }
        show_page(0);
        return;
    case 2:
        if (page_choice_1 >= 2) {
            page_choice_1 = 0;
        }
        else {
            page_choice_1++;
        }
        show_page(0);
        return;
    case 3:
        FUN_004757b0();
        return;
    case 4:
        if (teams[player_team].line_share[page_choice_1].overall < 0x64) {
            (teams[player_team].line_share[page_choice_1].overall)++;
        }
        FUN_00476520(1);
        return;
    case 5:
        if (teams[player_team].line_share[page_choice_1].overall > 0) {
            (teams[player_team].line_share[page_choice_1].overall)--;
        }
        FUN_00476520(1);
        return;
    case 6:
    case 9:
    case 0xc:
    case 0xf:
    case 0x12:
    case 0x15:
    case 0x18:
    case 0x1b:
    case 0x1e:
        if (*(short *)(DAT_0069eea0 + player_team * 0xe78 + (active_control - 6) / 3 * 2 + page_choice_1 * 0x18) < 0x64 && unshared_line_percent(player_team, page_choice_1) > 0) {
            (*(short *)(DAT_0069eea0 + player_team * 0xe78 + (active_control - 6) / 3 * 2 + page_choice_1 * 0x18))++;
        }
        return;
    case 7:
    case 0xa:
    case 0xd:
    case 0x10:
    case 0x13:
    case 0x16:
    case 0x19:
    case 0x1c:
    case 0x1f:
        if (*(short *)(DAT_0069eea0 + player_team * 0xe78 + (active_control - 7) / 3 * 2 + page_choice_1 * 0x18) > 0) {
            (*(short *)(DAT_0069eea0 + player_team * 0xe78 + (active_control - 7) / 3 * 2 + page_choice_1 * 0x18))--;
        }
        return;
    case 8:
    case 0xb:
    case 0xe:
    case 0x11:
    case 0x14:
    case 0x17:
    case 0x1a:
    case 0x1d:
    case 0x20:
        _f.local_18 = mouse_x - (page_controls[active_control].left + 0xa);
        _f.local_10 = unshared_line_percent(player_team, page_choice_1);
        _f.local_c = *(short *)(DAT_0069eea0 + player_team * 0xe78 + (active_control - 8) / 3 * 2 + page_choice_1 * 0x18);
        _f.local_14 = (active_control - 8) / 3;
        _f.local_8 = 0x82;
        _f.local_4 = _f.local_14 * 0x14 + 0x82;
        _f.local_18 = _f.local_18 > 0 ? _f.local_18 : 0;
        if (_f.local_18 - _f.local_c > _f.local_10) {
            _f.local_18 = ((&_f.local_c)[0] + 0) + _f.local_10;
        }
        *(short *)(DAT_0069eea0 + player_team * 0xe78 + (active_control - 8) / 3 * 2 + page_choice_1 * 0x18) = _f.local_18;
        return;
        break;
    default:
        icon_bar_action();
        return;
    }
}
