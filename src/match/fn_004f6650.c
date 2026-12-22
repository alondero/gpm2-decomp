// MATCH: exact
// Oracle function at virtual address 0x004f6650.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"
#include "car.h"

extern unsigned char *DAT_00590102;
extern short focus_car;
extern unsigned short DAT_00645fe0;
extern short DAT_00645fe2;
extern int memory_dc;
int show_page(int a1);
int find_window(int param_1);
int FUN_004f60b0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned char param_6);
int push_window(unsigned int param_1);
int pop_window(void);
int car_is_running(int car);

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
    pp = find_window(1);
    if ((0 < pp) && (windows[pp].in_use != 0)) {
        GetClientRect(*(HWND *)((int)&windows[pp].handle), &tt);
        tt.right = tt.right - tt.left;
        tt.bottom = tt.bottom - tt.top;
        qq = (int)focus_car;
        if ((DAT_00645fe0 == 0) && (car_is_running((int)DAT_00645fe2) == 1)) {
            qq = (int)DAT_00645fe2;
        }
        ww = (int)cars[qq].x -
            (tt.right / 4);
        gg = (int)cars[qq].y -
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
            if (push_window(0) == -1) {
                dd = 0;
            }
            show_page(0);
            if (dd != 0) {
                pop_window();
            }
        }
        memory_dc = windows[0].memory_dc;
        FUN_004f60b0(pp, ww, gg, mm, jj, 6);
        memory_dc = windows[pp].memory_dc;
    }
}
