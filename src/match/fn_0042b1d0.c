// MATCH: exact
// Oracle function at virtual address 0x0042b1d0.

#include "driver.h"

unsigned char * next_contract(int team, int role);
unsigned int FUN_0042b140(unsigned int team, unsigned int param_2);
int find_driver(unsigned int team, unsigned int seat);

unsigned int FUN_0042b1d0(unsigned int team, unsigned int param_2)
{
    struct {
        unsigned char *rec;
        int result;
        int index;
    } frame;

    frame.index = find_driver(team, param_2) - 1;
    if ((frame.index >= 0) && (FUN_0042b140(team, param_2) != 0)) {
        frame.rec = next_contract(team, param_2);
        frame.result = (int)drivers[frame.index].contract_races_left <= (int)*(short *)(frame.rec + 0x32)
            ? (int)*(short *)(frame.rec + 0x32) : (int)drivers[frame.index].contract_races_left;
        return frame.result;
    }
    else {
        return 0;
    }
}
