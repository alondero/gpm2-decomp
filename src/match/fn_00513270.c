// MATCH: exact
// Oracle function at virtual address 0x00513270.

extern int network_player;
extern int network_players[];
extern int network_mode;
extern int DAT_00718758;
int FUN_0051bd00();
void FUN_00513300();
void show_pit_stops();

void FUN_00513270()
{
    int i;

    if (network_mode != 0) {
        if (network_player == 0) {
            DAT_00718758 = 1;
            for (i = 0; network_players[0] > i; i++) {
                FUN_00513300(i, FUN_0051bd00(i), 1);
            }
            DAT_00718758 = 0;
        }
    } else {
        show_pit_stops(0, 0, 1);
    }
}
