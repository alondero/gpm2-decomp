// MATCH: exact
// Oracle function at virtual address 0x0042b140.

#include "driver.h"

unsigned char * next_contract(int team, int role);
int find_driver(unsigned int team, unsigned int seat);

unsigned int contract_can_be_offered(unsigned int team, unsigned int seat)
{
    int row;
    char *info;

    row = find_driver(team, seat) - 1;
    info = (char *)next_contract(team, seat);
    if ((unsigned int)(unsigned char)info[48] != 0) {
        if (row >= 0) {
            if ((int)drivers[row].contract_races_left >= (int)*(short *)&info[50]) {
                return 0;
            }
        }
    }
    return 1;
}
