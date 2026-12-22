// MATCH: exact
// Oracle function at virtual address 0x00427ab0.

#include "driver.h"

extern int driver_has_next_contract();

int FUN_00427ab0(void)
{
#pragma pack(push, 1)
    struct {
        int driver;
    } _f;
#pragma pack(pop)

    for (_f.driver = 0; _f.driver < 0x4e; _f.driver++) {
        if (drivers[_f.driver].team == 0xe && driver_has_next_contract(_f.driver) == 0) {
            return _f.driver;
        }
    }
    for (_f.driver = 0; _f.driver < 0x4e; _f.driver++) {
        if (drivers[_f.driver].team == 0xe) {
            return _f.driver;
        }
    }
}
