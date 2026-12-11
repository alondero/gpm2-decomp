// MATCH: exact
// Oracle function at virtual address 0x004f1f20. Workflow: docs/MATCHING.md

int FUN_004f1f70(char);

int FUN_004f1f20(char param_1)
{
    int pp;

    pp = FUN_004f1f70(param_1);
    if (pp >= 5) {
        return 0x10;
    } else {
        return (5 - pp) * 2 + 0x10;
    }
}
