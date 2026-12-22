// MATCH: exact
// Oracle function at virtual address 0x00462980.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern unsigned char DAT_00717ac0;
extern unsigned char DAT_00717ac4;
extern unsigned char DAT_00717ac8;
extern char s_des_ad_edy_00717ab4[];
extern char s_general_edy_00717aa8[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e980(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044ead0(unsigned int param_1);
int FUN_004508b0(void);
int FUN_00462a80(void);
int FUN_00462cf0(void);
int FUN_004e06a0(int param_1);

void FUN_00462980(void)
{
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_general_edy_00717aa8, DAT_006dc704, 0x14a0);
    FUN_00403340(s_des_ad_edy_00717ab4, DAT_006dc704 + 0x14a0, 0x14a0);
    FUN_0044e0e0(FUN_00462a80, FUN_00462cf0, FUN_0040bd00);
    FUN_0044e240(0, &DAT_00717ac0, 0x23a, 0x199, 5, 0x400d, 0, 1, 0);
    FUN_0044e240(0, &DAT_00717ac4, 0x9b, 0x7a, 0, 0x3d, 0, 0, 8);
    FUN_0044e240(0, &DAT_00717ac8, 0x87, 0x7a, 0, 0x2d, 0, 0, 0x10);
    FUN_0044e980(0, 0xf, 0x7c, 0x6e, 0x10);
    FUN_004508b0();
    FUN_0044ead0(0);
    FUN_004e06a0(0x28);
}
