// MATCH: exact
// Oracle function at virtual address 0x00450650.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_0071755c;
int FUN_00450770(void);

void FUN_00450650(void)
{
    KillTimer(DAT_006e932c, 10);
    if (DAT_0071755c == 1) {
        FUN_00450770();
    }
    else {
        switch ((int)DAT_006e8ef0) {
        case 11:
            SetTimer(DAT_006e932c, 0xb, 0x19, (TIMERPROC)0x0);
            break;
        case 10:
            SetTimer(DAT_006e932c, 0xb, 0x19, (TIMERPROC)0x0);
            break;
        }
    }
}
