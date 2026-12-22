// MATCH: exact
// Oracle function at virtual address 0x0044dae0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma intrinsic(memset)

void set_system_colours(int colours, int count_2)
{
    struct {
        int half;
        int remaining;
        int index;
        HDC dc;
        unsigned short version;
        unsigned short count;
        unsigned char palette[1024];
    } f;

    f.version = 0x300;
    f.count = 0x100;
    memset(f.palette, 0, 0x400);
    f.dc = GetDC((HWND)0);
    if (GetSystemPaletteUse(f.dc) == 2) {
        for (f.index = 0; f.index < count_2; f.index = f.index + 1) {
            f.palette[f.index * 4] = *(unsigned char *)(colours + 2 + f.index * 4);
            f.palette[f.index * 4 + 1] = *(unsigned char *)(colours + 1 + f.index * 4);
            f.palette[f.index * 4 + 2] = *(unsigned char *)(colours + f.index * 4);
            f.palette[f.index * 4 + 3] = 1;
        }
        for (; f.index < 0x100; f.index = f.index + 1) {
            f.palette[f.index * 4 + 3] = 1;
        }
        f.palette[0x3fc] = 0xff;
        f.palette[0x3fd] = 0xff;
        f.palette[0x3fe] = 0xff;
        f.palette[0x3ff] = 0;
        f.palette[0] = 0;
        f.palette[1] = 0;
        f.palette[2] = 0;
        f.palette[3] = 0;
    }
    else {
        f.half = GetDeviceCaps(f.dc, 0x18);
        GetSystemPaletteEntries(f.dc, 0, 0x100, f.palette);
        f.half = f.half / 2;
        for (f.index = 0; f.index < f.half; f.index = f.index + 1) {
            f.palette[f.index * 4 + 3] = 0;
        }
        f.remaining = count_2 - f.half;
        goto copy2_test;
    copy2_inc:
        f.index = f.index + 1;
    copy2_test:
        if (((f.index + 0) * 1) < f.remaining) {
            f.palette[f.index * 4] = *(unsigned char *)(colours + 2 + f.index * 4);
            f.palette[f.index * 4 + 1] = *(unsigned char *)(colours + 1 + f.index * 4);
            f.palette[f.index * 4 + 2] = *(unsigned char *)(colours + f.index * 4);
            f.palette[f.index * 4 + 3] = 1;
            goto copy2_inc;
        }
    copy2_done:
        ;
        for (; f.index < 0x100 - f.half; f.index = f.index + 1) {
            f.palette[f.index * 4 + 3] = 1;
        }
        for (f.index = 0x100 - f.half; f.index < 0x100; f.index = f.index + 1) {
            f.palette[f.index * 4 + 3] = 0;
        }
    }
    ReleaseDC((HWND)0, f.dc);
    CreatePalette((LOGPALETTE *)&f.version);
    goto palette_done;
palette_done:
    ;
}
