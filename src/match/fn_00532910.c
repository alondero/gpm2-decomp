// MATCH: exact
// Oracle function at virtual address 0x00532910.

extern int DAT_0054e128;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void FUN_00532910()
{
    KillTimer(0, DAT_0054e128);
}
