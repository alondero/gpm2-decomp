// MATCH: exact
// Oracle function at virtual address 0x004d0200.

#include "chassis.h"
#include "team.h"

extern unsigned char newest_legal_part;
int FUN_00430bb0(int param_1, int param_2);
unsigned char fitted_part(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);
unsigned char * newest_part(int param_1, int param_2);

void FUN_004d0200(int param_1, int param_2, int param_3)
{
    int pp;
    int mm;

    chassis[param_1][param_2].season_built = param_3;
    FUN_00430bb0(param_1, param_2);
    for (pp = 0; pp < 0x13; pp = pp + 1) {
        mm = newest_part(param_1, pp);
        mm = (unsigned int)teams[param_1].part_owned[pp][mm];
        if ((int)*(char *)((int)&newest_legal_part + pp) < mm) {
            mm = (unsigned int)*(char *)((int)&newest_legal_part + pp);
        }
        fitted_part(param_1, param_2, pp, mm, 1);
        chassis[param_1][param_2].condition[(&pp)[0]] = 100;
    }
}
