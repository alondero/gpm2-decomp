// MATCH: exact
// Oracle function at virtual address 0x004d0200.

#include "chassis.h"
#include "team.h"

extern unsigned char newest_legal_part;
int name_chassis(int team, int seat);
unsigned char fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);
unsigned char * newest_part(int team, int component);

void build_chassis(int team, int seat, int season)
{
    int component;
    int part;

    chassis[team][seat].season_built = season;
    name_chassis(team, seat);
    for (component = 0; component < 0x13; component = component + 1) {
        part = newest_part(team, component);
        part = (unsigned int)teams[team].part_owned[component][part];
        if ((int)*(char *)((int)&newest_legal_part + component) < part) {
            part = (unsigned int)*(char *)((int)&newest_legal_part + component);
        }
        fitted_part(team, seat, component, part, 1);
        chassis[team][seat].condition[(&component)[0]] = 100;
    }
}
