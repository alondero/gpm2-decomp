// MATCH: exact
// Oracle function at virtual address 0x0050f5f0.

#include "track.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_0;
extern char DAT_00651254[];
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern char DAT_00651258[];
extern char DAT_00651256[];
extern short car_count;
extern int DAT_0067dbd0;
extern short DAT_006811a0;
extern char DAT_0069cbb0[];
extern int FUN_00522c70();
extern int FUN_00522ca0();
extern int rand();

void FUN_0050f5f0(int param_1)
{
    int local_200_o;
    int local_ac_g;
    int local_1fc;
    int local_1f8_d;
    char local_148_m[4];
    int local_1f4_d;
    int local_1ec_b;
    char local_1e8_c[4];
    char local_1e4_d[152];
    int local_14c_l;
    int local_1f0_e;
    char local_144_m[152];
    int local_a8_h;
    int local_a4_h;
    int local_a0_h;
    char local_9c_p[4];
    char local_98_a[152];

    local_14c_l = 0;
    if (cars[param_1].track_position >> 1 <= DAT_006811a0) {
        local_200_o = DAT_006811a0 - (cars[param_1].track_position >> 1);
    }
    else {
        local_200_o = 1;
    }
    local_ac_g = cars[param_1].lap_target - cars[param_1].lap;
    local_a4_h = current_track.fastest_lap_fraction + (current_track.fastest_lap_minutes * 0x3c + current_track.fastest_lap_seconds) * 0x3e8;
    local_a0_h = (local_200_o + 0) * DAT_0067dbd0;
    local_a0_h += local_ac_g * local_a4_h;
    for (local_1f8_d = 0; car_count > local_1f8_d; local_1f8_d++) {
        if (cars[local_1f8_d].status < 8) {
            local_1fc = *(short *)(DAT_0065125c + local_1f8_d * 0xe) + ((*(short *)(DAT_00651256 + local_1f8_d * 0xe) * 0x3c + *(short *)(DAT_00651258 + local_1f8_d * 0xe)) * 0x3c + *(short *)(DAT_0065125a + local_1f8_d * 0xe)) * 0x3e8;
            local_1fc += cars[local_1f8_d].lap_fraction + (cars[local_1f8_d].lap_minutes * 0x3c + cars[local_1f8_d].lap_seconds) * 0x3e8;
            local_1fc += (DAT_006811a0 - (cars[local_1f8_d].track_position >> 1)) * DAT_0067dbd0;
            local_1fc += local_ac_g * local_a4_h;
            local_1fc += rand() * 0xa / 0x7fff;
            cars[local_1f8_d].lap = cars[local_1f8_d].lap + local_ac_g;
            if (cars[local_1f8_d].state == 0x87 && (cars[local_1f8_d].field_008 == 0x86 || cars[local_1f8_d].field_008 == 0x85)) {
                (cars[local_1f8_d].lap)--;
            }
            cars[local_1f8_d].race_fraction = (unsigned int)local_1fc % 0x3e8;
            cars[local_1f8_d].race_seconds = (unsigned int)((unsigned int)local_1fc / 0x3e8) % 0x3c;
            cars[local_1f8_d].race_minutes = (unsigned int)((unsigned int)local_1fc / 0xea60) % 0x3c;
            cars[local_1f8_d].race_hours = (unsigned int)((unsigned int)local_1fc / 0x36ee80) % 0x3c;
        }
        else {
            if (cars[local_1f8_d].status == 5 || cars[local_1f8_d].status == 0x19 ? 1 : 0) {
            }
        }
    }
    for (local_1f0_e = 0; local_1f0_e < 0x27; local_1f0_e++) {
        *(int *)(local_1e8_c + local_1f0_e * 4) = local_1f0_e;
        if (!(cars[local_1f0_e].status == 5 || cars[local_1f0_e].status == 0x19 ? 1 : 0)) {
            *(int *)(local_148_m + local_1f0_e * 4) = -3;
            *(int *)(local_9c_p + local_1f0_e * 4) = -3;
        }
        else {
            local_14c_l++;
            *(int *)(local_148_m + local_1f0_e * 4) = *(short *)(DAT_0065125a + ((&local_1f0_e)[0] + 0) * 0xe) * 0x64 + *(short *)(DAT_00651256 + local_1f0_e * 0xe) * 0x57e40 + *(short *)(DAT_0065125c + local_1f0_e * 0xe) / 0x64 + *(short *)(DAT_00651258 + local_1f0_e * 0xe) * 0x1770;
            *(int *)(local_9c_p + local_1f0_e * 4) = *(short *)(DAT_00651254 + local_1f0_e * 0xe);
        }
    }
    for (local_1f0_e = 0; local_1f0_e < 0x26; local_1f0_e++) {
        for (local_1f4_d = 0; local_1f4_d < 0x26; local_1f4_d++) {
            if (*(int *)(local_98_a + local_1f4_d * 4) > *(int *)(local_9c_p + local_1f4_d * 4)) {
                local_1ec_b = *(int *)(local_144_m + local_1f4_d * 4);
                *(int *)(local_144_m + local_1f4_d * 4) = *(int *)(local_148_m + local_1f4_d * 4);
                *(int *)(local_148_m + local_1f4_d * 4) = local_1ec_b;
                local_a8_h = *(int *)(local_98_a + local_1f4_d * 4);
                *(int *)(local_98_a + local_1f4_d * 4) = *(int *)(local_9c_p + local_1f4_d * 4);
                *(int *)(local_9c_p + local_1f4_d * 4) = local_a8_h;
                local_a8_h = *(int *)(local_1e4_d + local_1f4_d * 4);
                *(int *)(local_1e4_d + local_1f4_d * 4) = *(int *)(local_1e8_c + local_1f4_d * 4);
                *(int *)(local_1e8_c + local_1f4_d * 4) = local_a8_h;
                continue;
            }
            if (*(int *)(local_98_a + local_1f4_d * 4) == *(int *)(local_9c_p + local_1f4_d * 4) && *(int *)(local_144_m + local_1f4_d * 4) < *(int *)(local_148_m + local_1f4_d * 4)) {
                local_1ec_b = *(int *)(local_144_m + local_1f4_d * 4);
                *(int *)(local_144_m + local_1f4_d * 4) = *(int *)(local_148_m + local_1f4_d * 4);
                *(int *)(local_148_m + local_1f4_d * 4) = local_1ec_b;
                local_a8_h = *(int *)(local_98_a + local_1f4_d * 4);
                *(int *)(local_98_a + local_1f4_d * 4) = *(int *)(local_9c_p + local_1f4_d * 4);
                *(int *)(local_9c_p + local_1f4_d * 4) = local_a8_h;
                local_a8_h = *(int *)(local_1e4_d + local_1f4_d * 4);
                *(int *)(local_1e4_d + local_1f4_d * 4) = *(int *)(local_1e8_c + local_1f4_d * 4);
                *(int *)(local_1e8_c + local_1f4_d * 4) = local_a8_h;
                continue;
            }
        }
    }
    FUN_00522c70((int)DAT_0069cbb0);
    for (local_1f0_e = 0; local_1f0_e < local_14c_l; local_1f0_e++) {
        local_1f8_d = *(int *)(local_1e8_c + local_1f0_e * 4);
        FUN_00522ca0((int)DAT_0069cbb0, local_1f8_d, cars[local_1f8_d].race_hours, cars[local_1f8_d].race_minutes, cars[local_1f8_d].race_seconds, cars[local_1f8_d].race_fraction, cars[local_1f8_d].lap);
    }
}
