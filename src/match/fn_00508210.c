// MATCH: exact
// Oracle function at virtual address 0x00508210. Workflow: docs/MATCHING.md

extern int DAT_0055d420;
extern int DAT_0055d424;
void FUN_00507f10();
void FUN_00508270(int, int *);
__declspec(dllimport) int __stdcall KillTimer(int, int);
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void __stdcall FUN_00508210(int param_1, int param_2, int param_3, int param_4)
{
    int aa[6];

    KillTimer(0, DAT_0055d424);
    aa[4] = 1;
    FUN_00507f10(0xfe, 0, aa, FUN_00508270);
    DAT_0055d424 = SetTimer(0, 1, 0x7d0, DAT_0055d420);
}
