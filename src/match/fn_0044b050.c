// MATCH: exact
// Oracle function at virtual address 0x0044b050.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006f7380;
extern unsigned int DAT_00713cf4;

void FUN_0044b050(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    RECT uu;
    HBRUSH hh;
    HBITMAP xx;
    PALETTEENTRY kk [256];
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
    GetPaletteEntries(DAT_00713cf4, 0, 0x100, kk);
    aa = RGB(kk[param_6].peRed, kk[param_6].peGreen, kk[param_6].peBlue);
    SetTextColor(DAT_006f7380, aa);
    uu.left = param_1;
    uu.top = param_2;
    uu.right = param_3 + param_1;
    uu.bottom = param_4 + param_2;
    aa = RGB(kk[param_5].peRed, kk[param_5].peGreen, kk[param_5].peBlue);
    SetBkColor(DAT_006f7380, aa);
    SetBkMode(DAT_006f7380, 2);
    nn.bmType = 0;
    nn.bmWidth = 8;
    nn.bmHeight = 8;
    nn.bmWidthBytes = 2;
    nn.bmPlanes = 1;
    nn.bmBitsPixel = 1;
    nn.bmBits = &qq;
    xx = CreateBitmapIndirect(&nn);
    hh = CreatePatternBrush(xx);
    FillRect(DAT_006f7380, &uu, hh);
    DeleteObject(hh);
    DeleteObject(xx);
}
