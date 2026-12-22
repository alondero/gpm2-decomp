// MATCH: exact
// Oracle function at virtual address 0x00489aa0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "transport.h"
#include "car.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_0;
extern unsigned int network_player;
extern unsigned int network_mode;
extern short focus_car;
extern unsigned char pit_is_busy;
extern unsigned char session_type;
extern unsigned short cars_on_track;
int draw_race_buttons(unsigned int unused_button, int redraw);
int update_race_panel(unsigned int mask, unsigned int now);
int team_car(int seat, int team);
int put_car_in_pit(int car, int team);
int send_race_action(unsigned int must_be_kept, unsigned int car, unsigned int action, unsigned int param_4, unsigned int param_5);

void send_car_out(unsigned int seat, int team)
{
    int this_result;
    int dead14_2;
    int dead10_2;
    int the_saved;
    int the_dead8;
    int the_dead4;

    the_dead4 = 0;
    dead14_2 = 0;
    the_dead8 = 0;
    dead10_2 = 0;
    the_saved = (int)focus_car;
    focus_car = 0xffff;
    this_result = team_car(seat, team);
    focus_car = the_saved;
    if (this_result == -1) {
        seat = 2;
        focus_car = 0xffff;
        this_result = team_car(seat, team);
        focus_car = the_saved;
        if (this_result == -1) return;
    }
    put_car_in_pit(this_result, (int)cars[this_result].team);
    cars_on_track++;

    (&pit_is_busy)[cars[this_result].team] = 0;
    cars[this_result].hidden = 0;
    cars[this_result].field_506 = 0;
    cars[this_result].pit_request = 0;
    if ((network_mode != 0) && (network_player != 0)) {
        send_race_action(0, this_result, 5, (int)cars[this_result].pit_request, 0);
    }
    cars[this_result].flags =
        cars[this_result].flags & 0xffffffef;
    cars[this_result].state = 0x85;
    team_transport[team].cars_sent_out++;

    if (teams[cars[this_result].team].control == 0) {
        cars[this_result].fuel_laps = 5;
        if (session_type == 1) {
            cars[this_result].fuel_laps = 0x14;
        }
        goto session_flags;
    }
session_flags:
    ;
    if ((network_mode != 0) && (network_player != team)) goto skip_session;
    if (focus_car == this_result) {
        update_race_panel(0xffff, 1);
        draw_race_buttons(0, 1);
    }
skip_session:
    ;
    if ((network_mode != 0) && (network_player == 0)) {
        send_race_action(1, this_result, 0x70, (int)cars[this_result].state,
            cars[this_result].status);
    }
}
