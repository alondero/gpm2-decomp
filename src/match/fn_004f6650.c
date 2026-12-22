// MATCH: exact
// Oracle function at virtual address 0x004f6650.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_0058abc8;
extern char DAT_0058abcc;
extern unsigned char *DAT_00590102;
extern int DAT_00590106;
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern unsigned short DAT_00645fe0;
extern short DAT_00645fe2;
extern int DAT_006f7380;
int FUN_0044ead0(int a1);
int FUN_004f58c0(int param_1);
int FUN_004f60b0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned char param_6);
int FUN_004f86d0(unsigned int param_1);
int FUN_004f8830(void);
int FUN_0051ef20(int car);

void FUN_004f6650(void)
{
    int dd;
    int qq;
    RECT tt;
    int gg;
    int ww;
    int jj;
    int mm;
    int pp;

    dd = 1;
    pp = FUN_004f58c0(1);
    if ((0 < pp) && (*(int *)(&DAT_0058abc8 + pp * 0x555a) != 0)) {
        GetClientRect(*(HWND *)((int)&DAT_0058abcc + pp * 0x555a), &tt);
        tt.right = tt.right - tt.left;
        tt.bottom = tt.bottom - tt.top;
        qq = (int)DAT_00645d00;
        if ((DAT_00645fe0 == 0) && (FUN_0051ef20((int)DAT_00645fe2) == 1)) {
            qq = (int)DAT_00645fe2;
        }
        ww = (int)*(short *)(qq * 0x606 + DAT_00638ba8) -
            (tt.right / 4);
        gg = (int)*(short *)(qq * 0x606 + 2 + DAT_00638ba8) -
            (tt.bottom / 4);
        if (ww < 0) {
            ww = 0;
        }
        if (gg < 0) {
            gg = 0;
        }
        mm = tt.right / 2;
        jj = tt.bottom / 2;
        if (mm + ww >= 640) {
            ww = 0x280 - mm;
        }
        if (jj + gg >= 400) {
            gg = 400 - jj;
        }
        if (*DAT_00590102 == 0) {
            if (FUN_004f86d0(0) == -1) {
                dd = 0;
            }
            FUN_0044ead0(0);
            if (dd != 0) {
                FUN_004f8830();
            }
        }
        DAT_006f7380 = DAT_00590106;
        FUN_004f60b0(pp, ww, gg, mm, jj, 6);
        DAT_006f7380 = *(unsigned int *)((int)&DAT_00590106 + pp * 0x555a);
    }
}
