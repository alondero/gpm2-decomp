// MATCH: exact
// Oracle function at virtual address 0x0043cad0.

#include "team.h"

extern unsigned char DAT_005c80e0;
unsigned int FUN_004de2e0(int param_1, unsigned int param_2, unsigned short param_3);
int rand();

void FUN_0043cad0(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        if (teams[local_8].control == 1) {
            teams[local_8].security_adviser = 5;
            teams[local_8].parts_supplier = 5;
            teams[local_8].field_015 = 5;
            teams[local_8].tyre_supplier = 5;
            teams[local_8].fuel_supplier = 5;
            *(unsigned short *)(&DAT_005c80e0 + local_8 * 2) = 0;
            if (teams[local_8].difficulty != 0) {
                FUN_004de2e0(local_8, 0, 0xe, 4, (rand() * 5) / 0x7fff, -1);
                FUN_004de2e0(local_8, 0, 0xe, 1, (rand() * 5) / 0x7fff, -1);
                FUN_004de2e0(local_8, 0, 0xe, 0, (rand() * 5) / 0x7fff, -1);
                FUN_004de2e0(local_8, 0, 8, 0, (rand() * 5) / 0x7fff, -1);
            }
        }
    }
}
