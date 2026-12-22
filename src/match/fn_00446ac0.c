// MATCH: exact
// Oracle function at virtual address 0x00446ac0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006dfb10;
extern int DAT_006e5714;
extern int DAT_006e5718;
extern int DAT_006f7348;
extern int _DAT_006dfb08;
int FUN_00403d00(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004097f0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00446ac0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    int iVar1;

    int local_8;

    DAT_006e5714 = param_1;
    DAT_006e5718 = param_2;
    if (param_4 != 0) {
        _DAT_006dfb08 = 0xc;
    }
    else {
        _DAT_006dfb08 = 9;
    }
    FUN_004097f0(_DAT_006dfb08, DAT_006e5714, DAT_006e5718, 0x20, 0x20, &DAT_006dfb10);
    (&_DAT_006dfb08)[0] = _DAT_006dfb08 + 1;
    for (local_8 = 0; local_8 < param_3; local_8 = local_8 + 1) {
        DAT_006e5714 = DAT_006e5714 + 0x20;
        FUN_004097f0(_DAT_006dfb08, DAT_006e5714, DAT_006e5718, 0x20, 0x20, &DAT_006dfb10);
    }
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    DAT_006e5714 = DAT_006e5714 + 0x20;
    FUN_004097f0(_DAT_006dfb08, DAT_006e5714, DAT_006e5718, 0x20, 0x20, &DAT_006dfb10);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, param_6 + param_5, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00403d00(iVar1, (unsigned int)(param_4 != 0) - param_3 * 0x10 + DAT_006e5714,
        (unsigned int)(param_4 != 0) + DAT_006e5718 + 6, 0);
    if (param_7 != 0) {
        FUN_0044d6a0(param_1, param_2, 0xc0, 0x20);
    }
}
