// MATCH: exact
// Oracle function at virtual address 0x0050ac70. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
extern int DAT_0071b9f0;
extern int DAT_0071b9f4;
extern int DAT_0071b9f8;
void FUN_00533c90();
void FUN_00509e50();
int FUN_00507c30();
void FUN_0050ab30();
__declspec(dllimport) int __stdcall KillTimer(int,int);

void FUN_0050ac70()
{
    if (DAT_0071b9f0 != 0) {
    }
    DAT_0071b9f0 = 0;
    if (DAT_0071b9f4 != 0) {
        if (KillTimer(0,DAT_0071b9f4) != 0) {
            DAT_0071b9f4 = 0;
        }
    }
    if (DAT_0057b2ee != 0) {
        if (DAT_0071b9f8 != 0) {
            FUN_00533c90(0);
        }
        FUN_00509e50(0x7f00);
        if (FUN_00507c30() == 0) {
            FUN_0050ab30();
        }
    }
    DAT_0071b9f8 = 0;
}
