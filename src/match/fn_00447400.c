// MATCH: exact
// Oracle function at virtual address 0x00447400.

#include "control.h"
#include "team.h"

extern short page_context;
extern int page_choice_2;
extern int page_choice_3;
extern char ui_mode;
extern int scratch_buffer;
extern int panel_control;
extern int active_control;
extern int close_panel();
extern int restart_teams_panel();
extern int return_to_teams_panel();
extern int draw_livery_prompt();
extern int draw_livery_row();
extern int shade_control();
extern int enable_control();
extern int restore_control_area();

void car_colours_panel_action(void)
{
    int this_team;
    int this_livery;
    int scratch_buffer_k;
    int control_value_7;
    int local_14;
    int local_18;
    int control_value_2;

    this_team = 0;
    scratch_buffer_k = scratch_buffer;
    switch (panel_control) {
    case 1:
        for (; this_team < 0xd; this_team++) {
            teams[this_team].livery = *(char *)(scratch_buffer_k);
            scratch_buffer_k += 4;
        }
    case 0:
        close_panel(4);
        if (page_context == 1) {
            return_to_teams_panel();
        }
        else {
            if (page_context == 2) {
                restart_teams_panel();
            }
        }
        return;
    case 2:
        this_livery = page_choice_2;
        page_choice_2 = -1;
        if (ui_mode == 0xa) {
            control_value_2 = panel_controls[panel_control].value;
        }
        else {
            control_value_2 = page_controls[active_control].value;
        }
        draw_livery_row(control_value_2, 1);
        draw_livery_row(this_livery, 1);
        page_choice_3 = 0;
        draw_livery_prompt(1);
        shade_control(2, 0);
        restore_control_area(2, 1);
        return;
    default:
        if (page_choice_3 == 0) {
            this_livery = page_choice_2;
            if (ui_mode == 0xa) {
                page_choice_2 = panel_controls[panel_control].value;
            }
            else {
                page_choice_2 = page_controls[active_control].value;
            }
            draw_livery_row(this_livery, 1);
            draw_livery_row(page_choice_2, 1);
            page_choice_3 = 1;
            draw_livery_prompt(1);
            enable_control(2, 1);
        }
        else {
            this_livery = teams[page_choice_2].livery;
            if (ui_mode == 0xa) {
                local_14 = panel_controls[panel_control].value;
            }
            else {
                local_14 = page_controls[active_control].value;
            }
            teams[page_choice_2].livery = teams[local_14].livery;
            if (ui_mode == 0xa) {
                local_18 = panel_controls[panel_control].value;
            }
            else {
                local_18 = page_controls[active_control].value;
            }
            teams[local_18].livery = (char)this_livery;
            this_livery = page_choice_2;
            page_choice_2 = -1;
            if (ui_mode == 0xa) {
                control_value_7 = panel_controls[panel_control].value;
            }
            else {
                control_value_7 = page_controls[active_control].value;
            }
            draw_livery_row(control_value_7, 1);
            draw_livery_row(this_livery, 1);
            page_choice_3 = 0;
            draw_livery_prompt(1);
            shade_control(2, 0);
            restore_control_area(2, 1);
        }
        return;
    }
}
