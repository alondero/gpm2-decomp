// MATCH: exact
// Oracle function at virtual address 0x00537fc0. Workflow: docs/MATCHING.md

extern int DAT_0071eaa4;
int memset();

int FUN_00537fc0(int param_1,int param_2,int param_3,int param_4,int param_5)
{
    int pp;
    int aa[4];

    pp = 0x80004005;
    memset(aa,0,0x10);
    aa[0] = 0x10;
    aa[2] = param_2;
    if (DAT_0071eaa4 != 0) {
        pp = (*(int (__stdcall **)(int,int,int *,int,int,int,int))(*(int *)DAT_0071eaa4 + 0x18))(DAT_0071eaa4,param_1,aa,param_3,param_4,param_5,0);
    }
    return pp;
}
