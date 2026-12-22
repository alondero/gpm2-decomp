// MATCH: exact
// Oracle function at virtual address 0x004508f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned char DAT_00690a04;
extern int DAT_00692f64;
extern int DAT_00692f68;
extern int DAT_00695ef4;
extern int DAT_00695f0c;
extern unsigned char DAT_006b4748;
extern unsigned char DAT_006b4757;
extern int main_window;
extern int control_count;
extern int DAT_00717614;
extern int _DAT_006909f8;
int FUN_0044e9c0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int control_under_mouse(void);
int FUN_00450a70(void);

void FUN_004508f0(int param_1, int param_2)
{
    int local_8;

    local_8 = 0;
    DAT_00690a04 = 1;
    FUN_00450a70();
    if (DAT_006b4757 == 1) {
        while ((local_8 < 10 && ((unsigned int)(unsigned char)(&DAT_006b4748)[local_8] != 0xfa))) {
            FUN_0044e9c0((unsigned char)(&DAT_006b4748)[local_8] + 0xc9, local_8 * 0x14, param_1, 0x14, 0x14);
            page_controls[control_count - 1].pressed_picture =
                (unsigned int)(unsigned char)(&DAT_006b4748)[local_8] * 2 + 1;
            page_controls[control_count - 1].picture =
                page_controls[control_count - 1].pressed_picture - 1;
            if (param_2 != 0) {
                page_controls[control_count - 1].flags =
                    page_controls[control_count - 1].flags | 2;
            }
            local_8 = local_8 + 1;
        }
        local_8 = control_under_mouse();
        if ((local_8 != 9999) && (200 < page_controls[local_8].value)) {
            DAT_00695ef4 = page_controls[local_8].value - 0xc9;
            DAT_00695f0c = DAT_00695ef4;
            _DAT_006909f8 = local_8;
            SetTimer(main_window, 0xc, 500, (TIMERPROC)0x0);
            DAT_00692f64 = page_controls[local_8].left;
            DAT_00692f68 = page_controls[local_8].top;
            DAT_00717614 = 1;
        }
    }
}
