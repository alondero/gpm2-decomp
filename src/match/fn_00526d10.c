// MATCH: exact
// Oracle function at virtual address 0x00526d10.

#include "control.h"

extern int panel_control;
extern int active_control;
extern short DAT_00646048;
extern short DAT_00645fe0;
extern short DAT_00645fe2;
extern short DAT_00645fe6[];
extern signed char ui_mode;
void close_panel();
void FUN_00523390();
int find_control();
void FUN_00473090();
void draw_control();
void FUN_00526450();
void FUN_00526b70();

void FUN_00526d10(void)
{
    struct frame {
        int jj;
        int ii;
    } f;

    if (panel_control == 0 || panel_control == 1) {
        close_panel(0);
        FUN_00523390();
        if (panel_control == 0) {
            DAT_00645fe2 = DAT_00645fe6[DAT_00646048];
            DAT_00645fe0 = 0;
            f.jj = find_control(-3);
            FUN_00473090(f.jj, f.jj, 1, 1);
            draw_control(f.jj, 0);
            f.jj = find_control(-2);
            FUN_00473090(f.jj, f.jj, 0, 1);
            draw_control(f.jj, 0);
            FUN_00526450(1);
        }
    } else {
        f.ii = DAT_00646048;
        if (ui_mode == 10) {
            DAT_00646048 = (short)panel_controls[panel_control].value;
        } else {
            DAT_00646048 = (short)page_controls[active_control].value;
        }
        if ((DAT_00646048 + 0) != f.ii) {
            FUN_00526b70(DAT_00646048, 1);
            FUN_00526b70(f.ii, 1);
        }
    }
}
