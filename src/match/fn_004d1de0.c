// MATCH: exact
// Oracle function at virtual address 0x004d1de0.

#include "chassis.h"
#include "team.h"

extern unsigned char season_number;
extern short current_year;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);

void send_team_details(unsigned int target, int team)
{
    unsigned int *out_2;
    unsigned int packet_2[21];
    int this_loop[1];

    out_2 = packet_2;
    *out_2 = team;
    out_2 = out_2 + 1;
    *out_2 = (int)current_year;
    out_2 = out_2 + 1;
    *out_2 = (unsigned int)season_number;
    out_2 = out_2 + 1;
    *out_2 = (unsigned int)teams[team].engine;
    out_2 = out_2 + 1;
    *out_2 = teams[team].cash;
    out_2 = out_2 + 1;
    *out_2 = (unsigned int)teams[team].chassis_percent;
    out_2 = out_2 + 1;
    *out_2 = (unsigned int)teams[team].chassis_work_needed;
    out_2 = out_2 + 1;
    *out_2 = (unsigned int)teams[team].chassis_work;
    out_2 = out_2 + 1;
    *out_2 = (unsigned int)teams[team].chassis_year;
    out_2 = out_2 + 1;
    for (this_loop[0] = 0; this_loop[0] < 3; this_loop[0] = this_loop[0] + 1) {
        *out_2 = (unsigned int)(unsigned char)((unsigned char (*)[0x90])(&chassis[team][0].engine_fitted))[this_loop[0]][0];
        out_2 = out_2 + 1;
        *out_2 = (int)*(short *)&((unsigned char (*)[0x90])(&chassis[team][0].season_built))[this_loop[0]][0];
        out_2 = out_2 + 1;
    }
    send_packet(0x56, 0, target, 0, packet_2, 0x54);
}
