// MATCH: exact
// Oracle function at virtual address 0x00449b50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c994;
extern unsigned int DAT_006be744;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006e57ac;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006f7348;
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00449b50(int param_1, int param_2)
{
    int iVar1;

    int local_8;

    local_8 = 0xb;
    if ((&DAT_0069c994)[0] == param_1) {
        local_8 = 0xdc;
    }
    LoadStringA(DAT_006f7348, param_1 + 0x1cbb, &DAT_006e8a00, 0xff);
    iVar1 = (int)&DAT_006e8a00;
    FUN_00406de0(iVar1, 0x16, param_1 * 0x11 + 0x1e, 0, local_8);
    FUN_00405530(DAT_006e57a4, param_1 * 0x11 + DAT_006be744 + 0x2d, DAT_006e57ac,
        param_1 * 0x11 + DAT_006be744 + 0x2d, 0xe);
    if (param_2 != 0) {
        FUN_0044d6a0(DAT_006e57a4, param_1 * 0x11 + DAT_006be744 + 0x1e, DAT_006e57ac - DAT_006e57a4, 0x10)
            ;
    }
}
