// MATCH: exact
// Oracle function at virtual address 0x0045ed60.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern int DAT_00715088;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);
int FUN_0045ee00(int param_1, int param_2);

void FUN_0045ed60(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    FUN_0044ad40(2, DAT_00715088 - 1, 1);
    LoadStringA(DAT_006f7348, 0x1ac3, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00406de0(iVar1, 0x14, 0x1e, 0, 0xdc);
    for (; (local_8 < 0xd && (local_8 < DAT_00715088 - 2)); local_8 = local_8 + 1) {
        FUN_0045ee00(local_8, 0);
    }
}
