// MATCH: exact
// Oracle function at virtual address 0x004082b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int saved_area_old_bitmap;
extern unsigned int saved_area_bitmap;
extern unsigned int saved_area_dc;
extern int memory_dc;
extern unsigned char DAT_0071509c;

void save_or_restore_area(int x, int y, int width, int height, unsigned char flags)
{
    if (((flags & 2) == 2) || (DAT_0071509c > 1)) {
        DAT_0071509c = 0;
        BitBlt(memory_dc, x, y, width, height, saved_area_dc, 0, 0, 0xcc0020);
        saved_area_old_bitmap = SelectObject(saved_area_dc, saved_area_bitmap);
        DeleteObject(saved_area_old_bitmap);
        DeleteDC(saved_area_dc);
    }
    if ((flags & 1) == 1) {
        DAT_0071509c++;
        saved_area_dc = CreateCompatibleDC(memory_dc);
        saved_area_old_bitmap = CreateCompatibleBitmap(memory_dc, width, height);
        saved_area_bitmap = SelectObject(saved_area_dc, saved_area_old_bitmap);
        BitBlt(saved_area_dc, 0, 0, width, height, memory_dc, x, y, 0xcc0020);
    }
    if (((flags & 2) == 2) || ((flags & 4) == 4)) {
        saved_area_old_bitmap = SelectObject(saved_area_dc, saved_area_bitmap);
        DeleteObject(saved_area_old_bitmap);
        DeleteDC(saved_area_dc);
    }
}
