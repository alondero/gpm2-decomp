// MATCH: exact
// Oracle function at virtual address 0x004b3430.

extern int main_window;
extern int DAT_007191ec;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void FUN_004b3430()
{
    KillTimer(main_window, 0x47);
    DAT_007191ec = 0;
}
