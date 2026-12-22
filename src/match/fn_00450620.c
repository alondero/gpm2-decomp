// MATCH: exact
// Oracle function at virtual address 0x00450620.

extern int main_window;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void FUN_00450620()
{
    KillTimer(main_window, 0xa);
    KillTimer(main_window, 0xb);
}
