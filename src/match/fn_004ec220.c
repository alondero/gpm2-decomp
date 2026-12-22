// MATCH: exact
// Oracle function at virtual address 0x004ec220.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
extern short DAT_00716120;
int FUN_0040bd30(char param_1);
int FUN_0040d810(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int sprintf();

void FUN_004ec220(void)
{
    int iVar1;

    char local_60 [92];

    FUN_0040bd30(0x4a);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x22fb, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    sprintf(local_60, iVar1, (int)DAT_00716120);
    FUN_0040d810(local_60, 0x140, 0x24, 0xb, 0, 4);
}
