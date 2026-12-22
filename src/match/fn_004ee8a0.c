// MATCH: exact
// Oracle function at virtual address 0x004ee8a0.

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

HDC FUN_004ee8a0(unsigned int param_1, int param_2)
{
    unsigned char this_bitmap_info[0x428];
    HGDIOBJ j;
    unsigned char local_2[4];
    HDC dc_2;

    if (WinGRecommendDIBFormat(this_bitmap_info) == 0) {
        return (HDC)0x0;
    }
    *(int *)(this_bitmap_info + 8) = -param_2;
    *(unsigned int *)(this_bitmap_info + 4) = param_1;
    dc_2 = (HDC)WinGCreateDC();
    if (dc_2 != (HDC)0x0) {
        j = (HGDIOBJ)WinGCreateBitmap(dc_2, this_bitmap_info, local_2);
        if (j != (HGDIOBJ)0x0) {
            DAT_00717604 = SelectObject(dc_2, j);
        }
        else {
            DeleteDC(dc_2);
            dc_2 = (HDC)0x0;
        }
    }
    return dc_2;
}
