// MATCH: exact
// Oracle function at virtual address 0x004f7540.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0066dc37;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00407d40(int param_1, unsigned int param_2);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int FUN_0049d8e0(void);
int FUN_0049daa0(void);
int FUN_0049de50(void);
int FUN_004a1450(void);

void FUN_004f7540(void)
{
    int iVar1;
    int ff;
    int ss;

    FUN_0049d850(0, 0, 0x13a, 0xe2);
    FUN_004a1450();
    if (((DAT_0066dc37 == 1) || (DAT_0066dc37 == 3)) || (DAT_0066dc37 == 4)) {
        LoadStringA(DAT_006f7348, DAT_0066dc37 + 0x261, &DAT_006dace0, 0xff);
        ff = (int)&DAT_006dace0;
        iVar1 = FUN_00407d40(ff, 10);
        DAT_006dd4f8 = 10;
        LoadStringA(DAT_006f7348, DAT_0066dc37 + 0x261, &DAT_006dace0, 0xff);
        ss = (int)&DAT_006dace0;
        FUN_004039a0(ss, 0x9d - iVar1 / 2, 0x5a, 10);
    }
    else {
        FUN_0049d8e0();
        if ((&DAT_0066dc37)[0] == 2) {
            FUN_0049daa0();
        }
        else {
            FUN_0049de50();
        }
    }
}
