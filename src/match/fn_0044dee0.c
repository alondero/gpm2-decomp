// MATCH: exact
// Oracle function at virtual address 0x0044dee0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0053e130;
extern unsigned char DAT_00717568;
extern unsigned char DAT_007175b8;

void FUN_0044dee0(int param_1)
{
    int dc;
    unsigned int index;

    dc = GetDC(0);
    if ((param_1 != 0) && (GetSystemPaletteUse(dc) == 1)) {
        for (index = 0; index < 0x13; index = index + 1) {
            *(int *)(&DAT_0053e130 + index * 4) = GetSysColor(*(int *)(&DAT_00717568 + index * 4));
        }
        SetSystemPaletteUse(dc, 2);
        SetSysColors(0x13, &DAT_00717568, &DAT_007175b8);
        goto end;
    }
    if ((param_1 == 0) && (GetSystemPaletteUse(dc) == 2)) {
        SetSystemPaletteUse(dc, 1);
        SetSysColors(0x13, &DAT_00717568, &DAT_0053e130);
    }
end:
    ReleaseDC(0, dc);
}
