// MATCH: exact
// Oracle function at virtual address 0x0047df70.

#include "team.h"

extern int unused_0;

int merchandise_income(int team)
{
    int i;
    unsigned int result;

    i = 0;
    result = 0;
    for (; i < 0x14; i = i + 1) {
        if (teams[team].goods_state[i] == 0) {
            result = result + teams[team].goods_value[i];
        }
    }
    return result;
}
