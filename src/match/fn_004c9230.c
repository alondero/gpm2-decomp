// MATCH: exact
// Oracle function at virtual address 0x004c9230.

#include "team.h"

extern char DAT_0069ee9c[];
extern char DAT_0069eea0[];
extern char DAT_0069eeb8[];
extern char DAT_0069eed0[];
extern char DAT_0069f050[];
extern int rand();

void set_line_shares(int team, int last_position)
{
    int local_12;
    int local_18;
    int local_8;
    int local_1;
    int local_2;
    int p;
    int local_4;
    int local_14;
    int local_5;
    int local_9;
    int local_3;

    local_4 = 3;
    local_3 = 4;
    local_2 = -1;
    local_1 = -1;
    local_18 = -1;
    local_14 = -1;
    local_9 = -1;
    local_12 = -1;
    local_8 = -1;
    if (last_position < 3) {
        teams[team].line_share[0].overall = 0x28;
    }
    else {
        if (last_position < 6) {
            teams[team].line_share[0].overall = 0x19;
        }
        else {
            if (last_position < 0xb) {
                teams[team].line_share[0].overall = 0xa;
            }
            else {
                ((short (*)[1852])DAT_0069ee9c)[team][0] = 0;
            }
        }
    }
    teams[team].line_share[0].overall = teams[team].line_share[0].overall + rand() * 5 / 0x7fff;
    teams[team].line_share[1].overall = teams[team].line_share[0].overall;
    teams[team].line_share[2].overall = teams[team].line_share[0].overall;
    for (p = 0; teams[team].line_share[0].active_lines > p; p++) {
        local_5 = *(int *)((char *)&local_4 + p * 4);
        if (local_5 == -1 || *(unsigned char *)(DAT_0069f050 + local_5 + team * 0xe78) >= 0x32) {
            local_5 = teams[team].line_share[0].active_lines * rand() / 0x7fff;
        }
        if (*(unsigned char *)(DAT_0069f050 + local_5 + team * 0xe78) < 0x64) {
            ((short *)(DAT_0069eea0 + team * 0xe78))[local_5] = 0x64;
            ((short *)(DAT_0069eeb8 + team * 0xe78))[local_5] = 0x64;
            ((short *)(DAT_0069eed0 + team * 0xe78))[local_5] = 0x64;
            break;
        }
        local_5 = -2;
    }
    if (local_5 == -2) {
        teams[team].line_share[2].overall = 0;
        teams[team].line_share[1].overall = teams[team].line_share[2].overall;
        teams[team].line_share[0].overall = teams[team].line_share[1].overall;
    }
}
