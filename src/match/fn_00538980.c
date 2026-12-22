// MATCH: exact
// Oracle function at virtual address 0x00538980.

extern int link_window;
void no_action();
void FUN_00538a00();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void start_link_poll_timer(int fast)
{
    int pp;

    FUN_00538a00();
    if (fast == 1) {
        SetTimer(link_window, 0x11, 0x3c, 0);
    } else {
        SetTimer(link_window, 0x11, 0x3e8, 0);
    }
    no_action("timer started!");
}
