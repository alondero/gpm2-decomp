// MATCH: exact
// Oracle function at virtual address 0x0044fce0.

#include "control.h"

extern char DAT_00692fac;
extern int control_count;
char FUN_00403630(unsigned int param_1, int param_2, unsigned int param_3, int param_4);

int control_under_mouse(void)
{
    int index;

    for (index = 0; control_count > (index + 0); index = index + 1) {
        if (((((&DAT_00692fac)[index * 0x40] & 1) == 1) == 0)) {
            if (FUN_00403630(page_controls[index].left,
                page_controls[index].top,
                page_controls[index].right,
                page_controls[index].bottom) == 1) {
                return index;
            }
        }
    skip_control_body:
        ;
    }
    return 9999;
}
