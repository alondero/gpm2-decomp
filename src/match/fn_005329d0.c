// MATCH: exact
// Oracle function at virtual address 0x005329d0.

#include "car.h"

extern int network_player;
extern char DAT_00638818[];
extern char DAT_0063881a[];
extern char DAT_0063881c[];
extern int send_packet();

void FUN_005329d0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
#pragma pack(push, 1)
    struct {
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        char pad_1[8];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0x33;
    _f.local_28 = 0x10;
    _f.local_24 = param_2;
    _f.local_20 = param_3;
    _f.local_1c = param_4;
    _f.local_18 = param_5;
    if (param_1 != 0) {
        _f.local_4 = 0x89;
    }
    switch (param_3) {
    case 0x6a:
        _f.local_1c = cars[param_2].sample_count;
        _f.local_18 = cars[param_2].best_speed[cars[param_2].sample_count];
        _f.local_14 = cars[param_2].lap_speed[cars[param_2].sample_count];
        _f.local_10 = cars[param_2].track_position;
        _f.local_28 = 0x18;
        break;
    case 4:
        _f.local_1c = cars[param_2].field_016;
        _f.local_18 = cars[param_2].field_06e;
        _f.local_14 = cars[param_2].field_070;
        _f.local_10 = cars[param_2].field_072;
        _f.local_28 = 0x18;
        break;
    case 0x69:
        _f.local_1c = cars[param_2].fuel_laps;
        _f.local_18 = cars[param_2].lap;
        _f.local_14 = (char)cars[param_2].tyres[cars[param_2].tyre_set].condition;
        _f.local_28 = 0x14;
        break;
    case 0xb:
        _f.local_1c = cars[param_2].pit_lap[0];
        _f.local_18 = cars[param_2].pit_lap[1];
        _f.local_14 = cars[param_2].pit_lap[2];
        _f.local_10 = cars[param_2].pit_lap[3];
        _f.local_28 = 0x18;
        break;
    case 0x6b:
        _f.local_1c = cars[param_2].position;
        _f.local_18 = *(short *)(DAT_00638818 + param_2 * 0xe);
        _f.local_14 = *(short *)(DAT_0063881a + param_2 * 0xe);
        _f.local_10 = *(short *)(DAT_0063881c + param_2 * 0xe);
        _f.local_28 = 0x18;
        break;
    case 0xc:
    case 0xe:
        _f.local_18 = network_player;
        break;
    }
    if (param_3 >= 0xc8) {
        send_packet(_f.local_4, 0, 0xfe, 0, (int)&_f.local_24, _f.local_28);
    }
    if (param_3 >= 0x64 && network_player == 0) {
        send_packet(_f.local_4, 0, 0xfd, 0, (int)&_f.local_24, _f.local_28);
    }
    else {
        if (param_3 < 0x64) {
            send_packet(_f.local_4, 0, 0xfc, 0, (int)&_f.local_24, _f.local_28);
        }
    }
}
