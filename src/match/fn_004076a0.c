// MATCH: exact
// Oracle function at virtual address 0x004076a0.

extern int main_window;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void cancel_delayed_call()
{
    KillTimer(main_window, 3);
}
