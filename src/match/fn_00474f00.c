// MATCH: exact
// Oracle function at virtual address 0x00474f00.

#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern int unused_13;
extern int unused_14;
extern int unused_15;
extern int unused_16;
extern int unused_17;
extern int unused_18;
extern int unused_19;
extern int unused_20;
extern int unused_21;
extern int unused_22;
extern int unused_23;
extern int unused_24;
extern int unused_25;

void work_out_insurance(unsigned int team)
{
    int unused_1;
    int the_factor;
    int index_2;
    int the_adjusted;

    index_2 = 0;
    unused_1 = 0;
    teams[team].insurance_premium[0] = 0;
    teams[team].insurance_premium[1] = 0;
    teams[team].insurance_premium[2] = 0;
    for (; index_2 < 0x4e; index_2 = index_2 + 1) {
        if (drivers[index_2].team == team) {
            the_factor = 0;
            teams[(unsigned int)drivers[index_2].team].insurance_premium[(unsigned int)drivers[index_2].seat] = 0;
            if ((teams[(unsigned int)drivers[index_2].team].insurance_policy[(unsigned int)drivers[index_2].seat] & 4) == 4) {
                the_factor = 0x1b - (char)drivers[index_2].experience * 2;
                the_adjusted = (drivers[index_2].salary * the_factor) / 100 / 16;
                if (the_adjusted < 10000) {
                    the_adjusted = 10000;
                }
                teams[(unsigned int)drivers[index_2].team].insurance_premium[(unsigned int)drivers[index_2].seat] =
                    teams[(unsigned int)drivers[index_2].team].insurance_premium[(unsigned int)drivers[index_2].seat] + the_adjusted;
            }
            if ((teams[(unsigned int)drivers[index_2].team].insurance_policy[(unsigned int)drivers[index_2].seat] & 2) == 2) {
                the_factor = 7 - (char)drivers[index_2].experience;
                the_adjusted = (drivers[index_2].salary * the_factor) / 100 / 16;
                if (the_adjusted < 5000) {
                    the_adjusted = 5000;
                }
                teams[(unsigned int)drivers[index_2].team].insurance_premium[(unsigned int)drivers[index_2].seat] =
                    teams[(unsigned int)drivers[index_2].team].insurance_premium[(unsigned int)drivers[index_2].seat] + the_adjusted;
            }
        }
    }
    teams[team].insurance_cost =
        teams[team].insurance_premium[1] + teams[team].insurance_premium[0] +
        teams[team].insurance_premium[2] + 0x3d09;
}
