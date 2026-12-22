// MATCH: exact
// Oracle function at virtual address 0x0047c780.

#include "team.h"

extern char DAT_00680380;
extern short player_team;
extern char DAT_007181f0;
extern char DAT_00718258;
extern unsigned char DAT_00718480;
int FUN_0047de60(int team, int param_2);

void FUN_0047c780(void)
{
    int i;

    for (i = 0; i < 0x14; i = i + 1) {
        (&DAT_00680380)[i] = 1;
        if ((((&DAT_00718480)[i] & 4) != 0) &&
            (teams[player_team].goods_state[i] == 0xff)) {
            if ((0x10 - teams[player_team].last_position <=
                *(unsigned int *)(&DAT_007181f0 + i * 4)) ||
                ((unsigned int)teams[player_team].last_position + (unsigned int)(unsigned char)(&DAT_00718258)[i] +
                0xb > teams[player_team].last_merchandising_time) ||
                (FUN_0047de60((int)player_team, i) == 1)) {
                (&DAT_00680380)[i] = 0;
            }
        }
    }
}
