// MATCH: exact
// Oracle function at virtual address 0x00480090.

#include "track.h"
#include "car.h"
#include "team.h"

extern int network_player;
extern int network_mode;
extern short race_team;
extern short focus_car;
extern char weather_now;
extern char race_speed;
extern char DAT_0066d260;
extern short car_count;
extern char target_weather;
extern short race_ticks;
extern char DAT_0066d3d0;
extern char session_type;
extern unsigned short race_flags;
extern short DAT_0067d82e;
extern short DAT_0067d830;
extern short race_seat;
extern int page_choice_1;
extern short race_index;
extern short player_team;
extern short _DAT_0066de62;
int work_out_performance(int for_race);
int prepare_session(void);
int FUN_00487180(void);
int FUN_00488930(int param_1);
int FUN_00489800(void);
int FUN_004952d0(int car);
int team_car(int seat, int team);
int wait_for_network(unsigned int timeout);
int begin_session(int restored);
int next_running_seat(unsigned int team, int seat);
int focus_on_players(void);
int focus_on_team(unsigned int team);
int FUN_0051dff0(int param_1, unsigned int param_2, unsigned int c, unsigned int param_4);
int remove_system_menu(void);
int add_system_menu(void);
int FUN_0052bc30(void);
int send_car_action(int param_1, int car, int action, unsigned int param_4, unsigned int param_5);
int rand();

void FUN_00480090(void)
{
    int mode_2;
    int this_loop;

    mode_2 = page_choice_1;
    work_out_performance(1);
    if (((mode_2 == 2) || (mode_2 == 8)) || (mode_2 == 4)) {
        focus_on_players();
        focus_on_team((int)player_team);
        FUN_0052bc30();
        FUN_0051dff0(0, 0, 0, 0);
        race_ticks = 0;
        _DAT_0066de62 = 0;
        DAT_0066d3d0 = 0x14;
        DAT_0066d260 = 0;
        DAT_0067d82e = 0;
        if (((network_mode != 0) && (network_player != 0)) && ((race_flags & 8) == 0)) {
        }
        else {
            if ((((rand() * 3) / 0x7fff == 0) && (current_track.rain_likely == 1)) &&
                ((race_index < 3 || (10 < race_index)))) {
                if ((rand() * 3) / 0x7fff == 0) {
                    target_weather = 2;
                }
                else {
                    target_weather = 1;
                }
            }
            else {
                if ((rand() * 5) / 0x7fff != 1) {
                    target_weather = 0;
                }
                else {
                    if ((rand() * 3) / 0x7fff == 1) {
                        target_weather = 2;
                    }
                    else {
                        target_weather = 1;
                    }
                }
            }
            weather_now = target_weather;
        }
        if (((network_mode != 0) && (network_player == 0)) && ((race_flags & 8) == 0)) {
            send_car_action(1, 0, 0x66, (int)target_weather, (int)weather_now);
            wait_for_network(0x5dc);
        }
        FUN_00488930(0);
        if ((mode_2 == 4) || (mode_2 == 8)) {
            session_type = 1;
            for (this_loop = 0; this_loop < 0x27; this_loop = this_loop + 1) {
                if ((teams[cars[this_loop].team].control == 1)
                    || ('d' < cars[this_loop].fuel_laps)) {
                    cars[this_loop].fuel_laps = 7;
                }
                FUN_004952d0(this_loop);
            }
        }
    }
    else {
        FUN_00489800();
    }
    car_count = 0;
    DAT_0067d830 = car_count;
    prepare_session();
    if ((race_flags & 8) != 0) {
        FUN_00487180();
    }
    race_seat = 0;
    race_seat = next_running_seat((int)race_team, 0);
    focus_car = team_car((int)race_seat, (int)race_team);
    race_speed = 9;
    if (mode_2 == 8) {
    }
    else {
        if ((race_flags & 8) != 0) {
            remove_system_menu();
        }
        else {
            add_system_menu();
            if (mode_2 == 1) {
                begin_session(1);
            }
            else {
                begin_session(0);
            }
        }
    }
}
