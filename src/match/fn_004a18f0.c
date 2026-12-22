// MATCH: exact
// Oracle function at virtual address 0x004a18f0.

#include "car.h"

extern short DAT_00645d00;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
int FUN_004a1850(void);
unsigned int FUN_004c3230(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
int FUN_00520490(unsigned int param_1, int param_2);
int memcpy();
int memset();

void FUN_004a18f0(int param_1)
{
    int sVar1;
    unsigned int local_c;

    local_c = FUN_004c3230(0, (int)cars[param_1].lap_minutes,
        (int)cars[param_1].lap_seconds,
        (int)cars[param_1].lap_fraction, 0,
        (int)cars[param_1].best_minutes,
        (int)cars[param_1].best_seconds,
        (int)cars[param_1].best_fraction);
    if (DAT_0066dc37 == 5) {
        sVar1 = 2;
    }
    else {
        sVar1 = 0;
    }
    if (cars[param_1].laps_since_pit <= sVar1) {
        local_c = 0;
    }
    if (local_c == 1) {
        memcpy((void *)((int)cars[param_1].best_speed),
            (void *)((int)cars[param_1].lap_speed), 0x118);
        memcpy((void *)((int)cars[param_1].best_zone),
            (void *)((int)cars[param_1].lap_zone), 0x118);
    }
    if (((DAT_0066e508 & 8) != 0) && (2 < cars[param_1].laps_since_pit)) {
        FUN_00520490(local_c, param_1);
    }
    cars[param_1].sample_count = 0;
    memset((void *)((int)cars[param_1].lap_speed), 0, 0x118);
    memset((void *)((int)cars[param_1].lap_zone), 0, 4);
    if (((DAT_0066e508 & 7) != 3) && (DAT_00645d00 == param_1)) {
        FUN_004a1850();
    }
}
