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
unsigned int FUN_00411200(int param_1, int param_2, unsigned int param_3);
int find_driver(unsigned int param_1, unsigned int param_2);

void FUN_004c2ff0(int param_1)
{
    struct {
        int counter;
        int result;
    } frame;

    frame.counter = 0;
    FUN_00411200(param_1, season_number, teams[param_1].points);
    teams[param_1].history[(unsigned int)season_number].position =
        (unsigned short)teams[param_1].position;
    for (; frame.counter < 3; frame.counter = frame.counter + 1) {
        frame.result = find_driver(param_1, frame.counter) - 1;
        if (frame.result == -1) {
            ((F432_ROW *)(teams[param_1].history[(unsigned int)season_number].seats))[frame.counter].first = 0xff;
        }
        else {
            ((F432_ROW *)(teams[param_1].history[(unsigned int)season_number].seats))[frame.counter].first =
                (short)(char)drivers[frame.result].id;
            ((F432_ROW *)(teams[param_1].history[(unsigned int)season_number].seats))[frame.counter].second =
                (unsigned short)drivers[frame.result].position;
            ((F432_ROW *)(teams[param_1].history[(unsigned int)season_number].seats))[frame.counter].third =
                drivers[frame.result].season_points;
            ((F432_ROW *)(teams[param_1].history[(unsigned int)season_number].seats))[frame.counter].fourth =
                (unsigned short)drivers[frame.result].season_wins;
        }
    }
}
