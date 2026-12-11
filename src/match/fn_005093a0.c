// MATCH: exact
// Oracle function at virtual address 0x005093a0. Workflow: docs/MATCHING.md

void FUN_00509370(char);

void FUN_005093a0(unsigned int param_1, char *param_2)
{
    int pp;

    for (pp = 0; pp < param_1; pp = pp + 1) {
        FUN_00509370(*param_2);
        param_2 = param_2 + 1;
    }
}
