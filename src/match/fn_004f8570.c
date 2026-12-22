// MATCH: exact
// Oracle function at virtual address 0x004f8570.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#include <windows.h>
#undef WinGBitBlt

extern unsigned char DAT_0058abcc;
extern unsigned int DAT_006f7380;
extern unsigned int DAT_00713cf4;
extern int DAT_0071b33c;
UINT FUN_00408740(HDC param_1, HPALETTE param_2, BOOL param_3);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

void FUN_004f8570(void)
{
    HWND hWnd;
    RECT local_18;
    HDC local_8;

    if (DAT_0071b33c >= 0) {
        hWnd = *(HWND *)((int)&DAT_0058abcc + DAT_0071b33c * 0x555a);
        GetClientRect(hWnd, &local_18);
        local_8 = GetDC(hWnd);
        FUN_00408740(local_8, DAT_00713cf4, 0);
        WinGBitBlt(local_8, local_18.left, local_18.top, local_18.right, local_18.bottom, DAT_006f7380,
            local_18.left, local_18.top);
        ReleaseDC(hWnd, local_8);
    }
}
