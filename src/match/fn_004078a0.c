// MATCH: exact
// Oracle function at virtual address 0x004078a0. Written by tools/match_auto.py.

extern int DAT_006e932c;
extern int DAT_00715060;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void FUN_004078a0()
{
    DAT_00715060 = 128;
    KillTimer(DAT_006e932c, 1);
}
