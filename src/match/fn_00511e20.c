// MATCH: exact
// Oracle function at virtual address 0x00511e20. Workflow: docs/MATCHING.md

extern char DAT_006dace0[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_0071508c;
void FUN_0050ac70();
void FUN_00487760();
void FUN_005232f0();
void FUN_00527040();
int FUN_00511ec0();
int FUN_005120e0();
void FUN_00405b30();
void FUN_004066f0();
void FUN_00406770();
void FUN_004f7d80();
__declspec(dllimport) int __stdcall LoadStringA(int,int,char *,int);

void FUN_00511e20()
{
    int pp;

    FUN_0050ac70();
    FUN_00487760();
    FUN_005232f0();
    FUN_00527040();
    LoadStringA(DAT_006f7348,0x23a7,DAT_006dace0,0xff);
    pp = (int)DAT_006dace0;
    FUN_00405b30(pp,0x140,0x100,0,FUN_00511ec0,FUN_005120e0);
    DAT_0071508c |= 0x20;
    FUN_004066f0(0,0,0,0x280,0x1cc);
    FUN_00406770(0);
    FUN_004f7d80(0,DAT_006e932c);
}
