// MATCH: exact
// Oracle function at virtual address 0x004051f0. Workflow: docs/MATCHING.md

extern int DAT_006dd4f4;
extern char DAT_006dfb08;

void FUN_004051f0(int param_1, int param_2)
{
    int jj;
    int mm;
    int pp;

    jj = DAT_006dd4f4;
    mm = param_1;
    pp = param_2;
    jj += pp * 640 + mm;
    *(char *)jj = DAT_006dfb08;
}
