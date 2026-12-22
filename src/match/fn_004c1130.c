// MATCH: exact
// Oracle function at virtual address 0x004c1130.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int unused_0;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006b3d4c;
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_004c1580(int param_1);
unsigned int FUN_004d14f0(int param_1);

void FUN_004c1130(unsigned int param_1)
{
    int pp;
    int mm;
    int jj;

    pp = FUN_00441710(param_1);
    jj = 0;
    mm = FUN_004c1580(pp);
    teams[param_1].mechanics.output =
        (teams[param_1].line_share[2].overall * mm) / 100;
    teams[param_1].mechanics.available =
        ((100 - teams[param_1].line_share[2].overall) * mm) / 100;
    teams[param_1].mechanics.capacity =
        teams[param_1].mechanics.available;
    pp = FUN_00441650(param_1);
    if ((pp < 0) || (pp >= 0x20)) {
        pp = 0;
    }
    for (mm = 0, jj = 0; jj < 5; jj = jj + 1) {
        mm = mm + (int)*(short *)(&DAT_006b3d4c + pp * 0x4c + jj * 2) *
            (jj + 1) * 0x14;
    }
    if (teams[param_1].facility_state[0] == 2) {
        mm = mm * 3;
        mm = mm >> 1;
    }
    teams[param_1].design.output =
        (teams[param_1].line_share[0].overall * mm) / 100;
    teams[param_1].design.available =
        ((100 - teams[param_1].line_share[0].overall) * mm) / 100;
    teams[param_1].design.capacity =
        teams[param_1].design.available;
    pp = FUN_004416b0(param_1);
    if ((pp < 0) || (pp >= 0x20)) {
        pp = 0;
    }
    for (mm = 0, jj = 0; jj < 5; jj = jj + 1) {
        mm = mm + (int)*(short *)(&DAT_006ac4fc + pp * 0x4c + jj * 2) *
            (jj + 1) * 0x14;
    }
    if (teams[param_1].facility_state[1] == 2) {
        mm = mm * 3;
        mm = mm >> 1;
    }
    if (FUN_004d14f0(param_1) != 0) {
        mm = mm * 0x6e;
        mm = mm / 100;
    }
    teams[param_1].engineering.output =
        (teams[param_1].line_share[1].overall * mm) / 100;
    teams[param_1].engineering.available =
        ((100 - teams[param_1].line_share[1].overall) * mm) / 100;
    teams[param_1].engineering.capacity =
        teams[param_1].engineering.available;
    teams[param_1].field_626 = 0;
    teams[param_1].field_627 = 0;
    teams[param_1].field_628 = 0;
}
