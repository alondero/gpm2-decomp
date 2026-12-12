// MATCH: exact
// Oracle function at virtual address 0x00535bb0. Workflow: docs/MATCHING.md

extern char DAT_0054ccb0[];

int FUN_00535bb0()
{
    int pp;

    for (pp = 0; pp < 4; pp++) {
        if (DAT_0054ccb0[pp * 70] != 0) {
            continue;
        } else {
            break;
        }
    }
    return pp;
}
