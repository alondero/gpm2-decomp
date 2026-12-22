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
extern int DAT_0067dbd0;
extern char DAT_0069cbb0[];
extern int FUN_004a0930();
extern int FUN_00522da0();

void FUN_00510680(void)
{
    int local_208;
    int local_204_l;
    int local_200_l;
    int local_1fc_l;
    int local_1f8_a;
    char local_1f4_a[4];
    char local_1f0[152];
    int local_158_k;
    char local_154[4];
    char local_150_l[152];
    int local_b8_h;
    int local_b4_h;
    int local_b0_h;
    int local_ac_g;
    int local_a8_h;
    int local_a4_h;
    char local_a0_h[4];
    char local_9c_p[152];
    int local_4_l;

    local_200_l = 0;
    local_a4_h = 0;
    local_158_k = 0;
    for (local_200_l = 0; local_200_l < 0x27; local_200_l++) {
        *(int *)(local_1f4_a + local_200_l * 4) = local_200_l;
        if (!(cars[local_200_l].status == 5 || cars[local_200_l].status == 0x19 ? 1 : 0)) {
            *(int *)(local_154 + local_200_l * 4) = -3;
            *(int *)(local_a0_h + local_200_l * 4) = -3;
        }
        else {
            local_158_k++;
            *(int *)(local_154 + local_200_l * 4) = race_times[(&local_200_l)[0]].minutes * 0x1770 + race_times[local_200_l].seconds * 0x64 + *(short *)(DAT_00651256 + local_200_l * 0xe) * 0x57e40 + ((short (*)[7])DAT_0065125c)[local_200_l][0] / 0x64;
            *(int *)(local_a0_h + local_200_l * 4) = race_times[local_200_l].laps;
        }
    }
    for (local_200_l = 0; local_200_l < 0x26; local_200_l++) {
        for (local_208 = 0; local_208 < 0x26; local_208++) {
            if (*(int *)(local_9c_p + local_208 * 4) > *(int *)(local_a0_h + local_208 * 4)) {
                local_1fc_l = *(int *)(local_150_l + local_208 * 4);
                *(int *)(local_150_l + local_208 * 4) = *(int *)(local_154 + local_208 * 4);
                *(int *)(local_154 + local_208 * 4) = local_1fc_l;
                local_b0_h = *(int *)(local_9c_p + local_208 * 4);
                *(int *)(local_9c_p + local_208 * 4) = *(int *)(local_a0_h + local_208 * 4);
                *(int *)(local_a0_h + local_208 * 4) = local_b0_h;
                local_b0_h = *(int *)(local_1f0 + local_208 * 4);
                *(int *)(local_1f0 + local_208 * 4) = *(int *)(local_1f4_a + local_208 * 4);
                *(int *)(local_1f4_a + local_208 * 4) = local_b0_h;
                continue;
            }
            if (*(int *)(local_9c_p + local_208 * 4) == *(int *)(local_a0_h + local_208 * 4) && *(int *)(local_150_l + local_208 * 4) < *(int *)(local_154 + local_208 * 4)) {
                local_1fc_l = *(int *)(local_150_l + local_208 * 4);
                *(int *)(local_150_l + local_208 * 4) = *(int *)(local_154 + local_208 * 4);
                *(int *)(local_154 + local_208 * 4) = local_1fc_l;
                local_b0_h = *(int *)(local_9c_p + local_208 * 4);
                *(int *)(local_9c_p + local_208 * 4) = *(int *)(local_a0_h + local_208 * 4);
                *(int *)(local_a0_h + local_208 * 4) = local_b0_h;
                local_b0_h = *(int *)(local_1f0 + local_208 * 4);
                *(int *)(local_1f0 + local_208 * 4) = *(int *)(local_1f4_a + local_208 * 4);
                *(int *)(local_1f4_a + local_208 * 4) = local_b0_h;
                continue;
            }
        }
    }
    local_a8_h = race_times[(&first_finisher)[0]].minutes * 0x1770 + race_times[first_finisher].seconds * 0x64 + *(short *)(DAT_00651256 + first_finisher * 0xe) * 0x57e40 + ((short (*)[7])DAT_0065125c)[first_finisher][0] / 0x64;
    roll_length = (char)local_158_k;
    for (local_204_l = 0; local_204_l < 0x27; local_204_l++) {
        cars[local_204_l].position = 0x1a;
    }
    for (local_204_l = 0; roll_length > local_204_l; local_204_l++) {
        local_b8_h = *(int *)(local_1f4_a + local_204_l * 4);
        cars[local_b8_h].position = local_204_l;
        race_times[local_b8_h].driver = cars[local_b8_h].driver;
        race_times[local_b8_h].team = cars[local_b8_h].team;
        if (race_times[first_finisher].laps - 1 <= race_times[local_b8_h].laps && local_204_l != 0) {
            local_b4_h = FUN_004a0930(local_b8_h, first_finisher) * DAT_0067dbd0;
            *(unsigned int *)&local_b4_h >>= 1;
            local_1f8_a = (unsigned int)local_b4_h / 0x8ca0;
            local_b4_h -= local_1f8_a * 0x8ca0;
            local_4_l = (unsigned int)local_b4_h / 0x258;
            local_b4_h -= local_4_l * 0x258;
            local_ac_g = local_b4_h;
            race_times[local_b8_h].fraction = race_times[first_finisher].fraction;
            race_times[local_b8_h].seconds = race_times[first_finisher].seconds;
            race_times[local_b8_h].minutes = race_times[first_finisher].minutes;
            race_times[local_b8_h].hours = race_times[first_finisher].hours;
            race_times[local_b8_h].fraction = race_times[local_b8_h].fraction + local_ac_g;
            if (race_times[local_b8_h].fraction >= 0x3e8) {
                race_times[local_b8_h].fraction = race_times[local_b8_h].fraction - 0x3e8;
                (race_times[local_b8_h].seconds)++;
            }
            race_times[local_b8_h].seconds = race_times[local_b8_h].seconds + local_4_l;
            if (race_times[local_b8_h].seconds >= 0x3c) {
                race_times[local_b8_h].seconds = race_times[local_b8_h].seconds - 0x3c;
                (race_times[local_b8_h].minutes)++;
            }
            race_times[local_b8_h].minutes = race_times[local_b8_h].minutes + local_1f8_a;
            if (race_times[local_b8_h].minutes >= 0x3c) {
                race_times[local_b8_h].minutes = race_times[local_b8_h].minutes - 0x3c;
                (race_times[local_b8_h].hours)++;
            }
            cars[local_b8_h].race_hours = race_times[local_b8_h].hours;
            race_results[local_204_l].hours = cars[local_b8_h].race_hours;
            cars[local_b8_h].race_minutes = race_times[local_b8_h].minutes;
            race_results[local_204_l].minutes = cars[local_b8_h].race_minutes;
            cars[local_b8_h].race_seconds = race_times[local_b8_h].seconds;
            race_results[local_204_l].seconds = cars[local_b8_h].race_seconds;
            cars[local_b8_h].race_fraction = race_times[local_b8_h].fraction;
            race_results[local_204_l].fraction = cars[local_b8_h].race_fraction;
        }
        FUN_00522da0((int)DAT_0069cbb0, local_b8_h, cars[local_b8_h].race_hours, cars[local_b8_h].race_minutes, cars[local_b8_h].race_seconds, cars[local_b8_h].race_fraction, cars[local_b8_h].lap);
    }
}
