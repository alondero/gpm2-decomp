// MATCH: exact
// Oracle function at virtual address 0x005329d0.

#include "result.h"
#include "car.h"

extern int network_player;
extern int send_packet();

void send_car_action(int param_1, int car, int action, int param_4, int param_5)
{
    int this_type;
    int local_7;
    int car_a;
    int local_3;
    int local_2;
    int action_2;
    char unused_1[8];
    int local_1;
    int local_4;

    this_type = 0x33;
    local_7 = 0x10;
    car_a = car;
    action_2 = action;
    local_4 = param_4;
    local_3 = param_5;
    if (param_1 != 0) {
        this_type = 0x89;
    }
    switch (action) {
    case 0x6a:
        local_4 = cars[car].sample_count;
        local_3 = cars[car].best_speed[cars[car].sample_count];
        local_2 = cars[car].lap_speed[cars[car].sample_count];
        local_1 = cars[car].track_position;
        local_7 = 0x18;
        break;
    case 4:
        local_4 = cars[car].orders;
        local_3 = cars[car].field_06e;
        local_2 = cars[car].fuel_mix;
        local_1 = cars[car].tyre_use;
        local_7 = 0x18;
        break;
    case 0x69:
        local_4 = cars[car].fuel_laps;
        local_3 = cars[car].lap;
        local_2 = (char)cars[car].tyres[cars[car].tyre_set].condition;
        local_7 = 0x14;
        break;
    case 0xb:
        local_4 = cars[car].pit_lap[0];
        local_3 = cars[car].pit_lap[1];
        local_2 = cars[car].pit_lap[2];
        local_1 = cars[car].pit_lap[3];
        local_7 = 0x18;
        break;
    case 0x6b:
        local_4 = cars[car].position;
        local_3 = last_lap_times[car].minutes;
        local_2 = last_lap_times[car].seconds;
        local_1 = last_lap_times[car].fraction;
        local_7 = 0x18;
        break;
    case 0xc:
    case 0xe:
        local_3 = network_player;
        break;
    }
    if (action >= 0xc8) {
        send_packet(this_type, 0, 0xfe, 0, (int)&car_a, local_7);
    }
    if (action >= 0x64 && network_player == 0) {
        send_packet(this_type, 0, 0xfd, 0, (int)&car_a, local_7);
    }
    else {
        if (action < 0x64) {
            send_packet(this_type, 0, 0xfc, 0, (int)&car_a, local_7);
        }
    }
}
