// MATCH: exact
// Oracle function at virtual address 0x004ec420.

#include "driver.h"

extern unsigned char DAT_005b0b10;
extern unsigned int page_choice_1;
unsigned int compare_unsigned(unsigned int *param_1, unsigned int *param_2);
int qsort();

void FUN_004ec420(void)
{
    int local_1dc;
    unsigned char abStack_1d8 [464];
    int local_8;

    page_choice_1 = 0;
    for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
        abStack_1d8[local_8 * 6] = (unsigned char)local_8;
        *(unsigned int *)((int)&local_1dc + local_8 * 6) =
            0xffffff - (unsigned int)drivers[local_8].season_points;
        if (drivers[local_8].season_races != 0) {
            *(int *)((int)&local_1dc + local_8 * 6) =
                *(int *)((int)&local_1dc + local_8 * 6) - 0x14;
            page_choice_1 = page_choice_1 + 1;
        }
    }
    qsort(&local_1dc, 0x4e, 6, compare_unsigned);
    for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
        *(unsigned char **)(&DAT_005b0b10 + local_8 * 4) =
            &drivers[(unsigned int)abStack_1d8[local_8 * 6]];
    }
}
