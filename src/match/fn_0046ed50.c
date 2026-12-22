// MATCH: exact
// Oracle function at virtual address 0x0046ed50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int unused_0;
extern unsigned char DAT_0069f978;
int FUN_0046efc0(int team, int seat);

void FUN_0046ed50(int team, int seat)
{
    int i;

    for (i = 0; i < 6; i = i + 1) {
        teams[team].field_e48[i][seat] = 1;
    }
    FUN_0046efc0(team, seat);
}
