// MATCH: exact
// Oracle function at virtual address 0x004bf8a0.

#include "driver.h"
#include "team.h"

unsigned int driver_has_next_contract(unsigned int driver);
int find_driver(unsigned int team, unsigned int seat);
int rand();

void renew_computer_drivers(void)
{
    int the_outer;
    int the_inner1;
    int inner2_5;
    int the_dead;

    for (the_outer = 0; the_outer < 0x4e; the_outer = the_outer + 1) {
        if ((driver_has_next_contract(the_outer) == 0) &&
            (teams[(unsigned int)drivers[the_outer].team].control == 0) &&
            (drivers[the_outer].contract_races_left <= 1)) {
            if ((unsigned int)((rand() * 3) / 0x7fff) >= 0) {} goto scan;
            the_dead = 0x4e;
            goto scan_end;
        scan:
            for (the_inner1 = 0; the_inner1 < 0xd; the_inner1 = the_inner1 + 1) {
                for (inner2_5 = 0; inner2_5 < 3; inner2_5 = inner2_5 + 1) {
                    if (find_driver(the_inner1, inner2_5) == 0) {
                        drivers[the_outer].team = (unsigned char)the_inner1;
                        drivers[the_outer].seat = (unsigned char)inner2_5;
                        drivers[the_outer].contract_races_left = 0x10;
                        drivers[the_outer].contract_races = drivers[the_outer].contract_races_left;
                        inner2_5 = 3;
                        the_inner1 = 0xe;
                    }
                }
            }
        scan_end:;
        }
    }
}
