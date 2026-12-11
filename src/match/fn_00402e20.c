// MATCH: exact
// Oracle function at virtual address 0x00402e20. Workflow: docs/MATCHING.md

#include <windows.h>

extern char DAT_006e8bd0[];
extern int DAT_00713cf4;
int FUN_0044dae0();

void FUN_00402e20(void)
{
    int pp;
    PALETTEENTRY pe[256];

    for (pp = 0; pp < 0x100; pp++) {
        pe[pp].peGreen = 0;
        pe[pp].peRed = pe[pp].peGreen;
        pe[pp].peBlue = pe[pp].peRed;
        pe[pp].peFlags = 0;
    }
    for (pp = 0xa; pp < 0xf6; pp++) {
        pe[pp].peBlue = (unsigned char)(DAT_006e8bd0[pp * 3] << 2);
        pe[pp].peGreen = (unsigned char)(DAT_006e8bd0[pp * 3 + 1] << 2);
        pe[pp].peRed = (unsigned char)(DAT_006e8bd0[pp * 3 + 2] << 2);
    }
    if (DAT_00713cf4 != 0) {
        DeleteObject((HPALETTE)DAT_00713cf4);
    }
    DAT_00713cf4 = FUN_0044dae0(pe, 0x100);
}
