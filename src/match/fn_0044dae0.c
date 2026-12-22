// MATCH: exact
// Oracle function at virtual address 0x0044dae0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma intrinsic(memset)

void set_system_colours(int colours, int count_2)
{
    int this_half;
    unsigned char the_palette[1024];
    int index_6;
    struct {
        unsigned short version;
        unsigned short count;
    } this_record;
    HDC the_dc;
    int remaining_a;

    this_record.version = 0x300;
    this_record.count = 0x100;
    memset(the_palette, 0, 0x400);
    the_dc = GetDC((HWND)0);
    if (GetSystemPaletteUse(the_dc) == 2) {
        for (index_6 = 0; index_6 < count_2; index_6 = index_6 + 1) {
            the_palette[index_6 * 4] = *(unsigned char *)(colours + 2 + index_6 * 4);
            the_palette[index_6 * 4 + 1] = *(unsigned char *)(colours + 1 + index_6 * 4);
            the_palette[index_6 * 4 + 2] = *(unsigned char *)(colours + index_6 * 4);
            the_palette[index_6 * 4 + 3] = 1;
        }
        for (; index_6 < 0x100; index_6 = index_6 + 1) {
            the_palette[index_6 * 4 + 3] = 1;
        }
        the_palette[0x3fc] = 0xff;
        the_palette[0x3fd] = 0xff;
        the_palette[0x3fe] = 0xff;
        the_palette[0x3ff] = 0;
        the_palette[0] = 0;
        the_palette[1] = 0;
        the_palette[2] = 0;
        the_palette[3] = 0;
    }
    else {
        this_half = GetDeviceCaps(the_dc, 0x18);
        GetSystemPaletteEntries(the_dc, 0, 0x100, the_palette);
        this_half = this_half / 2;
        for (index_6 = 0; index_6 < this_half; index_6 = index_6 + 1) {
            the_palette[index_6 * 4 + 3] = 0;
        }
        remaining_a = count_2 - this_half;
        goto copy2_test;
    copy2_inc:
        index_6 = index_6 + 1;
    copy2_test:
        if (index_6 < remaining_a) {
            the_palette[index_6 * 4] = *(unsigned char *)(colours + 2 + index_6 * 4);
            the_palette[index_6 * 4 + 1] = *(unsigned char *)(colours + 1 + index_6 * 4);
            the_palette[index_6 * 4 + 2] = *(unsigned char *)(colours + index_6 * 4);
            the_palette[index_6 * 4 + 3] = 1;
            goto copy2_inc;
        }
    copy2_done:
        ;
        for (; index_6 < 0x100 - this_half; index_6 = index_6 + 1) {
            the_palette[index_6 * 4 + 3] = 1;
        }
        for (index_6 = 0x100 - this_half; index_6 < 0x100; index_6 = index_6 + 1) {
            the_palette[index_6 * 4 + 3] = 0;
        }
    }
    ReleaseDC((HWND)0, the_dc);
    CreatePalette((LOGPALETTE *)&this_record.version);
    goto palette_done;
palette_done:
    ;
}
