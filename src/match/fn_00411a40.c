// MATCH: exact
// Oracle function at virtual address 0x00411a40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int network_mode;
extern unsigned char session_type;
extern int DAT_007153f4;
extern int DAT_007153f8;
int FUN_004119f0();
int FUN_00411ac0();
int FUN_00411b50();
int stop_race_clock();
int set_cursor();
int FUN_0050ab10();

void FUN_00411a40(void)
{
    if (session_type != 0) {
        stop_race_clock();
    }
    if (network_mode != 0) {
        set_cursor(0x7f02);
        FUN_0050ab10();
        FUN_004119f0();
        DAT_007153f4 = (int)FUN_00411b50;
        DAT_007153f8 = (int)SetTimer((HWND)0, 0, 0x7d0, (TIMERPROC)DAT_007153f4);
    }
    else {
        FUN_00411ac0();
    }
}
