// MATCH: exact
// Oracle function at virtual address 0x0044e090.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int old_bitmap;

void free_memory_dc(HDC dc)
{
    HGDIOBJ ho;

    if ((dc != (HDC)0x0) && (old_bitmap != (HGDIOBJ)0x0)) {
        ho = SelectObject(dc, old_bitmap);
        DeleteObject(ho);
        DeleteDC(dc);
    }
}
