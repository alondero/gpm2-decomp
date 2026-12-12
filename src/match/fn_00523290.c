// MATCH: exact
// Oracle function at virtual address 0x00523290. Workflow: docs/MATCHING.md

extern char DAT_006dace0[];
extern int DAT_006e932c;
extern int DAT_006f7348;
__declspec(dllimport) int __stdcall GetSystemMenu(int,int);
__declspec(dllimport) int __stdcall LoadStringA(int,int,char *,int);
__declspec(dllimport) int __stdcall ModifyMenuA(int,int,int,int,int);

void FUN_00523290()
{
    int pp;
    int mm;
    int jj;

    pp = GetSystemMenu(DAT_006e932c,0);
    LoadStringA(DAT_006f7348,0x2523,DAT_006dace0,0xff);
    jj = (int)DAT_006dace0;
    ModifyMenuA(mm,7,0x401,0,jj);
}
