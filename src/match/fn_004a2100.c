// MATCH: exact
// Oracle function at virtual address 0x004a2100.

#define WIN32_LEAN_AND_MEAN
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#include <windows.h>
#undef WinGSetDIBColorTable

typedef int code();

extern unsigned int window_dc;
extern unsigned int framebuffer;
extern unsigned char ui_mode;
extern unsigned int memory_dc;
extern unsigned int palette;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int clear_screen(void);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int set_system_colours(int colours, int count);
int __stdcall WinGSetDIBColorTable(int, int, int, int);

void fade_to_black(code *callback_2)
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

    f.saved_mode = framebuffer;
    f.cursor = f.dest;
    f.callback = callback_2;
    GetPaletteEntries(palette, 0, 0x100, f.source);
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
        palette = (HPALETTE)set_system_colours((int)f.dest, 0x100);
        use_palette(window_dc, palette, 0);
        WinGSetDIBColorTable(memory_dc, 0, 0x100, (int)f.dest);
    }
    clear_screen(10);
    refresh_area(0, 0, 0x280, 0x1cc);
    ui_mode = 0xb;
    (*f.callback)();
}
