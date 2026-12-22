// MATCH: exact
// Oracle function at virtual address 0x0050bd90.

extern int network_player;
extern int network_players[];
extern int network_mode;
extern short race_team;
extern unsigned char focus_car;
extern unsigned char DAT_00646057[];
extern short player_team;
void FUN_0050be40();

void FUN_0050bd90()
{
    int i;

    if (network_mode != 0 && network_player == 0) {
        for (i = 0; network_players[0] > i; i++) {
            FUN_0050be40(i);
            DAT_00646057[i] = focus_car;
        }
        race_team = network_player;
        FUN_0050be40(race_team);
    } else {
        race_team = player_team;
        FUN_0050be40(player_team);
    }
}
