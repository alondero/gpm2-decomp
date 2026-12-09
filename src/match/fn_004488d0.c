// MATCH: exact
// Oracle function at virtual address 0x004488d0. Written by tools/match_auto.py.

extern int DAT_006e932c;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void FUN_004488d0()
{
    KillTimer(DAT_006e932c, 6);
}
