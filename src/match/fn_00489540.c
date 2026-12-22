// MATCH: exact
// Oracle function at virtual address 0x00489540.

#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

unsigned int FUN_00489540(int param_1)
{
    if (!((((((teams[cars[param_1].team].absent == 0) &&
        (teams[cars[param_1].team].control != 2)) &&
        (cars[param_1].driver != -1)) &&
        ((((cars[param_1].seat != 2 ||
        (cars[param_1 - 2].status >= 8)) ||
        (cars[param_1 - 1].status >= 8)) &&
        (((char)drivers[cars[param_1].driver].absence_races == 0 &&
        (chassis[cars[param_1].team][(unsigned int)cars[param_1].seat].season_built != -1)))))) &&
        (chassis[cars[param_1].team][(unsigned int)cars[param_1].seat].engine_fitted != 0)))) {
        return 0;
    } else {
        return 1;
    }
}
