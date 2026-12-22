// MATCH: exact
// Oracle function at virtual address 0x0047df70.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

struct row_0069ee10 { unsigned char flags[0x14]; int values[0x14]; char rest[0xe14]; };
extern struct row_0069ee10 DAT_0069ee10[];

int FUN_0047df70(int param_1)
{
    int local_c;
    int local_8;

    local_c = 0;
    local_8 = 0;
    for (; local_c < 0x14; local_c = local_c + 1) {
        if (DAT_0069ee10[param_1].flags[local_c] == 0) {
            local_8 = local_8 + *(int *)((char *)DAT_0069ee10 + (param_1 * 0x39e + 5) * 4 + local_c * 4);
        }
    }
    return local_8;
}
