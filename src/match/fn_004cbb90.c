// MATCH: exact
// Oracle function at virtual address 0x004cbb90.

#include "team.h"

extern unsigned int network_mode;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);

void send_event(unsigned char type, unsigned char team, unsigned char value_2, int first_value, ...)
{
    unsigned char the_counter;
    int *cursor_4;
    int the_value;
    struct {
        unsigned char first;
        unsigned char second;
        unsigned char third;
        int values[10];
    } the_packet;

    the_counter = 0;
    if ((teams[(unsigned int)team].control != 1) || (team == 0)) {
    }
    else {
        the_packet.first = type;
        the_packet.second = team;
        the_packet.third = value_2;
        cursor_4 = &first_value;
        do {
            cursor_4 = cursor_4 + 1;
            the_value = cursor_4[-1];
            the_packet.values[the_counter] = the_value;
            the_counter++;
        } while (the_value != -1 && (unsigned int)the_counter < 10);
        cursor_4 = 0;
        if (network_mode != 0) {
            send_packet(0x53, 0, team, 0, &the_packet.first, 0x2c);
        }
    }
}
