// MATCH: exact
// Oracle function at virtual address 0x00489aa0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"
#include "team.h"

extern int unused_0;
extern unsigned int network_player;
extern unsigned int network_mode;
extern short focus_car;
extern unsigned char DAT_006515a0;
extern unsigned char DAT_006515fa;
extern unsigned char session_type;
extern unsigned short DAT_0067d82c;
int draw_race_buttons(unsigned int param_1, int param_2);
int update_race_panel(unsigned int param_1, unsigned int param_2);
int team_car(int param_1, int param_2);
int FUN_0051f4e0(int param_1, int param_2);
int send_race_action(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_00489aa0(unsigned int param_1, int param_2)
{
    struct {
        int result;
        int dead14;
        int dead10;
        int saved;
        int dead8;
        int dead4;
    } frame;

    frame.dead4 = 0;
    frame.dead14 = 0;
    frame.dead8 = 0;
    frame.dead10 = 0;
    frame.saved = (int)focus_car;
    focus_car = 0xffff;
    frame.result = team_car(param_1, param_2);
    focus_car = frame.saved;
    if (frame.result == -1) {
        param_1 = 2;
        focus_car = 0xffff;
        frame.result = team_car(param_1, param_2);
        focus_car = frame.saved;
        if (frame.result == -1) return;
    }
    FUN_0051f4e0(frame.result, (int)cars[frame.result].team);
    DAT_0067d82c++;

    (&DAT_006515a0)[cars[frame.result].team] = 0;
    cars[frame.result].hidden = 0;
    cars[frame.result].field_506 = 0;
    cars[frame.result].pit_request = 0;
    if ((network_mode != 0) && (network_player != 0)) {
        send_race_action(0, frame.result, 5, (int)cars[frame.result].pit_request, 0);
    }
    cars[frame.result].flags =
        cars[frame.result].flags & 0xffffffef;
    cars[frame.result].state = 0x85;
    (&DAT_006515fa)[param_2 * 0x62]++;

    if (teams[cars[frame.result].team].control == 0) {
        cars[frame.result].fuel_laps = 5;
        if (session_type == 1) {
            cars[frame.result].fuel_laps = 0x14;
        }
        goto session_flags;
    }
session_flags:
    ;
    if ((network_mode != 0) && (network_player != param_2)) goto skip_session;
    if (focus_car == frame.result) {
        update_race_panel(0xffff, 1);
        draw_race_buttons(0, 1);
    }
skip_session:
    ;
    if ((network_mode != 0) && (network_player == 0)) {
        send_race_action(1, frame.result, 0x70, (int)cars[frame.result].state,
            cars[frame.result].status);
    }
}
