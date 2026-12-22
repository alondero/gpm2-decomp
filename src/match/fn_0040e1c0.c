// MATCH: exact
// Oracle function at virtual address 0x0040e1c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned short DAT_006b4754;
extern int DAT_006ba640;
extern int DAT_006be738;
extern unsigned char DAT_006dace0;
extern int DAT_006dc704;
extern int DAT_006f7348;
extern unsigned char DAT_00715970;
extern unsigned char DAT_00715974;
extern unsigned char DAT_00715978;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406770(unsigned char param_1);
int FUN_0040e2d0(void);
int FUN_0040e390(void);
int FUN_005232f0(void);
int FUN_00527040(void);

void FUN_0040e1c0(int param_1)
{
    int iVar1;

    DAT_006ba640 = param_1;
    DAT_006dc704 = DAT_006be738;
    FUN_005232f0();
    FUN_00527040();
    LoadStringA(DAT_006f7348, 0x12b6, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00405b30(iVar1, 0x180, 0xc0, 0, FUN_0040e2d0, FUN_0040e390);
    FUN_00405c90(1);
    FUN_00405f00(0, &DAT_00715970, 0xb4, 0x1e, 0x3c, 0x6d, 0, (DAT_006b4754 & 1) * 2 + 1, 0);
    FUN_00405f00(0, &DAT_00715974, 0xb4, 0x4e, 0x3c, 0x6d, 0, (DAT_006b4754 & 2) + 1, 0);
    FUN_00405f00(0, &DAT_00715978, 0xb4, 0x7e, 0x3c, 0x6d, 0, ((DAT_006b4754 & 0x100) >> 7) + 1, 0);
    FUN_00406770(0);
}
