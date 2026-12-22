// MATCH: exact
// Oracle function at virtual address 0x004ee0c0.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#define WinGStretchBlt WinGStretchBlt_hidden
#include <windows.h>
#undef WinGBitBlt
#undef WinGStretchBlt

extern int DAT_005b03e0;
extern int DAT_005b04b8;
extern char DAT_005b04bc;
extern int DAT_005b04c4;
extern int DAT_005b08d0;
extern int DAT_005b0a84;
extern int window_dc;
extern int palette;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
int __stdcall WinGStretchBlt(int, int, int, int, int, int, int, int, int, int);

void FUN_004ee0c0(void)
{
    if (palette != 0) {
        use_palette(DAT_005b03e0, palette, 0);
    }
    if ((DAT_005b04bc & 1) == 1) {
        WinGStretchBlt(window_dc, DAT_005b04b8, DAT_005b04c4, DAT_005b08d0 * 2, DAT_005b0a84 * 2,
            DAT_005b03e0, 0, 0, DAT_005b08d0, DAT_005b0a84);
    }
    else {
        if ((DAT_005b04bc & 2) == 2) {
            WinGStretchBlt(window_dc, 0, 0, 0x280, 0x1cc, DAT_005b03e0, 0, 0, DAT_005b08d0, DAT_005b0a84);
        }
        else {
            WinGBitBlt(window_dc, DAT_005b04b8, DAT_005b04c4, DAT_005b08d0, DAT_005b0a84, DAT_005b03e0, 0, 0);
        }
    }
}
