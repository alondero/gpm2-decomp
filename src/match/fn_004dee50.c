// MATCH: exact
// Oracle function at virtual address 0x004dee50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_006adb1e;
extern int DAT_006dc704;
extern int DAT_0071760c;
extern unsigned char DAT_0071a8e8;
extern unsigned char DAT_0071a8ec;
extern unsigned char DAT_0071a8f0;
extern unsigned char DAT_0071a8f4;
extern char s_achieve_edy_0071a8d0[];
extern char s_ptspos_edy_0071a8dc[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_004def90(void);
int FUN_004df680(void);

void FUN_004dee50(void)
{
    FUN_00403340(s_achieve_edy_0071a8d0, DAT_006dc704, 0x5280);
    FUN_00403340(s_ptspos_edy_0071a8dc, DAT_006dc704 + 0x5280, 0x2940);
    DAT_0069c994 = DAT_006adb1e - 1;
    if (DAT_00645d02 == 10) {
        DAT_0069c994 = DAT_0069c994 + 1;
    }
    FUN_0044e0e0(FUN_004def90, FUN_004df680, FUN_00407550);
    FUN_0044e240(0, &DAT_0071a8e8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044e240(0, &DAT_0071a8ec, 0x23a, 0x167, 0, 0x67, 0, 7, 0);
    if (1 < DAT_006adb1e) {
        FUN_0044e240(0, &DAT_0071a8f0, 500, 0x199, 0, 0x4027, 0, 5, 0);
        FUN_0044e240(0, &DAT_0071a8f4, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
        FUN_0044fe20(DAT_0071760c - 2, 0);
    }
    FUN_0044ead0(0);
}
