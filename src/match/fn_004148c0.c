// MATCH: exact
// Oracle function at virtual address 0x004148c0.

#include "team.h"

extern short DAT_00645d02;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_006e8b04;
extern unsigned int active_control;
int FUN_00409dc0(char param_1);
int FUN_00412a40(void);
int FUN_004148b0(void);
int FUN_00414a10(void);
int FUN_00416830(void);
int FUN_00416e20(void);
int FUN_0044ead0(unsigned int param_1);
int FUN_004cf3d0(void);

void FUN_004148c0(void)
{
    int bVar1;

    bVar1 = 1;
    switch(active_control) {
    case 0:
        bVar1 = 0;
        if (DAT_00645d02 == 10) {
        }
        else {
            FUN_00409dc0(0);
        }
        break;
    case 1:
        do {
            DAT_006e8b04++;

            if (DAT_006e8b04 == 0xd) {
                DAT_006e8b04 = 0;
            }
        } while (teams[DAT_006e8b04].control == 2);
        FUN_004148b0();
        FUN_00416e20();
        break;
    case 2:
        bVar1 = 0;
        FUN_00416830();
        break;
    case 3:
        if (DAT_00645d02 == 10) {
            FUN_004cf3d0();
        }
        else {
            FUN_00412a40();
        }
        bVar1 = 0;
        break;
    case 4:
    case 5:
    case 6:
        DAT_0069c998 = active_control - 4;
        FUN_00414a10();
        bVar1 = 0;
        break;
    }
    if (bVar1 == 1) {
        FUN_0044ead0(0);
    }
}
