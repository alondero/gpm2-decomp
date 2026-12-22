// MATCH: exact
// Oracle function at virtual address 0x00450270.

#include "control.h"

extern char DAT_00692fac;
extern char DAT_006e575c;
extern char DAT_006e8ef0;
int FUN_00406830(int param_1, unsigned char param_2);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044eb90(int param_1, unsigned int param_2);

void FUN_00450270(int param_1, int param_2)
{
    int local_14;
    int local_10;
    int local_c;
    int local_8;

    local_c = page_controls[param_1].left;
    local_10 = page_controls[param_1].top;
    local_8 = page_controls[param_1].right - local_c;
    local_14 = page_controls[param_1].bottom - local_10;
    if (DAT_006e8ef0 == '\n') {
        local_c = panel_controls[param_1].left;
        local_10 = panel_controls[param_1].top;
        local_8 = panel_controls[param_1].right - local_c;
        local_14 = panel_controls[param_1].bottom - local_10;
        *(unsigned int *)(&DAT_006e575c + param_1 * 0x40) =
            *(unsigned int *)(&DAT_006e575c + param_1 * 0x40) & 0xfffffffe;
        FUN_00406830(param_1, 4);
    }
    else {
        *(unsigned int *)(&DAT_00692fac + param_1 * 0x40) =
            *(unsigned int *)(&DAT_00692fac + param_1 * 0x40) & 0xfffffffe;
        FUN_0044eb90(param_1, 4);
    }
    if (param_2 != 0) {
        FUN_0044d6a0(local_c, local_10, local_8, local_14 + 2);
    }
}
