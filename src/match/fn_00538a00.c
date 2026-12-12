// MATCH: exact
// Oracle function at virtual address 0x00538a00. Workflow: docs/MATCHING.md

extern int DAT_0057b2c0;
extern int DAT_0071eaa8;
void FUN_00509b10();
__declspec(dllimport) int __stdcall KillTimer(int, int);
__declspec(dllimport) int __stdcall TerminateThread(int, int);

void FUN_00538a00()
{
    KillTimer(DAT_0057b2c0, 0x11);
    FUN_00509b10("timer kill!");
    if (DAT_0071eaa8 != 0) {
        TerminateThread(DAT_0071eaa8, 0);
        FUN_00509b10("Thread destroyed!");
    }
}
