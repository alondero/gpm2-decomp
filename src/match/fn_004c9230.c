// MATCH: exact
// Oracle function at virtual address 0x004c9230.

#include "team.h"

extern char DAT_0069ee9c[];
extern int rand();

void set_line_shares(int team, int last_position)
{
    int local_4;
    int local_3;
    int local_12;
    int local_2;
    int local_14;
    int local_1;
    int local_8;
    int p;
    int local_18;
    int local_9;
    int line;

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
        line = *(int *)((char *)&local_4 + p * 4);
        if (line == -1 || teams[team].line_progress[line] >= 0x32) {
            line = teams[team].line_share[0].active_lines * rand() / 0x7fff;
        }
        if (teams[team].line_progress[line] < 0x64) {
            ((short *)(&teams[team].line_share[0].line[0]))[line] = 0x64;
            ((short *)(&teams[team].line_share[1].line[0]))[line] = 0x64;
            ((short *)(&teams[team].line_share[2].line[0]))[line] = 0x64;
            break;
        }
        line = -2;
    }
    if (line == -2) {
        teams[team].line_share[2].overall = 0;
        teams[team].line_share[1].overall = teams[team].line_share[2].overall;
        teams[team].line_share[0].overall = teams[team].line_share[1].overall;
    }
}
