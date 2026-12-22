// MATCH: exact
// Oracle function at virtual address 0x00451620.

#include "control.h"

extern char DAT_006e8ef0;
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_00451620(int param_1, int param_2)
{
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
    } s;

    if (DAT_006e8ef0 == '\n') {
        s.local_10 = panel_controls[param_1].left;
        s.local_14 = panel_controls[param_1].top;
        s.local_8 = panel_controls[param_1].field_38 - s.local_10;
        s.local_c = panel_controls[param_1].bottom - s.local_14;
    }
    else {
        s.local_10 = page_controls[param_1].left;
        s.local_14 = page_controls[param_1].top;
        s.local_8 = page_controls[param_1].field_38 - s.local_10;
        s.local_c = page_controls[param_1].bottom - s.local_14;
    }
    FUN_0049d850(s.local_10, s.local_14, s.local_8, s.local_c);
    if (param_2 != 0) {
        FUN_0044d6a0(s.local_10, s.local_14, s.local_8, s.local_c);
    }
}
