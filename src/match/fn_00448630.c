// MATCH: exact
// Oracle function at virtual address 0x00448630.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_00697434;
extern char DAT_006dace0;
extern char DAT_006e8ef0;
extern int DAT_006f7348;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00406770(unsigned char param_1);
int FUN_00406e20(unsigned char param_1);
int FUN_004486c0(void);
int FUN_00448770(void);
int FUN_00449fb0(unsigned char param_1);

void FUN_00448630(unsigned int param_1)
{
    int iVar1;

    if (DAT_006e8ef0 == '\n') {
        FUN_00406e20(4);
    }
    LoadStringA(DAT_006f7348, 0x127d, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00405b30(iVar1, 0x140, 0x8c, 0, FUN_004486c0, FUN_00448770);
    FUN_00449fb0(1);
    FUN_00406770(0);
    MessageBeep(0x10);
    DAT_00697434 = param_1;
}
