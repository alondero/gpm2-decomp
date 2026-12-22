// MATCH: exact
// Oracle function at virtual address 0x00505000.

extern int DAT_0057b2c4;
__declspec(dllimport) int __stdcall UnregisterClassA(int, int);

int FUN_00505000()
{
    return UnregisterClassA((int)"ChatClass", DAT_0057b2c4);
}
