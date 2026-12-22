// MATCH: exact
// Oracle function at virtual address 0x0050ffe0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "result.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_0;
extern unsigned char DAT_00651254;
extern unsigned char DAT_00651256;
extern unsigned char DAT_00651258;
extern unsigned char DAT_0065125a;
extern unsigned char DAT_0065125c;
int add_result(int times, int car, int race_hours, int race_minutes, int race_seconds, int race_fraction, int lap);

void end_race_at_two_hours(void)
{
    int kk;
    int other_car;
    int e;
    int car_6;
    int tt;
    int count_9;
    int ww[39];
    int gg[39];
    int car_3;
    int mm[3];
    int pp[39];

    count_9 = 0;
    for (car_6 = 0; car_6 < 0x27; car_6 = car_6 + 1) {
        ww[car_6] = car_6;
        if ((cars[car_6].status == 5) ||
            (cars[car_6].status == 25)) {
            kk = 1;
        }
        else {
            kk = 0;
        }
        if (!kk) {
            gg[car_6] = -3;
            pp[car_6] = -3;
        }
        else {
            count_9 = count_9 + 1;
            gg[car_6] =
                (0 + (*(short *)(&DAT_0065125a + car_6 * 0xe) * 1)) * 100 +
                (0 + (*(short *)(&DAT_00651256 + car_6 * 0xe) * 1)) * 360000 +
                (int)(race_times[car_6].fraction * 1) / 100 +
                race_times[car_6].minutes * 6000;
            gg[car_6] =
                gg[car_6] + cars[car_6].position * 20000;
            pp[car_6] = (int)race_times[car_6].laps;
        }
    }
    for (car_6 = 0; car_6 < 0x26; car_6 = car_6 + 1) {
        for (e = 0; e < 0x26; e = e + 1) {
            if (pp[e + 1] > pp[e]) {
                tt = gg[e + 1];
                gg[e + 1] = gg[e];
                gg[e] = tt;
                car_3 = pp[e + 1];
                pp[e + 1] = pp[e];
                pp[e] = car_3;
                car_3 = ww[e + 1];
                ww[e + 1] = ww[e];
                ww[e] = car_3;
                continue;
            }
            if ((pp[e + 1] == pp[e]) &&
                (gg[e + 1] < (gg[e] + 0))) {
                tt = gg[e + 1];
                gg[e + 1] = gg[e];
                gg[e] = tt;
                car_3 = pp[e + 1];
                pp[e + 1] = pp[e];
                pp[e] = car_3;
                car_3 = ww[e + 1];
                ww[e + 1] = ww[e];
                ww[e] = car_3;
                continue;
            }
        }
    }
    car_3 = ww[0];
    cars[car_3].race_hours = 2;
    cars[car_3].race_minutes = 0;
    cars[car_3].race_seconds = 0;
    cars[car_3].race_fraction = 0;
    for (car_6 = 0; car_6 < count_9; car_6 = car_6 + 1) {
        other_car = ww[car_6];
        if ((car_6 != 0) &&
            (cars[other_car].lap ==
            cars[car_3].lap)) {
            cars[other_car].race_hours = 2;
            cars[other_car].race_minutes = 0;
            cars[other_car].race_seconds = 0;
            cars[other_car].race_fraction = 0;
        }
        add_result(&race_finishers[0], other_car, (int)cars[other_car].race_hours,
            (int)cars[other_car].race_minutes,
            (int)cars[other_car].race_seconds,
            (int)cars[other_car].race_fraction,
            cars[other_car].lap);
    }
}
