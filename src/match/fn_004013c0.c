// MATCH: exact
// Oracle function at virtual address 0x004013c0.

#include <windows.h>

extern int memory_dc;
extern int palette;
extern int __stdcall WinGSetDIBColorTable(int, int, int, void *);

void FUN_004013c0(void)
{
    RGBQUAD rgb[256];
    PALETTEENTRY pe[256];
    int ii;

    GetPaletteEntries((HPALETTE)palette, 0, 0x100, pe);
    for (ii = 0; ii < 0x100; ii++) {
        rgb[ii].rgbRed = pe[ii].peRed;
        rgb[ii].rgbGreen = pe[ii].peGreen;
        rgb[ii].rgbBlue = pe[ii].peBlue;
        rgb[ii].rgbReserved = 0;
    }
    WinGSetDIBColorTable(memory_dc, 0, 0x100, rgb);
}
