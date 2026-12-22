// MATCH: exact
// Oracle function at virtual address 0x00430cf0.

#include "driver.h"
#include "team.h"

extern unsigned char DAT_0069eb6d;
extern unsigned char DAT_0069ebcc;
extern unsigned char DAT_0069ebdf;
extern unsigned char DAT_0069ebf2;
extern unsigned char DAT_0069ed1e;
extern unsigned char DAT_0069f2b2;
extern unsigned char DAT_0069f2b3;
extern unsigned char DAT_0069f2b4;
extern unsigned char DAT_0069f624;
extern unsigned char DAT_0069f626;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_00715f80;
int FUN_00430f10(void);
int FUN_00474f00(unsigned int param_1);
unsigned char * FUN_004c9950(int param_1, int param_2);
int memset();

void FUN_00430cf0(void)
{
    int local_c;
    int local_8;

    for (local_8 = 0; local_8 < 0xe; local_8 = local_8 + 1) {
        teams[local_8].enquiries = 0;
        teams[local_8].offences = 0;
        teams[local_8].sponsor_count = 0;
        for (local_c = 0; local_c < 0x13; local_c = local_c + 1) {
            teams[local_8].part_allocation[local_c] = 0;
            teams[local_8].part_facility_hired[local_c] = 0;
            if (teams[local_8].part_stage[local_c] == teams[local_8].part_stages_needed[local_c]) {
                if ((&DAT_00715f80)[local_c] - 1 == FUN_004c9950(local_8, local_c)) {
                }
                else {
                    teams[local_8].part_stage[local_c] = 0;
                }
            }
        }
        FUN_00474f00(local_8);
        teams[local_8].season_wins = 0;
        teams[local_8].season_seconds = 0;
        teams[local_8].season_thirds = 0;
    }
    FUN_00430f10();
    for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
        memset(drivers[local_8].result, -1, 0x11);
    }
}
