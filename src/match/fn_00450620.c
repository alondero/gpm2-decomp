// MATCH: exact
// Oracle function at virtual address 0x00450620. Written by tools/match_auto.py.

extern int DAT_006e932c;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void FUN_00450620()
{
    KillTimer(DAT_006e932c, 0xa);
    KillTimer(DAT_006e932c, 0xb);
}
