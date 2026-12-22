// MATCH: exact
// Oracle function at virtual address 0x0047de60.

#include "team.h"

extern char goods_values[];
extern char goods_licence_races[];
extern int merchandise_income();

int licence_is_not_needed(int team, int goods)
{
    int the_position;
    int local_8;
    int local_12;
    int this_result;
    int local_1;

    the_position = teams[team].position;
    local_12 = *(unsigned char *)(goods_licence_races + goods) * *(int *)(goods_values + goods * 4) * 0x3e8;
    local_1 = local_12 + merchandise_income(team);
    if (the_position < 3) {
        local_8 = 5;
    }
    else {
        if (the_position < 6) {
            local_8 = 4;
        }
        else {
            if (the_position < 0xa) {
                local_8 = 2;
            }
            else {
                if (the_position < 0xc) {
                    local_8 = 1;
                }
                else {
                    local_8 = 0;
                }
            }
        }
    }
    if ((unsigned int)(local_8 * 0x186a0) > local_1) {
        this_result = 0;
    }
    else {
        this_result = 1;
    }
    return this_result;
}
