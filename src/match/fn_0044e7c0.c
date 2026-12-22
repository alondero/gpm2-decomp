// MATCH: exact
// Oracle function at virtual address 0x0044e7c0.

#include "control.h"

extern unsigned int control_count;
int add_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);

void add_hotspot_key(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4,
    unsigned int param_5, unsigned int param_6)
{
    add_hotspot(param_1, param_2, param_3, param_4, param_5);
    page_controls[control_count - 1].key = param_6;
}
