// MATCH: exact
// Oracle function at virtual address 0x00427b70.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006f7380;
extern unsigned int DAT_00713cf4;

void FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    struct {
        RECT local_418;
        HBRUSH local_408;
        PALETTEENTRY local_404[256];
    } s;

    GetPaletteEntries(DAT_00713cf4, 0, 0x100, s.local_404);
    s.local_408 = CreateSolidBrush(RGB(s.local_404[param_5].peRed, s.local_404[param_5].peGreen, s.local_404[param_5].peBlue));
    s.local_418.left = param_1;
    s.local_418.top = param_2;
    s.local_418.right = param_3 + param_1;
    s.local_418.bottom = param_4 + param_2;
    FillRect(DAT_006f7380, &s.local_418, s.local_408);
    DeleteObject(s.local_408);
}
