// MATCH: exact
// Oracle function at virtual address 0x004158a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_0069c998;
extern char DAT_006b7588;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006f7348;
extern int DAT_006f734c;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_004159b0(void);
int FUN_00415b20(void);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

void FUN_004158a0(void)
{
    int iVar1;
    int ff;

    DAT_006b7588 = (unsigned char)DAT_0069c998;
    LoadStringA(DAT_006f7348, 0x79, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00405b30(iVar1, 0x100, 0xd8, 0, FUN_004159b0, FUN_00415b20);
    LoadStringA(DAT_006f7348, 0x12f0, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    FUN_00405f00(0, ff, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    FUN_00406630(0, 0x11, 0x28, 0xd7, 0x10);
    FUN_00406630(0, 0x11, 0x3c, 0xd7, 0x10);
    if (FUN_004417d0((int)DAT_006dc7e0, 2) != 0) {
        FUN_00406630(0, 0x11, 0x50, DAT_006f734c - 0x22, 0x10);
    }
    FUN_00406770(0);
}
