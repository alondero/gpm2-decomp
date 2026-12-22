// MATCH: exact
// Oracle function at virtual address 0x00511300.

#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern char target_weather;
extern unsigned char season_number;
extern char DAT_006b47ae[];
extern int part_can_fail();
extern double sqrt();

int race_strength(int car)
{
    int other_team;
    int local_8;
    int local_14;
    char local_9[4];
    int the_result;
    int local_13;
    int driver_2;
    int i;

    driver_2 = cars[car].driver;
    other_team = cars[car].team;
    the_result = 0;
    if (driver_2 == -1) {
        return 0;
    }
    the_result += (char)drivers[driver_2].quickness * 2;
    the_result += (char)drivers[driver_2].experience;
    the_result += (char)drivers[driver_2].stamina - 2;
    the_result += (char)drivers[driver_2].intelligence / 2;
    the_result += (char)drivers[driver_2].reliability / 2;
    if (target_weather >= 2) {
        the_result += (char)drivers[driver_2].wet_weather * 2;
    }
    *(double *)local_9 = (double)(9 - teams[other_team].quality);
    *(double *)local_9 = *(double *)local_9 * *(double *)local_9 * *(double *)local_9;
    *(double *)local_9 = sqrt(*(int *)local_9, local_13);
    the_result += (int)*(double *)local_9;
    if (chassis[other_team][cars[car].seat].season_built < season_number) {
        the_result -= 0x32;
    }
    if (teams[other_team].control == 1) {
        for (i = 0; i < 0x13; i++) {
            if (part_can_fail(other_team, car, i) != 0) {
                local_14 = ((short (*)[216])(DAT_006b47ae + car * 0x90 + i * 2))[other_team][0];
                if (local_14 < local_8) {
                    local_8 = local_14;
                }
            }
        }
        if (local_8 < 5) {
            the_result = 0;
        }
        else {
            if (local_8 < 0x28) {
                the_result -= 0x14;
            }
        }
    }
    if (the_result > 0x37) {
        the_result = 0x32;
    }
    return the_result;
}
