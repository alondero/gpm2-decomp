// MATCH: exact
// Oracle function at virtual address 0x004a0a20.

#include "car.h"

extern unsigned char session_type;

int FUN_004a0a20(int param_1)
{
    struct {
        int valid;
        int index;
        int unused1;
        int unused2;
    } f;

    f.index = 0;
    f.unused1 = 0;
    f.unused2 = 0;
    do {
        if (cars[f.index].position == param_1) {
            if ((cars[f.index].status == session_type) ||
                ((unsigned int)cars[f.index].status == session_type + 0x14)) {
                f.valid = 1;
            }
            else {
                f.valid = 0;
            }
            if (f.valid != 0) {
                return f.index;
                goto scan_test;
            }
        }
        f.index = f.index + 1;
    scan_test: ;
    } while (f.index < 0x27);
    if (f.index >= 0x27) {
        return 0;
    }
    else {
        return f.index;
    }
function_end:
    ;
}
