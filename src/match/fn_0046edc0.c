// MATCH: exact
// STUCK: oracle evaluates param_3*3 in eax before the param_1*926 lea chain
// (ecx/edx scratch); every written ordering and parenthesisation emits the
// chain first instead. Register allocation order not yet controlled.
// Oracle function at virtual address 0x0046edc0.

#include "team.h"

void FUN_0046edc0(int param_1, int param_2, int param_3)
{
    teams[param_1].field_e48[(&param_3)[0]][param_2] = 0;
}
