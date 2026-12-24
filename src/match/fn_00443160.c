// MATCH: exact
// Oracle function at virtual address 0x00443160.

#include "track.h"
#include "staff.h"
#include "team.h"

extern unsigned char testing_costs;
int find_engineer(int team);
int find_mechanic(int team);

unsigned int cost_of_testing(int team, unsigned int track)
{
    int assistant;
    int mechanic_k;
    unsigned int the_result;
    int the_sum;
    int engineer_a;

    the_result = 50000;
    the_sum = 0;
    engineer_a = find_engineer(team);
    mechanic_k = find_mechanic(team);
    for (assistant = 0; assistant < 5; assistant = assistant + 1) {
        the_sum = the_sum +
            ((int)mechanics[mechanic_k].assistants[assistant] +
            (int)engineers[engineer_a].assistants[assistant]);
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
