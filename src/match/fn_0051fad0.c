// MATCH: exact
// Oracle function at virtual address 0x0051fad0.

#include "team.h"

extern short DAT_0066d250;
extern unsigned char DAT_0066d3e0[];
extern unsigned char player_team;
int rand();
void FUN_0051fad0(void);

void FUN_0051fad0(void)
{
    int team;
    int count;

    team = 0;
    count = 0;
    for (; team < 0xd && count < 4; team++) {
        if (teams[team].home_circuit == DAT_0066d250 || ((rand() << 2) / 0x7fff) == 0) {
            if (teams[team].control == 0) {
                DAT_0066d3e0[count * 10] = team;
                DAT_0066d3e0[count * 10 + 2] = 0;
                *(short *)(DAT_0066d3e0 + count * 10 + 4) = 0x270f;
                *(short *)(DAT_0066d3e0 + count * 10 + 6) = 0x270f;
                *(short *)(DAT_0066d3e0 + count * 10 + 8) = 0x270f;
                DAT_0066d3e0[count * 10 + 1] = 0;
                count++;
            }
        }
    }
    if (count < 4) {
        FUN_0051fad0();
    }
    DAT_0066d3e0[0] = player_team;
}
