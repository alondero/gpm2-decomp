// MATCH: exact
// Oracle function at virtual address 0x004d1fa0.

#include "team.h"

extern int unused_0;
extern unsigned char first_team_parts;

void keep_first_team_parts(void)
{
    int component;
    int the_part;

    for (component = 0; component < 0x13; component = component + 1) {
        for (the_part = 0; the_part < 0x10; the_part = the_part + 1) {
            *(unsigned int *)(&first_team_parts + component * 0x68 + the_part * 4) =
                (unsigned int)teams[0].part_owned[component][the_part];
        }
    }
}
