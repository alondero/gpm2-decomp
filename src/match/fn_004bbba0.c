// MATCH: exact
// Oracle function at virtual address 0x004bbba0.

#include "team.h"

unsigned int FUN_00464a80(int param_1, int param_2, int param_3);
int FUN_00464cd0(int param_1, int param_2, int param_3);
int rand();

void FUN_004bbba0(void)
{
    struct {
        int iVar1;
        int local_10;
        int local_c;
        int local_8;
    } s;

    if ((rand() * 3) / 0x7fff == 0) {
        s.local_10 = 0;
        do {
            s.local_8 = (rand() * 0xd) / 0x7fff;
            if ((teams[s.local_8].control != 0) || (teams[s.local_8].position < 3)
                ) {
                s.local_8 = -1;
                s.local_10 = s.local_10 + 1;
                if (s.local_10 == 0x32) {
                    return;
                }
            }
        } while (s.local_8 == -1);
        s.local_10 = 0;
        do {
            s.local_c = (rand() * 0xd) / 0x7fff;
            if ((teams[s.local_c].control != 0) ||
                ((int)(unsigned int)teams[s.local_c].position < s.local_8)) {
                s.local_c = -1;
                s.local_10 = s.local_10 + 1;
                if (s.local_10 == 0x32) {
                    return;
                }
            }
        } while (s.local_c == -1);
        s.iVar1 = FUN_00464cd0(s.local_8, s.local_c, 0xffffffff);
        if (((s.iVar1 != -1) && (s.iVar1 != 10)) && (s.iVar1 != 0x12)) {
            FUN_00464a80(s.local_c, s.local_8, s.iVar1);
        }
    }
}
