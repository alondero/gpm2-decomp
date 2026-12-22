// MATCH: exact
// Oracle function at virtual address 0x0046efc0.

#include "team.h"

extern int network_player;
extern int network_mode;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);

void send_setup_known(unsigned int team, unsigned int seat)
{
    int unused;
    unsigned char the_data[8];
    int the_counter;

    if (((network_mode != 0) && (network_player == 0)) && (teams[team].control == 1))
    {
        the_data[0] = (unsigned char)team;
        the_data[1] = (unsigned char)seat;
        for (the_counter = 0; the_counter < 6; the_counter = the_counter + 1) {
            the_data[the_counter + 2] = teams[team].setup_is_known[the_counter][seat];
        }
        send_packet(0x77, 0, team, 0, &the_data[0], 10);
    }
}
