// MATCH: exact
// Oracle function at virtual address 0x004e8d00.

#include "control.h"

extern short DAT_00645d02;
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern unsigned int DAT_007153fc;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
int FUN_00450ad0(void);
int FUN_00480000(int param_1);
int FUN_004a3d20(void);
int FUN_004c3df0(void);
int FUN_004e8400();
int FUN_00521050();

void FUN_004e8d00(void)
{
    int local_8;

    switch (DAT_00717610) {
    case 0:
        if (DAT_007153fc != 0) {
            FUN_00409dc0(0);
        }
        break;
    case 1:
        FUN_004a3d20();
        switch ((int)DAT_00645d02) {
        case 0:
            FUN_004e8400();
            break;
        case 10:
            FUN_004c3df0();
            break;
        default:
            FUN_00480000(1);
            break;
        }
        break;
    case 2:
        if (DAT_006e8ef0 == '\n') {
            local_8 = panel_controls[DAT_00715090].value;
        }
        else {
            local_8 = page_controls[DAT_00717610].value;
        }
        if (100 < local_8) {
            FUN_00450ad0();
        }
        else {
            FUN_00521050();
        }
        break;
    default:
        FUN_00450ad0();
        break;
    }
}
