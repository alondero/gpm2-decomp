// MATCH: exact
// Oracle function at virtual address 0x0042b430.

#include "driver.h"

extern unsigned int network_mode;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);

void send_driver_teams(void)
{
    struct {
        unsigned char type;
        unsigned char six;
        unsigned char zero;
        unsigned char payload[81];
    } packet_2;
    int the_index;
    unsigned char *this_cursor;

    if (network_mode != 0) {
        this_cursor = packet_2.payload;
        packet_2.type = 0;
        packet_2.six = 6;
        packet_2.zero = 0;
        for (the_index = 0; the_index < 0x4e; the_index = the_index + 1) {
            *this_cursor = drivers[the_index].team << 2 | drivers[the_index].seat;
            this_cursor = this_cursor + 1;
        }
        send_packet(0x50, 0, 0xfe, 0, &packet_2.type, 0x53);
    }
}
