// MATCH: exact
// Oracle function at virtual address 0x004a9310.

#include "network_state.h"

extern char weather_now;
extern char target_weather;
extern short race_view_on;
extern unsigned short race_flags;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
unsigned int car_is_running(int car);
int send_car_action(int must_be_kept, int car, int action, unsigned int param_4, unsigned int param_5);

void send_running_cars(void)
{
    unsigned char *ptr;
    int the_car;
    struct {
        unsigned char count;
        unsigned char values [39];
    } the_packet;

    ptr = the_packet.values;
    if ((((network.mode != 0) && (network.player == 0)) && ((network.mode == 99 || (network.mode == 1)))
        ) && (race_view_on == 0)) {
        the_packet.count = 0;
        for (the_car = 0; the_car < 0x27; the_car = the_car + 1) {
            if (car_is_running(the_car) != 0) {
                *ptr = (unsigned char)the_car;
                ptr = ptr + 1;
                the_packet.count++;
            }
        }
        send_packet(0x61, 0, 0xfd, 0, &the_packet.count, (int)ptr - (int)&the_packet.count);
    }
    if (((network.mode != 0) && (network.player == 0)) && ((race_flags & 8) == 0)) {
        send_car_action(1, 0, 0x66, (int)target_weather, (int)weather_now);
    }
}
