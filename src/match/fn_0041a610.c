// MATCH: exact
// Oracle function at virtual address 0x0041a610.

#include "driver.h"

int find_driver(unsigned int param_1, unsigned int param_2);

int FUN_0041a610(unsigned int param_1)
{
    int iVar1;
    int iVar2;
    int iVar3;
    int local_8;

    iVar1 = find_driver(param_1, 0) - 1;
    iVar2 = find_driver(param_1, 1) - 1;
    iVar3 = find_driver(param_1, 2);
    local_8 = 0;
    if ((iVar1 >= 0) && (drivers[iVar1].pays_to_drive == 0)) {
        local_8 = drivers[iVar1].salary + (unsigned int)local_8;
    }
    if ((iVar2 >= 0) && (drivers[iVar2].pays_to_drive == 0)) {
        local_8 = drivers[iVar2].salary + (unsigned int)local_8;
    }
    if ((0 < iVar3) && (drivers[iVar3 - 1].pays_to_drive == 0)) {
        local_8 = drivers[iVar3 - 1].salary + (unsigned int)local_8;
    }
    return local_8;
}
