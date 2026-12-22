// MATCH: exact
// Oracle function at virtual address 0x004ec420.

#include "driver.h"

extern unsigned char drivers_by_points;
extern unsigned int page_choice_1;
unsigned int compare_unsigned(unsigned int *param_1, unsigned int *param_2);
int qsort();

void sort_drivers_by_points(void)
{
    int local_1dc;
    unsigned char abStack_1d8 [464];
    int driver_2;

    page_choice_1 = 0;
    for (driver_2 = 0; driver_2 < 0x4e; driver_2 = driver_2 + 1) {
        abStack_1d8[driver_2 * 6] = (unsigned char)driver_2;
        *(unsigned int *)((int)&local_1dc + driver_2 * 6) =
            0xffffff - (unsigned int)drivers[driver_2].season_points;
        if (drivers[driver_2].season_races != 0) {
            *(int *)((int)&local_1dc + driver_2 * 6) =
                *(int *)((int)&local_1dc + driver_2 * 6) - 0x14;
            page_choice_1 = page_choice_1 + 1;
        }
    }
    qsort(&local_1dc, 0x4e, 6, compare_unsigned);
    for (driver_2 = 0; driver_2 < 0x4e; driver_2 = driver_2 + 1) {
        *(unsigned char **)(&drivers_by_points + driver_2 * 4) =
            &drivers[(unsigned int)abStack_1d8[driver_2 * 6]];
    }
}
