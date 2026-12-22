// MATCH: exact
// Oracle function at virtual address 0x00513170.

#include "control.h"

extern int control_count[];

int FUN_00513170(int param_1)
{
    int pp;

    pp = 0;
    for (; control_count[0] > pp; pp++) {
        if (page_controls[pp].value == param_1) {
            return pp;
        }
    }
}
