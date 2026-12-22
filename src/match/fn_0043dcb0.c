// MATCH: exact
// Oracle function at virtual address 0x0043dcb0.

#include "control.h"
#include "team.h"

extern char chosen_value[];
extern int page_choice_1;
extern int page_choice_2;
extern int mouse_x;
extern int panel_y;
extern int panel_x;
extern int graphics_buffer;
extern int panel_control;
extern int close_panel();
extern int refresh_panel();
extern int draw_picture();
extern int restart_teams_panel();
extern int draw_outline();
extern int return_to_teams_panel();
extern int show_quick_start_page();
extern int shade_box();

void team_logo_panel_action(void)
{
    int local_1;
    int the_picture;
    int k;
    int n;
    int local_3;
    int local_c;

    local_1 = (mouse_x - panel_controls[2].left) / 0x26;
    the_picture = *(int *)chosen_value;
    switch (panel_control) {
    case 0:
        teams[page_choice_1].logo = *(char *)chosen_value;
    case 1:
        close_panel(4);
        if (page_choice_2 == 0) {
            restart_teams_panel();
        }
        else {
            if (page_choice_2 == 1) {
                return_to_teams_panel();
            }
            else {
                if (page_choice_2 == 2) {
                    show_quick_start_page();
                }
            }
        }
        return;
    case 2:
        *(int *)chosen_value = local_1;
        break;
    case 3:
        *(int *)chosen_value = local_1 + 8;
        break;
    case 4:
        *(int *)chosen_value = local_1 + 0x10;
        break;
    case 5:
        *(int *)chosen_value = local_1 + 0x18;
        break;
    case 6:
        *(int *)chosen_value = local_1 + 0x20;
        break;
    case 7:
        if (*(int *)chosen_value % 8 != 0) {
            (*(int *)chosen_value)--;
        }
        else {
            panel_control = 0;
        }
        break;
    case 8:
        if (*(int *)chosen_value % 8 != 7) {
            (*(int *)chosen_value)++;
        }
        else {
            panel_control = 0;
        }
        break;
    case 9:
        if (*(int *)chosen_value > 7) {
            *(int *)chosen_value -= 8;
        }
        else {
            panel_control = 0;
        }
        break;
    case 0xa:
        if (*(int *)chosen_value < 0x20) {
            *(int *)chosen_value += 8;
        }
        else {
            panel_control = 0;
        }
        break;
    }
    if (panel_control != 0) {
        local_3 = panel_x + 0x19;
        local_c = panel_y + 0x37;
        k = the_picture % 8 * 0x26 + local_3;
        n = the_picture / 8 * 0x26 + local_c;
        shade_box(k - 2, n - 2, 0x24, 0x24, 0x700);
        draw_picture(the_picture, k, n, 0x20, 0x20, graphics_buffer);
        k = *(int *)chosen_value % 8 * 0x26 + local_3;
        n = *(int *)chosen_value / 8 * 0x26 + local_c;
        draw_outline(k - 2, n - 2, 0x24, 0x24, 0xb);
        refresh_panel();
    }
}
