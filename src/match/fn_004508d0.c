// MATCH: exact
// Oracle function at virtual address 0x004508d0.

#include "control.h"

void make_icon_bar();

void FUN_004508d0()
{
    page_controls[0].flags |= 1;
    make_icon_bar(0, 0);
}
