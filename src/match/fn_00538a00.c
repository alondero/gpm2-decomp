// MATCH: exact
// Oracle function at virtual address 0x00538a00.

extern int link_window;
extern int link_poll_thread;
void no_action();
__declspec(dllimport) int __stdcall KillTimer(int, int);
__declspec(dllimport) int __stdcall TerminateThread(int, int);

void stop_link_poll_timer()
{
    KillTimer(link_window, 0x11);
    no_action("timer kill!");
    if (link_poll_thread != 0) {
        TerminateThread(link_poll_thread, 0);
        no_action("Thread destroyed!");
    }
}
