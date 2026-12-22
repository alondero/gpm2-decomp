// MATCH: exact
// Oracle function at virtual address 0x00485330.

#include "control.h"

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
extern unsigned int network_player;
extern int network_mode;
extern int race_list_owner;
extern unsigned char picking_car_on_track;
extern int page_event;
extern unsigned char player_team;
extern char ui_mode;
extern unsigned char page_background;
extern int panel_control;
extern unsigned int panel_event;
extern int active_control;
extern unsigned int shown_car;
int restore_screen();
int show_area(int x, int y, int width, int height);
int show_race_page(void);
int draw_car_details_panel(void);
int resume_race_clock(void);
int redraw_window(int window);
int find_window(int kind);
int restore_window(int window);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int send_link_lobby_packet();

void pick_car_on_track_page_action(void)
{
    int the_control_value;
    int local_1;
    int local_c;

    switch (active_control) {
    case 1:
        if ((network_mode != 0) && (network_player == race_list_owner)) {
            send_packet(100, 0, 0xfe, 0, &player_team, 1);
        }
        picking_car_on_track = 0;
        send_link_lobby_packet();
        page_background = 0xff;
        show_race_page();
        restore_window(0);
        resume_race_clock();
        break;
    default:
        if (ui_mode == '\n') {
            the_control_value = panel_controls[panel_control].value;
        }
        else {
            the_control_value = page_controls[active_control].value;
        }
        if (ui_mode == '\n') {
            local_1 = panel_event == 1;
        }
        else {
            local_1 = page_event == 1;
        }
        if (local_1) {
            shown_car = the_control_value;
            draw_car_details_panel();
        }
        else {
            if (ui_mode == '\n') {
                local_c = panel_event == 3;
            }
            else {
                local_c = page_event == 3;
            }
            if (local_c) {
                restore_screen();
            }
        }
        show_area(0, 0, 0x280, 0x1cc);
        redraw_window(find_window(1));
        break;
    }
}
