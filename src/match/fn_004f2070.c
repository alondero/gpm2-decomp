// MATCH: exact
// Oracle function at virtual address 0x004f2070.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort

extern short DAT_00645d02;
extern int DAT_0069c994;
extern char DAT_0069eb50;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern char DAT_006dfa30;
extern char DAT_006dfa4e;
extern int DAT_006e8ed0;
extern char DAT_0071b2d4;
extern char s_okadvice_edy_0071b2c4[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_004e06a0(int param_1);
int FUN_004f2290(void);
int FUN_004f28d0(void);
unsigned int FUN_00511610(unsigned int *param_1, unsigned int *param_2);
int qsort();

void FUN_004f2070(void)
{
    int local_28;
    int local_2c;
    unsigned char abStack_24 [28];
    int local_8;

    local_28 = 0;
    local_8 = 0x2f;
    for (local_28 = 0; local_28 < 5; local_28 = local_28 + 1) {
        abStack_24[local_28 * 6] = (unsigned char)local_28;
        *(int *)((int)&local_2c + local_28 * 6) = 10 - *(short *)(&DAT_006dfa4e + local_28 * 0x24);
    }
    qsort(&local_2c, 5, 6, FUN_00511610);
    DAT_0069c994 = (int)DAT_006dc7e0;
    if (5 < (unsigned char)(&DAT_0069eb50)[DAT_0069c994 * 0xe78]) {
        (&DAT_0069eb50)[DAT_0069c994 * 0xe78] = 5;
    }
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_okadvice_edy_0071b2c4, DAT_006dc704, 0x2940);
    if (DAT_00645d02 == 10) {
        FUN_0044e0e0(FUN_004f2290, FUN_004f28d0, FUN_00407550);
    }
    else {
        FUN_0044e0e0(FUN_004f2290, FUN_004f28d0, FUN_0040bd00);
    }
    FUN_0044e240(0, &DAT_0071b2d4, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (local_28 = 0; local_28 < 5; local_28 = local_28 + 1) {
        local_8 = local_8 + 0x26;
        FUN_0044e240(abStack_24[local_28 * 6], &DAT_006dfa30 + (unsigned int)abStack_24[local_28 * 6] * 0x24, 0x1b
            , local_8, 5, 0, 0, 0, 0);
    }
    local_8 = local_8 + 0x28;
    FUN_0044e240(5, &DAT_006dfa30 + 0xb4, 0x1b, local_8, 5, 0, 0, 0, 0);
    if (DAT_00645d02 == 10) {
        FUN_00450010(0);
    }
    else {
        FUN_004508b0();
    }
    FUN_0044ead0(0);
    FUN_004e06a0(0x1b);
}
