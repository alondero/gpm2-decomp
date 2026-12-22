// MATCH: exact
// Oracle function at virtual address 0x004e80b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_005b0c90;
extern unsigned int DAT_005b42f4;
extern unsigned char DAT_005bb142;
extern unsigned int DAT_005bb144;
extern unsigned int DAT_005bb148;
extern unsigned int DAT_006dc704;
extern unsigned char DAT_0071afe4;
extern unsigned short _DAT_005b42f0;
extern char s_general_edy_0071afd8[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_004e5b00(unsigned int param_1, unsigned int param_2, int param_3, unsigned int param_4);
int FUN_004e8160(void);
int FUN_004e81d0(void);

void FUN_004e80b0(unsigned char param_1, unsigned int param_2, unsigned int param_3)
{
    DAT_005b42f4 = param_3;
    DAT_005bb142 = param_1;
    DAT_005bb148 = param_2;
    _DAT_005b42f0 = 0;
    FUN_004e5b00(&DAT_005b0c90, param_1, 0, 0);
    DAT_005bb144 = &DAT_005b0c90;
    FUN_00403340(s_general_edy_0071afd8, DAT_006dc704, 0x14a0);
    FUN_0044e0e0(FUN_004e8160, FUN_004e81d0, FUN_00407550);
    FUN_0044e240(1, &DAT_0071afe4, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044ead0(0);
}
