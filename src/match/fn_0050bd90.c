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
    int pp;

    if (network_mode != 0 && network_player == 0) {
        for (pp = 0; network_players[0] > pp; pp++) {
            FUN_0050be40(pp);
            DAT_00646057[pp] = focus_car;
        }
        race_team = network_player;
        FUN_0050be40(race_team);
    } else {
        race_team = player_team;
        FUN_0050be40(player_team);
    }
}
