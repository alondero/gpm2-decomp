// MATCH: exact
// Oracle function at virtual address 0x00516460.

extern int pit_stops_expected;
extern int network_mode;
extern int network_player;
extern short player_team;
extern signed char session_started;
extern int session_was_resumed;
extern unsigned char grid_page_was_shown;
extern unsigned char session_type;
extern unsigned short race_flags;
extern int page_choice_1;
extern int page_choice_3;
extern short focus_car;
extern unsigned char car_setup_kept;
extern unsigned char page_background;
void send_team_cars(int);
void send_link_lobby_packet();
void enter_race();
void wait_to_enter_race();
void show_next_pit_stop();
int next_human_team(int);
void load_race_pictures();
void begin_session(int);
void show_pit_stops(int, int, int);

void leave_pit_stops_page()
{
    int result;

    pit_stops_expected = 0;
    if (network_mode != 0 && network_player != 0) {
        send_team_cars(player_team);
    }
    if (network_mode != 0) {
        if (session_started != 0 || session_was_resumed == 0) {
            send_link_lobby_packet();
            enter_race();
        } else {
            grid_page_was_shown = 1;
            wait_to_enter_race();
        }
    } else {
        if (session_type == 5 && session_started != 0) {
            show_next_pit_stop();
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
            enter_race();
        } else {
            car_setup_kept = 1;
            page_background = 0;
            page_choice_1 = result;
            show_pit_stops(page_choice_1, 0, 1);
        }
    }
}
