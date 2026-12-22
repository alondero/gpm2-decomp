// MATCH: exact
// Oracle function at virtual address 0x004a7e80.

#include "chassis.h"
#include "team.h"

extern unsigned char season_number;
extern char s_cars_carovr_d_pcx_00718ba8[];
extern char s_cars_scars_d_pcx_00718bbc[];
int load_backdrop(char *name, unsigned int flags);
int draw_car_sponsors(unsigned int team, unsigned int seat, int param_3);
int sprintf();

void draw_team_car(int team, int seat, int other_seat, unsigned int flags)
{
    char name [52];

    if (flags != 0) {
        flags = 0x7fff;
    }
    sprintf(name, s_cars_carovr_d_pcx_00718ba8, (unsigned int)teams[team].livery);
    if (other_seat == 0) {
        load_backdrop(name, 0x34);
    }
    else if (other_seat == 1) {
        load_backdrop(name, 0x35);
    }
    else if (other_seat == 2) {
        load_backdrop(name, 0x74);
    }
    if (((flags & 2) != 0) &&
        (chassis[team][seat].season_built < (short)(unsigned short)season_number)) {
        sprintf(name, s_cars_scars_d_pcx_00718bbc, (unsigned int)teams[team].livery);
        if (other_seat == 0) {
            load_backdrop(name, 0x34);
        }
        else if (other_seat == 1) {
            load_backdrop(name, 0x35);
        }
        else if (other_seat == 2) {
            load_backdrop(name, 0x74);
        }
    }
    if ((flags & 1) != 0) {
        draw_car_sponsors(team, other_seat, 0);
    }
}
