// MATCH: exact
// Oracle function at virtual address 0x005329d0.

#include "result.h"
#include "car.h"

extern int network_player;
extern int send_packet();

void send_car_action(int param_1, int car, int action, int param_4, int param_5)
{
#pragma pack(push, 1)
    struct {
        int local_28;
        int car;
        int action;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        char pad_1[8];
        int type;
    } _f;
#pragma pack(pop)

    _f.type = 0x33;
    _f.local_28 = 0x10;
    _f.car = car;
    _f.action = action;
    _f.local_1c = param_4;
    _f.local_18 = param_5;
    if (param_1 != 0) {
        _f.type = 0x89;
    }
    switch (action) {
    case 0x6a:
        _f.local_1c = cars[car].sample_count;
        _f.local_18 = cars[car].best_speed[cars[car].sample_count];
        _f.local_14 = cars[car].lap_speed[cars[car].sample_count];
        _f.local_10 = cars[car].track_position;
        _f.local_28 = 0x18;
        break;
    case 4:
        _f.local_1c = cars[car].orders;
        _f.local_18 = cars[car].field_06e;
        _f.local_14 = cars[car].fuel_mix;
        _f.local_10 = cars[car].tyre_use;
        _f.local_28 = 0x18;
        break;
    case 0x69:
        _f.local_1c = cars[car].fuel_laps;
        _f.local_18 = cars[car].lap;
        _f.local_14 = (char)cars[car].tyres[cars[car].tyre_set].condition;
        _f.local_28 = 0x14;
        break;
    case 0xb:
        _f.local_1c = cars[car].pit_lap[0];
        _f.local_18 = cars[car].pit_lap[1];
        _f.local_14 = cars[car].pit_lap[2];
        _f.local_10 = cars[car].pit_lap[3];
        _f.local_28 = 0x18;
        break;
    case 0x6b:
        _f.local_1c = cars[car].position;
        _f.local_18 = last_lap_times[car].minutes;
        _f.local_14 = last_lap_times[car].seconds;
        _f.local_10 = last_lap_times[car].fraction;
        _f.local_28 = 0x18;
        break;
    case 0xc:
    case 0xe:
        _f.local_18 = network_player;
        break;
    }
    if (action >= 0xc8) {
        send_packet(_f.type, 0, 0xfe, 0, (int)&_f.car, _f.local_28);
    }
    if (action >= 0x64 && network_player == 0) {
        send_packet(_f.type, 0, 0xfd, 0, (int)&_f.car, _f.local_28);
    }
    else {
        if (action < 0x64) {
            send_packet(_f.type, 0, 0xfc, 0, (int)&_f.car, _f.local_28);
        }
    }
}
