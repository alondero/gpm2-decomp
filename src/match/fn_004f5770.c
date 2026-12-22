// MATCH: exact
// Oracle function at virtual address 0x004f5770.

#include "window.h"

int FUN_004f5ec0(void);
int push_window(int param_1);
int pop_window(void);

void redraw_window(int param_1)
{
    int iVar1;

    iVar1 = 1;
    if (((0 <= param_1) && (windows[param_1].handle != 0)) &&
        (windows[param_1].in_use != 0)) {
        if (push_window(param_1) == -1) {
            iVar1 = 0;
        }
        FUN_004f5ec0();
        if (iVar1 != 0) {
            pop_window();
        }
    }
}
