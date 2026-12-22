// MATCH: exact
// Oracle function at virtual address 0x0050bd90.

extern int network_player;
extern int network_players[];
extern int network_mode;
extern short race_team;
extern unsigned char focus_car;
extern unsigned char player_focus_cars[];
extern short player_team;
void focus_on_team();

void focus_on_players()
{
    int i;

    if (network_mode != 0 && network_player == 0) {
        for (i = 0; network_players[0] > i; i++) {
            focus_on_team(i);
            player_focus_cars[i] = focus_car;
        }
        race_team = network_player;
        focus_on_team(race_team);
    } else {
        race_team = player_team;
        focus_on_team(player_team);
    }
}
