// MATCH: exact
// Oracle function at virtual address 0x004082b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0053e004;
extern unsigned int DAT_0053e008;
extern unsigned int DAT_0053e010;
extern int memory_dc;
extern unsigned char DAT_0071509c;

void save_or_restore_area(int x, int y, int width, int height, unsigned char flags)
{
    if (((flags & 2) == 2) || (DAT_0071509c > 1)) {
        DAT_0071509c = 0;
        BitBlt(memory_dc, x, y, width, height, DAT_0053e010, 0, 0, 0xcc0020);
        DAT_0053e004 = SelectObject(DAT_0053e010, DAT_0053e008);
        DeleteObject(DAT_0053e004);
        DeleteDC(DAT_0053e010);
    }
    if ((flags & 1) == 1) {
        DAT_0071509c++;
        DAT_0053e010 = CreateCompatibleDC(memory_dc);
        DAT_0053e004 = CreateCompatibleBitmap(memory_dc, width, height);
        DAT_0053e008 = SelectObject(DAT_0053e010, DAT_0053e004);
        BitBlt(DAT_0053e010, 0, 0, width, height, memory_dc, x, y, 0xcc0020);
    }
    if (((flags & 2) == 2) || ((flags & 4) == 4)) {
        DAT_0053e004 = SelectObject(DAT_0053e010, DAT_0053e008);
        DeleteObject(DAT_0053e004);
        DeleteDC(DAT_0053e010);
    }
}
