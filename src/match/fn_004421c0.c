// MATCH: exact
// Oracle function at virtual address 0x004421c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006973d8;
extern unsigned char DAT_006973d9;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb58;
extern unsigned char DAT_0069eb59;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern unsigned char DAT_00717180;
extern unsigned char DAT_00717184;
extern char s_contcanc_edy_00717170[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_00442300(void);
int FUN_00443460(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e800(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0044ead0(unsigned int param_1);

void FUN_004421c0(void)
{
    int local_8;

    local_8 = 0;
    DAT_006dc704 = DAT_006e8ed0 + 0x400;
    FUN_00403340(s_contcanc_edy_00717170, DAT_006dc704, 0x2940);
    DAT_006973d8 = (&DAT_0069eb58)[DAT_0069c994 * 0xe78];
    DAT_006973d9 = (&DAT_0069eb59)[DAT_0069c994 * 0xe78];
    FUN_0044e0e0(FUN_00442300, FUN_00443460, FUN_00407550);
    FUN_0044e240(0, &DAT_00717180, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044e240(0, &DAT_00717184, 500, 0x199, 0, 0x401b, 0, 3, 0);
    for (; local_8 < 0x14; local_8 = local_8 + 1) {
        FUN_0044e800(0, (local_8 % 5) * 0x51 + 0x19, (local_8 / 5 & 3U) * 100 + 0x2a, 0x4e, 0x69);
    }
    FUN_0044ead0(0);
}
