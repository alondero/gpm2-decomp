// MATCH: exact
// Oracle function at virtual address 0x005032e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "engine.h"
#include "staff.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);

void FUN_005032e0(unsigned int team, unsigned int other_team)
{
#pragma pack(push, 1)
    struct {
        int uVar1;
        unsigned int local_f10 [926];
        unsigned int local_98 [36];
        unsigned int local_8;
    } _f;
#pragma pack(pop)

    _f.local_8 = find_designer(team);
    _f.uVar1 = find_designer(other_team);
    designers[_f.local_8].team = (unsigned char)other_team;
    designers[_f.uVar1].team = (unsigned char)team;
    _f.local_8 = find_engineer(team);
    _f.uVar1 = find_engineer(other_team);
    engineers[_f.local_8].team = (unsigned char)other_team;
    engineers[_f.uVar1].team = (unsigned char)team;
    _f.local_8 = find_mechanic(team);
    _f.uVar1 = find_mechanic(other_team);
    mechanics[_f.local_8].team = (unsigned char)other_team;
    mechanics[_f.uVar1].team = (unsigned char)team;
    _f.local_8 = find_commercial_manager(team);
    _f.uVar1 = find_commercial_manager(other_team);
    commercial_managers[_f.local_8].team = (unsigned char)other_team;
    commercial_managers[_f.uVar1].team = (unsigned char)team;
    for (_f.local_8 = 0; (int)_f.local_8 < 0x4e; _f.local_8 = _f.local_8 + 1) {
        if (drivers[_f.local_8].team == team) {
            drivers[_f.local_8].team = (unsigned char)other_team;
        }
        else if (drivers[_f.local_8].team == other_team) {
            drivers[_f.local_8].team = (unsigned char)team;
        }
    }
    for (_f.local_8 = 0; (int)_f.local_8 < 0x10; _f.local_8 = _f.local_8 + 1) {
        if ((int)engines[_f.local_8].team == team) {
            engines[_f.local_8].team = (unsigned char)other_team;
        }
        else if ((int)engines[_f.local_8].team == other_team) {
            engines[_f.local_8].team = (unsigned char)team;
        }
    }
    _f.local_8 = (unsigned int)teams[other_team].scenario;
    _f.uVar1 = teams[team].scenario;
    *(struct team *)(_f.local_f10) = teams[team];
    teams[team] = teams[other_team];
    teams[other_team] = *(struct team *)(_f.local_f10);
    teams[other_team].scenario = (unsigned char)_f.local_8;
    teams[team].scenario = _f.uVar1;
    for (_f.local_8 = 0; (int)_f.local_8 < 3; _f.local_8 = _f.local_8 + 1) {
        *(struct chassis *)(_f.local_98) = chassis[team][_f.local_8];
        chassis[team][_f.local_8] = chassis[other_team][_f.local_8];
        chassis[other_team][_f.local_8] = *(struct chassis *)(_f.local_98);
    }
}
