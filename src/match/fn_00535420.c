// MATCH: exact
// Oracle function at virtual address 0x00535420. Workflow: docs/MATCHING.md

extern int DAT_0071c804;
extern int DAT_0071c808;
__declspec(dllimport) int __stdcall KillTimer(int,int);

void FUN_00535420()
{
    if (DAT_0071c804 != 0) {
    }
    DAT_0071c804 = 0;
    if (DAT_0071c808 != 0) {
        if (KillTimer(0,DAT_0071c808) != 0) {
            DAT_0071c808 = 0;
        }
    }
}
