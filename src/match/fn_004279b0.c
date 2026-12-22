// MATCH: exact
// Oracle function at virtual address 0x004279b0.

#include "driver.h"
#include "team.h"

int find_driver(unsigned int team, unsigned int seat);

int weakest_test_driver(void)
{
    int the_best_value;
    int the_result;
    int this_best_index;
    int index_2;

    the_best_value = 0x7fff;
    for (index_2 = 0; index_2 < 0xd; index_2 = index_2 + 1) {
        if (teams[index_2].control == 0) {
            if ((int)(unsigned int)drivers[find_driver(index_2, 0) - 1].season_points <
                (int)(unsigned int)(unsigned short)the_best_value) {
                if (find_driver(index_2, 2) != 0) {
                    the_best_value = (unsigned int)drivers[find_driver(index_2, 0) - 1].season_points;
                    this_best_index = index_2;
                }
            }
        }
    }
    the_result = find_driver(this_best_index, 2) - 1;
    return the_result;
}
