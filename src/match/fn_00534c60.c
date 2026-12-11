// MATCH: exact
// Oracle function at virtual address 0x00534c60. Workflow: docs/MATCHING.md

extern int DAT_0071c7fc;
int malloc();

int FUN_00534c60(int *param_1, int param_2)
{
    int pp;

    pp = malloc(param_2);
    if (pp == 0) {
        return 8;
    }
    *param_1 = pp;
    DAT_0071c7fc++;
    return 0;
}
