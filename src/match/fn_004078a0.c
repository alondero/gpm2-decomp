// MATCH: exact
// Oracle function at virtual address 0x004078a0.

extern int main_window;
extern int timer_is_running;
__declspec(dllimport) int __stdcall KillTimer(int, int);

void FUN_004078a0()
{
    timer_is_running = 128;
    KillTimer(main_window, 1);
}
