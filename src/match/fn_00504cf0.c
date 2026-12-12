// MATCH: exact
// Oracle function at virtual address 0x00504cf0. Workflow: docs/MATCHING.md

extern int DAT_0057b2c0;
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_006e932c;
int FUN_004119f0();
int FUN_005066c0();
int FUN_005080b0();
void FUN_0050a6f0();
__declspec(dllimport) int __stdcall KillTimer(int,int);

int FUN_00504cf0()
{
    FUN_005066c0();
    FUN_004119f0();
    FUN_0050a6f0();
    KillTimer(DAT_0057b2c0,0x11);
    KillTimer(DAT_0057b2c0,1);
    if (DAT_0057b2ee == 2 && DAT_0057b2e6 != 0) {
        KillTimer(DAT_006e932c,0x1e);
    }
    FUN_005080b0();
    DAT_0057b2ee = 0;
    return 1;
}
