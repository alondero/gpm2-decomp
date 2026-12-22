// MATCH: exact
// Oracle function at virtual address 0x004f8830.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0058aae0;
extern unsigned char DAT_0058abcc;
extern unsigned char DAT_005b0140;
extern unsigned char DAT_005b0170;
extern unsigned char DAT_005b01a0;
extern unsigned char DAT_005b01d0;
extern unsigned int DAT_006b75f0;
extern unsigned int DAT_006dd4f4;
extern unsigned int DAT_006f7380;
extern unsigned int DAT_00713d40;
extern unsigned int DAT_0071b33c;
extern unsigned char DAT_0071b344;
int FUN_004f50e0(int param_1);
int FUN_004f81f0(int param_1);

int FUN_004f8830(void)
{
    int iVar1;

    if (DAT_0071b344 != 0) {
        --DAT_0071b344;
        if (*(int *)(&DAT_005b01a0 + (unsigned int)DAT_0071b344 * 4) == 0) {
            MessageBeep(0);
            return DAT_0071b33c;
        }
        iVar1 = *(int *)(&DAT_0058aae0 + (unsigned int)DAT_0071b344 * 4);
        if ((IsWindowVisible(*(HWND *)((int)&DAT_0058abcc + iVar1 * 0x555a)) != 0) || (iVar1 == 0)) {
            DAT_0071b33c = iVar1;
            DAT_00713d40 = *(unsigned int *)(&DAT_005b01d0 + (unsigned int)DAT_0071b344 * 4);
            DAT_006f7380 = *(unsigned int *)(&DAT_005b0140 + (unsigned int)DAT_0071b344 * 4);
            DAT_006dd4f4 = *(unsigned int *)(&DAT_005b0170 + (unsigned int)DAT_0071b344 * 4);
            DAT_006b75f0 = *(unsigned int *)(&DAT_005b01a0 + (unsigned int)DAT_0071b344 * 4);
            FUN_004f81f0(DAT_0071b33c);
        }
        else {
            FUN_004f50e0(0);
        }
    }
    else {
        MessageBeep(0x30);
    }
    return DAT_0071b33c;
}
