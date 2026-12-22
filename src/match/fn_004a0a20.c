// MATCH: exact
// Oracle function at virtual address 0x004a0a20.

#include "car.h"

extern unsigned char session_type;

int car_in_place(int place)
{
    int unused2;
    int unused_1;
    int index_2;
    int this_valid;

    index_2 = 0;
    unused_1 = 0;
    unused2 = 0;
    do {
        if (cars[index_2].position == place) {
            if ((cars[index_2].status == session_type) ||
                ((unsigned int)cars[index_2].status == session_type + 0x14)) {
                this_valid = 1;
            }
            else {
                this_valid = 0;
            }
            if (this_valid != 0) {
                return index_2;
                goto scan_test;
            }
        }
        index_2 = index_2 + 1;
    scan_test: ;
    } while (index_2 < 0x27);
    if (index_2 >= 0x27) {
        return 0;
    }
    else {
        return index_2;
    }
function_end:
    ;
}
