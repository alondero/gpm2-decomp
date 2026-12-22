// MATCH: exact
// Oracle function at virtual address 0x0047c780.

#include "team.h"

extern char DAT_00680380;
extern short player_team;
extern char DAT_007181f0;
extern char DAT_00718258;
extern unsigned char DAT_00718480;
int FUN_0047de60(int param_1, int param_2);

void FUN_0047c780(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0x14; local_8 = local_8 + 1) {
        (&DAT_00680380)[local_8] = 1;
        if ((((&DAT_00718480)[local_8] & 4) != 0) &&
            (teams[player_team].goods_state[local_8] == 0xff)) {
            if ((0x10 - teams[player_team].last_position <=
                *(unsigned int *)(&DAT_007181f0 + local_8 * 4)) ||
                ((unsigned int)teams[player_team].last_position + (unsigned int)(unsigned char)(&DAT_00718258)[local_8] +
                0xb > teams[player_team].field_76c) ||
                (FUN_0047de60((int)player_team, local_8) == 1)) {
                (&DAT_00680380)[local_8] = 0;
            }
        }
    }
}
