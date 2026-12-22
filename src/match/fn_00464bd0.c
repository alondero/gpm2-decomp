// MATCH: exact
// Oracle function at virtual address 0x00464bd0.

#include "team.h"

extern int network_mode;
extern int send_packet();

void send_acquired_part(int team, char other_team, int component, char is_bought)
{
    int i;
    struct {
        char data;
        char team;
        char component;
        char line_progress;
        char pad_1[16];
    } the_packet;

    i = 0;
    if (network_mode == 0) {
    }
    else {
        the_packet.data = is_bought;
        if (component >= 0x13) {
            the_packet.team = other_team;
            the_packet.component = component - 0x13;
            the_packet.line_progress = teams[team].line_progress[component - 0x13];
            send_packet(0x65, 0, 0xfe, 0, (int)&the_packet.data, 4);
        }
        else {
            the_packet.team = other_team;
            the_packet.component = (char)component;
            for (i = 0; i < 0x10; i++) {
                *(char *)((char *)&the_packet.line_progress + i) = teams[team].part_owned[component][i];
            }
            send_packet(0x66, 0, 0xfe, 0, (int)&the_packet.data, 0x13);
        }
    }
}
