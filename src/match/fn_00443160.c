// MATCH: exact
// Oracle function at virtual address 0x00443160.

#include "track.h"
#include "staff.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern unsigned char DAT_006b6604;
extern unsigned char testing_costs;
int find_engineer(int team);
int find_mechanic(int team);

unsigned int cost_of_testing(int team, unsigned int track)
{
    int loop_2;
    int the_sum;
    unsigned int the_result;
    int this_second;
    int the_first;

    the_result = 50000;
    the_sum = 0;
    the_first = find_engineer(team);
    this_second = find_mechanic(team);
    for (loop_2 = 0; loop_2 < 5; loop_2 = loop_2 + 1) {
        the_sum = the_sum +
            ((int)mechanics[this_second].assistants[loop_2] +
            (int)engineers[the_first].assistants[loop_2]);
    }
    the_result = the_result + the_sum * 500;
    if ((unsigned int)teams[team].home_circuit != track) {
        the_result = the_result +
            (unsigned int)(*(int *)(&testing_costs +
            (unsigned int)teams[team].home_country * 4 +
            tracks[track].country * 0x54) * the_sum) / 100;
    }
    else {
        the_result = the_result / 10;
    }
    return the_result;
}
