// MATCH: exact
// Oracle function at virtual address 0x004438b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006973d8;
extern unsigned char DAT_006973d9;
extern unsigned char DAT_006973f0;
extern unsigned int DAT_0069c8fc;
extern unsigned short DAT_0069cf0e;
extern unsigned int DAT_006dc704;
extern int DAT_006e8ed0;
extern unsigned char DAT_007171f8;
extern unsigned char DAT_007171fc;
extern char s_contcanc_edy_007171e8[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_00443a50(void);
int FUN_00443cb0(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e800(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0044ead0(unsigned int param_1);

void FUN_004438b0(void)
{
    int local_8;

    local_8 = 0;
    DAT_006dc704 = DAT_006e8ed0 + 0x400;
    FUN_00403340(s_contcanc_edy_007171e8, DAT_006dc704, 0x2940);
    DAT_0069c8fc = 0;
    for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
        *(int *)(&DAT_006973f0 + local_8 * 4) = (int)(short)(&DAT_0069cf0e)[local_8];
    }
    DAT_006973d9 = (&DAT_006973f0)[DAT_0069c8fc * 4];
    DAT_006973d8 = DAT_006973d9;
    FUN_0044e0e0(FUN_00443a50, FUN_00443cb0, FUN_00407550);
    FUN_0044e240(0, &DAT_007171f8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044e240(0, &DAT_007171fc, 500, 0x199, 0, 0x401b, 0, 3, 0);
    for (local_8 = 0; local_8 < 0x14; local_8 = local_8 + 1) {
        FUN_0044e800(0, (local_8 % 5) * 0x51 + 0x19, (local_8 / 5 & 3U) * 100 + 0x2a, 0x4e, 0x69);
    }
    for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
        FUN_0044e800(1, 0x1d1, local_8 * 0x10 + 0x75, 0x96, 0x10);
    }
    FUN_0044ead0(0);
}
