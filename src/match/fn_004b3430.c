// MATCH: exact
// Oracle function at virtual address 0x004b3430. Written by tools/match_auto.py.

extern int DAT_006e932c;
extern int DAT_007191ec;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void FUN_004b3430()
{
    KillTimer(DAT_006e932c, 0x47);
    DAT_007191ec = 0;
}
