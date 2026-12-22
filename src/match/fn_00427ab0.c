// MATCH: exact
// Oracle function at virtual address 0x00427ab0.

#include "driver.h"

extern int driver_has_next_contract();

int FUN_00427ab0(void)
{
#pragma pack(push, 1)
    struct {
        int local_4;
    } _f;
#pragma pack(pop)

    for (_f.local_4 = 0; _f.local_4 < 0x4e; _f.local_4++) {
        if (drivers[_f.local_4].team == 0xe && driver_has_next_contract(_f.local_4) == 0) {
            return _f.local_4;
        }
    }
    for (_f.local_4 = 0; _f.local_4 < 0x4e; _f.local_4++) {
        if (drivers[_f.local_4].team == 0xe) {
            return _f.local_4;
        }
    }
}
