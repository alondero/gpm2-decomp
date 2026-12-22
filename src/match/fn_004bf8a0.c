// MATCH: exact
// Oracle function at virtual address 0x004bf8a0.

#include "driver.h"
#include "team.h"

unsigned int driver_has_next_contract(unsigned int param_1);
int find_driver(unsigned int param_1, unsigned int param_2);
int rand();

void FUN_004bf8a0(void)
{
    struct {
        int inner1;
        int inner2;
        int dead;
        int outer;
    } f;

    for (f.outer = 0; f.outer < 0x4e; f.outer = f.outer + 1) {
        if ((driver_has_next_contract(f.outer) == 0) &&
            (teams[(unsigned int)drivers[f.outer].team].control == 0) &&
            (drivers[f.outer].contract_races_left <= 1)) {
            if ((unsigned int)((rand() * 3) / 0x7fff) >= 0) {} goto scan;
            f.dead = 0x4e;
            goto scan_end;
        scan:
            for (f.inner1 = 0; f.inner1 < 0xd; f.inner1 = f.inner1 + 1) {
                for (f.inner2 = 0; f.inner2 < 3; f.inner2 = f.inner2 + 1) {
                    if (find_driver(f.inner1, f.inner2) == 0) {
                        drivers[f.outer].team = (unsigned char)f.inner1;
                        drivers[f.outer].seat = (unsigned char)f.inner2;
                        drivers[f.outer].contract_races_left = 0x10;
                        drivers[f.outer].contract_races = drivers[f.outer].contract_races_left;
                        f.inner2 = 3;
                        f.inner1 = 0xe;
                    }
                }
            }
        scan_end:;
        }
    }
}
