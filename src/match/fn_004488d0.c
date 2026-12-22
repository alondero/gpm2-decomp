// MATCH: exact
// Oracle function at virtual address 0x004488d0.

extern int main_window;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void FUN_004488d0()
{
    KillTimer(main_window, 6);
}
