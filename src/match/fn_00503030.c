// MATCH: exact
// Oracle function at virtual address 0x00503030. Workflow: docs/MATCHING.md

extern int DAT_00589fcc;
extern int DAT_0067db2b;
void FUN_00508290();

void FUN_00503030(int *param_1,int *param_2,int *param_3)
{
    int pp;
    int mm;
    int jj;
    pp = *(int *)((char *)param_1 + 2);
    mm = *(int *)((char *)param_1 + 6);
    jj = *param_2;
    switch (*(int *)((char *)param_2 + 0x10)) {
    case 0:
        break;
    case 1:
        *param_3 = 1;
        *(int *)((char *)param_3 + 0xc) = (int)&DAT_00589fcc;
        FUN_00508290();
        break;
    case 0x3a:
        *param_3 = 1;
        *(int *)((char *)param_3 + 0xc) = (int)&DAT_0067db2b;
        break;
    }
}
