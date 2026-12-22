// MATCH: exact
// Oracle function at virtual address 0x0044e900.

#include "control.h"

extern unsigned int control_count;
extern unsigned char DAT_0071762c;
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);

void FUN_0044e900(unsigned int value, unsigned int x, unsigned int y, int param_4, unsigned int param_5)
{
    add_control(value, &DAT_0071762c, x, y, 0, 0, 0, 0, param_5 | 4);
    page_controls[control_count - 1].right =
        page_controls[control_count - 1].left + param_4 * 0x20;
    page_controls[control_count - 1].bottom =
        page_controls[control_count - 1].top + 0x20;
}
