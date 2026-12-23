// MATCH: exact
// Oracle function at virtual address 0x0046daa0.

#include "network_state.h"
#include "chassis.h"
#include "team.h"

extern int fitted_part();
extern int send_packet();

void send_fitted_parts(int team, int seat)
{
    int data_2;
    char the_data[44];
    int this_part;
    int this_component;

    data_2 = (int)the_data;
    this_part = (int)(chassis[team][seat].part);
    if (network.mode != 0) {
        *(char *)(data_2) = (char)team;
        data_2++;
        *(char *)(data_2) = (char)seat;
        data_2++;
        for (this_component = 0; this_component < 0x13; this_component++) {
            *(char *)(data_2) = fitted_part(team, seat, this_component, 0, 2);
            data_2++;
            *(char *)(data_2) = *(char *)(this_part + this_component * 2 + 0x2e);
            data_2++;
        }
        *(int *)(data_2) = teams[team].cash;
        send_packet(0x68, 0, 0xfe, 0, (int)the_data, 0x2c);
    }
}
