// MATCH: exact
// Oracle function at virtual address 0x004278d0.

#include "driver.h"

int FUN_004279b0(void);
int find_driver(unsigned int team, unsigned int seat);

int FUN_004278d0(int driver)
{
    struct {
        int second;
        int first;
        int team;
        int driver;
        int result;
    } s;

    s.driver = FUN_004279b0();
    s.team = drivers[s.driver].team;
    s.first = find_driver(s.team, 1);
    drivers[s.first - 1].seat = 2;
    s.second = find_driver(s.team, 0);
    drivers[s.second - 1].seat = 1;
    drivers[driver].team = s.team;
    drivers[driver].seat = 0;
    s.result = s.driver;
    if (s.result >= 0) {
    }
    return s.result;
}
