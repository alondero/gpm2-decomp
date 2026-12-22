// MATCH: exact
// Oracle function at virtual address 0x00508030.

#include "network.h"

extern unsigned char has_baton;
extern int DAT_0055dbcc;
extern unsigned char DAT_0055dbd0;
extern int packet_count;
extern int network_player;
extern int DAT_0057b3c8;
extern int ticks_without_baton;
extern unsigned char DAT_0071b940;

void reset_serial_link()
{
    DAT_0057b3c8 = 0xa;
    DAT_0055dbcc = 0xa;
    ticks_without_baton = 0;
    packet_count = 0;
    DAT_0055dbd0 = 0;
    DAT_0071b940 = 0;
    if (link_players[network_player].is_host == 1) {
        has_baton = 1;
    } else {
        has_baton = 0;
    }
}
