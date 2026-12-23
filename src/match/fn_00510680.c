// MATCH: exact
// Oracle function at virtual address 0x00510680.

#include "result.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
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
    int swap;
    int the_minutes;
    int the_order[39];
    int count;
    int total_times_5[39];
    int car_2;
    int this_time_behind;
    int swap_a;
    int fraction_5;
    int unread_h;
    int unread_8;
    int the_car_laps[39];
    int extra_seconds_4;

    car = 0;
    unread_8 = 0;
    count = 0;
    for (car = 0; car < 0x27; car++) {
        the_order[car] = car;
        if (!(cars[car].status == 5 || cars[car].status == 0x19 ? 1 : 0)) {
            total_times_5[car] = -3;
            the_car_laps[car] = -3;
        }
        else {
            count++;
            total_times_5[car] = (race_times[car].minutes + 0) * 0x1770 + (race_times[car].seconds + 0) * 0x64 + race_times[car].hours * 0x57e40 + race_times[car].fraction / 0x64;
            the_car_laps[car] = race_times[car].laps;
        }
    }
    for (car = 0; car < 0x26; car++) {
        for (i = 0; i < 0x26; i++) {
            if (the_car_laps[i + 1] > the_car_laps[i]) {
                swap = total_times_5[i + 1];
                total_times_5[i + 1] = total_times_5[i];
                total_times_5[i] = swap;
                swap_a = the_car_laps[i + 1];
                the_car_laps[i + 1] = the_car_laps[i];
                the_car_laps[i] = swap_a;
                swap_a = the_order[i + 1];
                the_order[i + 1] = the_order[i];
                the_order[i] = swap_a;
                continue;
            }
            if (the_car_laps[i + 1] == the_car_laps[i] && total_times_5[i + 1] < total_times_5[i]) {
                swap = total_times_5[i + 1];
                total_times_5[i + 1] = total_times_5[i];
                total_times_5[i] = swap;
                swap_a = the_car_laps[i + 1];
                the_car_laps[i + 1] = the_car_laps[i];
                the_car_laps[i] = swap_a;
                swap_a = the_order[i + 1];
                the_order[i + 1] = the_order[i];
                the_order[i] = swap_a;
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
        car_2 = the_order[the_car];
        cars[car_2].position = the_car;
        race_times[car_2].driver = cars[car_2].driver;
        race_times[car_2].team = cars[car_2].team;
        if (race_times[first_finisher].laps - 1 <= race_times[car_2].laps && the_car != 0) {
            this_time_behind = distance_ahead(car_2, first_finisher) * time_per_point;
            *(unsigned int *)&this_time_behind >>= 1;
            the_minutes = (unsigned int)this_time_behind / 0x8ca0;
            this_time_behind -= the_minutes * 0x8ca0;
            extra_seconds_4 = (unsigned int)this_time_behind / 0x258;
            this_time_behind -= extra_seconds_4 * 0x258;
            fraction_5 = this_time_behind;
            race_times[car_2].fraction = race_times[first_finisher].fraction;
            race_times[car_2].seconds = race_times[first_finisher].seconds;
            race_times[car_2].minutes = race_times[first_finisher].minutes;
            race_times[car_2].hours = race_times[first_finisher].hours;
            race_times[car_2].fraction = race_times[car_2].fraction + fraction_5;
            if (race_times[car_2].fraction >= 0x3e8) {
                race_times[car_2].fraction = race_times[car_2].fraction - 0x3e8;
                race_times[car_2].seconds++;
            }
            race_times[car_2].seconds = race_times[car_2].seconds + extra_seconds_4;
            if (race_times[car_2].seconds >= 0x3c) {
                race_times[car_2].seconds = race_times[car_2].seconds - 0x3c;
                race_times[car_2].minutes++;
            }
            race_times[car_2].minutes = race_times[car_2].minutes + the_minutes;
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
