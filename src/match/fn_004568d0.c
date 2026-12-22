// MATCH: exact
// Oracle function at virtual address 0x004568d0.

#include "track.h"

extern short season_tracks;
extern short race_index;

int percentage_of_race(int percent)
{
    int laps;

    laps = tracks[(short)(&season_tracks)[race_index]].laps;
    laps = laps + 1;
    laps = laps * percent;
    laps = laps / 100;
    return laps;
}
