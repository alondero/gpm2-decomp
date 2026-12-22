// MATCH: exact
// Oracle function at virtual address 0x0041ddc0.

#include "staff.h"

unsigned int FUN_0041ddc0(unsigned int param_1, int person)
{
    switch(param_1) {
    case 4:
        return designers[person].salary;
        break;
    case 5:
        return engineers[person].salary;
        break;
    case 6:
        return mechanics[person].salary;
        break;
    case 7:
        return commercial_managers[person].salary;
        break;
    }
}
