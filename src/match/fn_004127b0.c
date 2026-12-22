// MATCH: exact
// Oracle function at virtual address 0x004127b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006dacd0;
extern unsigned int DAT_006dd4f4;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_00713cf4;
UINT FUN_00408740(HDC param_1, HPALETTE param_2, BOOL param_3);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044dae0(int param_1, int param_2);

void FUN_004127b0(int param_1)
{
    unsigned char ww [1024];
    unsigned int gg;
    int jj;
    HDC mm;
    unsigned int pp;

    pp = DAT_006dd4f4;
    for (gg = 0; gg < 0x100; gg = gg + 1) {
        ww[gg * 4 + 2] = 0;
        ww[gg * 4 + 1] = 0;
        ww[gg * 4] = 0;
        ww[gg * 4 + 3] = 0;
    }
    mm = GetDC(DAT_006e932c);
    for (gg = 0; gg < 0x3c; gg = gg + 1) {
        if (DAT_00713cf4 != (HGDIOBJ)0x0) {
            DeleteObject(DAT_00713cf4);
        }
        DAT_00713cf4 = (HGDIOBJ)FUN_0044dae0(ww, 0x100);
        FUN_00408740(DAT_006dacd0, DAT_00713cf4, 0);
        for (jj = 0; jj < 0x100; jj = jj + 1) {
            ww[jj * 4 + 2] = ww[jj * 4 + 2] + 5;
            if (*(unsigned char *)(param_1 + 2 + jj * 4) < ww[jj * 4 + 2]) {
                ww[jj * 4 + 2] = *(unsigned char *)(param_1 + 2 + jj * 4);
            }
            ww[jj * 4] = ww[jj * 4] + 5;
            if (*(unsigned char *)(param_1 + jj * 4) < ww[jj * 4]) {
                ww[jj * 4] = *(unsigned char *)(param_1 + jj * 4);
            }
            ww[jj * 4 + 1] = ww[jj * 4 + 1] + 5;
            if (*(unsigned char *)(param_1 + 1 + jj * 4) < ww[jj * 4 + 1]) {
                ww[jj * 4 + 1] = *(unsigned char *)(param_1 + 1 + jj * 4);
            }
            ww[jj * 4 + 3] = 0;
        }
    }
    ReleaseDC(DAT_006e932c, mm);
    FUN_0044d670(0, 0, 0x280, 0x1cc);
}
