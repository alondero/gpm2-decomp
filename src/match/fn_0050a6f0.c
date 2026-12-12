// MATCH: exact
// Oracle function at virtual address 0x0050a6f0. Workflow: docs/MATCHING.md

extern int DAT_0071b948;
extern int DAT_0071b94c;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void FUN_0050a6f0()
{
    if (DAT_0071b948 != 0) {
    }
    DAT_0071b948 = 0;
    if (DAT_0071b94c != 0) {
        if (KillTimer(0, DAT_0071b94c) != 0) {
            DAT_0071b94c = 0;
        }
    }
}
