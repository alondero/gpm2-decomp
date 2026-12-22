// MATCH: exact
// Oracle function at virtual address 0x00513270.

extern int network_player;
extern int network_players[];
extern int network_mode;
extern int DAT_00718758;
int FUN_0051bd00();
void FUN_00513300();
void FUN_005131c0();

void FUN_00513270()
{
    int pp;

    if (network_mode != 0) {
        if (network_player == 0) {
            DAT_00718758 = 1;
            for (pp = 0; network_players[0] > pp; pp++) {
                FUN_00513300(pp, FUN_0051bd00(pp), 1);
            }
            DAT_00718758 = 0;
        }
    } else {
        FUN_005131c0(0, 0, 1);
    }
}
