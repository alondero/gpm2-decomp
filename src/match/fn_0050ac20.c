// MATCH: exact
// Oracle function at virtual address 0x0050ac20.

extern int network_mode;
extern int DAT_0071b9f0;
extern int waiting_cursor_timer;
extern int waiting_cursor_shown;
int stop_waiting_cursor();
int show_waiting_cursor();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void start_waiting_cursor()
{
    if (network_mode != 0) {
        stop_waiting_cursor();
        DAT_0071b9f0 = (int)show_waiting_cursor;
        waiting_cursor_timer = SetTimer(0, 0, 0xfa0, DAT_0071b9f0);
        waiting_cursor_shown = 0;
    }
}
