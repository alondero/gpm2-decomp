// MATCH: exact
// Oracle function at virtual address 0x004a7e80.

#include "chassis.h"
#include "team.h"

extern unsigned char season_number;
extern char s_cars_carovr_d_pcx_00718ba8[];
extern char s_cars_scars_d_pcx_00718bbc[];
int load_backdrop(char *param_1, unsigned int param_2);
int FUN_00479d40(unsigned int param_1, unsigned int param_2, int param_3);
int sprintf();

void FUN_004a7e80(int param_1, int param_2, int param_3, unsigned int param_4)
{
    char local_38 [52];

    if (param_4 != 0) {
        param_4 = 0x7fff;
    }
    sprintf(local_38, s_cars_carovr_d_pcx_00718ba8, (unsigned int)teams[param_1].livery);
    if (param_3 == 0) {
        load_backdrop(local_38, 0x34);
    }
    else if (param_3 == 1) {
        load_backdrop(local_38, 0x35);
    }
    else if (param_3 == 2) {
        load_backdrop(local_38, 0x74);
    }
    if (((param_4 & 2) != 0) &&
        (chassis[param_1][param_2].season_built < (short)(unsigned short)season_number)) {
        sprintf(local_38, s_cars_scars_d_pcx_00718bbc, (unsigned int)teams[param_1].livery);
        if (param_3 == 0) {
            load_backdrop(local_38, 0x34);
        }
        else if (param_3 == 1) {
            load_backdrop(local_38, 0x35);
        }
        else if (param_3 == 2) {
            load_backdrop(local_38, 0x74);
        }
    }
    if ((param_4 & 1) != 0) {
        FUN_00479d40(param_1, param_3, 0);
    }
}
