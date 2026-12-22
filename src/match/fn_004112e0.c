// MATCH: exact
// Oracle function at virtual address 0x004112e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_00713cf4;

int FUN_004112e0(void)
{
    PALETTEENTRY local_8;

    if ((&DAT_00713cf4)[0] != (HPALETTE)0x0) {
        GetPaletteEntries(DAT_00713cf4, 0x68, 1, &local_8);
    }
    if (local_8.peRed == 0) {
        return 1;
    }
    else {
        return 0;
    }
}
