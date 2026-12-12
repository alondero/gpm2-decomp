// MATCH: exact
// Oracle function at virtual address 0x00512110. Workflow: docs/MATCHING.md

extern char DAT_006dace0[];
extern int DAT_006e932c;
extern int DAT_006f7348;
void FUN_00487760();
void FUN_005232f0();
void FUN_00527040();
int FUN_00405b30();
int FUN_00405c90();
int FUN_00406770();
int FUN_004f7d80();
int FUN_005121a0();
int FUN_00512230();
__declspec(dllimport) int __stdcall LoadStringA(int,int,char *,int);

void FUN_00512110()
{
    int pp;

    FUN_00487760();
    FUN_005232f0();
    FUN_00527040();
    LoadStringA(DAT_006f7348,0x23a7,DAT_006dace0,0xff);
    pp = (int)DAT_006dace0;
    FUN_00405b30(pp,0x140,0x100,0,FUN_005121a0,FUN_00512230);
    FUN_00405c90(1);
    FUN_00406770(0);
    FUN_004f7d80(0,DAT_006e932c);
}
