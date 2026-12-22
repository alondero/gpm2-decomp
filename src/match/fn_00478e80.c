// MATCH: exact
// Oracle function at virtual address 0x00478e80.

#include "team.h"

extern char DAT_00692f74[];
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
extern int FUN_00450770();
extern int icon_bar_action();
extern int FUN_00475ec0();
extern int FUN_00476390();
extern int FUN_00476ab0();
extern int show_research_projects_page();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void research_project_page_action(void)
{
    int local_3c_p;
    int local_38_b;
    int local_34_b;
    int local_30_b;
    int local_2c_p;
    int local_28_b;
    int local_24_b;
    int local_20_b;
    int local_1c_a;
    int local_18_b;
    int local_14_b;
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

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
            FUN_00450770();
            LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
            local_28_b = (int)title_buffer;
            LoadStringA(app_instance, 0x1f2c, (int)text_buffer, 0xff);
            local_2c_p = (int)text_buffer;
            show_message(main_window, local_2c_p, local_28_b, 0);
        }
        else {
            local_4_l = (active_control - 4) / 3;
            if (*(short *)(DAT_0069eea0 + page_choice_2 * 2 + player_team * 0xe78 + local_4_l * 0x18) < 0x64 && FUN_00476ab0(player_team, local_4_l) > 0) {
                (teams[player_team].line_share[local_4_l].line[page_choice_2])++;
            }
            unsaved_changes = 1;
            FUN_00475ec0(page_choice_2, local_4_l, 2);
            FUN_00476390(local_4_l, 1);
        }
        return;
    case 5:
    case 8:
    case 0xb:
        if (teams[player_team].line_progress[page_choice_2] == 0x64) {
            FUN_00450770();
            LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
            local_30_b = (int)title_buffer;
            LoadStringA(app_instance, 0x1f2c, (int)text_buffer, 0xff);
            local_34_b = (int)text_buffer;
            show_message(main_window, local_34_b, local_30_b, 0);
        }
        else {
            local_4_l = (active_control - 5) / 3;
            if (*(short *)(DAT_0069eea0 + page_choice_2 * 2 + player_team * 0xe78 + local_4_l * 0x18) > 0) {
                (teams[player_team].line_share[local_4_l].line[page_choice_2])--;
            }
            unsaved_changes = 1;
            FUN_00475ec0(page_choice_2, local_4_l, 2);
            FUN_00476390(local_4_l, 1);
        }
        return;
    case 6:
    case 9:
    case 0xc:
        if (teams[player_team].line_progress[page_choice_2] == 0x64) {
            FUN_00450770();
            LoadStringA(app_instance, 0x67, (int)title_buffer, 0xff);
            local_38_b = (int)title_buffer;
            LoadStringA(app_instance, 0x1f2c, (int)text_buffer, 0xff);
            local_3c_p = (int)text_buffer;
            show_message(main_window, local_3c_p, local_38_b, 0);
            return;
        }
        local_4_l = (active_control - 6) / 3;
        local_1c_a = mouse_x - (*(int *)(DAT_00692f74 + (active_control << 6)) + 4);
        local_14_b = FUN_00476ab0(player_team, local_4_l);
        local_10_f = *(short *)(DAT_0069eea0 + page_choice_2 * 2 + player_team * 0xe78 + local_4_l * 0x18);
        local_18_b = (active_control - 6) / 3;
        local_c_g = 0x82;
        local_8 = local_18_b * 0x14 + 0x82;
        local_1c_a = local_1c_a > 0 ? local_1c_a : 0;
        if (local_1c_a - local_10_f > local_14_b) {
            local_1c_a = local_10_f + local_14_b;
        }
        *(short *)(DAT_0069eea0 + page_choice_2 * 2 + player_team * 0xe78 + local_4_l * 0x18) = local_1c_a;
        FUN_00475ec0(page_choice_2, local_4_l, 2);
        FUN_00476390(local_4_l, 1);
        unsaved_changes = 1;
        return;
        break;
    default:
        icon_bar_action();
        return;
    }
}
