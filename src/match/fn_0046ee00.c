// MATCH: exact
// Oracle function at virtual address 0x0046ee00.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int unused_0;
extern unsigned char DAT_0069f978;
int FUN_0046efc0(int param_1, int param_2);

void FUN_0046ee00(int param_1, int param_2)
{
    int local_8;

    for (local_8 = 0; local_8 < 6; local_8 = local_8 + 1) {
        teams[param_1].field_e48[local_8][param_2] = 0;
    }
    FUN_0046efc0(param_1, param_2);
}
