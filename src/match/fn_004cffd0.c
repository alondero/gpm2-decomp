// MATCH: exact
// Oracle function at virtual address 0x004cffd0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_006dc7e0;
int FUN_004cff40(int param_1, int param_2);

int FUN_004cffd0(unsigned int param_1, int param_2)
{
    int local_c;
    int local_8;

    local_8 = 0;
    for (local_c = 0; local_c < param_2; local_c = local_c + 1) {
        local_8 = local_8 + FUN_004cff40((int)DAT_006dc7e0, local_c);
    }
    return local_8;
}
