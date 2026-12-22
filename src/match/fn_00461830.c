// MATCH: exact
// Oracle function at virtual address 0x00461830.

#include "team.h"

int FUN_00461830(int team)
{
    int the_facility;
    int the_result;

    for (the_facility = 0, the_result = 0; the_facility < 6; the_facility = the_facility + 1) {
        if (teams[team].facility_state[the_facility] == 0) {
            the_result = the_result + 1;
        }
    }
    return the_result;
}
