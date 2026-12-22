// MATCH: exact
// Oracle function at virtual address 0x004a8310.

#include "result.h"
#include "car.h"

extern unsigned int network_mode;
extern unsigned short DAT_00645fe4;
extern unsigned char DAT_006b3380;
unsigned int FUN_00522c70(int param_1);

void FUN_004a8310(void)
{
    int car;
    int local_8;

    car = 0;
    if (network_mode != 0) {
        local_8 = 0x200;
    }
    else {
        local_8 = 0;
    }
    for (car = 0; car < 0x1a; car = car + 1) {
        cars[car].flags = local_8;
    }
    if (network_mode != 0) {
        DAT_00645fe4 = 0;
    }
    FUN_00522c70(&race_finishers[0]);
    FUN_00522c70(&qualifying_times[0]);
    FUN_00522c70(&DAT_006b3380);
}
