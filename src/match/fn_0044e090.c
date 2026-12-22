// MATCH: exact
// Oracle function at virtual address 0x0044e090.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_00717604;

void FUN_0044e090(HDC param_1)
{
    HGDIOBJ ho;

    if ((param_1 != (HDC)0x0) && (DAT_00717604 != (HGDIOBJ)0x0)) {
        ho = SelectObject(param_1, DAT_00717604);
        DeleteObject(ho);
        DeleteDC(param_1);
    }
}
