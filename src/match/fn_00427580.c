// MATCH: exact
// Oracle function at virtual address 0x00427580.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand
#include "driver.h"
#include "team.h"

int FUN_00427ab0(void);
unsigned int driver_has_next_contract(unsigned int param_1);
int FUN_0042b030(unsigned int param_1, int *param_2, int *param_3);
int rand();

int FUN_00427580(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_c4;
        int local_c0;
        unsigned int local_bc [44];
        int local_c;
        int local_8;
    } _f;
#pragma pack(pop)

    if ((param_2 < 0) || (param_2 >= 78)) {
        param_2 = FUN_00427ab0();
    }
    if ((param_1 < 0) || (param_1 >= 78)) {
        do {
            param_1 = (rand() * 0x30) / 0x7fff + 0x1e;
        } while (drivers[param_1].team != 14);
    }
    *(struct driver *)(_f.local_bc) = drivers[param_2];
    drivers[param_2] = drivers[param_1];
    drivers[param_1] = *(struct driver *)(_f.local_bc);
    FUN_0042b030(param_2, &_f.local_c4, &_f.local_c0);
    FUN_0042b030(param_1, &_f.local_c, &_f.local_8);
    if (driver_has_next_contract(param_2) != 0) {
        teams[_f.local_c4].contracts[_f.local_c0 + 4].person = (unsigned char)param_1;
    }
    if (driver_has_next_contract(param_1) != 0) {
        teams[_f.local_c].contracts[_f.local_8 + 4].person = (unsigned char)param_2;
    }
    return param_2;
}
