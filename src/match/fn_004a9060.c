// MATCH: exact
// Oracle function at virtual address 0x004a9060.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "result.h"
#include "car.h"

#pragma pack(push, 1)
typedef struct { unsigned char b[26]; } _copy_26;
#pragma pack(pop)
extern char shown_grid_slots;
extern short DAT_006b1cb2;
extern short qualifying_count;
unsigned int * slowest_allowed_time(unsigned int *result);
unsigned int time_is_longer(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);
int car_is_running(int car);

void mark_qualifiers(void)
{
#pragma pack(push, 1)
    struct {
        unsigned char result [28];
        int grid_slot;
        unsigned int local_28 [2];
        short other_minutes;
        short other_seconds;
        short other_fraction;
        unsigned char _pad1[14];
        unsigned int local_c;
        int car;
    } _f;
#pragma pack(pop)

    _f.grid_slot = 0;
    _f.local_c = 0;
    if (qualifying_count != 0) {
        *(_copy_26 *)(_f.local_28) = *(_copy_26 *)((unsigned int *)slowest_allowed_time(_f.result));
    }
    for (_f.grid_slot = 0; _f.grid_slot < 0x1a; _f.grid_slot = _f.grid_slot + 1) {
        for (_f.car = 0; _f.car < 0x27; _f.car = _f.car + 1) {
            *(unsigned int *)(&shown_grid_slots + _f.car * 4) = 0;
        }
    }
    for (_f.grid_slot = 0; _f.grid_slot < 0x1a; _f.grid_slot = _f.grid_slot + 1) {
        for (_f.car = 0; _f.car < 0x27; _f.car = _f.car + 1) {
            if (((cars[_f.car].grid_slot == _f.grid_slot) &&
                (*(int *)(&shown_grid_slots + _f.car * 4) == 0)) &&
                (cars[_f.car].status < 8)) {
                *(unsigned int *)(&shown_grid_slots + _f.car * 4) = 1;
                break;
            }
        }
        if (_f.car >= 39) {
            for (_f.car = 0; _f.car < 0x27; _f.car = _f.car + 1) {
                if (((*(int *)(&shown_grid_slots + _f.car * 4) == 0) &&
                    car_is_running(_f.car) != 0) &&
                    (cars[_f.car].status < 8)) {
                    *(unsigned int *)(&shown_grid_slots + _f.car * 4) = 1;
                    break;
                }
            }
        }
        if (_f.car < 0x27) {
            if (cars[_f.car].qualifying_minutes != 9999) {
                if (time_is_longer(0, (int)qualifying_times[_f.grid_slot].minutes,
                    (int)qualifying_times[_f.grid_slot].seconds,
                    (int)qualifying_times[_f.grid_slot].fraction, 0, (int)_f.other_minutes,
                    (int)_f.other_seconds, (int)_f.other_fraction) != 0) {
                    (&DAT_006b1cb2)[_f.grid_slot * 0xd] = 2;
                }
                else {
                    (&DAT_006b1cb2)[_f.grid_slot * 0xd] = 1;
                }
            }
            else {
                (&DAT_006b1cb2)[_f.grid_slot * 0xd] = 0;
            }
        }
    }
}
