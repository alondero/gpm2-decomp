// MATCH: exact
// Oracle function at virtual address 0x00427750. Workflow: docs/MATCHING.md

int rand();

int FUN_00427750(int param_1)
{
    int pp;

    pp = -param_1;
    pp++;
    if (pp > 0x30) {
        pp = rand() * 48 / 0x7fff;
    }
    pp = pp + 0x30;
    return pp;
}
