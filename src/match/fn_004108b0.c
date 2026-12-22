// MATCH: exact
// Oracle function at virtual address 0x004108b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

#define ZEXT14(x) ((unsigned int)(unsigned char)(x))

extern unsigned char season_number;
int points_in_season(int team, int season);

unsigned int achievement_level(int team)
{
    int local_c4;
    int season;
    unsigned int achievement_step_2;
    int local_bc [46];

    season = 0;
    local_bc[0] = 1;
    local_bc[1] = 2;
    local_bc[2] = 4;
    local_bc[3] = 8;
    local_bc[4] = 10;
    local_bc[5] = 0xf;
    local_bc[6] = 0x14;
    local_bc[7] = 0x1e;
    local_bc[8] = 0x28;
    local_bc[9] = 0x32;
    local_bc[10] = 0x46;
    local_bc[0xb] = 100;
    local_bc[0xc] = 0x7d;
    local_bc[0xd] = 0xaa;
    local_bc[0xe] = 200;
    local_bc[0xf] = 0xfa;
    local_bc[0x10] = 300;
    local_bc[0x11] = 400;
    local_bc[0x12] = 500;
    local_bc[0x13] = 0x28a;
    local_bc[0x14] = 900;
    local_bc[0x15] = 0x4e2;
    local_bc[0x16] = 0x5dc;
    local_bc[0x17] = 0x6d6;
    local_bc[0x18] = 2000;
    local_bc[0x19] = 0x8ca;
    local_bc[0x1a] = 0x9c4;
    local_bc[0x1b] = 0xabe;
    local_bc[0x1c] = 3000;
    local_bc[0x1d] = 0xcb2;
    local_bc[0x1e] = 0xdac;
    local_bc[0x1f] = 0xea6;
    local_bc[0x20] = 4000;
    local_bc[0x21] = 0x1194;
    local_bc[0x22] = 5000;
    local_bc[0x23] = 6000;
    local_bc[0x24] = 7000;
    local_bc[0x25] = 8000;
    local_bc[0x26] = 9000;
    local_bc[0x27] = 10000;
    local_bc[0x28] = 12000;
    local_bc[0x29] = 14000;
    local_bc[0x2a] = 16000;
    local_bc[0x2b] = 18000;
    local_bc[0x2c] = 20000;
    local_bc[0x2d] = 25000;
    for (local_c4 = 0; season <= (int)(unsigned int)season_number; season = 1 + season) {
        local_c4 = local_c4 + points_in_season(team, season);
    }
    achievement_step_2 = (unsigned int)teams[team].achievement_step;
    while (local_bc[achievement_step_2] < local_c4) {
        achievement_step_2 = achievement_step_2 + 1;
        if (achievement_step_2 >= 0x2e) break;
    }
    if ((int)(unsigned int)teams[team].achievement_step < (int)achievement_step_2) {
        teams[team].achievement_step = (unsigned char)achievement_step_2;
        teams[team].achievement_level++;

        if (9 <= teams[team].achievement_level) {
            teams[team].achievement_level = 9;
        }
    }
    return ZEXT14(teams[team].achievement_level);
}
