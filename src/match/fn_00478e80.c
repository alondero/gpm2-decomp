// MATCH: exact
// Oracle function at virtual address 0x00478e80.

#include "control.h"
#include "team.h"

extern int page_choice_2;
extern char DAT_0069eea0[];
extern char unsaved_changes;
extern int mouse_x;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int active_control;
extern int advance_game();
extern int show_message();
extern int show_page();
extern int release_control();
extern int icon_bar_action();
extern int draw_research_bar();
extern int draw_unallocated_research();
extern int unshared_line_percent();
extern int show_research_projects_page();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void research_project_page_action(void)
{
    int the_text;
    int title_7;
    int text_2;
    int title;
    int text;
    int the_title;
    int local_24_b;
    int local_20_b;
    int local_1c_a;
    int local_18_b;
    int local_14_b;
    int local_10_f;
    int local_c_g;
    int local_8;
    int role_j;

    switch (active_control) {
    case 0:
        advance_game(0);
        return;
    case 1:
        show_research_projects_page();
        return;
    case 2:
        local_20_b = page_choice_2;
        page_choice_2--;
        if (local_20_b == 0) {
            page_choice_2 = 8;
        }
        show_page(0);
        return;
    case 3:
        local_24_b = page_choice_2;
        page_choice_2++;
        if (local_24_b == 8) {
            page_choice_2 = 0;
        }
        show_page(0);
        return;
    case 4:
    case 7:
    case 0xa:
        if (teams[player_team].line_progress[page_choice_2] == 0x64) {
            release_control();
            LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
            the_title = (int)title_buffer;
            LoadStringA(app_instance, 0x1f2c, (int)text_buffer, 0xff);
            text = (int)text_buffer;
            show_message(main_window, text, the_title, 0);
        }
        else {
            role_j = (active_control - 4) / 3;
            if (*(short *)(DAT_0069eea0 + page_choice_2 * 2 + player_team * 0xe78 + role_j * 0x18) < 0x64 && unshared_line_percent(player_team, role_j) > 0) {
                (teams[player_team].line_share[role_j].line[page_choice_2])++;
            }
            unsaved_changes = 1;
            draw_research_bar(page_choice_2, role_j, 2);
            draw_unallocated_research(role_j, 1);
        }
        return;
    case 5:
    case 8:
    case 0xb:
        if (teams[player_team].line_progress[page_choice_2] == 0x64) {
            release_control();
            LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
            title = (int)title_buffer;
            LoadStringA(app_instance, 0x1f2c, (int)text_buffer, 0xff);
            text_2 = (int)text_buffer;
            show_message(main_window, text_2, title, 0);
        }
        else {
            role_j = (active_control - 5) / 3;
            if (*(short *)(DAT_0069eea0 + page_choice_2 * 2 + player_team * 0xe78 + role_j * 0x18) > 0) {
                (teams[player_team].line_share[role_j].line[page_choice_2])--;
            }
            unsaved_changes = 1;
            draw_research_bar(page_choice_2, role_j, 2);
            draw_unallocated_research(role_j, 1);
        }
        return;
    case 6:
    case 9:
    case 0xc:
        if (teams[player_team].line_progress[page_choice_2] == 0x64) {
            release_control();
            LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
            title_7 = (int)title_buffer;
            LoadStringA(app_instance, 0x1f2c, (int)text_buffer, 0xff);
            the_text = (int)text_buffer;
            show_message(main_window, the_text, title_7, 0);
            return;
        }
        role_j = (active_control - 6) / 3;
        local_1c_a = mouse_x - (page_controls[active_control].left + 4);
        local_14_b = unshared_line_percent(player_team, role_j);
        local_10_f = *(short *)(DAT_0069eea0 + page_choice_2 * 2 + player_team * 0xe78 + role_j * 0x18);
        local_18_b = (active_control - 6) / 3;
        local_c_g = 0x82;
        local_8 = local_18_b * 0x14 + 0x82;
        local_1c_a = local_1c_a > 0 ? local_1c_a : 0;
        if (local_1c_a - local_10_f > local_14_b) {
            local_1c_a = local_10_f + local_14_b;
        }
        *(short *)(DAT_0069eea0 + page_choice_2 * 2 + player_team * 0xe78 + role_j * 0x18) = local_1c_a;
        draw_research_bar(page_choice_2, role_j, 2);
        draw_unallocated_research(role_j, 1);
        unsaved_changes = 1;
        return;
        break;
    default:
        icon_bar_action();
        return;
    }
}
