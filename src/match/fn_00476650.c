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
extern int leave_research_pages();
extern int draw_department_split();
extern int unshared_line_percent();

void design_spending_page_action(void)
{
    int local_1;
    int local_2;
    int local_4;
    int local_3;
    int local_c;
    int local_5;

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
        leave_research_pages();
        return;
    case 4:
        if (teams[player_team].line_share[page_choice_1].overall < 0x64) {
            (teams[player_team].line_share[page_choice_1].overall)++;
        }
        draw_department_split(1);
        return;
    case 5:
        if (teams[player_team].line_share[page_choice_1].overall > 0) {
            (teams[player_team].line_share[page_choice_1].overall)--;
        }
        draw_department_split(1);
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
        local_5 = mouse_x - (page_controls[active_control].left + 0xa);
        local_3 = unshared_line_percent(player_team, page_choice_1);
        local_c = *(short *)(DAT_0069eea0 + player_team * 0xe78 + (active_control - 8) / 3 * 2 + page_choice_1 * 0x18);
        local_4 = (active_control - 8) / 3;
        local_2 = 0x82;
        local_1 = local_4 * 0x14 + 0x82;
        local_5 = local_5 > 0 ? local_5 : 0;
        if (local_5 - local_c > local_3) {
            local_5 = (local_c + 0) + local_3;
        }
        *(short *)(DAT_0069eea0 + player_team * 0xe78 + (active_control - 8) / 3 * 2 + page_choice_1 * 0x18) = local_5;
        return;
        break;
    default:
        icon_bar_action();
        return;
    }
}
