// MATCH: exact
// Oracle function at virtual address 0x004b2080.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "chassis.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;

int FUN_004b2080(HFILE param_1)
{
    if (_lwrite(param_1, chassis[page_choice_1][page_choice_2].part, 0x90) == -1) {
        return 0;
    }
    return 1;
}
