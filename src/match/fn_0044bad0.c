// MATCH: exact
// Oracle function at virtual address 0x0044bad0.

#include "control.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern char window_title_prefix[];
extern char app_title[];
extern int game_identifier;
extern char chosen_game_identifier[];
extern int link_choice;
extern int link_service_kind;
extern int file_block_size;
extern int link_service_count;
extern char link_service_ids[];
extern int page_choice_1;
extern char link_service_names[];
extern int panel_y;
extern char text_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
struct block_16 { char bytes[16]; };
extern int close_panel();
extern int show_career_options_page();
extern int draw_link_service_button();
extern int wait_for_link_players();
extern int show_message();
extern int use_game_link_handlers();
extern int set_cursor();
extern int hold_input();
extern int release_input();
extern int direct_play_packet_limit();
extern int start_direct_play();
extern int stop_link_play();
extern int open_direct_play();
__declspec(dllimport) int __stdcall GetComputerNameA(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int _strnicmp();
extern int free();
extern int strchr();
extern int strcpy();
extern int strlen();
extern int strstr();

void link_play_panel_action(void)
{
    int the_text;
    int text;
    int control_value;
    int packet_limit_6;
    int p;
    char text_9[200];
    int service_6;
    int local_4_l;

    if (ui_mode == 0xa) {
        control_value = panel_controls[panel_control].value;
    }
    else {
        control_value = page_controls[active_control].value;
    }
    if (control_value == 0xa) {
        p = page_choice_1;
        p++;
        if (p >= link_service_count) {
            p = 0;
        }
        panel_control = p + 5;
        link_play_panel_action();
        page_choice_1 = p;
    }
    else {
        if (panel_control >= 0 && panel_control <= 2) {
            if (panel_control != 0 && *(int *)(link_service_ids + page_choice_1 * 4) != 0) {
                *(struct block_16 *)chosen_game_identifier = *(struct block_16 *)(*(int *)(link_service_ids + page_choice_1 * 4));
                game_identifier = (int)chosen_game_identifier;
                link_choice = page_choice_1;
                if (_strnicmp((int)(link_service_names + page_choice_1 * 0x32), "Modem", 3) == 0) {
                    link_service_kind = 0;
                }
                else {
                    if (_strnicmp((int)(link_service_names + page_choice_1 * 0x32), "Serial", 3) == 0) {
                        link_service_kind = 1;
                    }
                    else {
                        if (_strnicmp((int)(link_service_names + page_choice_1 * 0x32), "IPX", 3) == 0) {
                            link_service_kind = 2;
                        }
                        else {
                            if (strstr((int)(link_service_names + page_choice_1 * 0x32), "TCP", 3) != 0) {
                                link_service_kind = 3;
                            }
                        }
                    }
                }
                file_block_size = 0x7530;
            }
            for (p = 0; p < link_service_count; p++) {
                free(*(int *)(link_service_ids + p * 4));
            }
        }
        switch (panel_control) {
        case 0:
            close_panel(4);
            show_career_options_page();
            return;
        case 1:
            p = 0;
            set_cursor(0x7f02);
            hold_input();
            if (start_direct_play() != 0) {
                packet_limit_6 = direct_play_packet_limit();
                packet_limit_6 -= 0x12;
                packet_limit_6 -= 0xa;
                if ((unsigned int)file_block_size > packet_limit_6) {
                    file_block_size = packet_limit_6;
                }
                set_cursor(0x7f02);
                if (open_direct_play("", 0) != 0) {
                    use_game_link_handlers();
                    p = 1;
                }
                else {
                    stop_link_play();
                    release_input();
                    set_cursor(0x7f00);
                }
            }
            else {
                release_input();
                stop_link_play();
                close_panel(4);
                show_career_options_page();
            }
            if (p == 0) {
                LoadStringA(app_instance, 0x3e99, (int)text_buffer, 0xff);
                text = (int)text_buffer;
                show_message(main_window, text, app_title, 0);
            }
            return;
        case 2:
            p = 0;
            strcpy((int)text_9, window_title_prefix);
            local_4_l = 0xc8 - strlen((int)text_9);
            GetComputerNameA(strchr((int)text_9, 0), (int)&local_4_l);
            if (start_direct_play() != 0) {
                packet_limit_6 = direct_play_packet_limit();
                packet_limit_6 -= 0x12;
                packet_limit_6 -= 0xa;
                if ((unsigned int)file_block_size > packet_limit_6) {
                    file_block_size = packet_limit_6;
                }
                if (open_direct_play((int)text_9, 1) != 0) {
                    use_game_link_handlers();
                    wait_for_link_players();
                    p = 1;
                }
            }
            else {
                close_panel(4);
                show_career_options_page();
            }
            if (p == 0) {
                LoadStringA(app_instance, 0x3e99, (int)text_buffer, 0xff);
                the_text = (int)text_buffer;
                show_message(main_window, the_text, app_title, 0);
                stop_link_play();
            }
            return;
        default:
            if (panel_control - 5 != page_choice_1) {
                service_6 = page_choice_1;
                page_choice_1 = panel_control - 5;
                draw_link_service_button(panel_controls[service_6 + 5].left, service_6 * 0x1e + panel_y + 0x20, 5, 0, 0x3a9a, service_6, 1);
                draw_link_service_button(panel_controls[page_choice_1 + 5].left, page_choice_1 * 0x1e + panel_y + 0x20, 5, 1, 0x3a9a, page_choice_1, 1);
            }
            return;
        }
    }
}
