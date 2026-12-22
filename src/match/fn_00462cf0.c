// MATCH: exact
// Oracle function at virtual address 0x00462cf0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern char DAT_006b3d28;
extern int DAT_006be730;
extern short DAT_006dc7e0;
extern char DAT_006e8ef0;
extern unsigned int DAT_00715090;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
int FUN_00450ad0(void);
int FUN_00453950(void);
int FUN_00462c10(int param_1);

void FUN_00462cf0(void)
{
    short *mm;
    int pp;
    int jj;

    mm = (short *)(teams[DAT_006dc7e0].line_share);
    switch(DAT_00717610) {
    case 0:
        FUN_00409dc0(0);
        break;
    case 1:
        FUN_00453950();
        break;
    case 2:
        if (0 < *mm) {
            (*mm)--;
            DAT_006b3d28 = 1;
        }
        FUN_00462c10(1);
        break;
    case 3:
        if (*mm < 100) {
            (*mm)++;
            DAT_006b3d28 = 1;
        }
        FUN_00462c10(1);
        break;
    case 4:
        pp = DAT_006be730 - 0x14;
        *mm = 100 - max(0, min(pp, 100));
        DAT_006b3d28 = 1;
        FUN_00462c10(1);
        break;
    default:
        if (DAT_006e8ef0 == '\n') {
            jj = panel_controls[DAT_00715090].value;
        }
        else {
            jj = page_controls[DAT_00717610].value;
        }
        if (jj >= 100) {
            FUN_00450ad0();
        }
        break;
    }
}
