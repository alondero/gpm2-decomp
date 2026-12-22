// MATCH: exact
// Oracle function at virtual address 0x004a7600.

#include "transport.h"

extern char DAT_006515b0[];
extern int hospitality_cost();

int cost_of_transport(int team)
{
    int the_result;
    int i;

    i = 0;
    the_result = 0;
    for (; i < 4; i++) {
        the_result += *(short *)((int)((unsigned int)(int)DAT_006515b0 + (i * 2)) + team * 0x62) * team_transport[team].person_cost;
    }
    the_result += team_transport[team].taken[4] * team_transport[team].car_cost;
    the_result += team_transport[team].taken[5] * team_transport[team].parts_cost;
    the_result += hospitality_cost(team);
    return the_result;
}
