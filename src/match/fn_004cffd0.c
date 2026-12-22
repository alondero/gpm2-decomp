// MATCH: exact
// Oracle function at virtual address 0x004cffd0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short player_team;
int chassis_cost(int team, int seat);

int FUN_004cffd0(unsigned int param_1, int param_2)
{
    int seat;
    int result;

    result = 0;
    for (seat = 0; seat < param_2; seat = seat + 1) {
        result = result + chassis_cost((int)player_team, seat);
    }
    return result;
}
