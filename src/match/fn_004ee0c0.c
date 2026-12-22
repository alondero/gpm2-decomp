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
extern int DAT_006dacd0;
extern int DAT_00713cf4;
UINT FUN_00408740(HDC param_1, HPALETTE param_2, BOOL param_3);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
int __stdcall WinGStretchBlt(int, int, int, int, int, int, int, int, int, int);

void FUN_004ee0c0(void)
{
    if (DAT_00713cf4 != 0) {
        FUN_00408740(DAT_005b03e0, DAT_00713cf4, 0);
    }
    if ((DAT_005b04bc & 1) == 1) {
        WinGStretchBlt(DAT_006dacd0, DAT_005b04b8, DAT_005b04c4, DAT_005b08d0 * 2, DAT_005b0a84 * 2,
            DAT_005b03e0, 0, 0, DAT_005b08d0, DAT_005b0a84);
    }
    else {
        if ((DAT_005b04bc & 2) == 2) {
            WinGStretchBlt(DAT_006dacd0, 0, 0, 0x280, 0x1cc, DAT_005b03e0, 0, 0, DAT_005b08d0, DAT_005b0a84);
        }
        else {
            WinGBitBlt(DAT_006dacd0, DAT_005b04b8, DAT_005b04c4, DAT_005b08d0, DAT_005b0a84, DAT_005b03e0, 0, 0);
        }
    }
}
