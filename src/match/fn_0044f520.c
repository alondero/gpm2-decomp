// MATCH: exact
// Oracle function at virtual address 0x0044f520.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned int DAT_00690a00;
extern unsigned char DAT_00692f91;
extern int (*DAT_00695f04)();
extern unsigned int DAT_006973c0;
extern unsigned int DAT_00713d40;
extern unsigned int pressed_key;
extern unsigned int active_control;
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0044fce0(void);
int FUN_004505d0(void);
int FUN_0046f490(int param_1);

void FUN_0044f520(void)
{
    int selected;

    DAT_00690a00 = DAT_00690a00 | 4;
    if (((pressed_key == 0) && (active_control == 9999)) ||
        ((active_control != 9999 && (page_controls[active_control].type == 10)))) {
        active_control = FUN_0044fce0();
        if (active_control != 9999) {
            if ((page_controls[active_control].type == 4) ||
                (page_controls[active_control].type == 0xb)) {
                (*DAT_00695f04)();
                active_control = 9999;
            }
            else if (page_controls[active_control].type == 3) {
                if (((&DAT_00692f91)[active_control * 0x40] & 4) == 4) {
                    selected = active_control;
                    active_control = 0xfffffffe;
                    (*DAT_00695f04)();
                    active_control = selected;
                }
                FUN_0046f490(active_control);
            }
            else if ((page_controls[active_control].type == 9) ||
                (page_controls[active_control].type == 10)) {
                DAT_006973c0 = 5;
                DAT_00690a00 = DAT_00690a00 | 1;
                (*DAT_00695f04)();
                DAT_00690a00 = DAT_00690a00 & 0xfffffffe;
            }
            else {
                FUN_0044eb90(active_control, 0x40);
                if ((page_controls[active_control].type == 8) ||
                    (page_controls[active_control].type == 0x10)) {
                    FUN_004505d0();
                }
            }
        }
        if (active_control != 9999) {
            SetCapture(DAT_00713d40);
        }
    }
}
