// MATCH: exact
// STUCK: oracle evaluates param_3*3 in eax before the param_1*926 lea chain
// (ecx/edx scratch); every written ordering and parenthesisation emits the
// chain first instead. Register allocation order not yet controlled.
// Oracle function at virtual address 0x0046edc0.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;

void setup_item_changed(int team, int seat, int item)
{
    teams[team].setup_is_known[item][seat] = 0;
}
