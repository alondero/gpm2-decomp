// MATCH: exact
// Oracle function at virtual address 0x00526d10.

#include "control.h"

extern int DAT_00715090;
extern int DAT_00717610;
extern short DAT_00646048;
extern short DAT_00645fe0;
extern short DAT_00645fe2;
extern short DAT_00645fe6[];
extern signed char DAT_006e8ef0;
void FUN_00406e20();
void FUN_00523390();
int FUN_0044ff50();
void FUN_00473090();
void FUN_0044eb90();
void FUN_00526450();
void FUN_00526b70();

void FUN_00526d10(void)
{
    struct frame {
        int jj;
        int ii;
    } f;

    if (DAT_00715090 == 0 || DAT_00715090 == 1) {
        FUN_00406e20(0);
        FUN_00523390();
        if (DAT_00715090 == 0) {
            DAT_00645fe2 = DAT_00645fe6[DAT_00646048];
            DAT_00645fe0 = 0;
            f.jj = FUN_0044ff50(-3);
            FUN_00473090(f.jj, f.jj, 1, 1);
            FUN_0044eb90(f.jj, 0);
            f.jj = FUN_0044ff50(-2);
            FUN_00473090(f.jj, f.jj, 0, 1);
            FUN_0044eb90(f.jj, 0);
            FUN_00526450(1);
        }
    } else {
        f.ii = DAT_00646048;
        if (DAT_006e8ef0 == 10) {
            DAT_00646048 = (short)panel_controls[DAT_00715090].value;
        } else {
            DAT_00646048 = (short)page_controls[DAT_00717610].value;
        }
        if ((DAT_00646048 + 0) != f.ii) {
            FUN_00526b70(DAT_00646048, 1);
            FUN_00526b70(f.ii, 1);
        }
    }
}
