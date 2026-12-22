// MATCH: exact
// Oracle function at virtual address 0x00410870.

extern short player_team;
int FUN_004108b0();
int sprintf();

void FUN_00410870(int param_1)
{
    int pp;

    pp = 0;
    pp = FUN_004108b0(player_team);
    sprintf(param_1, "phot%c.pcx", pp + 0x61);
}
