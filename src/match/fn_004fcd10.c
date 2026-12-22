// MATCH: exact
// Oracle function at virtual address 0x004fcd10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char cycling_colours;
extern unsigned char DAT_0058a611;
extern unsigned char DAT_0058a612;
extern unsigned char DAT_0058a613;
extern unsigned int palette;

void read_palette_for_cycling(void)
{
    int i;
    PALETTEENTRY entries [256];

    GetPaletteEntries(palette, 0, 0x100, entries);
    for (i = 0; i < 0x100; i = i + 1) {
        (&DAT_0058a612)[i * 4] = entries[i].peRed;
        (&DAT_0058a611)[i * 4] = entries[i].peGreen;
        (&cycling_colours)[i * 4] = entries[i].peBlue;
        (&DAT_0058a613)[i * 4] = 0;
    }
}
