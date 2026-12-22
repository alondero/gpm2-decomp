// MATCH: exact
// Oracle function at virtual address 0x00535ee0.

#include "network.h"

int find_machine_by_conversation(int conversation)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (link_machines[i].conversation == conversation) {
            break;
        }
    }
    return i;
}
