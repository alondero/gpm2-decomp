// MATCH: exact
// Oracle function at virtual address 0x0052b340.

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
extern int network_player;
extern int network_mode;
extern int race_list_owner;
extern short focus_car;
extern short two_cars_view_on;
extern short player_team;
extern int active_control;
void send_packet();
void return_to_race_page();
void next_running_car();
void show_select_car_panel();
void open_two_cars_page();

void lap_times_page_action(void)
{
    switch (active_control) {
    case 1:
        if (network_mode != 0 && network_player == race_list_owner) {
            send_packet(0x64, 0, 0xfe, 0, &player_team, 1);
        }
        focus_car = page_controls[1].value;
        if (two_cars_view_on != 0) {
            open_two_cars_page();
        } else {
            return_to_race_page();
        }
        break;
    case 2:
        show_select_car_panel();
        break;
    case 3:
        next_running_car(1);
        break;
    case 4:
        next_running_car(-1);
        break;
    }
}
