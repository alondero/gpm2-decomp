// MATCH: exact
// Oracle function at virtual address 0x0047e000.

#include "team.h"

extern unsigned char DAT_0069ed20;

int sponsorship_income(int team)
{
    int i;
    int result;

    for (i = 0, result = 0; i < 0x1e; i++) {
        if (teams[team].sponsor[i] != 0xff) {
            result = result + teams[team].sponsor_value[i];
        }
    }
    return result;
}
