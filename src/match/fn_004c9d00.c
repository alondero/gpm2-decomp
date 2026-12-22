// MATCH: exact
// Oracle function at virtual address 0x004c9d00.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a8;
int FUN_004c9de0(int param_1, int param_2);
int qsort();

int FUN_004c9d00(unsigned char *param_1)
{
    unsigned int local_74;
    unsigned int local_70 [26];
    size_t local_8;

    for (local_74 = 0, local_8 = 0; (int)local_74 < 0xd; local_74 = local_74 + 1) {
        if ((&DAT_0069eb3b)[local_74 * 0xe78] == 0) {
            local_70[local_8 * 2] = local_74;
            local_70[local_8 * 2 + 1] = (unsigned int)(unsigned char)(&DAT_0069f2a8)[local_74 * 0xe78];
            local_8 = local_8 + 1;
        }
    }
    qsort(local_70, local_8, 8, FUN_004c9de0);
    for (local_74 = 0; (int)local_74 < (int)local_8; local_74 = local_74 + 1) {
        *param_1 = (char)local_70[local_74 * 2];
        param_1 = param_1 + 1;
    }
    return local_8 - 1;
}
