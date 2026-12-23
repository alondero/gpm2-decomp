// MATCH: exact
// Oracle function at virtual address 0x004e9b20.

#include "driver.h"
#include "team.h"

void set_team_positions(void)
{
    int local_14c;
    int the_position;
    unsigned int auStack_144 [78];
    int local_c;
    int position;

    for (local_14c = 0; local_14c < 0xd; local_14c = local_14c + 1) {
        auStack_144[local_14c] = (unsigned int)teams[local_14c].points;
    }
    the_position = 0;
    while (the_position < 0xd) {
        local_c = 0;
        for (local_14c = 0; local_14c < 0xd; local_14c = local_14c + 1) {
            if ((int)local_c < (int)auStack_144[local_14c]) {
                local_c = auStack_144[local_14c];
            }
        }
        position = the_position;
        for (local_14c = 0; local_14c < 0xd; local_14c = local_14c + 1) {
            if (auStack_144[local_14c] == local_c) {
                teams[local_14c].position = (unsigned char)the_position;
                auStack_144[local_14c] = 0xffffffff;
                position = position + 1;
            }
        }
        the_position = position;
    }
    for (local_14c = 0; local_14c < 0x4e; local_14c = local_14c + 1) {
        auStack_144[local_14c] = (unsigned int)drivers[local_14c].season_points;
    }
    the_position = 0;
    while (the_position < 0x4e) {
        local_c = 0;
        for (local_14c = 0; local_14c < 0x4e; local_14c = local_14c + 1) {
            if ((int)local_c < (int)auStack_144[local_14c]) {
                local_c = auStack_144[local_14c];
            }
        }
        position = the_position;
        for (local_14c = 0; local_14c < 0x4e; local_14c = local_14c + 1) {
            if (auStack_144[local_14c] == local_c) {
                drivers[local_14c].position = (unsigned char)the_position;
                auStack_144[local_14c] = 0xffffffff;
                position = position + 1;
            }
        }
        the_position = position;
    }
}
