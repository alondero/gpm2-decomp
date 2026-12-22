// MATCH: exact
// Oracle function at virtual address 0x0046ed50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069f978;
int FUN_0046efc0(int param_1, int param_2);

void FUN_0046ed50(int param_1, int param_2)
{
    int local_8;

    for (local_8 = 0; local_8 < 6; local_8 = local_8 + 1) {
        (&DAT_0069f978)[param_2 + local_8 * 3 + param_1 * 0xe78] = 1;
    }
    FUN_0046efc0(param_1, param_2);
}
