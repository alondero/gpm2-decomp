// MATCH: exact
// Oracle function at virtual address 0x0051fa20. Workflow: docs/MATCHING.md

extern short DAT_0069eb24;
extern unsigned char DAT_0069ec11[];
extern unsigned char DAT_0069ec12[];

void FUN_0051fa20()
{
    int pp;
    int mask;

    pp = 0;
    if (DAT_0069eb24 == 0) {
        mask = 0;
    } else {
        mask = 4;
    }
    for (; pp < 0xe; pp++) {
        DAT_0069ec11[pp * 3704] &= mask;
        DAT_0069ec12[pp * 3704] = 0;
    }
}
