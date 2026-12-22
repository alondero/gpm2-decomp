// MATCH: exact
// Oracle function at virtual address 0x004ee240.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_005b03e4;
extern unsigned int DAT_0071b1cc;
unsigned int FUN_004ee7d0(LPVOID param_1, int param_2);

int FUN_004ee240(void)
{
    int result;
    int local_14 [4];

    _llseek(DAT_005b03e4, *(LONG *)(DAT_0071b1cc + 0x50), 0);
    result = FUN_004ee7d0(local_14, 0x10);
    if (result < 0) {
        return result;
    }
    *(int *)(DAT_0071b1cc + 0x54) = *(int *)(DAT_0071b1cc + 0x50) + local_14[0];
    return 0;
}
