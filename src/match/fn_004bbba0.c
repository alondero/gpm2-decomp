// MATCH: exact
// Oracle function at virtual address 0x004bbba0.

#include "team.h"

unsigned int FUN_00464a80(int team, int other_team, int component);
int FUN_00464cd0(int team, int other_team, int param_3);
int rand();

void FUN_004bbba0(void)
{
    struct {
        int component;
        int count;
        int team;
        int other_team;
    } s;

    if ((rand() * 3) / 0x7fff == 0) {
        s.count = 0;
        do {
            s.other_team = (rand() * 0xd) / 0x7fff;
            if ((teams[s.other_team].control != 0) || (teams[s.other_team].position < 3)
                ) {
                s.other_team = -1;
                s.count = s.count + 1;
                if (s.count == 0x32) {
                    return;
                }
            }
        } while (s.other_team == -1);
        s.count = 0;
        do {
            s.team = (rand() * 0xd) / 0x7fff;
            if ((teams[s.team].control != 0) ||
                ((int)(unsigned int)teams[s.team].position < s.other_team)) {
                s.team = -1;
                s.count = s.count + 1;
                if (s.count == 0x32) {
                    return;
                }
            }
        } while (s.team == -1);
        s.component = FUN_00464cd0(s.other_team, s.team, 0xffffffff);
        if (((s.component != -1) && (s.component != 10)) && (s.component != 0x12)) {
            FUN_00464a80(s.team, s.other_team, s.component);
        }
    }
}
