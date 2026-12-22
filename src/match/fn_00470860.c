// MATCH: exact
// Oracle function at virtual address 0x00470860.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern char DAT_00717ce0;
extern char DAT_00717ce4;
extern char s_profit_edy_00717cd4[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_004508b0(void);
int FUN_00470920(void);
int FUN_00472080(void);

void FUN_00470860(void)
{
    DAT_0069c994 = 1;
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_profit_edy_00717cd4, DAT_006e8ed0, 0x3de0);
    FUN_0044e0e0(FUN_00470920, FUN_00472080, FUN_0040bd00);
    FUN_0044e240(0, &DAT_00717ce0, 0x23a, 0x199, 2, 0x400d, 0, 1, 0);
    FUN_0044e240(0, &DAT_00717ce4, 500, 0x199, 2, 0x401b, 0, 3, 0);
    if (DAT_00645d02 != 10) {
        FUN_004508b0();
    }
    FUN_0044ead0(0);
}
