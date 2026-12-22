// MATCH: exact
// Oracle function at virtual address 0x00411200.

#include "team.h"

int set_points_in_season(int team, int season, int points)
{
    teams[team].history[season].points = points;
    return points;
}
