// MATCH: exact
// Oracle function at virtual address 0x00464cd0.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern unsigned int page_draw;
int draw_driver_aids_page(void);
unsigned char * newest_part(int team, int component);

int part_worth_swapping(int team, int other_team, int component_to_skip)
{
    int pp;
    int mm;
    int component;
    int result;
    int jj;

    component = 0;
    jj = 0;
    result = -1;
    if (page_draw == (void *)draw_driver_aids_page) {
        for (component = 0x13; component < 0x1c; component = component + 1) {
            pp = (int)teams[other_team].line_progress[component];
            mm = (int)teams[team].line_progress[component];
            if (((mm <= pp) && (jj < pp - mm)) && (component != component_to_skip)) {
                jj = pp - mm;
                result = component;
            }
        }
    }
    else {
        for (; component < 0x13; component = component + 1) {
            pp = newest_part(other_team, component);
            mm = newest_part(team, component);
            if (((((mm <= pp) && (jj < pp - mm)) && (component != 8)) &&
                ((component != 9 && (component != 10)))) && (component != component_to_skip)) {
                jj = pp - mm;
                result = component;
            }
        }
    }
    return result;
}
