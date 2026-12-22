// MATCH: exact
// Oracle function at virtual address 0x00408740.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

UINT FUN_00408740(HDC param_1, HPALETTE param_2, BOOL param_3)
{
    HPALETTE ho;

    if ((param_2 != (HPALETTE)0x0) && (param_1 != (HDC)0x0)) {
        ho = SelectPalette(param_1, param_2, param_3);
        if (ho != param_2) {
            DeleteObject(ho);
        }
        return RealizePalette(param_1);
    }
    return 0;
}
