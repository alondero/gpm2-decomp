// MATCH: exact
// Oracle function at virtual address 0x0044b050.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int memory_dc;
extern unsigned int palette;

void FUN_0044b050(int x, int y, int width, int height, int param_5, int param_6)
{
    RECT this_rect;
    HBRUSH brush;
    HBITMAP xx;
    PALETTEENTRY the_colours [256];
    BITMAP nn;
    unsigned int aa;
    unsigned int qq;
    unsigned int dd;
    unsigned int tt;
    unsigned int gg;
    unsigned int ww;
    unsigned int jj;
    unsigned int mm;
    unsigned int pp;

    qq = 0xff;
    dd = 0xf7;
    tt = 0xff;
    gg = 0xdd;
    ww = 0xff;
    jj = 0x7f;
    mm = 0xff;
    pp = 0xff;
    GetPaletteEntries(palette, 0, 0x100, the_colours);
    aa = RGB(the_colours[param_6].peRed, the_colours[param_6].peGreen, the_colours[param_6].peBlue);
    SetTextColor(memory_dc, aa);
    this_rect.left = x;
    this_rect.top = y;
    this_rect.right = width + x;
    this_rect.bottom = height + y;
    aa = RGB(the_colours[param_5].peRed, the_colours[param_5].peGreen, the_colours[param_5].peBlue);
    SetBkColor(memory_dc, aa);
    SetBkMode(memory_dc, 2);
    nn.bmType = 0;
    nn.bmWidth = 8;
    nn.bmHeight = 8;
    nn.bmWidthBytes = 2;
    nn.bmPlanes = 1;
    nn.bmBitsPixel = 1;
    nn.bmBits = &qq;
    xx = CreateBitmapIndirect(&nn);
    brush = CreatePatternBrush(xx);
    FillRect(memory_dc, &this_rect, brush);
    DeleteObject(brush);
    DeleteObject(xx);
}
