// MATCH: exact
// Oracle function at virtual address 0x0047bb50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00406770(unsigned char param_1);
int FUN_0047bbc0(void);
int FUN_0047c640(void);

void FUN_0047bb50(void)
{
    int iVar1;

    LoadStringA(DAT_006f7348, 0x18b0, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00405b30(iVar1, 0x1c4, 0x13a, 0, FUN_0047bbc0, FUN_0047c640);
    FUN_00405c90(1);
    FUN_00406770(0);
}
