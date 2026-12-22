// MATCH: exact
// Oracle function at virtual address 0x0046e410.

#include "part.h"
#include "team.h"

extern unsigned char newest_legal_part;
extern unsigned char DAT_0069f16c;

int cheapest_part(int team, int param_2)
{
    int this_part;
    int this_best;
    int f;
    int the_cost;
    int this_result;

    this_result = 0;
    this_best = 0x7fff;
    for (f = 0; f < *(char *)((int)&newest_legal_part + param_2); f = f + 1) {
        this_part = (unsigned int)(unsigned char)(&DAT_0069f16c)[(param_2 * 0x10 + 0x40000000 - 0x40000000) + team * 0xe78 + f];
        the_cost = parts[(param_2 * 0x10 + 0x40000000 - 0x40000000) + this_part].cost;
        if (the_cost < this_best) {
            this_best = the_cost;
            this_result = f;
        }
    }
    return this_result;
}
