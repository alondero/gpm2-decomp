// MATCH: exact
// Oracle function at virtual address 0x00411a40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int network_mode;
extern unsigned char session_type;
extern int link_timer_procedure;
extern int link_timer;
int stop_link_timer();
int FUN_00411ac0();
int FUN_00411b50();
int stop_race_clock();
int set_cursor();
int hold_input();

void ask_to_leave_race(void)
{
    if (session_type != 0) {
        stop_race_clock();
    }
    if (network_mode != 0) {
        set_cursor(0x7f02);
        hold_input();
        stop_link_timer();
        link_timer_procedure = (int)FUN_00411b50;
        link_timer = (int)SetTimer((HWND)0, 0, 0x7d0, (TIMERPROC)link_timer_procedure);
    }
    else {
        FUN_00411ac0();
    }
}
