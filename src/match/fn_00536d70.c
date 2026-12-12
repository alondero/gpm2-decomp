// MATCH: exact
// Oracle function at virtual address 0x00536d70. Workflow: docs/MATCHING.md

extern char DAT_0054ccb0[];
extern char DAT_0054ccc8[];
extern char DAT_0054ccc4[];

void FUN_00536d70()
{
    int pp;

    for (pp = 0; pp < 4; pp++) {
        DAT_0054ccb0[pp * 70] = 0;
        *(int *)&DAT_0054ccc4[pp * 70] = 0;
        DAT_0054ccc8[pp * 70] = 0;
    }
}
