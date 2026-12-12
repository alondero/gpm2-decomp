// MATCH: exact
// Oracle function at virtual address 0x00534dd0. Workflow: docs/MATCHING.md

extern int DAT_0071c7fc;
int realloc();

int FUN_00534dd0(int *param_1,int param_2)
{
    int pp;

    pp = realloc(*param_1,param_2);
    if (pp == 0) {
        return 8;
    }
    if (param_2 == 0) {
        DAT_0071c7fc--;
    } else {
        if (*param_1 == 0) {
            DAT_0071c7fc++;
        }
    }
    *param_1 = pp;
    return 0;
}
