// MATCH: exact
// Oracle function at virtual address 0x004e9f30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern int DAT_006dc704;
extern char DAT_0071b0b8;
extern char DAT_0071b0bc;
extern char DAT_0071b0c0;
extern char DAT_0071b0c4;
extern char s_general_edy_0071b0a0[];
extern char s_ptspos_edy_0071b0ac[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_004508b0(void);
int FUN_004e9dd0(void);
int FUN_004ea070(void);
int FUN_004ea670(void);

void FUN_004e9f30(void)
{
    DAT_0069c99c = FUN_004e9dd0();
    DAT_0069c994 = 0;
    DAT_0069c998 = 0;
    FUN_00403340(s_general_edy_0071b0a0, DAT_006dc704, 0xce40);
    FUN_00403340(s_ptspos_edy_0071b0ac, DAT_006dc704 + 0x7bc0, 0x2940);
    FUN_0044e0e0(FUN_004ea070, FUN_004ea670, FUN_00407550);
    FUN_0044e240(2, &DAT_0071b0b8, 0x23a, 0x199, 2, 0x400d, 0, 1, 0);
    FUN_0044e240(2, &DAT_0071b0bc, 0x168, 0x199, 2, 0x70, 0, 0xd, 0);
    FUN_0044e240(2, &DAT_0071b0c0, 500, 0x199, 2, 0x4027, 0, 5, 0);
    FUN_0044e240(2, &DAT_0071b0c4, 0x1ae, 0x199, 2, 0x4025, 0, 3, 0);
    FUN_0044fe20(4, 0);
    if (DAT_00645d02 != 10) {
        FUN_004508b0();
    }
    FUN_0044ead0(0);
}
