// MATCH: exact
// Oracle function at virtual address 0x004568d0.

#include "track.h"

extern short season_tracks;
extern short race_index;

int FUN_004568d0(int param_1)
{
    int iVar1;

    iVar1 = tracks[(short)(&season_tracks)[race_index]].laps;
    iVar1 = iVar1 + 1;
    iVar1 = iVar1 * param_1;
    iVar1 = iVar1 / 100;
    return iVar1;
}
