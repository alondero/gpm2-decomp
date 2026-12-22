// MATCH: exact
// Oracle function at virtual address 0x004a8310.

#include "result.h"
#include "car.h"

extern unsigned int network_mode;
extern unsigned short coverage_follows_focus;
extern unsigned char spare_results;
unsigned int clear_result_table(int results);

void clear_race_results(void)
{
    int car;
    int local_8;

    car = 0;
    if (network_mode != 0) {
        local_8 = 0x200;
    }
    else {
        local_8 = 0;
    }
    for (car = 0; car < 0x1a; car = car + 1) {
        cars[car].flags = local_8;
    }
    if (network_mode != 0) {
        coverage_follows_focus = 0;
    }
    clear_result_table(&race_finishers[0]);
    clear_result_table(&qualifying_times[0]);
    clear_result_table(&spare_results);
}
