// MATCH: exact
// Oracle function at virtual address 0x00427330.

#include "team.h"
#include "driver.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
int find_driver(unsigned int team, unsigned int seat);
int book_payment(unsigned int team, int item, int amount);

int put_driver_in_seat(int driver, unsigned int team, unsigned int seat, unsigned int salary, unsigned char races,
    unsigned int race_bonus, unsigned int championship_bonus)
{
    int local_1;
    int this_driver;
    int team_m;

    team_m = (unsigned int)drivers[driver].team;
    this_driver = find_driver(team, seat) - 1;
    local_1 = 1;
    if ((this_driver >= 0) && (this_driver < 0x4e)) {
        drivers[this_driver].seat = drivers[driver].seat;
        drivers[this_driver].team = (unsigned char)team_m;
    }
    if ((local_1 != 0) && (((teams[team_m].insurance_policy[(unsigned int)drivers[driver].seat] & 4) == 4)
        && (team_m != team)) && (drivers[driver].contract_races_left != 0)) {
        book_payment(team_m, 0xe, drivers[driver].salary);
    }
    drivers[driver].seat = (unsigned char)seat;
    drivers[driver].team = (unsigned char)team;
    drivers[driver].salary = salary;
    if (drivers[driver].pays_to_drive != 0) {
        championship_bonus = 0;
        race_bonus = championship_bonus;
    }
    drivers[driver].race_bonus = race_bonus;
    drivers[driver].championship_bonus = championship_bonus;
    drivers[driver].contract_races = races;
    drivers[driver].contract_races_left = races;
    return this_driver;
}
