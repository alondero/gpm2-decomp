// MATCH: exact
// Oracle function at virtual address 0x0044e800.

#include "control.h"

extern unsigned int control_count;
extern unsigned char DAT_00717624;
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);

void FUN_0044e800(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5)
{
    FUN_0044e240(param_1, &DAT_00717624, param_2, param_3, 0, 0, 0, 0, 4);
    page_controls[control_count - 1].right =
        page_controls[control_count - 1].left + param_4;
    page_controls[control_count - 1].bottom =
        page_controls[control_count - 1].top + param_5;
}
