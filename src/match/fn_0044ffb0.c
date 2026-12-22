// MATCH: exact
// Oracle function at virtual address 0x0044ffb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern char DAT_00692f9c;
extern int DAT_0071760c;
int FUN_00450270(int param_1, int param_2);

void FUN_0044ffb0(int param_1, unsigned int param_2)
{
    int local_8;

    for (local_8 = 0; local_8 < DAT_0071760c; local_8 = local_8 + 1) {
        if (page_controls[local_8].value == param_1) {
            FUN_00450270(local_8, param_2);
        }
    }
}
