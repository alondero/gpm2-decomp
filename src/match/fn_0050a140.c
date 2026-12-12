// MATCH: exact
// Oracle function at virtual address 0x0050a140. Workflow: docs/MATCHING.md

extern char DAT_0054e8d0[];
extern int DAT_0056c740;
extern int DAT_0056c744;
extern int DAT_0057b2c0;
extern int DAT_0057b2c4;
extern char DAT_0057b300[];
extern int DAT_006e932c;
int FUN_0050a1d0();
int strcpy();
__declspec(dllimport) int __stdcall DialogBoxParamA(int,int,int,int,int);

void FUN_0050a140(int param_1,int param_2)
{
    int aa[2];

    aa[0] = DAT_0057b2c0;
    aa[1] = DAT_0057b2c4;
    if (DAT_0056c744 != 0) {
    } else {
        strcpy(DAT_0054e8d0,param_1);
        strcpy(DAT_0057b300,param_2);
        DAT_0056c740 = (int)FUN_0050a1d0;
        DialogBoxParamA(aa[1],0x88,DAT_006e932c,DAT_0056c740,0);
        DAT_0056c744 = 0;
    }
}
