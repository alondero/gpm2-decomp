// MATCH: exact
// Oracle function at virtual address 0x005329d0.

#include "result.h"
#include "car.h"

extern int network_player;
extern int send_packet();

void send_car_action(int to_one, int car, int action, int param_4, int param_5)
{
    int this_type;
    int local_7;
    struct {
        int car_a;
        int action_2;
        int local_4;
        int local_3;
        int local_2;
        int local_1;
    } the_packet;
    char unused_1[8];

    this_type = 0x33;
    local_7 = 0x10;
    the_packet.car_a = car;
    the_packet.action_2 = action;
    the_packet.local_4 = param_4;
    the_packet.local_3 = param_5;
    if (to_one != 0) {
        this_type = 0x89;
    }
    switch (action) {
    case 0x6a:
        the_packet.local_4 = cars[car].sample_count;
        the_packet.local_3 = cars[car].best_speed[cars[car].sample_count];
        the_packet.local_2 = cars[car].lap_speed[cars[car].sample_count];
        the_packet.local_1 = cars[car].track_position;
        local_7 = 0x18;
        break;
    case 4:
        the_packet.local_4 = cars[car].orders;
        the_packet.local_3 = cars[car].pace;
        the_packet.local_2 = cars[car].fuel_mix;
        the_packet.local_1 = cars[car].tyre_use;
        local_7 = 0x18;
        break;
    case 0x69:
        the_packet.local_4 = cars[car].fuel_laps;
        the_packet.local_3 = cars[car].lap;
        the_packet.local_2 = (char)cars[car].tyres[cars[car].tyre_set].condition;
        local_7 = 0x14;
        break;
    case 0xb:
        the_packet.local_4 = cars[car].pit_lap[0];
        the_packet.local_3 = cars[car].pit_lap[1];
        the_packet.local_2 = cars[car].pit_lap[2];
        the_packet.local_1 = cars[car].pit_lap[3];
        local_7 = 0x18;
        break;
    case 0x6b:
        the_packet.local_4 = cars[car].position;
        the_packet.local_3 = last_lap_times[car].minutes;
        the_packet.local_2 = last_lap_times[car].seconds;
        the_packet.local_1 = last_lap_times[car].fraction;
        local_7 = 0x18;
        break;
    case 0xc:
    case 0xe:
        the_packet.local_3 = network_player;
        break;
    }
    if (action >= 0xc8) {
        send_packet(this_type, 0, 0xfe, 0, (int)&the_packet.car_a, local_7);
    }
    if (action >= 0x64 && network_player == 0) {
        send_packet(this_type, 0, 0xfd, 0, (int)&the_packet.car_a, local_7);
    }
    else {
        if (action < 0x64) {
            send_packet(this_type, 0, 0xfc, 0, (int)&the_packet.car_a, local_7);
        }
    }
}
