// MATCH: exact
// Oracle function at virtual address 0x00508290. Written by tools/match_auto.py.

extern int DAT_0055d424;
int FUN_00507e90();
__declspec(dllimport) int __stdcall KillTimer(int, int);

void FUN_00508290()
{
    KillTimer(0, DAT_0055d424);
    FUN_00507e90();
}
