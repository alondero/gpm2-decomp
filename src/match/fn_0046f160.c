// MATCH: exact
// Oracle function at virtual address 0x0046f160.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "chassis.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern unsigned int network_mode;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);

void send_gear_ratios(int team, int seat)
{
    struct {
        unsigned char first;
        unsigned char second;
        unsigned char third;
        unsigned char values[7];
    } the_packet;
    unsigned char the_counter;

    if (network_mode != 0) {
        the_packet.first = (unsigned char)team;
        the_packet.second = (unsigned char)seat;
        the_packet.third = chassis[team][seat].gears;
        for (the_counter = 0; the_counter < 7; the_counter++) {
            the_packet.values[the_counter] = chassis[team][seat].gear_ratio[the_counter];
        }
        send_packet(0x6d, 0, 0xfe, 0, &the_packet.first, 10);
    }
}
