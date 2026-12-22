// MATCH: exact
// Oracle function at virtual address 0x004508d0.

#include "control.h"

void FUN_004508f0();

void FUN_004508d0()
{
    page_controls[0].flags |= 1;
    FUN_004508f0(0, 0);
}
