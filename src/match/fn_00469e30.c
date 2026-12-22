// MATCH: exact
// Oracle function at virtual address 0x00469e30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern int DAT_006f7348;
extern unsigned int DAT_006f734c;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00469f20(void);
int FUN_0046a030(void);

void FUN_00469e30(void)
{
    int iVar1;
    int ff;

    LoadStringA(DAT_006f7348, 0x3ae1, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00405b30(iVar1, 0x100, 0xd8, 0, FUN_00469f20, FUN_0046a030);
    LoadStringA(DAT_006f7348, 0x12f0, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    FUN_00405f00(0, ff, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    FUN_00406630(0, 0x11, 0x28, DAT_006f734c - 0x22, 0x10);
    FUN_00406630(0, 0x11, 0x3c, DAT_006f734c - 0x22, 0x10);
    FUN_00406630(0, 0x11, 0x50, DAT_006f734c - 0x22, 0x10);
    FUN_00406770(0);
}
