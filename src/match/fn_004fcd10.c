// MATCH: exact
// Oracle function at virtual address 0x004fcd10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0058a610;
extern unsigned char DAT_0058a611;
extern unsigned char DAT_0058a612;
extern unsigned char DAT_0058a613;
extern unsigned int DAT_00713cf4;

void FUN_004fcd10(void)
{
    int i;
    PALETTEENTRY entries [256];

    GetPaletteEntries(DAT_00713cf4, 0, 0x100, entries);
    for (i = 0; i < 0x100; i = i + 1) {
        (&DAT_0058a612)[i * 4] = entries[i].peRed;
        (&DAT_0058a611)[i * 4] = entries[i].peGreen;
        (&DAT_0058a610)[i * 4] = entries[i].peBlue;
        (&DAT_0058a613)[i * 4] = 0;
    }
}
