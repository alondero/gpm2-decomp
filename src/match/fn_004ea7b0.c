// MATCH: exact
// Oracle function at virtual address 0x004ea7b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_006adb1e;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern int DAT_0071760c;
extern char DAT_0071b0f8;
extern char DAT_0071b0fc;
extern char DAT_0071b100;
extern char DAT_0071b104;
extern char s_records_edy_0071b0ec[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_004508b0(void);
int FUN_004ea8e0(void);
int FUN_004ead70(void);

void FUN_004ea7b0(void)
{
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_records_edy_0071b0ec, DAT_006dc704 + 0x3de0, 0x14a0);
    DAT_0069c994 = 0;
    FUN_0044e0e0(FUN_004ea8e0, FUN_004ead70, FUN_00407550);
    FUN_0044e240(0, &DAT_0071b0f8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044e240(0, &DAT_0071b0fc, 0x23a, 0x167, 0, 0x72, 0, 7, 0);
    if (DAT_006adb1e >= 0x10) {
        FUN_0044e240(0, &DAT_0071b100, 500, 0x199, 0, 0x4027, 0, 5, 0);
        FUN_0044e240(0, &DAT_0071b104, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
        FUN_0044fe20(DAT_0071760c - 1, 0);
    }
    if (DAT_00645d02 != 10) {
        FUN_004508b0();
    }
    FUN_0044ead0(0);
}
