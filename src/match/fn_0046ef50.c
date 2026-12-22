// MATCH: exact
// Oracle function at virtual address 0x0046ef50.

extern short player_team;
void FUN_0046eeb0(int team);
int FUN_0046eef0(int team);
void FUN_0046ef20(int team, char param_2);

void FUN_0046ef50(unsigned int team, int param_2)
{
    if (FUN_0046eef0((int)player_team) != param_2) {
        FUN_0046eeb0(team, 0);
        FUN_0046eeb0(team, 1);
        FUN_0046eeb0(team, 2);
        FUN_0046ef20((int)player_team, param_2);
    }
}
