// MATCH: exact
// Oracle function at virtual address 0x00427330.

#include "driver.h"

extern char DAT_0069ec20;
int find_driver(unsigned int team, unsigned int seat);
int book_payment(unsigned int team, int item, int amount);

int put_driver_in_seat(int driver, unsigned int team, unsigned int seat, unsigned int salary, unsigned char races,
    unsigned int race_bonus, unsigned int championship_bonus)
{
    int local_c[3];

    local_c[0] = (unsigned int)drivers[driver].team;
    local_c[1] = find_driver(team, seat) - 1;
    local_c[2] = 1;
    if ((local_c[1] >= 0) && (local_c[1] < 0x4e)) {
        drivers[local_c[1]].seat = drivers[driver].seat;
        drivers[local_c[1]].team = (unsigned char)local_c[0];
    }
    if ((local_c[2] != 0) && ((((&DAT_0069ec20)[(unsigned int)drivers[driver].seat * 4 + local_c[0] * 0xe78] & 4) == 4)
        && (local_c[0] != team)) && (drivers[driver].contract_races_left != 0)) {
        book_payment(local_c[0], 0xe, drivers[driver].salary);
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
    return local_c[1];
}
