// MATCH: exact
// Oracle function at virtual address 0x00426e40.

#include "staff.h"

int FUN_004254e0(int param_1, int param_2);

void FUN_00426e40(unsigned int param_1, int param_2)
{
    switch(param_1) {
    case 4:
        (designers[param_2].assistants[0])++;
        break;
    case 5:
        (engineers[param_2].assistants[0])++;
        break;
    case 6:
        (mechanics[param_2].assistants[0])++;
        break;
    case 7:
        (commercial_managers[param_2].assistants[0])++;
        break;
    }
    FUN_004254e0(param_1, param_2);
    return;
}
