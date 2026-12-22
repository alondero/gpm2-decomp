// MATCH: exact
// Oracle function at virtual address 0x0046ee70.

#include "team.h"

int is_setup_known(int team, int seat, int item)
{
    return teams[team].setup_is_known[item][seat];
}
