// MATCH: exact
// Oracle function at virtual address 0x004111c0.

#include "team.h"

int points_in_season(int team, int season)
{
    return teams[team].history[season].points;
}
