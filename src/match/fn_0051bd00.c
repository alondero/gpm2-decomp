// MATCH: exact
// Oracle function at virtual address 0x0051bd00. Workflow: docs/MATCHING.md

extern int DAT_00638ba8;

int FUN_0051bd00(int param_1)
{
    int pp;
    int mm;

    pp = 0;
    for (pp = 0; pp < 3; pp++) {
        mm = param_1 * 3 + pp;
        if (*(unsigned char *)(DAT_00638ba8 + mm * 1542 + 0x514) < 8) {
            return pp;
        }
    }
    return 0;
}
