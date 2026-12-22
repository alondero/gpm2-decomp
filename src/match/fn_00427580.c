// MATCH: exact
// Oracle function at virtual address 0x00427580.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand
#include "driver.h"
#include "team.h"

int FUN_00427ab0(void);
unsigned int driver_has_next_contract(unsigned int driver);
int FUN_0042b030(unsigned int person, int *param_2, int *param_3);
int rand();

int FUN_00427580(int driver, int other_driver)
{
#pragma pack(push, 1)
    struct {
        int team;
        int local_c0;
        unsigned int local_bc [44];
        int other_team;
        int local_8;
    } _f;
#pragma pack(pop)

    if ((other_driver < 0) || (other_driver >= 78)) {
        other_driver = FUN_00427ab0();
    }
    if ((driver < 0) || (driver >= 78)) {
        do {
            driver = (rand() * 0x30) / 0x7fff + 0x1e;
        } while (drivers[driver].team != 14);
    }
    *(struct driver *)(_f.local_bc) = drivers[other_driver];
    drivers[other_driver] = drivers[driver];
    drivers[driver] = *(struct driver *)(_f.local_bc);
    FUN_0042b030(other_driver, &_f.team, &_f.local_c0);
    FUN_0042b030(driver, &_f.other_team, &_f.local_8);
    if (driver_has_next_contract(other_driver) != 0) {
        teams[_f.team].contracts[_f.local_c0 + 4].person = (unsigned char)driver;
    }
    if (driver_has_next_contract(driver) != 0) {
        teams[_f.other_team].contracts[_f.local_8 + 4].person = (unsigned char)other_driver;
    }
    return other_driver;
}
