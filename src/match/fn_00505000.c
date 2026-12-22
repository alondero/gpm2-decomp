// MATCH: exact
// Oracle function at virtual address 0x00505000.

extern int link_instance;
__declspec(dllimport) int __stdcall UnregisterClassA(int, int);

int FUN_00505000()
{
    return UnregisterClassA((int)"ChatClass", link_instance);
}
