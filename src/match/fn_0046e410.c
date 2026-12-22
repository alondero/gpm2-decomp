// MATCH: exact
// Oracle function at virtual address 0x0046e410.

#include "part.h"
#include "team.h"

extern unsigned char newest_legal_part;
extern unsigned char DAT_0069f16c;

int FUN_0046e410(int param_1, int param_2)
{
    struct {
        int best;
        int result;
        int part;
        int i;
        int cost;
    } s;

    s.result = 0;
    s.best = 0x7fff;
    for (s.i = 0; s.i < *(char *)((int)&newest_legal_part + param_2); s.i = s.i + 1) {
        s.part = (unsigned int)(unsigned char)(&DAT_0069f16c)[(param_2 * 0x10 + 0x40000000 - 0x40000000) + param_1 * 0xe78 + s.i];
        s.cost = parts[(param_2 * 0x10 + 0x40000000 - 0x40000000) + s.part].cost;
        if (s.cost < s.best) {
            s.best = s.cost;
            s.result = s.i;
        }
    }
    return s.result;
}
