// MATCH: exact
// Oracle function at virtual address 0x005397a0. Workflow: docs/MATCHING.md

extern int DAT_005487dc;
extern int DAT_00589f1c;
int FUN_00538510();

int FUN_005397a0(int param_1,int param_2,int param_3)
{
    int pp;
    int mm;

    switch (param_1) {
    case 0xfc:
        mm = DAT_00589f1c;
        break;
    case 0xfb:
        mm = 0;
        break;
    }
    pp = FUN_00538510(DAT_005487dc,mm,1,param_2,param_3);
    if (pp < 0) {
        return 0;
    }
    return 1;
}
