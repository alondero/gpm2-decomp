// MATCH: exact
// Oracle function at virtual address 0x0045b510.

#include "team.h"

extern unsigned char part_count;
unsigned char * newest_part(int team, int component);

int FUN_0045b510(int team, int component, int other_part)
{
    struct {
        int skill;
        int part;
        int result;
    } f;

    f.result = 0;
    f.part = (unsigned int)teams[team].part_owned[component][other_part];
    if ((unsigned int)(unsigned char)(&part_count)[component] - 1 == f.part) {
        f.skill = newest_part(team, component);
        if ((unsigned int)(unsigned char)(&part_count)[component] - 1 == f.skill) {
            ++f.skill;
        }
        f.result = (f.skill * 100) / (int)(unsigned int)(unsigned char)(&part_count)[component];
        f.result = f.result + 5;
    }
    else {
        if (other_part != 0) {
            f.result = ((other_part + 1) * 100) /
                (int)(unsigned int)(unsigned char)(&part_count)[component];
        }
        else {
            if (other_part == 0) {
                f.result = 1;
            }
        }
    }
    if (100 < f.result) {
        f.result = 100;
    }
    return f.result;
}
