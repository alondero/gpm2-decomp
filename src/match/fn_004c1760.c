// MATCH: exact
// Oracle function at virtual address 0x004c1760.

#include "team.h"

int mechanics_have_work(int team, int work)
{
    if (teams[team].mechanics.available >= work) {
        return 1;
    } else {
        return 0;
    }
}
