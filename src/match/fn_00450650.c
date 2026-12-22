// MATCH: exact
// Oracle function at virtual address 0x00450650.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char ui_mode;
extern int main_window;
extern int DAT_0071755c;
int FUN_00450770(void);

void FUN_00450650(void)
{
    KillTimer(main_window, 10);
    if (DAT_0071755c == 1) {
        FUN_00450770();
    }
    else {
        switch ((int)ui_mode) {
        case 11:
            SetTimer(main_window, 0xb, 0x19, (TIMERPROC)0x0);
            break;
        case 10:
            SetTimer(main_window, 0xb, 0x19, (TIMERPROC)0x0);
            break;
        }
    }
}
