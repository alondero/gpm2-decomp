// MATCH: exact
// Oracle function at virtual address 0x004aae80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "result.h"
#include "car.h"

#pragma pack(push, 1)
typedef struct { unsigned char b[26]; } _copy_26;
#pragma pack(pop)
extern char DAT_006b1cb0;
extern short qualifying_count;
unsigned int * slowest_allowed_time(unsigned int *result);
unsigned int time_is_longer(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);

void remove_failed_qualifiers(void)
{
    struct {
        unsigned char ec[28];
        int d0;
        int i;
        int arr[39];
        unsigned int a2c[2];
        short s24;
        short s22;
        short s20;
        unsigned char pad[12];
        int local_10;
        int car;
        int count;
    } f;

    *(_copy_26 *)(f.a2c) = *(_copy_26 *)((unsigned int *)slowest_allowed_time(f.ec));
    f.local_10 = (int)qualifying_count;
    f.count = 0;
    for (f.d0 = 0; 0 + (int)qualifying_count > f.d0; f.d0++) {
        if (time_is_longer(0, (int)qualifying_times[f.d0].minutes,
            (int)qualifying_times[f.d0].seconds,
            (int)qualifying_times[f.d0].fraction, 0, (int)f.s24, (int)f.s22,
            (int)f.s20) != 0) {
            f.count++;
        }
    }
    if (3 < f.count) {
        for (f.d0 = 0; f.d0 < f.count; f.d0++) {
            f.arr[f.d0 + 3] = f.local_10 - (f.count - f.d0);
        }
        f.arr[0] = f.local_10 - 3;
        f.arr[1] = f.local_10 - 2;
        f.arr[2] = f.local_10 - 1;
    }
    else {
        for (f.d0 = 0; f.d0 < f.count; f.d0++) {
            f.arr[f.d0] = f.local_10 - (f.count - f.d0);
        }
    }
    for (f.i = 0; f.i + 0 < f.count; f.i++) {
        f.d0 = f.arr[f.i];
        f.car = (int)qualifying_times[f.d0].car;
        if (f.i < 3) {
            (qualifying_count)--;
            *(unsigned short *)(&DAT_006b1cb0 + f.d0 * 0x1a) = 0;
            cars[f.car].status =
                cars[f.car].status + 20;
        }
    }
}
