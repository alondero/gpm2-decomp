// MATCH: exact
// Oracle function at virtual address 0x004ed4c0. Written by tools/match_auto.py.

extern int DAT_006e932c;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void FUN_004ed4c0()
{
    KillTimer(DAT_006e932c, 0x1f);
}
