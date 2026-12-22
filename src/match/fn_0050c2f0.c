// MATCH: exact
// Oracle function at virtual address 0x0050c2f0.

#include "speed.h"
#include "car.h"

extern int unused_0;
extern short car_count;
extern unsigned char *DAT_00638ba8;
void work_out_performance();
void work_out_car_score();

void load_car_speeds(void)
{
    int the_team;
    int the_car;
    int i;
    int tt_2;

    the_car = 0;
    work_out_performance(1);
    for (; car_count > the_car; the_car++) {
        work_out_car_score(the_car);
        the_team = cars[the_car].team;
        tt_2 = DAT_00638ba8[the_car * 0x606 + 0x26];
        for (i = 0; i < 6; i++) {
            cars[the_car].corner_speed[i] =
                corner_speeds[the_team][tt_2].speed[i];
            cars[the_car].straight_speed[i] =
                straight_speeds[the_team][tt_2].speed[i];
        }
    }
}
