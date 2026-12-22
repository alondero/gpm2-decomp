// MATCH: exact
// Oracle function at virtual address 0x00510680.

#include "result.h"
#include "car.h"

extern int unused_0;
extern int DAT_00638ba8;
extern unsigned char roll_length;
extern char DAT_00651250[];
extern char DAT_00651252[];
extern char DAT_00651254[];
extern char DAT_00651256[];
extern char DAT_00651258[];
extern short first_finisher;
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern char DAT_0066dc46[];
extern char DAT_0066dc48[];
extern char DAT_0066dc4a[];
extern char DAT_0066dc4c[];
extern int time_per_point;
extern char DAT_0069cbb0[];
extern int distance_ahead();
extern int add_race_time();

void FUN_00510680(void)
{
    int i;
    int the_car;
    int car;
    int local_1fc_l;
    int local_1f8_a;
    char local_1f4_a[4];
    char local_1f0[152];
    int count;
    char local_154[4];
    char local_150_l[152];
    int car_2;
    int local_b4_h;
    int local_b0_h;
    int local_ac_g;
    int local_a8_h;
    int local_a4_h;
    char local_a0_h[4];
    char local_9c_p[152];
    int local_4_l;

    car = 0;
    local_a4_h = 0;
    count = 0;
    for (car = 0; car < 0x27; car++) {
        *(int *)(local_1f4_a + car * 4) = car;
        if (!(cars[car].status == 5 || cars[car].status == 0x19 ? 1 : 0)) {
            *(int *)(local_154 + car * 4) = -3;
            *(int *)(local_a0_h + car * 4) = -3;
        }
        else {
            count++;
            *(int *)(local_154 + car * 4) = race_times[(&car)[0]].minutes * 0x1770 + race_times[car].seconds * 0x64 + *(short *)(DAT_00651256 + car * 0xe) * 0x57e40 + ((short (*)[7])DAT_0065125c)[car][0] / 0x64;
            *(int *)(local_a0_h + car * 4) = race_times[car].laps;
        }
    }
    for (car = 0; car < 0x26; car++) {
        for (i = 0; i < 0x26; i++) {
            if (*(int *)(local_9c_p + i * 4) > *(int *)(local_a0_h + i * 4)) {
                local_1fc_l = *(int *)(local_150_l + i * 4);
                *(int *)(local_150_l + i * 4) = *(int *)(local_154 + i * 4);
                *(int *)(local_154 + i * 4) = local_1fc_l;
                local_b0_h = *(int *)(local_9c_p + i * 4);
                *(int *)(local_9c_p + i * 4) = *(int *)(local_a0_h + i * 4);
                *(int *)(local_a0_h + i * 4) = local_b0_h;
                local_b0_h = *(int *)(local_1f0 + i * 4);
                *(int *)(local_1f0 + i * 4) = *(int *)(local_1f4_a + i * 4);
                *(int *)(local_1f4_a + i * 4) = local_b0_h;
                continue;
            }
            if (*(int *)(local_9c_p + i * 4) == *(int *)(local_a0_h + i * 4) && *(int *)(local_150_l + i * 4) < *(int *)(local_154 + i * 4)) {
                local_1fc_l = *(int *)(local_150_l + i * 4);
                *(int *)(local_150_l + i * 4) = *(int *)(local_154 + i * 4);
                *(int *)(local_154 + i * 4) = local_1fc_l;
                local_b0_h = *(int *)(local_9c_p + i * 4);
                *(int *)(local_9c_p + i * 4) = *(int *)(local_a0_h + i * 4);
                *(int *)(local_a0_h + i * 4) = local_b0_h;
                local_b0_h = *(int *)(local_1f0 + i * 4);
                *(int *)(local_1f0 + i * 4) = *(int *)(local_1f4_a + i * 4);
                *(int *)(local_1f4_a + i * 4) = local_b0_h;
                continue;
            }
        }
    }
    local_a8_h = race_times[(&first_finisher)[0]].minutes * 0x1770 + race_times[first_finisher].seconds * 0x64 + *(short *)(DAT_00651256 + first_finisher * 0xe) * 0x57e40 + ((short (*)[7])DAT_0065125c)[first_finisher][0] / 0x64;
    roll_length = (char)count;
    for (the_car = 0; the_car < 0x27; the_car++) {
        cars[the_car].position = 0x1a;
    }
    for (the_car = 0; roll_length > the_car; the_car++) {
        car_2 = *(int *)(local_1f4_a + the_car * 4);
        cars[car_2].position = the_car;
        race_times[car_2].driver = cars[car_2].driver;
        race_times[car_2].team = cars[car_2].team;
        if (race_times[first_finisher].laps - 1 <= race_times[car_2].laps && the_car != 0) {
            local_b4_h = distance_ahead(car_2, first_finisher) * time_per_point;
            *(unsigned int *)&local_b4_h >>= 1;
            local_1f8_a = (unsigned int)local_b4_h / 0x8ca0;
            local_b4_h -= local_1f8_a * 0x8ca0;
            local_4_l = (unsigned int)local_b4_h / 0x258;
            local_b4_h -= local_4_l * 0x258;
            local_ac_g = local_b4_h;
            race_times[car_2].fraction = race_times[first_finisher].fraction;
            race_times[car_2].seconds = race_times[first_finisher].seconds;
            race_times[car_2].minutes = race_times[first_finisher].minutes;
            race_times[car_2].hours = race_times[first_finisher].hours;
            race_times[car_2].fraction = race_times[car_2].fraction + local_ac_g;
            if (race_times[car_2].fraction >= 0x3e8) {
                race_times[car_2].fraction = race_times[car_2].fraction - 0x3e8;
                (race_times[car_2].seconds)++;
            }
            race_times[car_2].seconds = race_times[car_2].seconds + local_4_l;
            if (race_times[car_2].seconds >= 0x3c) {
                race_times[car_2].seconds = race_times[car_2].seconds - 0x3c;
                (race_times[car_2].minutes)++;
            }
            race_times[car_2].minutes = race_times[car_2].minutes + local_1f8_a;
            if (race_times[car_2].minutes >= 0x3c) {
                race_times[car_2].minutes = race_times[car_2].minutes - 0x3c;
                (race_times[car_2].hours)++;
            }
            cars[car_2].race_hours = race_times[car_2].hours;
            race_results[the_car].hours = cars[car_2].race_hours;
            cars[car_2].race_minutes = race_times[car_2].minutes;
            race_results[the_car].minutes = cars[car_2].race_minutes;
            cars[car_2].race_seconds = race_times[car_2].seconds;
            race_results[the_car].seconds = cars[car_2].race_seconds;
            cars[car_2].race_fraction = race_times[car_2].fraction;
            race_results[the_car].fraction = cars[car_2].race_fraction;
        }
        add_race_time((int)DAT_0069cbb0, car_2, cars[car_2].race_hours, cars[car_2].race_minutes, cars[car_2].race_seconds, cars[car_2].race_fraction, cars[car_2].lap);
    }
}
