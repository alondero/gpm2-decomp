// MATCH: exact
// Oracle function at virtual address 0x00450160.

#include "control.h"

extern char DAT_006e8ef0;
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00450010(int param_1);

void FUN_00450160(int param_1, int param_2)
{
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
    } s;

    s.local_10 = page_controls[param_1].left;
    s.local_14 = page_controls[param_1].top;
    s.local_8 = page_controls[param_1].right - s.local_10;
    s.local_c = page_controls[param_1].bottom - s.local_14;
    if (param_1 == -1) {
    }
    else {
        if (DAT_006e8ef0 == '\n') {
            s.local_10 = panel_controls[param_1].left;
            s.local_14 = panel_controls[param_1].top;
            s.local_8 = (panel_controls[param_1].right - s.local_10) + 1;
            s.local_c = (panel_controls[param_1].bottom - s.local_14) + 1;
        }
        FUN_00409ad0(s.local_10, s.local_14, s.local_8, s.local_c + 1, 0x400);
        FUN_00450010(param_1);
        if (param_2 != 0) {
            FUN_0044d6a0(s.local_10, s.local_14, s.local_8, s.local_c + 2);
        }
    }
}
