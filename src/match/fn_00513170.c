// MATCH: exact
// Oracle function at virtual address 0x00513170. Workflow: docs/MATCHING.md

extern int DAT_00692f9c[];
extern int DAT_0071760c[];

int FUN_00513170(int param_1)
{
    int pp;

    pp = 0;
    for (; DAT_0071760c[0] > pp; pp++) {
        if (DAT_00692f9c[pp * 16] == param_1) {
            return pp;
        }
    }
}
