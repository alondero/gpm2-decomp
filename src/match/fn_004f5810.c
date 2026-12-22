// MATCH: exact
// Oracle function at virtual address 0x004f5810.

#include "window.h"

unsigned int FUN_004f5810(int param_1)
{
    if ((((param_1 >= 0) && (param_1 < 7)) && (windows[param_1].handle != 0))
        && (windows[param_1].in_use != 0)) {
        return 1;
        goto end;
    }
    return 0;
end: ;
}
