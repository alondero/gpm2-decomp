// MATCH: exact
// Oracle function at virtual address 0x00410ea0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006ba6e2;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00406770(unsigned char param_1);
int FUN_00407810(unsigned int param_1, unsigned int param_2);
int FUN_00410f40(void);
int FUN_00410f50(void);
int FUN_00410f70(unsigned char param_1);
int FUN_004eede0(void);
int FUN_005232f0(void);
int FUN_00527040(void);

void FUN_00410ea0(void)
{
    char *ff;

    FUN_005232f0();
    FUN_00527040();
    DAT_006ba6e2 = 0;
    FUN_004eede0();
    LoadStringA(DAT_006f7348, 0x2520, &DAT_006dace0, 0xff);
    ff = &DAT_006dace0;
    FUN_00405b30(ff, 0x11a, 0x130, 0, FUN_00410f40, FUN_00410f50);
    FUN_00405c90(1);
    FUN_00406770(0);
    FUN_00410f70(0);
    FUN_00407810(FUN_00410f70, 3000);
}
