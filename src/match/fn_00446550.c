// MATCH: exact
// Oracle function at virtual address 0x00446550.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069c8b8;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f734c;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_004449a0(int param_1);
int FUN_00446620(void);
int FUN_004467f0(void);
int FUN_00449fb0(unsigned char param_1);

void FUN_00446550(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    DAT_0069c8b8 = FUN_004449a0(0);
    LoadStringA(DAT_006f7348, 0x1260, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00405b30(iVar1, 0x120, 0x140, 0, FUN_00446620, FUN_004467f0);
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    FUN_00449fb0(2);
    for (; local_8 < 0xd; local_8 = local_8 + 1) {
        FUN_00406630(0, 0x11, local_8 * 0x10 + 0x20, DAT_006f734c - 0x22, 0x10);
    }
    FUN_00406770(0);
}
