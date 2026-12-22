// MATCH: exact
// Oracle function at virtual address 0x005032e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "engine.h"
#include "staff.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

int find_designer(int param_1);
int find_engineer(int param_1);
int find_mechanic(int param_1);
int find_commercial_manager(int param_1);

void FUN_005032e0(unsigned int param_1, unsigned int param_2)
{
#pragma pack(push, 1)
    struct {
        int uVar1;
        unsigned int local_f10 [926];
        unsigned int local_98 [36];
        unsigned int local_8;
    } _f;
#pragma pack(pop)

    _f.local_8 = find_designer(param_1);
    _f.uVar1 = find_designer(param_2);
    designers[_f.local_8].team = (unsigned char)param_2;
    designers[_f.uVar1].team = (unsigned char)param_1;
    _f.local_8 = find_engineer(param_1);
    _f.uVar1 = find_engineer(param_2);
    engineers[_f.local_8].team = (unsigned char)param_2;
    engineers[_f.uVar1].team = (unsigned char)param_1;
    _f.local_8 = find_mechanic(param_1);
    _f.uVar1 = find_mechanic(param_2);
    mechanics[_f.local_8].team = (unsigned char)param_2;
    mechanics[_f.uVar1].team = (unsigned char)param_1;
    _f.local_8 = find_commercial_manager(param_1);
    _f.uVar1 = find_commercial_manager(param_2);
    commercial_managers[_f.local_8].team = (unsigned char)param_2;
    commercial_managers[_f.uVar1].team = (unsigned char)param_1;
    for (_f.local_8 = 0; (int)_f.local_8 < 0x4e; _f.local_8 = _f.local_8 + 1) {
        if (drivers[_f.local_8].team == param_1) {
            drivers[_f.local_8].team = (unsigned char)param_2;
        }
        else if (drivers[_f.local_8].team == param_2) {
            drivers[_f.local_8].team = (unsigned char)param_1;
        }
    }
    for (_f.local_8 = 0; (int)_f.local_8 < 0x10; _f.local_8 = _f.local_8 + 1) {
        if ((int)engines[_f.local_8].team == param_1) {
            engines[_f.local_8].team = (unsigned char)param_2;
        }
        else if ((int)engines[_f.local_8].team == param_2) {
            engines[_f.local_8].team = (unsigned char)param_1;
        }
    }
    _f.local_8 = (unsigned int)teams[param_2].field_774;
    _f.uVar1 = teams[param_1].field_774;
    *(struct team *)(_f.local_f10) = teams[param_1];
    teams[param_1] = teams[param_2];
    teams[param_2] = *(struct team *)(_f.local_f10);
    teams[param_2].field_774 = (unsigned char)_f.local_8;
    teams[param_1].field_774 = _f.uVar1;
    for (_f.local_8 = 0; (int)_f.local_8 < 3; _f.local_8 = _f.local_8 + 1) {
        *(struct chassis *)(_f.local_98) = chassis[param_1][_f.local_8];
        chassis[param_1][_f.local_8] = chassis[param_2][_f.local_8];
        chassis[param_2][_f.local_8] = *(struct chassis *)(_f.local_98);
    }
}
