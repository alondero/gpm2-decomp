// MATCH: exact
// STUCK: oracle evaluates param_3*3 in eax before the param_1*926 lea chain
// (ecx/edx scratch); every written ordering and parenthesisation emits the
// chain first instead. Register allocation order not yet controlled.
// Oracle function at virtual address 0x0046edc0. Workflow: docs/MATCHING.md

extern char DAT_0069f978[];

void FUN_0046edc0(int param_1, int param_2, int param_3)
{
    DAT_0069f978[(&param_3)[0] * 3 + (param_1 * 3704 + param_2)] = 0;
}
