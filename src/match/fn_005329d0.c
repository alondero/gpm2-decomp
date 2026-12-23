// MATCH: exact
// Oracle function at virtual address 0x005329d0.

#include "network_state.h"
#include "result.h"
#include "car.h"

extern int send_packet();

void send_car_action(int to_one, int car, int action, int value, int value_2)
{
    int this_type;
    int size;
    struct {
        int car_a;
        int action_2;
        int field_1;
        int field_2;
        int field_3;
        int field_4;
    } the_packet;
    char unused_1[8];

    this_type = 0x33;
    size = 0x10;
    the_packet.car_a = car;
    the_packet.action_2 = action;
    the_packet.field_1 = value;
    the_packet.field_2 = value_2;
    if (to_one != 0) {
        this_type = 0x89;
    }
    switch (action) {
    case 0x6a:
        the_packet.field_1 = cars[car].sample_count;
        the_packet.field_2 = cars[car].best_speed[cars[car].sample_count];
        the_packet.field_3 = cars[car].lap_speed[cars[car].sample_count];
        the_packet.field_4 = cars[car].track_position;
        size = 0x18;
        break;
    case 4:
        the_packet.field_1 = cars[car].orders;
        the_packet.field_2 = cars[car].pace;
        the_packet.field_3 = cars[car].fuel_mix;
        the_packet.field_4 = cars[car].tyre_use;
        size = 0x18;
        break;
    case 0x69:
        the_packet.field_1 = cars[car].fuel_laps;
        the_packet.field_2 = cars[car].lap;
        the_packet.field_3 = cars[car].tyres[cars[car].tyre_set].condition;
        size = 0x14;
        break;
    case 0xb:
        the_packet.field_1 = cars[car].pit_lap[0];
        the_packet.field_2 = cars[car].pit_lap[1];
        the_packet.field_3 = cars[car].pit_lap[2];
        the_packet.field_4 = cars[car].pit_lap[3];
        size = 0x18;
        break;
    case 0x6b:
        the_packet.field_1 = cars[car].position;
        the_packet.field_2 = last_lap_times[car].time[MINUTES];
        the_packet.field_3 = last_lap_times[car].time[SECONDS];
        the_packet.field_4 = last_lap_times[car].time[FRACTION];
        size = 0x18;
        break;
    case 0xc:
    case 0xe:
        the_packet.field_2 = network.player;
        break;
    }
    if (action >= 0xc8) {
        send_packet(this_type, 0, 0xfe, 0, (int)&the_packet.car_a, size);
    }
    if (action >= 0x64 && network.player == 0) {
        send_packet(this_type, 0, 0xfd, 0, (int)&the_packet.car_a, size);
    }
    else {
        if (action < 0x64) {
            send_packet(this_type, 0, 0xfc, 0, (int)&the_packet.car_a, size);
        }
    }
}
