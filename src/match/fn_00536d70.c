// MATCH: exact
// Oracle function at virtual address 0x00536d70.

#include "network.h"

extern char DAT_0054ccc4[];

void clear_machine_names()
{
    int i;

    for (i = 0; i < 4; i++) {
        link_machines[i].name[0] = 0;
        *(int *)&DAT_0054ccc4[i * 70] = 0;
        link_machines[i].team_name[0] = 0;
    }
}
