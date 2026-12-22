// MATCH: exact
// Oracle function at virtual address 0x00531840.

#include "car.h"

int send_packet();
int write_car_setup_bytes();

void send_car(int target, int car)
{
    char data[24];

    data[0] = car;
    write_car_setup_bytes((int)&cars[car], &data[1]);
    send_packet(0x1e, 0, target, 0, data, 0x17);
}
