// MATCH: exact
// Oracle function at virtual address 0x0044fd80.

#include "control.h"

extern int unused_0;
extern char DAT_00692fac;
extern int control_count;
char FUN_00403630(int param_1, int param_2, int param_3, int param_4);

int FUN_0044fd80(int param_1)
{
    int index;

    for (index = param_1; index < control_count; index = index + 1) {
        if (((((&DAT_00692fac)[index * 0x40] & 1) == 1) == 0)) {
            if (FUN_00403630(page_controls[index].left,
                page_controls[index].top,
                page_controls[index].right,
                page_controls[index].bottom) == 1) {
                return index;
            }
        }
    skip_region_body:
        ;
    }
    return 9999;
}
