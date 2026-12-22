// MATCH: exact
// Oracle function at virtual address 0x00511840.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern char DAT_006adb2c;
extern char DAT_006adb34;
int FUN_0049d630(void);

void FUN_00511840(unsigned int param_1, int param_2)
{
    unsigned char *pbVar1;
    int iVar2;
    int local_c;

    pbVar1 = (unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x50d);
    iVar2 = 0;
    if (param_2 < 0) {
        param_2 = 0;
    }
    *(short *)(DAT_00645d00 * 0x606 + param_1 * 2 - -0x6e + DAT_00638ba8) = (short)param_2;
    if (*pbVar1 != 100) {
        local_c = (int)*(short *)(DAT_00645d00 * 0x606 - -0x6e + DAT_00638ba8);
        if (local_c < *(short *)(DAT_00645d00 * 0x606 - -0x70 + DAT_00638ba8)) {
            local_c = (int)*(short *)(DAT_00645d00 * 0x606 - -0x70 + DAT_00638ba8);
        }
        if (local_c < *(short *)(DAT_00645d00 * 0x606 - -0x72 + DAT_00638ba8)) {
            local_c = (int)*(short *)(DAT_00645d00 * 0x606 - -0x72 + DAT_00638ba8);
        }
        iVar2 = (int)(char)(&DAT_006adb34)
            [*(short *)(DAT_00645d00 * 0x606 - -0x22 + DAT_00638ba8) * 0xae] < (int)(char)(&DAT_006adb2c)
            [*(short *)(DAT_00645d00 * 0x606 - -0x22 + DAT_00638ba8) * 0xae] ? (int)(char)(&DAT_006adb34)
            [*(short *)(DAT_00645d00 * 0x606 - -0x22 + DAT_00638ba8) * 0xae] : (int)(char)(&DAT_006adb2c)
            [*(short *)(DAT_00645d00 * 0x606 - -0x22 + DAT_00638ba8) * 0xae];
        iVar2 = iVar2 * 3;
        iVar2 = iVar2 + 0x17;
        if ((iVar2 < local_c) && ((int)(unsigned int)*pbVar1 < iVar2)) {
            *pbVar1 = local_c - iVar2;
        }
    }
    FUN_0049d630((int)DAT_00645d00);
}
