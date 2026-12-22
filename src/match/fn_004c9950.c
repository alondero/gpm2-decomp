// MATCH: exact
// Oracle function at virtual address 0x004c9950.

#include "team.h"

int newest_part(int team, int component)
{
    struct {
        int count;
        unsigned char *ptr;
    } frame;

    frame.count = 0;
    frame.ptr = teams[team].part_owned[component];
    for (; frame.count < 0x10; frame.count++) {
        if (*frame.ptr++ == 0x10) {
            return frame.count - 1;
        }
    }
}
