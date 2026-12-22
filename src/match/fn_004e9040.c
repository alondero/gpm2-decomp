// MATCH: exact
// Oracle function at virtual address 0x004e9040.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern int DAT_006dc704;
extern char DAT_0071b060;
extern char DAT_0071b064;
extern char DAT_0071b068;
extern char s_continue_edy_0071b050[];
extern char s_general_edy_0071b044[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_004508b0(void);
int FUN_004e8e20(void);
int FUN_004e9160(void);
int FUN_004e9dd0(void);

void FUN_004e9040(void)
{
    FUN_00403340(s_general_edy_0071b044, DAT_006dc704, 0x3de0);
    if (DAT_00645d02 == 10) {
        FUN_00403340(s_continue_edy_0071b050, DAT_006dc704, 0x14a0);
    }
    DAT_0069c99c = FUN_004e9dd0();
    DAT_0069c998 = 0;
    FUN_0044e0e0(FUN_004e9160, FUN_004e8e20, FUN_00407550);
    FUN_0044e240(2, &DAT_0071b060, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    FUN_0044e240(2, &DAT_0071b064, 500, 0x199, 2, 0x4027, 0, 5, 0);
    FUN_0044e240(2, &DAT_0071b068, 0x1ae, 0x199, 2, 0x4025, 0, 3, 0);
    FUN_0044fe20(3, 0);
    if (DAT_00645d02 != 10) {
        FUN_004508b0();
    }
    FUN_0044ead0(0);
}
