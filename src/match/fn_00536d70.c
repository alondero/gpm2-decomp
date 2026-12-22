// MATCH: exact
// Oracle function at virtual address 0x00536d70.

#include "network.h"

void clear_machine_names()
{
    int i;

    for (i = 0; i < 4; i++) {
        link_machines[i].name[0] = 0;
        link_machines[i].conversation = 0;
        link_machines[i].team_name[0] = 0;
    }
}
