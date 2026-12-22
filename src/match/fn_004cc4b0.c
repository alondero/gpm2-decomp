// MATCH: exact
// Oracle function at virtual address 0x004cc4b0.

#include "driver.h"
#include "team.h"

int FUN_0042ae40(int param_1, int param_2);
unsigned int FUN_0042ae80(int param_1, int param_2);
unsigned char * FUN_0042aef0(int param_1, int param_2);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_004cc8c0(int param_1, int param_2);

void FUN_004cc4b0(void)
{
    struct frame {
        int local_28c;
        unsigned int auStack_288 [78];
        int local_150;
        int local_14c;
        int local_148;
        unsigned int auStack_144 [78];
        int local_c;
        int local_8;
    } f;

    f.local_c = 0;
    f.local_148 = 0;
    for (f.local_c = 0; f.local_c < 0x4e; f.local_c = f.local_c + 1) {
        f.auStack_144[f.local_c] = 0;
        --drivers[f.local_c].contract_races_left;
        if (drivers[f.local_c].contract_races_left == 0) {
            f.auStack_288[f.local_c] = 1;
            drivers[f.local_c].team = 0xe;
        }
        else {
            f.auStack_288[f.local_c] = 0;
        }
    }
    for (f.local_28c = 0; f.local_28c < 0xd; f.local_28c = f.local_28c + 1) {
        if (teams[f.local_28c].control != 2) {
            for (f.local_148 = 0; f.local_148 < 3; f.local_148 = f.local_148 + 1) {
                if (FUN_0042ae40(f.local_28c, f.local_148) != 0) {
                    --teams[f.local_28c].contracts[f.local_148 + 4].field_32;
                }
            }
        }
    }
    for (f.local_28c = 0; f.local_28c < 0xd; f.local_28c = f.local_28c + 1) {
        if (teams[f.local_28c].control != 2) {
            for (f.local_148 = 0; f.local_148 < 3; f.local_148 = f.local_148 + 1) {
                f.local_150 = FUN_004417d0(f.local_28c, f.local_148);
                if (f.local_150 != 0) {
                    if (drivers[f.local_150 - 1].contract_races_left != 0) {
                        f.local_150 = 0;
                    }
                    else {
                    }
                }
                else {
                    f.local_150 = 1;
                }

                if ((f.local_150 != 0) && (FUN_0042ae40(f.local_28c, f.local_148) != 0)) {
                    f.local_14c = FUN_0042aef0(f.local_28c, f.local_148);
                    f.local_8 = FUN_0042ae80(f.local_28c, f.local_148);
                    if (drivers[f.local_8].team == 14) {
                        drivers[f.local_8].team = (unsigned char)f.local_28c;
                        drivers[f.local_8].seat = (unsigned char)f.local_148;
                        drivers[f.local_8].salary = *(unsigned int *)(f.local_14c + 2);
                        drivers[f.local_8].race_bonus = *(unsigned int *)(f.local_14c + 8);
                        drivers[f.local_8].championship_bonus = *(unsigned int *)(f.local_14c + 0xc);
                        drivers[f.local_8].contract_races = *(unsigned char *)(f.local_14c + 6);
                        drivers[f.local_8].contract_races_left = drivers[f.local_8].contract_races;
                        *(unsigned char *)(f.local_14c + 0x30) = 0;
                        goto inner_continue;
                    }
                }
            inner_continue:
                ;
            }
        }
    }
    FUN_004cc8c0(0, 0xc);
}
