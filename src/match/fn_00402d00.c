// MATCH: exact
// Oracle function at virtual address 0x00402d00. Workflow: docs/MATCHING.md

#include <windows.h>

extern int DAT_00713cf4;
extern int DAT_00715058;
int FUN_0044dae0();

void FUN_00402d00(void)
{
    int pp;
    PALETTEENTRY pe[256];

    for (pp = 0; pp < 0x100; pp++) {
        pe[pp].peGreen = 0;
        pe[pp].peRed = pe[pp].peGreen;
        pe[pp].peBlue = pe[pp].peRed;
        switch (DAT_00715058) {
        case 0:
            pe[pp].peBlue = (unsigned char)pp;
            break;
        case 1:
            pe[pp].peGreen = (unsigned char)pp;
            break;
        case 2:
            pe[pp].peRed = (unsigned char)pp;
            break;
        }
        pe[pp].peFlags = 0;
    }
    if (DAT_00713cf4 != 0) {
        DeleteObject((HPALETTE)DAT_00713cf4);
    }
    DAT_00713cf4 = FUN_0044dae0(pe, 0x100);
}
