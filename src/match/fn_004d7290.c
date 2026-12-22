// MATCH: exact
// Oracle function at virtual address 0x004d7290.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_005c80e0;
extern short DAT_006dc7e0;
extern char DAT_00705cf0;
extern char DAT_0071a840;
extern char DAT_0071a844;
extern char s_handfont_edy_0071a830[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e800(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_004d7390(void);
int FUN_004d75a0(void);
int FUN_004d77a0(void);

void FUN_004d7290(void)
{
    int local_8;

    local_8 = 1;
    FUN_00403340(s_handfont_edy_0071a830, &DAT_00705cf0, 0xe000);
    FUN_004d77a0();
    FUN_0044e0e0(FUN_004d7390, FUN_004d75a0, FUN_0040bd00);
    FUN_0044e240(0, &DAT_0071a840, 0x23a, 0x167, 0, 0x402e, 0, 7, 0);
    FUN_0044e240(0, &DAT_0071a844, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (; local_8 < 0xf; local_8 = local_8 + 1) {
        FUN_0044e800(0, 0x48, local_8 * 0x10 + 0x50, 0x181, 0x10);
    }
    if (*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) == 0) {
        FUN_00450010(1);
    }
    FUN_004508b0();
    FUN_0044ead0(0);
}
