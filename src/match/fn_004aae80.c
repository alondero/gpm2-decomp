// MATCH: exact
// Oracle function at virtual address 0x004aae80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "result.h"
#include "car.h"

#pragma pack(push, 1)
typedef struct { unsigned char b[26]; } _copy_26;
#pragma pack(pop)
unsigned int * slowest_allowed_time(unsigned int *result);
unsigned int time_is_longer(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);

void remove_failed_qualifiers(void)
{
    unsigned char ec_7[28];
    char unused_4[10];
    int qualifying_count_a;
    int the_arr[39];
    struct {
        short s24;
        short s22;
    } this_record;
    unsigned int the_a2c[2];
    short the_s20;
    int this_count;
    int the_car;
    int n;
    int d0_9;

    *(_copy_26 *)(the_a2c) = *(_copy_26 *)((unsigned int *)slowest_allowed_time(ec_7));
    qualifying_count_a = qualifying_times.count;
    this_count = 0;
    for (d0_9 = 0; 0 + qualifying_times.count > d0_9; d0_9++) {
        if (time_is_longer(0, (int)qualifying_times.rows[d0_9].minutes,
            (int)qualifying_times.rows[d0_9].seconds,
            (int)qualifying_times.rows[d0_9].fraction, 0, (int)this_record.s24, (int)this_record.s22,
            (int)the_s20) != 0) {
            this_count++;
        }
    }
    if (3 < this_count) {
        for (d0_9 = 0; d0_9 < this_count; d0_9++) {
            the_arr[d0_9 + 3] = qualifying_count_a - (this_count - d0_9);
        }
        the_arr[0] = qualifying_count_a - 3;
        the_arr[1] = qualifying_count_a - 2;
        the_arr[2] = qualifying_count_a - 1;
    }
    else {
        for (d0_9 = 0; d0_9 < this_count; d0_9++) {
            the_arr[d0_9] = qualifying_count_a - (this_count - d0_9);
        }
    }
    for (n = 0; n < this_count; n++) {
        d0_9 = the_arr[n];
        the_car = (int)qualifying_times.rows[d0_9].car;
        if (n < 3) {
            qualifying_times.count--;
            qualifying_times.rows[d0_9].field_10 = 0;
            cars[the_car].status =
                cars[the_car].status + 20;
        }
    }
}
