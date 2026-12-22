// MATCH: exact
// Oracle function at virtual address 0x00472930.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_0069ec2c;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00717d84;
extern char DAT_00717d88;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_00472930(void)
{
    int iVar1;
    int iVar2;

    unsigned int uVar1;

    LoadStringA(DAT_006f7348, 0x223b, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    uVar1 = FUN_00406de0(iVar1, 0x22, 0x100, 0, 0xdc);
    DAT_006dd4f8 = 0xb;
    FUN_004a61e0(&DAT_00717d84, 0x3d09, uVar1, 0x100, 0);
    LoadStringA(DAT_006f7348, 0x223c, &DAT_006dace0, 0xff);
    iVar2 = (int)&DAT_006dace0;
    uVar1 = FUN_00406de0(iVar2, 0x22, 0x112, 0, 0xdc);
    DAT_006dd4f8 = 0xb;
    FUN_004a61e0(&DAT_00717d88, *(unsigned int *)(&DAT_0069ec2c + (&DAT_006dc7e0)[0] * 0xe78), uVar1, 0x112, 0);
}
