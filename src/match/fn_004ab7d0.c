// MATCH: exact
// Oracle function at virtual address 0x004ab7d0.

#include "team.h"

int best_computer_team(int first, int maximum)
{
    int the_result;
    int position_2;

    position_2 = -1;
    the_result = -1;
    for (; first < 13; first++) {
        if (teams[first].position <= maximum &&
            teams[first].position > position_2 &&
            teams[first].control == 0) {
            position_2 = teams[first].position;
            the_result = first;
        }
    }
    return the_result;
}
