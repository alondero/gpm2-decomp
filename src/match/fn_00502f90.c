// MATCH: exact
// Oracle function at virtual address 0x00502f90. Workflow: docs/MATCHING.md

extern char DAT_0067db2b;
void FUN_005166c0();
void FUN_005165f0();

void FUN_00502f90(int *param_1,int *param_2,char *param_3)
{
    int pp;
    int mm;
    int jj;
    jj = *(int *)((char *)param_1 + 0xa);
    pp = *(int *)((char *)param_1 + 6);
    mm = *param_2;
    switch (*(int *)((char *)param_2 + 0x10)) {
    case 0:
        break;
    case 0x3a:
        DAT_0067db2b = *param_3;
        if (*param_2 == 0) {
            if (DAT_0067db2b != 0) {
                FUN_005166c0();
            } else {
                FUN_005165f0();
            }
        }
        break;
    }
}
