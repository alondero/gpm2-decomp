// MATCH: exact
// Oracle function at virtual address 0x004f50e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;
extern unsigned int DAT_006973d4;
extern unsigned int DAT_006e5710;
extern unsigned int DAT_00715000;
int FUN_004f81f0(int param_1);

void FUN_004f50e0(int param_1)
{
    if ((*(int *)((int)&DAT_0058abcc + param_1 * 0x555a) != 0) &&
        (*(int *)(&DAT_0058abc8 + param_1 * 0x555a) != 0)) {
        if ((DAT_00715000 != (HWND)0x0) && (DAT_006e5710 != 0)) {
            SetWindowLongA(DAT_00715000, -4, DAT_006973d4);
            SendMessageA(DAT_00715000, 0x112, 0xf060, 0);
            DAT_00715000 = (HWND)0x0;
        }
        BringWindowToTop(*(HWND *)((int)&DAT_0058abcc + param_1 * 0x555a));
        SetActiveWindow(*(HWND *)((int)&DAT_0058abcc + param_1 * 0x555a));
        FUN_004f81f0(param_1);
    }
}
