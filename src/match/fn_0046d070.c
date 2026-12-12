// MATCH: exact
// Oracle function at virtual address 0x0046d070. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
int FUN_0046d250();
int FUN_00506c40();

void FUN_0046d070(int param_1,int param_2,int param_3)
{
    char aa[128];
    int pp;

    pp = (int)aa;
    if (DAT_0057b2ee != 0) {
        *(int *)&aa[0] = 0;
        *(int *)&aa[4] = 7;
        *(int *)&aa[8] = param_2;
        *(int *)&aa[12] = param_3;
        pp = FUN_0046d250(&aa[16],param_2,param_3);
    }
    FUN_00506c40(0x33,0,param_1,0,aa,0x80);
}
