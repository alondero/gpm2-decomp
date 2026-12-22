// MATCH: exact
// Oracle function at virtual address 0x004f8b70.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#include <windows.h>
#undef WinGBitBlt

extern int DAT_0058abcc;
extern int DAT_006dfa20;
extern int DAT_00713cf4;
UINT FUN_00408740(HDC param_1, HPALETTE param_2, BOOL param_3);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

void FUN_004f8b70(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    HDC pp;
    int mm;
    HWND jj;

    mm = param_2;
    jj = DAT_0058abcc;
    pp = GetDC(jj);
    FUN_00408740(pp, DAT_00713cf4, 0);
    WinGBitBlt(pp, param_1, param_2, param_3, param_4, DAT_006dfa20, param_1, mm);
    ReleaseDC(jj, pp);
}
