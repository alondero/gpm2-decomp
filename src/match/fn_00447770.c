// MATCH: exact
// Oracle function at virtual address 0x00447770.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern unsigned int page_choice_2;

void FUN_00447770(unsigned char param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        if (((&page_choice_2)[0] != local_8) &&
            (teams[local_8].livery == teams[page_choice_2].livery)) {
            teams[local_8].livery = param_1;
            local_8 = 0xe;
        }
    }
}
