// MATCH: exact
// Oracle function at virtual address 0x00505000. Written by tools/match_auto.py.

extern int DAT_0057b2c4;
__declspec(dllimport) int __stdcall UnregisterClassA(int, int);

int FUN_00505000()
{
    return UnregisterClassA((int)"ChatClass", DAT_0057b2c4);
}
