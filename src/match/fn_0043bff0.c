// MATCH: exact
// Oracle function at virtual address 0x0043bff0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char DAT_006dace0;
extern char DAT_006e8a00;
extern int DAT_006f7348;
extern short _DAT_00716256;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00411340(int param_1);
int FUN_0043c0e0(int param_1, int param_2);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);
int sprintf();

void FUN_0043bff0(void)
{
    int iVar1;
    int cc;
    int local_134;
    char local_130 [300];

    local_134 = 0;
    FUN_00411340(0);
    FUN_0044ad40(2, 0xe, 1);
    LoadStringA((&DAT_006f7348)[0], (int)_DAT_00716256 + 0x1cbb, &DAT_006e8a00, 0xff);
    iVar1 = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348, 0x1ac6, &DAT_006dace0, 0xff);
    cc = (int)&DAT_006dace0;
    sprintf(local_130, cc, iVar1);
    FUN_00406de0(local_130, 0x14, 0x10e, 0, 0xdc);
    for (; local_134 < 0xd; local_134 = local_134 + 1) {
        FUN_0043c0e0(local_134, 0);
    }
}
