// MATCH: exact
// Oracle function at virtual address 0x004e9750.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern int DAT_006f7344;
extern char DAT_0071b08c;
extern char s_resulcar_edy_0071b07c[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_004508b0(void);
int FUN_004e8e20(void);
int FUN_004e97d0(void);

void FUN_004e9750(void)
{
    FUN_00403340(s_resulcar_edy_0071b07c, DAT_006f7344, 0xd4f8);
    FUN_0044e0e0(FUN_004e97d0, FUN_004e8e20, FUN_00407550);
    FUN_0044e240(2, &DAT_0071b08c, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    if (DAT_00645d02 != 10) {
        FUN_004508b0();
    }
    FUN_0044ead0(0);
}
