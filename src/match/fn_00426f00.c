// MATCH: exact
// Oracle function at virtual address 0x00426f00.

#include "driver.h"

extern unsigned int sponsor_order;
extern unsigned int DAT_006b7434;

void find_largest_bonuses(void)
{
    int driver;

    for (driver = 0; driver < 0x4e; driver = driver + 1) {
        if (drivers[driver].team != 2) {
            if (sponsor_order < drivers[driver].race_bonus) {
                sponsor_order = drivers[driver].race_bonus;
            }
            if (DAT_006b7434 < drivers[driver].championship_bonus) {
                DAT_006b7434 = drivers[driver].championship_bonus;
            }
        }
    }
}
