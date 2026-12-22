// MATCH: exact
// Oracle function at virtual address 0x004a2ce0.

#include "car.h"

extern char DAT_00638bb0[];
extern short DAT_0066d26a;
extern short DAT_0066d3b4;
extern char DAT_00678a00[];
extern short DAT_00645d00;
extern char DAT_00678a02[];
extern char DAT_00692f9c[];
extern int DAT_006be730;
extern int DAT_006be734;
extern char DAT_006e574c[];
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
extern int FUN_0044ead0();
extern int FUN_00480000();
extern int FUN_004a1b80();
extern int FUN_004a39e0();

void FUN_004a2ce0(void)
{
    int local_24_b;
    int local_20_b;
    int local_1c_a;
    int local_18_b;
    char local_14_b[4];
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

    local_8 = 0;
    *(int *)local_14_b = FUN_004a1b80(DAT_00645d00, cars[DAT_00645d00].lane_offset);
    local_c_g = *(short *)local_14_b;
    local_10_f = *(short *)((local_14_b + 2));
    if (DAT_006e8ef0 == 0xa) {
        local_24_b = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
    }
    else {
        local_24_b = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
    }
    switch (local_24_b) {
    case 3:
        FUN_00480000(4);
        break;
    case 4:
        if (DAT_00645d00 > 0) {
            DAT_00645d00 = DAT_00645d00 - 1;
        }
        else {
            DAT_00645d00 = DAT_0066d26a - 1;
        }
        break;
    case 5:
        if (DAT_0066d26a - 1 <= DAT_00645d00) {
            DAT_00645d00 = 0;
        }
        else {
            DAT_00645d00 = DAT_00645d00 + 1;
        }
        break;
    case 6:
        if (cars[DAT_00645d00].heading > 0) {
            cars[DAT_00645d00].heading = cars[DAT_00645d00].heading - 1;
        }
        else {
            cars[DAT_00645d00].heading = 0xf;
        }
        break;
    case 7:
        if (cars[DAT_00645d00].heading >= 0xf) {
            cars[DAT_00645d00].heading = 0;
        }
        else {
            cars[DAT_00645d00].heading = cars[DAT_00645d00].heading + 1;
        }
        break;
    case 0xa:
        DAT_0066d26a = 0x1a;
        local_4_l = 0x82;
        for (local_18_b = 0; local_18_b < 3; local_18_b++) {
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].track_position;
            local_4_l++;
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].x;
            local_4_l++;
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].y;
            local_4_l++;
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].heading;
            local_4_l++;
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].lane_offset;
            local_4_l++;
        }
        local_4_l = 0;
        if (*(short *)(DAT_00638bb0 + local_4_l * 2) != 0) {
            for (local_18_b = 0; local_18_b < 3; local_18_b++) {
                cars[local_18_b].track_position = *(short *)(DAT_00638bb0 + local_4_l * 2);
                local_4_l++;
                cars[local_18_b].x = *(short *)(DAT_00638bb0 + local_4_l * 2);
                local_4_l++;
                cars[local_18_b].y = *(short *)(DAT_00638bb0 + local_4_l * 2);
                local_4_l++;
                cars[local_18_b].heading = *(short *)(DAT_00638bb0 + local_4_l * 2);
                local_4_l++;
                cars[local_18_b].lane_offset = *(short *)(DAT_00638bb0 + local_4_l * 2);
                local_4_l++;
            }
        }
        FUN_0044ead0(0);
        break;
    case 0xb:
        DAT_00645d00 = 1;
        DAT_0066d26a = 3;
        local_4_l = 0;
        for (local_18_b = 0; local_18_b < 0x1a; local_18_b++) {
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].track_position;
            local_4_l++;
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].x;
            local_4_l++;
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].y;
            local_4_l++;
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].heading;
            local_4_l++;
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].lane_offset;
            local_4_l++;
        }
        local_4_l = 0x82;
        if (*(short *)(DAT_00638bb0 + local_4_l * 2) != 0) {
            for (local_18_b = 0; local_18_b < 3; local_18_b++) {
                cars[local_18_b].track_position = *(short *)(DAT_00638bb0 + local_4_l * 2);
                local_4_l++;
                cars[local_18_b].x = *(short *)(DAT_00638bb0 + local_4_l * 2);
                local_4_l++;
                cars[local_18_b].y = *(short *)(DAT_00638bb0 + local_4_l * 2);
                local_4_l++;
                cars[local_18_b].heading = *(short *)(DAT_00638bb0 + local_4_l * 2);
                local_4_l++;
                cars[local_18_b].lane_offset = *(short *)(DAT_00638bb0 + local_4_l * 2);
                local_4_l++;
            }
        }
        break;
    case 0xc:
        cars[DAT_00645d00].x = DAT_006be730 - 4;
        cars[DAT_00645d00].y = DAT_006be734 - 4;
        local_20_b = 2;
        local_1c_a = 0x3e7;
        for (; (DAT_0066d3b4 + 0) > local_20_b; local_20_b += 2) {
            if (((short (*)[771])((int)&cars[0]))[((&DAT_00645d00)[0] + 0)][0] >= *(short *)(DAT_00678a00 + local_20_b * 2) - 2 && *(short *)(DAT_00678a02 + ((&local_20_b)[0] + 0) * 2) - 2 <= cars[DAT_00645d00].y && ((short (*)[771])((int)&cars[0]))[((&DAT_00645d00)[0] + 0)][0] <= *(short *)(DAT_00678a00 + local_20_b * 2) + 2 && cars[DAT_00645d00].y <= *(short *)(DAT_00678a02 + local_20_b * 2) + 2) {
                cars[DAT_00645d00].track_position = local_20_b;
                local_8 = 1;
                break;
            }
        }
        if (local_8 == 0) {
            FUN_0044ead0(0);
            return;
        }
        break;
    case 0xf:
        (cars[DAT_00645d00].lane_offset)--;
        local_8 = 1;
        break;
    case 0x10:
        (cars[DAT_00645d00].lane_offset)++;
        local_8 = 1;
        break;
    case 0x19:
        cars[DAT_00645d00].track_position = cars[DAT_00645d00].track_position - 4;
    case 0x1a:
        cars[DAT_00645d00].track_position = cars[DAT_00645d00].track_position + 2;
        cars[DAT_00645d00].x = *(short *)(DAT_00678a00 + cars[DAT_00645d00].track_position * 2);
        cars[DAT_00645d00].y = *(short *)(DAT_00678a02 + cars[DAT_00645d00].track_position * 2);
        local_8 = 1;
        break;
    case 8:
        FUN_004a39e0(1);
        break;
    case 9:
        FUN_004a39e0(2);
        break;
    case 0x12:
        FUN_004a39e0(3);
        break;
    case 0x13:
        local_4_l = 0x82;
        for (local_18_b = 0; local_18_b < 3; local_18_b++) {
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].track_position;
            local_4_l++;
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].x;
            local_4_l++;
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].y;
            local_4_l++;
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].heading;
            local_4_l++;
            *(short *)(DAT_00638bb0 + local_4_l * 2) = cars[local_18_b].lane_offset;
            local_4_l++;
        }
        FUN_004a39e0(4);
        break;
    }
    if (local_8 != 0) {
        cars[DAT_00645d00].x = *(short *)(DAT_00678a00 + cars[DAT_00645d00].track_position * 2);
        cars[DAT_00645d00].y = *(short *)(DAT_00678a02 + cars[DAT_00645d00].track_position * 2);
        *(int *)local_14_b = FUN_004a1b80(DAT_00645d00, cars[DAT_00645d00].lane_offset);
        cars[DAT_00645d00].x = *(short *)local_14_b;
        cars[DAT_00645d00].y = *(short *)((local_14_b + 2));
    }
    FUN_0044ead0(0);
}
