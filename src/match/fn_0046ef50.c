// MATCH: exact
// Oracle function at virtual address 0x0046ef50.

extern short player_team;
void FUN_0046eeb0(int param_1);
int FUN_0046eef0(int param_1);
void FUN_0046ef20(int param_1, char param_2);

void FUN_0046ef50(unsigned int param_1, int param_2)
{
    if (FUN_0046eef0((int)player_team) != param_2) {
        FUN_0046eeb0(param_1, 0);
        FUN_0046eeb0(param_1, 1);
        FUN_0046eeb0(param_1, 2);
        FUN_0046ef20((int)player_team, param_2);
    }
}
