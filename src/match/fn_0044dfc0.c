// MATCH: exact
// Oracle function at virtual address 0x0044dfc0.

#define WIN32_LEAN_AND_MEAN
#define WinGCreateBitmap WinGCreateBitmap_hidden
#define WinGCreateDC WinGCreateDC_hidden
#define WinGRecommendDIBFormat WinGRecommendDIBFormat_hidden
#include <windows.h>
#undef WinGCreateBitmap
#undef WinGCreateDC
#undef WinGRecommendDIBFormat

extern unsigned int DAT_00717604;
int __stdcall WinGCreateBitmap(int, int, int);
int __stdcall WinGCreateDC(void);
int __stdcall WinGRecommendDIBFormat(int);

HDC FUN_0044dfc0(void)
{
    struct frame {
        HGDIOBJ h;
        unsigned char local_434 [4];
        HDC dc;
        unsigned char bitmap_info [0x428];
    } f;

    if (WinGRecommendDIBFormat(f.bitmap_info) == 0) {
        return (HDC)0x0;
    }
    *(unsigned int *)(f.bitmap_info + 8) = 0xfffffa51;
    *(unsigned int *)(f.bitmap_info + 4) = 0x27e;
    f.dc = (HDC)WinGCreateDC();
    if (f.dc != (HDC)0x0) {
        f.h = (HGDIOBJ)WinGCreateBitmap(f.dc, f.bitmap_info, f.local_434);
        if (f.h != (HGDIOBJ)0x0) {
            DAT_00717604 = SelectObject(f.dc, f.h);
        }
        else {
            DeleteDC(f.dc);
            f.dc = (HDC)0x0;
        }
    }
    return f.dc;
}
