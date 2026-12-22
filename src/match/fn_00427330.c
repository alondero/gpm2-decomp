// MATCH: exact
// Oracle function at virtual address 0x00427330.

#include "driver.h"

extern char DAT_0069ec20;
int find_driver(unsigned int team, unsigned int seat);
int book_payment(unsigned int team, int item, int amount);

int FUN_00427330(int driver, unsigned int team, unsigned int seat, unsigned int param_4, unsigned char param_5,
    unsigned int param_6, unsigned int param_7)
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
        && (local_c[0] + 0 != team)) && (drivers[driver].contract_races_left != 0)) {
        book_payment(local_c[0], 0xe, drivers[driver].salary);
    }
    drivers[driver].seat = (unsigned char)seat;
    drivers[driver].team = (unsigned char)team;
    drivers[driver].salary = param_4;
    if (drivers[driver].pays_to_drive != 0) {
        param_7 = 0;
        param_6 = param_7;
    }
    drivers[driver].race_bonus = param_6;
    drivers[driver].championship_bonus = param_7;
    drivers[driver].contract_races = param_5;
    drivers[driver].contract_races_left = param_5;
    return local_c[1];
}
