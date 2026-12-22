// MATCH: exact
// Oracle function at virtual address 0x004bbba0.

#include "team.h"

unsigned int copy_better_parts(int team, int other_team, int component);
int FUN_00464cd0(int team, int other_team, int param_3);
int rand();

void FUN_004bbba0(void)
{
    int the_other_team;
    int the_team;
    int the_count;
    int this_component;

    if ((rand() * 3) / 0x7fff == 0) {
        the_count = 0;
        do {
            the_other_team = (rand() * 0xd) / 0x7fff;
            if ((teams[the_other_team].control != 0) || (teams[the_other_team].position < 3)
                ) {
                the_other_team = -1;
                the_count = the_count + 1;
                if (the_count == 0x32) {
                    return;
                }
            }
        } while (the_other_team == -1);
        the_count = 0;
        do {
            the_team = (rand() * 0xd) / 0x7fff;
            if ((teams[the_team].control != 0) ||
                ((int)(unsigned int)teams[the_team].position < the_other_team)) {
                the_team = -1;
                the_count = the_count + 1;
                if (the_count == 0x32) {
                    return;
                }
            }
        } while (the_team == -1);
        this_component = FUN_00464cd0(the_other_team, the_team, 0xffffffff);
        if (((this_component != -1) && (this_component != 10)) && (this_component != 0x12)) {
            copy_better_parts(the_team, the_other_team, this_component);
        }
    }
}
