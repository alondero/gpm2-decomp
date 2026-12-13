// MATCH: exact
// Oracle function at virtual address 0x0044fe90. Workflow: docs/MATCHING.md

extern char DAT_00692fac[];
void FUN_0044eb90();

void FUN_0044fe90(int param_1, int param_2)
{
    *(int *)&DAT_00692fac[param_1 * 64] &= -4;
    if (param_2 != 0) {
        FUN_0044eb90(param_1, 0);
    } else {
        FUN_0044eb90(param_1, 4);
    }
}
