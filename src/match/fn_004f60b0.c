// MATCH: exact
// Oracle function at virtual address 0x004f60b0.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#define WinGStretchBlt WinGStretchBlt_hidden
#include <windows.h>
#undef WinGBitBlt
#undef WinGStretchBlt

extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;
extern unsigned int DAT_006f7380;
extern unsigned int DAT_00713cf4;
extern unsigned int DAT_0071b33c;
UINT FUN_00408740(HDC param_1, HPALETTE param_2, BOOL param_3);
int FUN_004f86d0(int param_1);
int FUN_004f8830(void);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
int __stdcall WinGStretchBlt(int, int, int, int, int, int, int, int, int, int);

void FUN_004f60b0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned char param_6)
{
    struct {
        int local_30;
        RECT local_2c;
        unsigned int local_1c;
        HDC local_18;
        RECT rc;
    } s;

    s.local_30 = 0;
    s.local_1c = 1;
    if (((0 <= param_1) && (*(int *)((int)&DAT_0058abcc + param_1 * 0x555a) != 0)) &&
        (*(int *)(&DAT_0058abc8 + param_1 * 0x555a) != 0)) {
        if (param_1 + 0 == DAT_0071b33c) {
            s.local_1c = 0;
        }
        if (s.local_1c != 0) {
            FUN_004f86d0(param_1);
        }
        GetClientRect(*(HWND *)((int)&DAT_0058abcc + param_1 * 0x555a), &s.local_2c);
        s.rc = s.local_2c;
        s.local_18 = GetDC(*(HWND *)((int)&DAT_0058abcc + param_1 * 0x555a));
        if ((param_6 & 4) == 4) {
        }
        else {
            s.local_2c.left = s.local_2c.left < param_2 ? s.local_2c.left : param_2;
            s.local_2c.top = s.local_2c.top < param_3 ? s.local_2c.top : param_3;
            s.local_2c.right = s.local_2c.right - s.local_2c.left;
            s.local_2c.bottom = s.local_2c.bottom - s.local_2c.top;
            s.local_2c.right = s.local_2c.right < param_4 ? s.local_2c.right : param_4;
            s.local_2c.bottom = s.local_2c.bottom < param_5 ? s.local_2c.bottom : param_5;
        }
        if ((param_6 & 1) == 1) {
            s.local_30 = 0x1cc;
        }
        if (0x5af < s.local_2c.bottom + s.local_30) {
            s.local_2c.bottom = 0x5af - s.local_30;
        }
        FUN_00408740(s.local_18, DAT_00713cf4, 0);
        if ((param_6 & 2) == 2) {
            WinGStretchBlt(s.local_18, s.local_2c.left, s.local_2c.top, s.local_2c.right, s.local_2c.bottom, DAT_006f7380
                , param_2, param_3, param_4, param_5);
        }
        else {
            WinGBitBlt(s.local_18, s.local_2c.left, s.local_2c.top, s.local_2c.right, s.local_2c.bottom, DAT_006f7380,
                param_2, s.local_30 + param_3);
        }
        ReleaseDC(*(HWND *)((int)&DAT_0058abcc + param_1 * 0x555a), s.local_18);
        if (s.local_1c != 0) {
            FUN_004f8830();
        }
    }
}
