// MATCH: exact
// Oracle function at virtual address 0x00523130. Written by tools/match_auto.py.

extern int DAT_006e932c;
__declspec(dllimport) int __stdcall GetSystemMenu(int, int);

void FUN_00523130()
{
    GetSystemMenu(DAT_006e932c, 1);
}
