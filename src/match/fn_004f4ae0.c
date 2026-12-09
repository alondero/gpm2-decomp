// MATCH: exact
// Oracle function at virtual address 0x004f4ae0. Written by tools/match_auto.py.

extern int DAT_006be6fc;
int FUN_004f4b30();
__declspec(dllimport) int __stdcall UnregisterClassA(int, int);

void FUN_004f4ae0()
{
    FUN_004f4b30();
    UnregisterClassA((int)"ChildClass", DAT_006be6fc);
}
