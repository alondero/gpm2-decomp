// MATCH: exact
// Oracle function at virtual address 0x0040dea0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned short DAT_006b4754;
extern int DAT_006be738;
extern unsigned char DAT_006dace0;
extern int DAT_006dc704;
extern int DAT_006f7348;
extern unsigned char DAT_0071596c;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406770(unsigned char param_1);
int FUN_0040df80(void);
int FUN_0040e0e0(void);
int FUN_005232f0(void);
int FUN_00527040(void);

void FUN_0040dea0(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    FUN_005232f0();
    FUN_00527040();
    DAT_006dc704 = DAT_006be738;
    LoadStringA(DAT_006f7348, 0x12ac, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00405b30(iVar1, 0x180, 0x100, 0, FUN_0040df80, FUN_0040e0e0);
    FUN_00405c90(1);
    for (; local_8 < 4; local_8 = local_8 + 1) {
        FUN_00405f00(0, &DAT_0071596c, 0xb4, local_8 * 0x30 + 0x1e, 0x3c, 0x6d, 0,
            (((int)(unsigned int)DAT_006b4754 >> (local_8 + 4)) & 1) == 0 ? 1 : 3, 0);
    }
    FUN_00406770(0);
}
