// MATCH: exact
// Oracle function at virtual address 0x00513270.

extern int network_player;
extern int network_players[];
extern int network_mode;
extern int sending_all_pit_stops;
int first_running_seat();
void send_pit_stops();
void show_pit_stops();

void send_all_pit_stops()
{
    int i;

    if (network_mode != 0) {
        if (network_player == 0) {
            sending_all_pit_stops = 1;
            for (i = 0; network_players[0] > i; i++) {
                send_pit_stops(i, first_running_seat(i), 1);
            }
            sending_all_pit_stops = 0;
        }
    } else {
        show_pit_stops(0, 0, 1);
    }
}
