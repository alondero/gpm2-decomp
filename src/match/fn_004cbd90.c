// MATCH: exact
// Oracle function at virtual address 0x004cbd90.

#include "team.h"

extern unsigned char races_in_season;
extern unsigned char DAT_0069df02;
extern short race_index;
extern unsigned char season_number;
int FUN_004c3c40(unsigned char param_1, unsigned char param_2, unsigned char param_3);
unsigned int FUN_004de2e0(int param_1, unsigned int param_2, unsigned short param_3);
int FUN_004f0da0(unsigned char param_1);
int FUN_004f1c20(unsigned char param_1);
int FUN_004f1f20(int param_1);

void FUN_004cbd90(int param_1)
{
    --teams[param_1].fuel_races_left;
    if (teams[param_1].fuel_races_left == 0) {
        if (teams[param_1].control == 1) {
            FUN_004de2e0(param_1, 0, 0xe, 4, teams[param_1].fuel_supplier, 0xffffffff);
            if ((season_number != 9) || (race_index + 1 < (int)(unsigned int)(&races_in_season)[0])) {
                FUN_004c3c40(0x12, param_1, 1, 0xffffffff);
            }
            teams[param_1].fuel_supplier = 5;
        }
        else if (teams[param_1].control == 0) {
            teams[param_1].fuel_supplier =
                (&DAT_0069df02)[(unsigned int)teams[param_1].engine * 0x20];
            teams[param_1].fuel_races = FUN_004f1c20(teams[param_1].fuel_supplier);
            teams[param_1].fuel_races_left = teams[param_1].fuel_races;
        }
    }
    --teams[param_1].tyre_races_left;
    if (teams[param_1].tyre_races_left == 0) {
        if (teams[param_1].control == 1) {
            FUN_004de2e0(param_1, 0, 0xe, 1, teams[param_1].tyre_supplier, 0xffffffff);
            if ((season_number != 9) || (race_index + 1 < (int)(unsigned int)(&races_in_season)[0])) {
                FUN_004c3c40(0x16, param_1, 1, 0xffffffff);
            }
            teams[param_1].tyre_supplier = 5;
        }
        else if (teams[param_1].control == 0) {
            teams[param_1].tyre_supplier =
                (char)((int)(unsigned int)teams[param_1].quality >> 1);
            teams[param_1].tyre_races = FUN_004f0da0(teams[param_1].tyre_supplier);
            teams[param_1].tyre_races_left = teams[param_1].tyre_races;
        }
    }
    --teams[param_1].parts_races_left;
    if (teams[param_1].parts_races_left == 0) {
        if (teams[param_1].control == 1) {
            FUN_004de2e0(param_1, 0, 0xe, 0, teams[param_1].parts_supplier, 0xffffffff);
            if ((season_number != 9) || (race_index + 1 < (int)(unsigned int)(&races_in_season)[0])) {
                FUN_004c3c40(0x23, param_1, 1, 0xffffffff);
            }
            teams[param_1].parts_supplier = 5;
        }
        else if (teams[param_1].control == 0) {
            teams[param_1].parts_supplier =
                (char)((int)(unsigned int)teams[param_1].quality >> 1);
            teams[param_1].parts_races = FUN_004f1f20(teams[param_1].parts_supplier);
            teams[param_1].parts_races_left = teams[param_1].parts_races;
        }
    }
    --teams[param_1].security_races_left;
    if (teams[param_1].security_races_left == 0) {
        if (teams[param_1].control == 1) {
            FUN_004de2e0(param_1, 0, 8, 0, teams[param_1].security_adviser, 0xffffffff);
            if ((season_number != 9) || (race_index + 1 < (int)(unsigned int)(&races_in_season)[0])) {
                FUN_004c3c40(0x24, param_1, 1, 0xffffffff);
            }
            teams[param_1].security_adviser = 5;
        }
        else if (teams[param_1].control == 0) {
            teams[param_1].security_adviser =
                (char)((int)(unsigned int)teams[param_1].quality >> 1);
            teams[param_1].security_races = 0x10;
            teams[param_1].security_races_left = teams[param_1].security_races;
        }
    }
}
