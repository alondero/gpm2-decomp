// MATCH: exact
// Oracle function at virtual address 0x00469520.

#include "driver.h"

int find_driver(unsigned int param_1, unsigned int param_2);

unsigned int FUN_00469520(unsigned int param_1, int param_2)
{
    int index;

    if (param_2 == 2) {
        return 1;
    }
    index = find_driver(param_1, param_2);
    if (index-- != 0 && (char)drivers[index].experience >= 3) {
        return 1;
    }
    return 0;
}
