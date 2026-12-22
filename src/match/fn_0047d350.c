// MATCH: exact
// Oracle function at virtual address 0x0047d350.

#include "team.h"

extern short race_index;
extern unsigned char goods_values;
extern unsigned char goods_flags;

unsigned int licence_value(int team, int goods, int races)
{
    unsigned int result;
    int local_48 [17];

    local_48[0] = 0x8c;
    local_48[1] = 0x87;
    local_48[2] = 0x82;
    local_48[3] = 0x7d;
    local_48[4] = 0x78;
    local_48[5] = 0x73;
    local_48[6] = 0x6e;
    local_48[7] = 0x69;
    local_48[8] = 100;
    local_48[9] = 100;
    local_48[10] = 100;
    local_48[0xb] = 0x5f;
    local_48[0xc] = 0x5f;
    local_48[0xd] = 0x5a;
    local_48[0xe] = 0x5a;
    local_48[0xf] = 0x5a;
    local_48[0x10] = 0x5a;
    result = *(int *)(&goods_values + goods * 4) * races * 1000;
    if (5 < race_index) {
        if (((&goods_flags)[goods] & 8) != 0) {
            result = local_48[0x10 - (unsigned int)teams[team].position] * result;
        }
        else {
            result = local_48[teams[team].position] * result;
        }
        result = result / 100;
    }
    return result;
}
