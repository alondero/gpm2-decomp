// MATCH: exact
// Oracle function at virtual address 0x0042b1d0.

#include "driver.h"

unsigned char * next_contract(int team, int role);
unsigned int FUN_0042b140(unsigned int team, unsigned int param_2);
int find_driver(unsigned int team, unsigned int seat);

unsigned int FUN_0042b1d0(unsigned int team, unsigned int param_2)
{
    int the_index;
    int the_result;
    unsigned char *the_rec;

    the_index = find_driver(team, param_2) - 1;
    if ((the_index >= 0) && (FUN_0042b140(team, param_2) != 0)) {
        the_rec = next_contract(team, param_2);
        the_result = (int)drivers[the_index].contract_races_left <= (int)*(short *)(the_rec + 0x32)
            ? (int)*(short *)(the_rec + 0x32) : (int)drivers[the_index].contract_races_left;
        return the_result;
    }
    else {
        return 0;
    }
}
