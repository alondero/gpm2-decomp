// MATCH: exact
// Oracle function at virtual address 0x004a18f0.

#include "car.h"

extern short focus_car;
extern unsigned char session_type;
extern unsigned short race_flags;
int FUN_004a1850(void);
unsigned int FUN_004c3230(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
int FUN_00520490(unsigned int param_1, int car);
int memcpy();
int memset();

void FUN_004a18f0(int car)
{
    int sVar1;
    unsigned int local_c;

    local_c = FUN_004c3230(0, (int)cars[car].lap_minutes,
        (int)cars[car].lap_seconds,
        (int)cars[car].lap_fraction, 0,
        (int)cars[car].best_minutes,
        (int)cars[car].best_seconds,
        (int)cars[car].best_fraction);
    if (session_type == 5) {
        sVar1 = 2;
    }
    else {
        sVar1 = 0;
    }
    if (cars[car].laps_since_pit <= sVar1) {
        local_c = 0;
    }
    if (local_c == 1) {
        memcpy((void *)((int)cars[car].best_speed),
            (void *)((int)cars[car].lap_speed), 0x118);
        memcpy((void *)((int)cars[car].best_zone),
            (void *)((int)cars[car].lap_zone), 0x118);
    }
    if (((race_flags & 8) != 0) && (2 < cars[car].laps_since_pit)) {
        FUN_00520490(local_c, car);
    }
    cars[car].sample_count = 0;
    memset((void *)((int)cars[car].lap_speed), 0, 0x118);
    memset((void *)((int)cars[car].lap_zone), 0, 4);
    if (((race_flags & 7) != 3) && (focus_car == car)) {
        FUN_004a1850();
    }
}
