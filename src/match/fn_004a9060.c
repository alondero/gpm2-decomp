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
unsigned int * slowest_allowed_time(unsigned int *result);
unsigned int time_is_longer(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);
int car_is_running(int car);

void mark_qualifiers(void)
{
    unsigned char this_result[28];
    int grid_slot_4;
    unsigned int slowest_time[2];
    struct {
        short other_minutes;
        short other_seconds;
    } record_9;
    struct {
        short other_fraction;
        unsigned char _pad1[14];
    } record_8;
    unsigned int unread_8;
    int car_2;

    grid_slot_4 = 0;
    unread_8 = 0;
    if (qualifying_times.count != 0) {
        *(_copy_26 *)(slowest_time) = *(_copy_26 *)((unsigned int *)slowest_allowed_time(this_result));
    }
    for (grid_slot_4 = 0; grid_slot_4 < 0x1a; grid_slot_4 = grid_slot_4 + 1) {
        for (car_2 = 0; car_2 < 0x27; car_2 = car_2 + 1) {
            *(unsigned int *)(&shown_grid_slots + car_2 * 4) = 0;
        }
    }
    for (grid_slot_4 = 0; grid_slot_4 < 0x1a; grid_slot_4 = grid_slot_4 + 1) {
        for (car_2 = 0; car_2 < 0x27; car_2 = car_2 + 1) {
            if (((cars[car_2].grid_slot == grid_slot_4) &&
                (*(int *)(&shown_grid_slots + car_2 * 4) == 0)) &&
                (cars[car_2].status < 8)) {
                *(unsigned int *)(&shown_grid_slots + car_2 * 4) = 1;
                break;
            }
        }
        if (car_2 >= 39) {
            for (car_2 = 0; car_2 < 0x27; car_2 = car_2 + 1) {
                if (((*(int *)(&shown_grid_slots + car_2 * 4) == 0) &&
                    car_is_running(car_2) != 0) &&
                    (cars[car_2].status < 8)) {
                    *(unsigned int *)(&shown_grid_slots + car_2 * 4) = 1;
                    break;
                }
            }
        }
        if (car_2 < 0x27) {
            if (cars[car_2].qualifying_minutes != 9999) {
                if (time_is_longer(0, (int)qualifying_times.rows[grid_slot_4].minutes,
                    (int)qualifying_times.rows[grid_slot_4].seconds,
                    (int)qualifying_times.rows[grid_slot_4].fraction, 0, (int)record_9.other_minutes,
                    (int)record_9.other_seconds, (int)record_8.other_fraction) != 0) {
                    qualifying_times.rows[grid_slot_4].qualified = 2;
                }
                else {
                    qualifying_times.rows[grid_slot_4].qualified = 1;
                }
            }
            else {
                qualifying_times.rows[grid_slot_4].qualified = 0;
            }
        }
    }
}
