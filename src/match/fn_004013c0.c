// MATCH: exact
// Oracle function at virtual address 0x004013c0. Workflow: docs/MATCHING.md

#include <windows.h>

extern int DAT_006f7380;
extern int DAT_00713cf4;
extern int __stdcall WinGSetDIBColorTable(int, int, int, void *);

void FUN_004013c0(void)
{
    RGBQUAD rgb[256];
    PALETTEENTRY pe[256];
    int ii;

    GetPaletteEntries((HPALETTE)DAT_00713cf4, 0, 0x100, pe);
    for (ii = 0; ii < 0x100; ii++) {
        rgb[ii].rgbRed = pe[ii].peRed;
        rgb[ii].rgbGreen = pe[ii].peGreen;
        rgb[ii].rgbBlue = pe[ii].peBlue;
        rgb[ii].rgbReserved = 0;
    }
    WinGSetDIBColorTable(DAT_006f7380, 0, 0x100, rgb);
}
