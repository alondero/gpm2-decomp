// MATCH: exact
// Oracle function at virtual address 0x004c1130.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"
#include "team.h"

extern int unused_0;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006b3d4c;
int find_designer(int param_1);
int find_engineer(int param_1);
int find_mechanic(int param_1);
int FUN_004c1580(int param_1);
unsigned int FUN_004d14f0(int param_1);

void FUN_004c1130(unsigned int param_1)
{
    int pp;
    int mm;
    int jj;

    pp = find_mechanic(param_1);
    jj = 0;
    mm = FUN_004c1580(pp);
    teams[param_1].mechanics.output =
        (teams[param_1].line_share[2].overall * mm) / 100;
    teams[param_1].mechanics.available =
        ((100 - teams[param_1].line_share[2].overall) * mm) / 100;
    teams[param_1].mechanics.capacity =
        teams[param_1].mechanics.available;
    pp = find_designer(param_1);
    if ((pp < 0) || (pp >= 0x20)) {
        pp = 0;
    }
    for (mm = 0, jj = 0; jj < 5; jj = jj + 1) {
        mm = mm + (int)designers[pp].assistants[jj] *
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
    pp = find_engineer(param_1);
    if ((pp < 0) || (pp >= 0x20)) {
        pp = 0;
    }
    for (mm = 0, jj = 0; jj < 5; jj = jj + 1) {
        mm = mm + (int)engineers[pp].assistants[jj] *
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
