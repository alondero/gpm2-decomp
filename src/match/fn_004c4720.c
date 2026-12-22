// MATCH: exact
// Oracle function at virtual address 0x004c4720.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_005ca094;
extern unsigned char DAT_005ca184;
extern unsigned int DAT_006dc704;
extern unsigned char DAT_007198f8;
extern unsigned char DAT_007198fc;
extern char s_scruits_edy_007198ec[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_004c47e0(void);
int FUN_004c54d0(void);

void FUN_004c4720(void)
{
    unsigned char cVar1;

    cVar1 = (&DAT_005ca184)[(unsigned int)DAT_005ca094 * 0x2c];
    FUN_00403340(s_scruits_edy_007198ec, DAT_006dc704, 0x2940);
    FUN_0044e0e0(FUN_004c47e0, FUN_004c54d0, FUN_00407550);
    FUN_0044e240(0, &DAT_007198f8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    if (cVar1 == 2) {
        FUN_0044e240(0, &DAT_007198fc, 500, 0x199, 0, 0x61, 0, 3, 0);
    }
    FUN_0044ead0(0);
}
