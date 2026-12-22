// MATCH: exact
// Oracle function at virtual address 0x004de500.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern unsigned char DAT_005beb90;
extern unsigned char DAT_005c80e0;

int FUN_004de500(int param_1, int param_2)
{
    int iVar1;
    int local_c;
    int local_8;

    local_8 = 0;
    local_c = 0;
    while (local_c < *(short *)(&DAT_005c80e0 + param_1 * 2)) {
        iVar1 = local_c;
        local_c = local_c + 1;
        if (*(short *)(&DAT_005beb90 + iVar1 * 0x2a + param_1 * 0xb7c) == param_2) {
            local_8 = local_8 + 1;
        }
    }
    return local_8;
}
