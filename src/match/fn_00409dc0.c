// MATCH: exact
// Oracle function at virtual address 0x00409dc0.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int network_mode;
extern char new_game_is_open;
extern short race_index;
extern int menu_last_line;
extern char text_buffer[];
extern char menus_are_on;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern unsigned char developer_mode;
extern char open_menu_number;
extern unsigned char team_bar_shown;
extern int menu_needs_redraw;
extern int highlighted_line;
extern short current_year;
extern int menu_title_at_mouse();
extern int open_menu(char);
extern int show_help();
extern int show_about_message();
extern int close_menu();
extern int menu_line_at_mouse();
extern int restore_menu_area();
extern int highlight_menu_line();
extern int show_race_news_options_panel();
extern int show_sound_options_panel();
extern int show_toolbar_options_page();
extern int show_credits_panel();
extern int load_saved_game();
extern int ask_to_save_or_load();
extern int ask_to_restart();
extern int ask_to_leave_race();
extern int save_screen();
extern int show_customise_game_panel();
extern int show_main_picture_page();
extern int refresh_area();
extern int show_message();
extern int count_human_teams();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void advance_game(char key)
{
    int local_8;
    int the_text;
    char the_menu;
    int title_3;
    int text;
    int title;
    int title_7;
    int text_2;
    int local_12;

    local_12 = 0x270f;
    local_8 = 0;
    the_menu = 0;
    if (team_bar_shown == 0) {
    }
    else {
        if (key == 0 && menu_title_at_mouse() != 0) {
            local_8 = 1;
        }
        switch (key) {
        case 0x25:
            if (open_menu_number == 2) {
                the_menu = 1;
                local_8 = 1;
            }
            else {
                if (open_menu_number == 3) {
                    the_menu = 2;
                    local_8 = 1;
                }
                else {
                    return;
                }
            }
            break;
        case 0x27:
            if (open_menu_number == 1) {
                the_menu = 2;
                local_8 = 1;
            }
            else {
                if (open_menu_number == 2) {
                    the_menu = 3;
                    local_8 = 1;
                }
                else {
                    return;
                }
            }
            break;
        case 0x26:
            if (highlighted_line > 0) {
                highlighted_line--;
                highlight_menu_line(highlighted_line);
            }
            return;
        case 0x28:
            if (highlighted_line == 0x270f) {
                highlighted_line = 0;
                highlight_menu_line(highlighted_line);
            }
            else {
                if (highlighted_line < menu_last_line) {
                    highlighted_line++;
                    highlight_menu_line(highlighted_line);
                }
            }
            return;
        case 0xd:
            if (highlighted_line == 0x270f) {
                return;
            }
            key = highlighted_line + 1;
            break;
        }
        if (local_8 == 1) {
            restore_menu_area();
            refresh_area(0, 0x14, 0x280, 0x10e);
            open_menu(the_menu);
            menu_needs_redraw = 0;
        }
        else {
            if (key == 0x20) {
                close_menu();
            }
            switch (open_menu_number) {
            case 1:
                if (key == 0) {
                    highlighted_line = menu_line_at_mouse();
                }
                else {
                    local_12 = 0x270f;
                    switch (key) {
                    case 1:
                    case 0x4f:
                    case 0x6f:
                        local_12 = 0;
                        break;
                    case 2:
                    case 0x53:
                    case 0x73:
                        local_12 = 1;
                        break;
                    case 3:
                    case 0x41:
                    case 0x61:
                        local_12 = 2;
                        break;
                    case 4:
                    case 0x52:
                    case 0x72:
                        local_12 = 3;
                        break;
                    case 5:
                    case 0x58:
                    case 0x78:
                        local_12 = 4;
                        break;
                    }
                }
                switch (local_12) {
                case 0:
                    close_menu();
                    menus_are_on = 0;
                    load_saved_game(0);
                    menus_are_on = 1;
                    break;
                case 1:
                    close_menu();
                    ask_to_save_or_load(4);
                    menus_are_on = 1;
                    break;
                case 2:
                    close_menu();
                    menus_are_on = 0;
                    ask_to_save_or_load(1);
                    menus_are_on = 1;
                    break;
                case 3:
                    close_menu();
                    ask_to_restart();
                    break;
                case 4:
                    close_menu();
                    menus_are_on = 0;
                    ask_to_leave_race();
                    break;
                default:
                    break;
                }
                break;
            case 2:
                if (key == 0) {
                    highlighted_line = menu_line_at_mouse();
                }
                else {
                    local_12 = 0x270f;
                    switch (key) {
                    case 1:
                    case 0x53:
                    case 0x73:
                        local_12 = 0;
                        break;
                    case 2:
                    case 0x43:
                    case 0x63:
                        local_12 = 1;
                        break;
                    case 3:
                    case 0x48:
                    case 0x68:
                        local_12 = 2;
                        break;
                    case 4:
                    case 0x4d:
                    case 0x6d:
                        local_12 = 3;
                        break;
                    case 5:
                    case 0x4e:
                    case 0x6e:
                        local_12 = 4;
                        break;
                    }
                }
                switch (local_12) {
                case 0:
                    close_menu();
                    show_sound_options_panel(0);
                    break;
                case 1:
                    close_menu();
                    if (network_mode != 0) {
                        LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                        title_3 = (int)title_buffer;
                        LoadStringA(app_instance, 0x3aa5, (int)text_buffer, 0xff);
                        text = (int)text_buffer;
                        show_message(main_window, text, title_3, 0);
                    }
                    else {
                        if (teams[0].scenario != 0 || count_human_teams() != 1) {
                            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                            title = (int)title_buffer;
                            LoadStringA(app_instance, 0x2433, (int)text_buffer, 0xff);
                            text_2 = (int)text_buffer;
                            show_message(main_window, text_2, title, 0);
                        }
                        else {
                            if (developer_mode != 0 || (race_index == 0 && current_year == 0x7cc)) {
                                save_screen();
                                new_game_is_open = 0;
                                show_customise_game_panel();
                            }
                            else {
                                LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                                title_7 = (int)title_buffer;
                                LoadStringA(app_instance, 0x23a2, (int)text_buffer, 0xff);
                                the_text = (int)text_buffer;
                                show_message(main_window, the_text, title_7, 0);
                            }
                        }
                    }
                    break;
                case 2:
                    close_menu();
                    show_toolbar_options_page();
                    break;
                case 3:
                    close_menu();
                    show_main_picture_page();
                    break;
                case 4:
                    close_menu();
                    show_race_news_options_panel();
                    break;
                default:
                    break;
                }
                break;
            case 3:
                if (key == 0) {
                    highlighted_line = menu_line_at_mouse();
                }
                else {
                    local_12 = 0x270f;
                    switch (key) {
                    case 1:
                    case 0x48:
                    case 0x68:
                        local_12 = 0;
                        break;
                    case 2:
                    case 0x43:
                    case 0x63:
                        local_12 = 1;
                        break;
                    case 3:
                    case 0x41:
                    case 0x61:
                        local_12 = 2;
                        break;
                    }
                }
                switch (local_12) {
                case 0:
                    close_menu();
                    show_help();
                    break;
                case 2:
                    close_menu();
                    show_about_message();
                    break;
                case 1:
                    close_menu();
                    show_credits_panel();
                    break;
                default:
                    break;
                }
                break;
            default:
                close_menu();
            }
            if (highlighted_line == 0x270f && local_12 == 0x270f) {
                close_menu();
            }
        }
    }
}
