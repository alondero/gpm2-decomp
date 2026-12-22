// MATCH: exact
// Oracle function at virtual address 0x00427330.

#include "driver.h"

extern char DAT_0069ec20;
int find_driver(unsigned int param_1, unsigned int param_2);
int book_payment(unsigned int param_1, int param_2, int param_3);

int FUN_00427330(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned char param_5,
    unsigned int param_6, unsigned int param_7)
{
    int local_c[3];

    local_c[0] = (unsigned int)drivers[param_1].team;
    local_c[1] = find_driver(param_2, param_3) - 1;
    local_c[2] = 1;
    if ((local_c[1] >= 0) && (local_c[1] < 0x4e)) {
        drivers[local_c[1]].seat = drivers[param_1].seat;
        drivers[local_c[1]].team = (unsigned char)local_c[0];
    }
    if ((local_c[2] != 0) && ((((&DAT_0069ec20)[(unsigned int)drivers[param_1].seat * 4 + local_c[0] * 0xe78] & 4) == 4)
        && (local_c[0] + 0 != param_2)) && (drivers[param_1].contract_races_left != 0)) {
        book_payment(local_c[0], 0xe, drivers[param_1].salary);
    }
    drivers[param_1].seat = (unsigned char)param_3;
    drivers[param_1].team = (unsigned char)param_2;
    drivers[param_1].salary = param_4;
    if (drivers[param_1].pays_to_drive != 0) {
        param_7 = 0;
        param_6 = param_7;
    }
    drivers[param_1].race_bonus = param_6;
    drivers[param_1].championship_bonus = param_7;
    drivers[param_1].contract_races = param_5;
    drivers[param_1].contract_races_left = param_5;
    return local_c[1];
}
