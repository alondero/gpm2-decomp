// MATCH: exact
// Oracle function at virtual address 0x00426e40.

#include "staff.h"

int FUN_004254e0(int role, int person);

void hire_assistant(unsigned int role, int person)
{
    switch(role) {
    case 4:
        (designers[person].assistants[0])++;
        break;
    case 5:
        (engineers[person].assistants[0])++;
        break;
    case 6:
        (mechanics[person].assistants[0])++;
        break;
    case 7:
        (commercial_managers[person].assistants[0])++;
        break;
    }
    FUN_004254e0(role, person);
    return;
}
