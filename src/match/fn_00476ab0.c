// MATCH: exact
// Oracle function at virtual address 0x00476ab0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069ee9e;
extern unsigned char DAT_0069eea0;

int FUN_00476ab0(int param_1, int param_2)
{
    int local_c;
    int local_8;

    local_8 = 100;
    for (local_c = 0; local_c < *(short *)(&DAT_0069ee9e + param_1 * 0xe78 + param_2 * 0x18);
        local_c = local_c + 1) {
        local_8 = local_8 - *(short *)(&DAT_0069eea0 + local_c * 2 + param_2 * 0x18 + param_1 * 0xe78);
    }
    return local_8;
}
