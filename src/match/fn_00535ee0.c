// MATCH: exact
// Oracle function at virtual address 0x00535ee0. Workflow: docs/MATCHING.md

extern char DAT_0054ccc4[];

int FUN_00535ee0(int param_1)
{
    int pp;

    for (pp = 0; pp < 3; pp++) {
        if (*(int *)&DAT_0054ccc4[pp * 70] == param_1) {
            break;
        }
    }
    return pp;
}
