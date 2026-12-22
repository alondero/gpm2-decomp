// MATCH: exact
// Oracle function at virtual address 0x00455c60.

#include "chassis.h"

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;

void FUN_00455c60(void)
{
    int divisor;
    int index;

    index = 0;
    divisor = 100 / (chassis[DAT_0069c994][DAT_0069c998].gears - 1);
    for (; index < chassis[DAT_0069c994][DAT_0069c998].gears;
        index = index + 1) {
        chassis[DAT_0069c994][DAT_0069c998].gear_ratio[(&index)[0]] =
            (index + 1) * divisor;
    }
    if (chassis[DAT_0069c994][DAT_0069c998].gears == 7) {
        chassis[DAT_0069c994][DAT_0069c998].gear_ratio[3] = 0x43;
        chassis[DAT_0069c994][DAT_0069c998].gear_ratio[4] = 0x53;
        chassis[DAT_0069c994][DAT_0069c998].gear_ratio[5] = 0x61;
    }
}
