// MATCH: exact
// Oracle function at virtual address 0x0046e810.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "part.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_0;
extern int unused_1;
extern int unused_0;
extern unsigned char newest_legal_part;

int FUN_0046e810(int param_1, unsigned int param_2)
{
    int jj;
    int ww;
    unsigned int tt;
    int mm;
    int pp;

    pp = 0;
    ww = 0x7fff;
    for (mm = 0; mm < *(char *)((int)&newest_legal_part + param_2); mm = mm + 1) {
        tt = (unsigned int)teams[param_1].part_owned[param_2][mm];
        jj = parts[param_2 * 0x10 + tt].score;
        if (jj < ww) {
            ww = jj;
            pp = mm;
        }
    }
    return pp;
}
