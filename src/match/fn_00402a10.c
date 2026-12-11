// MATCH: exact
// Oracle function at virtual address 0x00402a10. Workflow: docs/MATCHING.md

#include <windows.h>

extern int DAT_006dacd0;
extern int DAT_006e932c;
extern int DAT_00713cf4;
int FUN_004076a0();
int FUN_00407920();
int FUN_004b3f60();
int FUN_004edd10();
int FUN_00504ca0();

void FUN_00402a10(void)
{
    FUN_00504ca0();
    FUN_004edd10(0);
    FUN_004b3f60();
    FUN_00407920();
    FUN_004076a0();
    WinHelpA((HWND)DAT_006e932c, "gpmhelp.hlp", 2, 0);
    if (DAT_00713cf4 != 0) {
        DeleteObject(SelectPalette((HDC)DAT_006dacd0, (HPALETTE)GetStockObject(0xf), 0));
    }
    DAT_00713cf4 = 0;
    ReleaseDC((HWND)DAT_006e932c, (HDC)DAT_006dacd0);
    PostQuitMessage(0);
}
