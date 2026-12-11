// MATCH: exact
// Oracle function at virtual address 0x004c1760. Workflow: docs/MATCHING.md

extern int DAT_0069f136[];

int FUN_004c1760(int param_1, int param_2)
{
    if (DAT_0069f136[param_1 * 926] >= param_2) {
        return 1;
    } else {
        return 0;
    }
}
