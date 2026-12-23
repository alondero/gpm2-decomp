// MATCH: exact
// Oracle function at virtual address 0x004a4c90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "track.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern unsigned int network_player;
extern int network_players;
extern int network_mode;
extern unsigned char player_at_announcement;
extern unsigned char session_type;
extern unsigned short race_flags;
extern int page_choice_1;
extern short race_index;
extern unsigned char stages_to_play;
extern unsigned short player_team;
extern unsigned int main_window;
extern int active_control;
int show_main_page(void);
int start_time_limit(void);
int draw_control(int control, unsigned int flags);
int toggle_control(int control, int style);
int show_banned_teams_page(void);
int show_diary_page(void);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int send_race_action(int must_be_kept, int car, int action, int param_4, int param_5);

// Below the declarations, because above them it would change the operand order.
#include "rules.h"

void race_announcement_page_action(void)
{
    int target;
    unsigned int the_data [8];
    int session;

    session = 0;
    switch (active_control) {
    case 0:
        break;
    case 1:
        if (page_choice_1 == 1) {
            session_type = 0;
            if (network_mode != 0) {
                player_team = (unsigned short)network_player;
            }
            start_time_limit();
            show_main_page();
        }
        else if (page_choice_1 == 2) {
            current_track = tracks[rules.season_tracks[race_index]];
            show_diary_page();
        }
        else {
            if (network_mode != 0) {
                if (network_player == 0) {
                    send_race_action(1, 0, 0x6c, stages_to_play, session_type);
                }
                else if ((network_mode == 2) && (network_player != 0)) {
                    SetTimer(main_window, 0x1e, 4000, (TIMERPROC)0x0);
                }
            }
            show_banned_teams_page();
            session_type = 1;
        }
        break;
    case 2:
        start_time_limit();
        show_main_page();
        break;
    default:
        session = active_control - 3;
        stages_to_play = stages_to_play ^ (1 << session);
        toggle_control(active_control, 2);
        draw_control(active_control, 0);
        if (((network_mode != 0) && (network_player == 0)) && ((race_flags & 8) == 0)) {
            the_data[0] = 0;
            the_data[1] = 0x72;
            the_data[2] = (unsigned int)stages_to_play;
            the_data[3] = (unsigned int)session_type;
            for (target = 1; target < network_players; target = target + 1) {
                if ((&player_at_announcement)[target] != 0) {
                    send_packet(0x33, 0, target, 0, the_data, 0x20);
                }
            }
        }
        break;
    }
}
