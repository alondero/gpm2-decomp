// MATCH: exact
// Oracle function at virtual address 0x00510680.

#include "result.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern unsigned char roll_length;
extern short first_finisher;
extern int time_per_point;
extern int distance_ahead();
extern int add_race_time();

void sort_cars_by_race_time(void)
{
    int i;
    int the_car;
    int car;
    int local_1fc_l;
    int local_1f8_a;
    int local_1f4_a[1];
    int local_1f0[38];
    int count;
    int local_154[1];
    int local_150_l[38];
    int car_2;
    int local_b4_h;
    int local_b0_h;
    int local_ac_g;
    int unread_h;
    int unread_8;
    int local_a0_h[1];
    int local_9c_p[38];
    int local_4_l;

    car = 0;
    unread_8 = 0;
    count = 0;
    for (car = 0; car < 0x27; car++) {
        local_1f4_a[car] = car;
        if (!(cars[car].status == 5 || cars[car].status == 0x19 ? 1 : 0)) {
            local_154[car] = -3;
            local_a0_h[car] = -3;
        }
        else {
            count++;
            local_154[car] = (race_times[car].minutes + 0) * 0x1770 + (race_times[car].seconds + 0) * 0x64 + race_times[car].hours * 0x57e40 + race_times[car].fraction / 0x64;
            local_a0_h[car] = race_times[car].laps;
        }
    }
    for (car = 0; car < 0x26; car++) {
        for (i = 0; i < 0x26; i++) {
            if (local_9c_p[i] > local_a0_h[i]) {
                local_1fc_l = local_150_l[i];
                local_150_l[i] = local_154[i];
                local_154[i] = local_1fc_l;
                local_b0_h = local_9c_p[i];
                local_9c_p[i] = local_a0_h[i];
                local_a0_h[i] = local_b0_h;
                local_b0_h = local_1f0[i];
                local_1f0[i] = local_1f4_a[i];
                local_1f4_a[i] = local_b0_h;
                continue;
            }
            if (local_9c_p[i] == local_a0_h[i] && local_150_l[i] < local_154[i]) {
                local_1fc_l = local_150_l[i];
                local_150_l[i] = local_154[i];
                local_154[i] = local_1fc_l;
                local_b0_h = local_9c_p[i];
                local_9c_p[i] = local_a0_h[i];
                local_a0_h[i] = local_b0_h;
                local_b0_h = local_1f0[i];
                local_1f0[i] = local_1f4_a[i];
                local_1f4_a[i] = local_b0_h;
                continue;
            }
        }
    }
    unread_h = (race_times[first_finisher].minutes + 0) * 0x1770 + (race_times[first_finisher].seconds + 0) * 0x64 + race_times[first_finisher].hours * 0x57e40 + race_times[first_finisher].fraction / 0x64;
    roll_length = (char)count;
    for (the_car = 0; the_car < 0x27; the_car++) {
        cars[the_car].position = 0x1a;
    }
    for (the_car = 0; roll_length > the_car; the_car++) {
        car_2 = local_1f4_a[the_car];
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
                race_times[car_2].seconds++;
            }
            race_times[car_2].seconds = race_times[car_2].seconds + local_4_l;
            if (race_times[car_2].seconds >= 0x3c) {
                race_times[car_2].seconds = race_times[car_2].seconds - 0x3c;
                race_times[car_2].minutes++;
            }
            race_times[car_2].minutes = race_times[car_2].minutes + local_1f8_a;
            if (race_times[car_2].minutes >= 0x3c) {
                race_times[car_2].minutes = race_times[car_2].minutes - 0x3c;
                race_times[car_2].hours++;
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
        add_race_time((int)race_finishers, car_2, cars[car_2].race_hours, cars[car_2].race_minutes, cars[car_2].race_seconds, cars[car_2].race_fraction, cars[car_2].lap);
    }
}
