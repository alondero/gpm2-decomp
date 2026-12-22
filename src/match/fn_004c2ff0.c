// MATCH: exact
// Oracle function at virtual address 0x004c2ff0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"
#include "team.h"

typedef struct {
    short first;
    unsigned short second;
    unsigned short third;
    unsigned short fourth;
} F432_ROW;

extern unsigned char season_number;
unsigned int FUN_00411200(int team, int season, unsigned int points);
int find_driver(unsigned int team, unsigned int seat);

void FUN_004c2ff0(int team)
{
    struct {
        int counter;
        int result;
    } frame;

    frame.counter = 0;
    FUN_00411200(team, season_number, teams[team].points);
    teams[team].history[(unsigned int)season_number].position =
        (unsigned short)teams[team].position;
    for (; frame.counter < 3; frame.counter = frame.counter + 1) {
        frame.result = find_driver(team, frame.counter) - 1;
        if (frame.result == -1) {
            ((F432_ROW *)(teams[team].history[(unsigned int)season_number].seats))[frame.counter].first = 0xff;
        }
        else {
            ((F432_ROW *)(teams[team].history[(unsigned int)season_number].seats))[frame.counter].first =
                (short)(char)drivers[frame.result].id;
            ((F432_ROW *)(teams[team].history[(unsigned int)season_number].seats))[frame.counter].second =
                (unsigned short)drivers[frame.result].position;
            ((F432_ROW *)(teams[team].history[(unsigned int)season_number].seats))[frame.counter].third =
                drivers[frame.result].season_points;
            ((F432_ROW *)(teams[team].history[(unsigned int)season_number].seats))[frame.counter].fourth =
                (unsigned short)drivers[frame.result].season_wins;
        }
    }
}
