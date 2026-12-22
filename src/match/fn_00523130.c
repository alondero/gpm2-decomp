// MATCH: exact
// Oracle function at virtual address 0x00523130.

extern int main_window;
__declspec(dllimport) int __stdcall GetSystemMenu(int, int);

void FUN_00523130()
{
    GetSystemMenu(main_window, 1);
}
