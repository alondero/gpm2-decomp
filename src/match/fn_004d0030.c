// MATCH: exact
// Oracle function at virtual address 0x004d0030.

extern short player_team;
int chassis_cost(int team, int seat);

int FUN_004d0030(unsigned int team, int param_2)
{
    int i;
    unsigned int result;

    result = 0;
    for (i = 0; i + 0 < param_2; i = i + 1) {
        result = result + chassis_cost((int)player_team, 10);
    }
    return result;
}
