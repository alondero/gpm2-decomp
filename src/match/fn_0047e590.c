// MATCH: exact
// Oracle function at virtual address 0x0047e590.

#include "sponsor.h"
#include "team.h"

extern char interest_wanted;
extern char zone_class;

unsigned int sponsor_offer(int team, int sponsor, int zone)
{
    int the_weights[5];
    int this_dead;
    unsigned int the_percent;
    unsigned int the_value;
    int this_zero;

    the_weights[0] = 0x2d;
    the_weights[1] = 0x19;
    the_weights[2] = 0xf;
    the_weights[3] = 10;
    the_weights[4] = 5;
    this_zero = 0;
    this_dead = 0;
    the_value = (unsigned int)(the_weights[*(int *)(&zone_class + zone * 4)] *
        sponsors[sponsor].budget) / 100;
    if (sponsors[sponsor].money_left < the_value) {
        the_value = 0;
    }
    if (*(int *)(&interest_wanted + sponsors[sponsor].wealth * 4) == 0) {
        the_percent = 100;
    }
    else {
        the_percent = ((unsigned int)teams[team].sponsor_interest[sponsor] * 100) /
            *(unsigned int *)(&interest_wanted + sponsors[sponsor].wealth * 4);
        the_percent = the_percent < 100 ? the_percent : 100;
    }
    if ((teams[this_zero].scenario == 3) && (the_percent < 10)) {
        the_percent = 10;
    }
    the_value = the_value * the_percent;
    the_value = the_value / 100;
    the_value = the_value + (sponsor / 10) * 1000;
    the_value = the_value / 1000;
    the_value = the_value * 1000;
    the_value = sponsors[sponsor].money_left < the_value ?
        sponsors[sponsor].money_left : the_value;
    return the_value;
}
