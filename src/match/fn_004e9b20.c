// MATCH: exact
// Oracle function at virtual address 0x004e9b20.

#include "driver.h"
#include "team.h"

void set_team_positions(void)
{
    int local_14c;
    int local_148;
    unsigned int auStack_144 [78];
    int local_c;
    int local_8;

    for (local_14c = 0; local_14c < 0xd; local_14c = local_14c + 1) {
        auStack_144[local_14c] = (unsigned int)teams[local_14c].points;
    }
    local_148 = 0;
    while (local_148 < 0xd) {
        local_c = 0;
        for (local_14c = 0; local_14c < 0xd; local_14c = local_14c + 1) {
            if ((int)local_c < (int)auStack_144[local_14c]) {
                local_c = auStack_144[local_14c];
            }
        }
        local_8 = local_148;
        for (local_14c = 0; local_14c < 0xd; local_14c = local_14c + 1) {
            if (auStack_144[local_14c] == local_c) {
                teams[local_14c].position = (unsigned char)local_148;
                auStack_144[local_14c] = 0xffffffff;
                local_8 = local_8 + 1;
            }
        }
        local_148 = local_8;
    }
    for (local_14c = 0; local_14c < 0x4e; local_14c = local_14c + 1) {
        auStack_144[local_14c] = (unsigned int)drivers[local_14c].season_points;
    }
    local_148 = 0;
    while (local_148 < 0x4e) {
        local_c = 0;
        for (local_14c = 0; local_14c < 0x4e; local_14c = local_14c + 1) {
            if ((int)local_c < (int)auStack_144[local_14c]) {
                local_c = auStack_144[local_14c];
            }
        }
        local_8 = local_148;
        for (local_14c = 0; local_14c < 0x4e; local_14c = local_14c + 1) {
            if (auStack_144[local_14c] == local_c) {
                drivers[local_14c].position = (unsigned char)local_148;
                auStack_144[local_14c] = 0xffffffff;
                local_8 = local_8 + 1;
            }
        }
        local_148 = local_8;
    }
}
