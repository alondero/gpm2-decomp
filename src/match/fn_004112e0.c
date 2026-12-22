// MATCH: exact
// Oracle function at virtual address 0x004112e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int palette;

int palette_is_black(void)
{
    PALETTEENTRY colours;

    if ((&palette)[0] != (HPALETTE)0x0) {
        GetPaletteEntries(palette, 0x68, 1, &colours);
    }
    if (colours.peRed == 0) {
        return 1;
    }
    else {
        return 0;
    }
}
