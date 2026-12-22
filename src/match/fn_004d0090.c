// MATCH: exact
// Oracle function at virtual address 0x004d0090.

extern short player_team;
int chassis_cost(int team, int seat);

int chassis_extra_cost(unsigned int param_1, int param_2)
{
    int seat;
    int result;

    result = 0;
    for (seat = 0; seat < param_2; seat++) {
        result = result + (chassis_cost((int)player_team, seat) - chassis_cost((int)player_team, 10));
    }
    return result;
}
