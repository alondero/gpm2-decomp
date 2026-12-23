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
    int local_2;
    int local_c;

    local_c = (unsigned int)drivers[driver].team;
    local_2 = find_driver(team, seat) - 1;
    local_1 = 1;
    if ((local_2 >= 0) && (local_2 < 0x4e)) {
        drivers[local_2].seat = drivers[driver].seat;
        drivers[local_2].team = (unsigned char)local_c;
    }
    if ((local_1 != 0) && (((teams[local_c].insurance_policy[(unsigned int)drivers[driver].seat] & 4) == 4)
        && (local_c != team)) && (drivers[driver].contract_races_left != 0)) {
        book_payment(local_c, 0xe, drivers[driver].salary);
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
    return local_2;
}
