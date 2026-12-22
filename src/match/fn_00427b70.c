// MATCH: exact
// Oracle function at virtual address 0x00427b70.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int memory_dc;
extern unsigned int palette;

void fill_area(int x, int y, int width, int height, int colour)
{
    struct {
        RECT rect;
        HBRUSH brush;
        PALETTEENTRY colours[256];
    } s;

    GetPaletteEntries(palette, 0, 0x100, s.colours);
    s.brush = CreateSolidBrush(RGB(s.colours[colour].peRed, s.colours[colour].peGreen, s.colours[colour].peBlue));
    s.rect.left = x;
    s.rect.top = y;
    s.rect.right = width + x;
    s.rect.bottom = height + y;
    FillRect(memory_dc, &s.rect, s.brush);
    DeleteObject(s.brush);
}
