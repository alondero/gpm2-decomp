// MATCH: exact
// Oracle function at virtual address 0x00516460.

extern int DAT_0071be78;
extern int network_mode;
extern int network_player;
extern short player_team;
extern signed char session_started;
extern int DAT_0071875c;
extern unsigned char DAT_0067d9c6;
extern unsigned char session_type;
extern unsigned short race_flags;
extern int page_choice_1;
extern int page_choice_3;
extern short focus_car;
extern unsigned char DAT_0066d268;
extern unsigned char page_background;
void send_team_cars(int);
void send_link_lobby_packet();
void FUN_005166c0();
void FUN_005165f0();
void FUN_00481790();
int next_human_team(int);
void load_race_pictures();
void begin_session(int);
void show_pit_stops(int, int, int);

void FUN_00516460()
{
    int result;

    DAT_0071be78 = 0;
    if (network_mode != 0 && network_player != 0) {
        send_team_cars(player_team);
    }
    if (network_mode != 0) {
        if (session_started != 0 || DAT_0071875c == 0) {
            send_link_lobby_packet();
            FUN_005166c0();
        } else {
            DAT_0067d9c6 = 1;
            FUN_005165f0();
        }
    } else {
        if (session_type == 5 && session_started != 0) {
            FUN_00481790();
            return;
        }
        if ((race_flags & 8) == 0 &&
            (session_type == 4 || session_type == 5) &&
            session_started == 0 &&
            next_human_team(page_choice_1) == 0) {
            focus_car = page_choice_3;
            load_race_pictures();
            begin_session(0);
            return;
        }
        result = next_human_team(page_choice_1);
        if (result == 0 || session_started != 0) {
            FUN_005166c0();
        } else {
            DAT_0066d268 = 1;
            page_background = 0;
            page_choice_1 = result;
            show_pit_stops(page_choice_1, 0, 1);
        }
    }
}
