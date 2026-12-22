// MATCH: exact
// Oracle function at virtual address 0x0047df70.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

struct row_0069ee10 { unsigned char flags[0x14]; int values[0x14]; char rest[0xe14]; };
extern struct row_0069ee10 DAT_0069ee10[];

int merchandise_income(int team)
{
    int i;
    int result;

    i = 0;
    result = 0;
    for (; i < 0x14; i = i + 1) {
        if (DAT_0069ee10[team].flags[i] == 0) {
            result = result + *(int *)((char *)DAT_0069ee10 + (team * 0x39e + 5) * 4 + i * 4);
        }
    }
    return result;
}
