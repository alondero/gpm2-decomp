// MATCH: exact
// Oracle function at virtual address 0x00513170.

#include "control.h"

extern int DAT_0071760c[];

int FUN_00513170(int param_1)
{
    int pp;

    pp = 0;
    for (; DAT_0071760c[0] > pp; pp++) {
        if (page_controls[pp].value == param_1) {
            return pp;
        }
    }
}
