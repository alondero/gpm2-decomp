// MATCH: exact
// Oracle function at virtual address 0x0051ed70.

#include "car.h"
#include "driver.h"

extern unsigned char car_incident;
int FUN_005126f0(int param_1, unsigned int param_2, unsigned int param_3, int param_4);
int rand();

void FUN_0051ed70(int param_1, int param_2)
{
    if ((char)drivers[cars[param_2].driver].experience + 2 < (rand() * 7) / 0x7fff) {
        cars[param_2].state = 0x80;
        cars[param_2].spin_ticks = 0;
        cars[param_2].lane_offset =
            cars[param_2].heading;
        (&car_incident)[param_2] = ((rand() * 3) / 0x7fff) + '\n';
        FUN_005126f0(param_2, param_2, 0x67, 0);
        if ((rand() * 2) / 0x7fff == 0) {
            cars[param_1].spin_ticks = 0;
            cars[param_1].state = 0x80;
            cars[param_1].lane_offset =
                cars[param_1].heading;
            (&car_incident)[param_1] = ((rand() * 3) / 0x7fff) + '\n';
            FUN_005126f0(param_1, param_1, 0x67, 0);
        }
    }
}
