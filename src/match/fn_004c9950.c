// MATCH: exact
// Oracle function at virtual address 0x004c9950.

#include "team.h"

int FUN_004c9950(int param_1, int param_2)
{
    struct {
        int count;
        unsigned char *ptr;
    } frame;

    frame.count = 0;
    frame.ptr = teams[param_1].part_owned[param_2];
    for (; frame.count < 0x10; frame.count++) {
        if (*frame.ptr++ == 0x10) {
            return frame.count - 1;
        }
    }
}
