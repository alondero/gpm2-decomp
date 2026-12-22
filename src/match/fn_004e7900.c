// MATCH: exact
// Oracle function at virtual address 0x004e7900.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_005bb144;
extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern char DAT_0071af8c;
extern char DAT_0071af90;
extern char DAT_0071af94;
extern char s_general_edy_0071af80[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e800(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0044ead0(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_00450010(int param_1);
int FUN_004508d0(void);
int FUN_004b3bb0(void);
int FUN_004e7a80(void);
int FUN_004e7af0(void);
int FUN_004e7d60(void);

void FUN_004e7900(int param_1, int param_2)
{
    DAT_005bb144 = param_2;
    if (DAT_00645d02 != 10) {
        FUN_004b3bb0();
    }
    DAT_0069c994 = param_1;
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_general_edy_0071af80, DAT_006dc704, 0x3de0);
    FUN_0044e0e0(FUN_004e7af0, FUN_004e7d60, FUN_004e7a80);
    FUN_0044e240(1, &DAT_0071af8c, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    if (1 < *(short *)(DAT_005bb144 + 0x3660)) {
        FUN_0044e240(2, &DAT_0071af90, 500, 0x199, 0, 0x4027, 0, 5, 0);
        FUN_0044e240(3, &DAT_0071af94, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
        FUN_0044e800(4, 0x82, 0x28, 10, 10);
        if (param_1 == 0) {
            FUN_0044fe20(3, 0);
        }
        else if (*(short *)(DAT_005bb144 + 0x3660) - 1 <= param_1) {
            FUN_0044fe20(2, 0);
        }
    }
    FUN_0044e800(5, 10, 0x1b8, 10, 10);
    if (DAT_00645d02 != 10) {
        FUN_004508d0();
    }
    FUN_00450010(0);
    FUN_0044ead0(0);
}
