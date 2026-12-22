// MATCH: exact
// Oracle function at virtual address 0x004a2100.

#define WIN32_LEAN_AND_MEAN
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#include <windows.h>
#undef WinGSetDIBColorTable

typedef int code();

extern unsigned int DAT_006dacd0;
extern unsigned int DAT_006dd4f4;
extern unsigned char DAT_006e8ef0;
extern unsigned int DAT_006f7380;
extern unsigned int DAT_00713cf4;
UINT FUN_00408740(HDC param_1, HPALETTE param_2, BOOL param_3);
int FUN_0040fba0(void);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044dae0(int param_1, int param_2);
int __stdcall WinGSetDIBColorTable(int, int, int, int);

void FUN_004a2100(code *param_1)
{
    struct {
        code *callback;
        unsigned int outer;
        int inner;
        PALETTEENTRY source[256];
        PALETTEENTRY dest[256];
        PALETTEENTRY *cursor;
        unsigned int saved_mode;
    } f;

    f.saved_mode = DAT_006dd4f4;
    f.cursor = f.dest;
    f.callback = param_1;
    GetPaletteEntries(DAT_00713cf4, 0, 0x100, f.source);
    for (f.outer = 0; f.outer < 0x100; f.outer = f.outer + 1) {
        f.dest[f.outer].peBlue = f.source[f.outer].peRed;
        f.dest[f.outer].peGreen = f.source[f.outer].peGreen;
        f.dest[f.outer].peRed = f.source[f.outer].peBlue;
        f.dest[f.outer].peFlags = 0;
    }
    for (f.outer = 0; f.outer < 0x16; f.outer = f.outer + 1) {
        f.cursor = f.dest;
        for (f.inner = 0; f.inner < 0x100; f.inner = f.inner + 1) {
            if (0xc < f.cursor->peBlue) {
                f.cursor->peBlue = f.cursor->peBlue - 0xc;
            }
            else {
                f.cursor->peBlue = 0;
            }
            if (0xc < f.cursor->peRed) {
                f.cursor->peRed = f.cursor->peRed - 0xc;
            }
            else {
                f.cursor->peRed = 0;
            }
            if (0xc < f.cursor->peGreen) {
                f.cursor->peGreen = f.cursor->peGreen - 0xc;
            }
            else {
                f.cursor->peGreen = 0;
            }
            f.cursor->peFlags = 0;
            f.cursor = f.cursor + 1;
        }
        DAT_00713cf4 = (HPALETTE)FUN_0044dae0((int)f.dest, 0x100);
        FUN_00408740(DAT_006dacd0, DAT_00713cf4, 0);
        WinGSetDIBColorTable(DAT_006f7380, 0, 0x100, (int)f.dest);
    }
    FUN_0040fba0(10);
    FUN_0044d670(0, 0, 0x280, 0x1cc);
    DAT_006e8ef0 = 0xb;
    (*f.callback)();
}
