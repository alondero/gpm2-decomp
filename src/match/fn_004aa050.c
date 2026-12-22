// MATCH: exact
// Oracle function at virtual address 0x004aa050.

#include "car.h"

extern unsigned short DAT_0061b262;
extern char DAT_0066dc37;
extern int DAT_00717610;
int FUN_004aa140(void);

void FUN_004aa050(void)
{
    int local_8;

    local_8 = 0;
    if (DAT_00717610 != 0) {
        DAT_0066dc37++;

        for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
            if ((cars[local_8].best_minutes == 9999) &&
                (cars[local_8].status < 8)) {
                cars[local_8].status =
                    cars[local_8].status + 20;
            }
        }
        DAT_0061b262 = 6;
        FUN_004aa140();
    }
}
