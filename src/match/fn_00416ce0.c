// MATCH: exact
// Oracle function at virtual address 0x00416ce0.

#include "control.h"

extern int DAT_0057b2ee;
extern unsigned char DAT_006b756c;
extern int DAT_006e8b04;
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00406e20(unsigned char param_1);
int FUN_004148b0(void);
int FUN_00416b90(int param_1, int param_2);
int FUN_00416e20(void);
int FUN_0044ead0(unsigned int param_1);

void FUN_00416ce0(void)
{
    unsigned int local_8;

    switch (DAT_00715090) {
    case 0:
        FUN_00406e20(0);
        FUN_004148b0();
        FUN_00416e20();
        FUN_0044ead0(0);
        break;
    case 1:
        FUN_00406e20(0);
        DAT_006e8b04 = (unsigned int)DAT_006b756c;
        if (DAT_0057b2ee != 0) {
            FUN_0044ead0(0);
        }
        break;
    default:
        if (DAT_006e8ef0 == '\n') {
            local_8 = panel_controls[DAT_00715090].value;
        }
        else {
            local_8 = page_controls[DAT_00717610].value;
        }
        if (DAT_006e8b04 != local_8) {
            FUN_00416b90(DAT_006e8b04, 0);
            if (DAT_006e8ef0 == '\n') {
                DAT_006e8b04 = panel_controls[DAT_00715090].value;
            }
            else {
                DAT_006e8b04 = page_controls[DAT_00717610].value;
            }
            FUN_00416b90(DAT_006e8b04, 1);
        }
        break;
    }
}
