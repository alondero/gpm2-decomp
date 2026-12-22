// MATCH: exact
// Oracle function at virtual address 0x0044b680.

#include "control.h"

extern int link_choice;
extern int network_players;
extern int players_connected;
extern int page_choice_1;
extern int panel_y;
extern char ui_mode;
extern int panel_control;
extern int active_control;
extern int close_panel();
extern int show_career_options_page();
extern int draw_wide_button();
extern int show_link_play_panel();
extern int set_link_play_buttons();
extern int FUN_0044b5d0();
extern int show_link_team_selection_panel();
extern int use_game_link_handlers();
extern int connect_to_player();
extern int show_link_settings_dialog();
extern int start_network_game();
extern int tell_players_leaving();
extern int create_chat_window();
extern int ask_master_or_slave();

void old_link_play_panel_action(void)
{
    int local_8;
    int control_value_2;
    int the_control_value;

    if (panel_control < 3) {
        if (page_choice_1 == 1) {
            switch (panel_control) {
            case 0:
                close_panel(4);
                show_career_options_page();
                return;
            case 1:
            case 2:
                players_connected = 0;
                link_choice = 1;
                if (connect_to_player(panel_control == 2 ? 1 : 0) != 0) {
                    close_panel(4);
                    network_players = 2;
                    show_link_team_selection_panel();
                }
                else {
                    close_panel(4);
                    show_link_play_panel();
                }
                return;
            }
        }
        else {
            if (panel_control == 1) {
                close_panel(4);
                show_career_options_page();
                return;
            }
        }
    }
    if (ui_mode == 0xa) {
        control_value_2 = panel_controls[panel_control].value;
    }
    else {
        control_value_2 = page_controls[active_control].value;
    }
    if (control_value_2 == 0xa) {
        if (page_choice_1 == 1) {
            panel_control = 4;
        }
        else {
            panel_control = 3;
        }
        old_link_play_panel_action();
        return;
    }
    else {
        if (ui_mode == 0xa) {
            the_control_value = panel_controls[panel_control].value;
        }
        else {
            the_control_value = page_controls[active_control].value;
        }
        if (the_control_value == 0xb) {
            panel_control = 0;
            old_link_play_panel_action();
        }
    }
    switch (panel_control) {
    case 0:
        players_connected = 0;
        switch (page_choice_1) {
        case 1:
            link_choice = 1;
            if (connect_to_player(0) != 0) {
                network_players = 2;
                show_link_team_selection_panel();
            }
            else {
                show_link_play_panel();
            }
            break;
        case 2:
            link_choice = 2;
            use_game_link_handlers();
            local_8 = ask_master_or_slave();
            switch (local_8) {
            case 3:
                tell_players_leaving();
                show_career_options_page();
                break;
            case 0:
                tell_players_leaving();
                break;
            case 1:
            case 2:
                create_chat_window();
                start_network_game(local_8);
                break;
            }
            switch (local_8) {
            case 1:
            case 3:
                break;
            case 2:
                break;
            default:
                close_panel(4);
                show_link_play_panel();
                break;
            }
            goto LAB_0044b97b;
            close_panel(4);
            show_link_play_panel();
        LAB_0044b97b:
            ;
            break;
        }
        return;
    case 1:
        close_panel(4);
        show_career_options_page();
        return;
    case 3:
    case 4:
        if (panel_control - 2 != page_choice_1) {
            local_8 = page_choice_1;
            page_choice_1 = panel_control - 2;
            draw_wide_button(panel_controls[local_8 + 2].left, (local_8 - 1) * 0x1e + panel_y + 0x20, 3, 0, 0x3a9a, local_8 - 1, 1);
            draw_wide_button(panel_controls[page_choice_1 + 2].left, (page_choice_1 - 1) * 0x1e + panel_y + 0x20, 3, 1, 0x3a9a, page_choice_1 - 1, 1);
            FUN_0044b5d0(1);
            set_link_play_buttons(1);
        }
        return;
    case 5:
        show_link_settings_dialog(page_choice_1);
        return;
    }
}
