// MATCH: exact
// Oracle function at virtual address 0x00511840.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"
#include "driver.h"

extern int unused_0;
extern int DAT_00638ba8;
extern short DAT_00645d00;
int FUN_0049d630(void);

void FUN_00511840(unsigned int param_1, int param_2)
{
    unsigned char *pbVar1;
    int iVar2;
    int local_c;

    pbVar1 = (unsigned char *)((int)&cars[DAT_00645d00].pit_wish);
    iVar2 = 0;
    if (param_2 < 0) {
        param_2 = 0;
    }
    *(short *)(DAT_00645d00 * 0x606 + param_1 * 2 - -0x6e + DAT_00638ba8) = (short)param_2;
    if (*pbVar1 != 100) {
        local_c = (int)cars[DAT_00645d00].field_06e;
        if (local_c < cars[DAT_00645d00].field_070) {
            local_c = (int)cars[DAT_00645d00].field_070;
        }
        if (local_c < cars[DAT_00645d00].field_072) {
            local_c = (int)cars[DAT_00645d00].field_072;
        }
        iVar2 = (int)(char)drivers[cars[DAT_00645d00].driver].experience < (int)(char)drivers[cars[DAT_00645d00].driver].quickness ? (int)(char)drivers[cars[DAT_00645d00].driver].experience : (int)(char)drivers[cars[DAT_00645d00].driver].quickness;
        iVar2 = iVar2 * 3;
        iVar2 = iVar2 + 0x17;
        if ((iVar2 < local_c) && ((int)(unsigned int)*pbVar1 < iVar2)) {
            *pbVar1 = local_c - iVar2;
        }
    }
    FUN_0049d630((int)DAT_00645d00);
}
