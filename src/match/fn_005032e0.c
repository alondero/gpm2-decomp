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
    unsigned int local_8;
    unsigned int local_98[36];
    unsigned int local_1[926];
    int uVar1;

    local_8 = find_designer(team);
    uVar1 = find_designer(other_team);
    designers[local_8].team = (unsigned char)other_team;
    designers[uVar1].team = (unsigned char)team;
    local_8 = find_engineer(team);
    uVar1 = find_engineer(other_team);
    engineers[local_8].team = (unsigned char)other_team;
    engineers[uVar1].team = (unsigned char)team;
    local_8 = find_mechanic(team);
    uVar1 = find_mechanic(other_team);
    mechanics[local_8].team = (unsigned char)other_team;
    mechanics[uVar1].team = (unsigned char)team;
    local_8 = find_commercial_manager(team);
    uVar1 = find_commercial_manager(other_team);
    commercial_managers[local_8].team = (unsigned char)other_team;
    commercial_managers[uVar1].team = (unsigned char)team;
    for (local_8 = 0; (int)local_8 < 0x4e; local_8 = local_8 + 1) {
        if (drivers[local_8].team == team) {
            drivers[local_8].team = (unsigned char)other_team;
        }
        else if (drivers[local_8].team == other_team) {
            drivers[local_8].team = (unsigned char)team;
        }
    }
    for (local_8 = 0; (int)local_8 < 0x10; local_8 = local_8 + 1) {
        if ((int)engines[local_8].team == team) {
            engines[local_8].team = (unsigned char)other_team;
        }
        else if ((int)engines[local_8].team == other_team) {
            engines[local_8].team = (unsigned char)team;
        }
    }
    local_8 = (unsigned int)teams[other_team].scenario;
    uVar1 = teams[team].scenario;
    *(struct team *)(local_1) = teams[team];
    teams[team] = teams[other_team];
    teams[other_team] = *(struct team *)(local_1);
    teams[other_team].scenario = (unsigned char)local_8;
    teams[team].scenario = uVar1;
    for (local_8 = 0; (int)local_8 < 3; local_8 = local_8 + 1) {
        *(struct chassis *)(local_98) = chassis[team][local_8];
        chassis[team][local_8] = chassis[other_team][local_8];
        chassis[other_team][local_8] = *(struct chassis *)(local_98);
    }
}
