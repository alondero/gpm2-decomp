// MATCH: exact
// Oracle function at virtual address 0x0044f6e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned int DAT_00690a00;
extern int (*DAT_00695f04)();
extern unsigned int DAT_006973c0;
extern unsigned int pressed_key;
extern unsigned int active_control;
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0044fce0(void);
int FUN_00450620(void);

void FUN_0044f6e0(void)
{
    DAT_00690a00 = DAT_00690a00 & 0xfffffffb;
    ReleaseCapture();
    if ((pressed_key != 0) || (active_control == 9999)) {
    }
    else {
        FUN_0044eb90(active_control, 0);
        if ((FUN_0044fce0() == active_control) &&
            (((page_controls[active_control].type != 8 &&
            (page_controls[active_control].type != 0x10)) ||
            (page_controls[active_control].type == 10)))) {
            DAT_006973c0 = 4;
            (*DAT_00695f04)();
        }
        FUN_00450620();
        active_control = 9999;
        DAT_00690a00 = DAT_00690a00 & 0xfd;
    }
}
