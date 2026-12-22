// MATCH: exact
// Oracle function at virtual address 0x00442a60.

#include "team.h"

extern unsigned char races_in_season;
extern short season_tracks;
extern short race_index;

unsigned int can_test_at_circuit(int team, unsigned int home_circuit)
{
    int i;

    if (teams[team].home_circuit == home_circuit) {
        return 1;
    }
    if (race_index == 0) {
        return 1;
    }
    for (i = 0; i < race_index; i = i + 1) {
        if ((int)(short)(&season_tracks)[i] == home_circuit) {
            return 1;
        }
    }
    for (i = 0; i < (int)(unsigned int)races_in_season; i = i + 1) {
        if ((int)(short)(&season_tracks)[i] == home_circuit) {
            return 0;
        }
    }
    return 1;
}
