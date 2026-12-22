// MATCH: exact
// Oracle function at virtual address 0x00402e20.

#include <windows.h>

extern char DAT_006e8bd0[];
extern int palette;
int FUN_0044dae0();

void FUN_00402e20(void)
{
    int d;
    PALETTEENTRY pe[256];

    for (d = 0; d < 0x100; d++) {
        pe[d].peGreen = 0;
        pe[d].peRed = pe[d].peGreen;
        pe[d].peBlue = pe[d].peRed;
        pe[d].peFlags = 0;
    }
    for (d = 0xa; d < 0xf6; d++) {
        pe[d].peBlue = (unsigned char)(DAT_006e8bd0[d * 3] << 2);
        pe[d].peGreen = (unsigned char)(DAT_006e8bd0[d * 3 + 1] << 2);
        pe[d].peRed = (unsigned char)(DAT_006e8bd0[d * 3 + 2] << 2);
    }
    if (palette != 0) {
        DeleteObject((HPALETTE)palette);
    }
    palette = FUN_0044dae0(pe, 0x100);
}
