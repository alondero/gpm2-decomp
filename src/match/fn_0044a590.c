// MATCH: exact
// Oracle function at virtual address 0x0044a590.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069743c;
extern int DAT_00697450;
extern char DAT_0069c93e;
extern unsigned short DAT_0069c944;
extern unsigned short DAT_0069c946;
extern unsigned char DAT_0069c990;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e572c;
extern int DAT_006f7348;
extern unsigned char DAT_00716fd0;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004097f0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(int a1, int a2, int a3, int a4);

void FUN_0044a590(int param_1, int param_2)
{
    struct {
        int ff;
        int iVar6;
        int copy;
        int iVar4;
        int iVar3;
        int iVar5;
        int iVar1;
    } s;

    s.iVar1 = *(int *)(&DAT_00716fd0 + (unsigned int)DAT_0069c990 * 4) + param_1;
    s.iVar3 = (unsigned int)DAT_0069c944 + 1;
    s.iVar4 = (param_1 * 0x10 + 0) + (unsigned int)DAT_0069c946 + 1;
    s.iVar5 = (DAT_006e572c - s.iVar3) - 2;
    s.copy = s.iVar4;
    s.iVar6 = param_1 * 2 + DAT_0069743c;
    if (DAT_0069c93e != param_1) {
        FUN_00409ad0(s.iVar3, s.iVar4, s.iVar5, 0x10, 0x600);
        FUN_004097f0(s.iVar6 + 1, s.iVar3, s.iVar4, 0x10, 0x10, &DAT_00697450);
        DAT_006dd4f8 = 0xb;
    }
    else {
        FUN_00427b70(s.iVar3, s.iVar4, s.iVar5, 0x10, 0xb);
        FUN_004097f0(s.iVar6, s.iVar3, s.iVar4, 0x10, 0x10, &DAT_00697450);
        DAT_006dd4f8 = 10;
    }
    LoadStringA(DAT_006f7348, s.iVar1, &DAT_006dace0, 0xff);
    s.ff = (int)&DAT_006dace0;
    FUN_004039a0(s.ff, s.iVar3 + 0x15, s.iVar4, 0);
    if (param_2 != 0) {
        FUN_0044d6a0(s.iVar3, s.iVar4, s.iVar5, 0x10);
    }
}
