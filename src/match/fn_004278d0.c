// MATCH: exact
// Oracle function at virtual address 0x004278d0.

#include "driver.h"

int FUN_004279b0(void);
int find_driver(unsigned int team, unsigned int seat);

int FUN_004278d0(int driver)
{
    int the_result;
    int the_driver;
    int first_7;
    int other_team;
    int the_second;

    the_driver = FUN_004279b0();
    other_team = drivers[the_driver].team;
    first_7 = find_driver(other_team, 1);
    drivers[first_7 - 1].seat = 2;
    the_second = find_driver(other_team, 0);
    drivers[the_second - 1].seat = 1;
    drivers[driver].team = other_team;
    drivers[driver].seat = 0;
    the_result = the_driver;
    if (the_result >= 0) {
    }
    return the_result;
}
