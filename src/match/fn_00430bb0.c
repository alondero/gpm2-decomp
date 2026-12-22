// MATCH: exact
// Oracle function at virtual address 0x00430bb0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069e0f1;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006b47fa;
extern char s__c_c__2d__3d_00716340[];
extern unsigned char DAT_006b4780;
int sprintf();

void FUN_00430bb0(int param_1, int param_2)
{
    sprintf((char *)(param_1 * 0x1b0 + param_2 * 0x90 + (int)&DAT_006b4780) + 0x6a, s__c_c__2d__3d_00716340,
        (int)(char)(&DAT_0069e0f0)[(unsigned int)(unsigned char)(&DAT_0069eb30)[param_1 * 0xe78] * 0x14],
        (int)(char)(&DAT_0069e0f1)[(unsigned int)(unsigned char)(&DAT_0069eb30)[param_1 * 0xe78] * 0x14], 0,
        *(short *)(&DAT_006b47fa + param_2 * 0x90 + param_1 * 0x1b0) + 1);
}
