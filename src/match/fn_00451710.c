// MATCH: exact
// Oracle function at virtual address 0x00451710.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern int DAT_0069c998;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern int DAT_006e8ed0;
extern char DAT_00717640;
extern char DAT_00717644;
extern char DAT_00717648;
extern char s_engine_edy_00717634[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_004508b0(void);
int FUN_00451830(void);
int FUN_00452030(void);
int FUN_004e06a0(int param_1);

void FUN_00451710(void)
{
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_engine_edy_00717634, DAT_006e8ed0 + 0x14a0, 0x2940);
    DAT_0069c998 = (int)DAT_006dc7e0;
    if (DAT_00645d02 == 10) {
        FUN_0044e0e0(FUN_00451830, FUN_00452030, FUN_00407550);
    }
    else {
        FUN_0044e0e0(FUN_00451830, FUN_00452030, FUN_0040bd00);
    }
    FUN_0044e240(0, &DAT_00717640, 500, 0x199, 0, 0x6c, 0, 3, 0);
    FUN_0044e240(0, &DAT_00717644, 0x23a, 0x167, 0, 0x6f, 0, 5, 0);
    FUN_0044e240(0, &DAT_00717648, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    if (DAT_00645d02 != 10) {
        FUN_004508b0();
    }
    FUN_0044ead0(0);
    FUN_004e06a0(0x1e);
}
