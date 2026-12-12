// MATCH: exact
// Oracle function at virtual address 0x00537f50. Workflow: docs/MATCHING.md

extern int DAT_00714110;
extern int DAT_0071eaa4;
int __stdcall FUN_0053a04e();

int FUN_00537f50(int param_1)
{
    int aa[2];

    aa[0] = 0x80004005;
    aa[1] = 0;
    aa[0] = FUN_0053a04e(param_1,&aa[1],0);
    if (aa[0] == 0 && aa[1] != 0) {
        aa[0] = (*(int (__stdcall **)(int,int *,int *))(*(int *)aa[1]))(aa[1],&DAT_00714110,&DAT_0071eaa4);
        (*(int (__stdcall **)(int))(*(int *)aa[1] + 8))(aa[1]);
    }
    return aa[0];
}
