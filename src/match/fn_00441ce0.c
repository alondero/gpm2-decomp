// MATCH: exact
// Oracle function at virtual address 0x00441ce0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb35;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_006f734c;
extern int DAT_0071508c;
extern int _DAT_0069c8c8;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_004066f0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00441df0(void);
int FUN_00442000(void);
int FUN_00449fb0(unsigned char param_1);

void FUN_00441ce0(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    LoadStringA(DAT_006f7348, 0x11e8, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00405b30(iVar1, 0x109, 0x180, 0, FUN_00441df0, FUN_00442000);
    DAT_0071508c = DAT_0071508c | 0x20;
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    FUN_00449fb0(2);
    for (; local_8 < 0x10; local_8 = local_8 + 1) {
        FUN_004066f0(local_8, DAT_006e8eec + 0x12, local_8 * 0x12 + 0x4e,
            (&DAT_006e8eec)[0] + DAT_006f734c - 0x12, local_8 * 0x12 + 0x5f);
    }
    _DAT_0069c8c8 = (unsigned int)(unsigned char)(&DAT_0069eb35)[DAT_0069c994 * 0xe78];
    FUN_00406770(0);
}
