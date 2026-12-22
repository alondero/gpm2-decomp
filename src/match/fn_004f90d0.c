// MATCH: exact
// Oracle function at virtual address 0x004f90d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0058aa38;
extern unsigned int DAT_0058aa40;
extern unsigned int DAT_0058aa44;
extern unsigned int DAT_0058aa48;
int FUN_004f93c0(HDC param_1);

void __stdcall FUN_004f90d0(int param_1, WPARAM param_2, unsigned int *param_3)
{
    struct {
        HDC hDC;
        unsigned int *rect;
    } s;

    if (param_1 >= 0) {
        s.rect = param_3;
        DAT_0058aa44 = *s.rect;
        DAT_0058aa48 = s.rect[1];
        s.hDC = GetDC(DAT_0058aa38);
        FUN_004f93c0(s.hDC);
        ReleaseDC(DAT_0058aa38, s.hDC);
    }
    CallNextHookEx(DAT_0058aa40, param_1, param_2, (LPARAM)param_3);
    return;
}
