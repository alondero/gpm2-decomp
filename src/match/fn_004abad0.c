// MATCH: exact
// Oracle function at virtual address 0x004abad0.

#include "car.h"
#include "driver.h"

int play_commentary(int param_1, unsigned int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int rand();

void FUN_004abad0(void)
{
    struct frame {
        int valid;
        int other_count;
        int table_count;
        int index;
        int active_count;
        int table [39];
    } f;

    f.active_count = 0;
    f.table_count = 0;
    f.other_count = 0;
    for (f.index = 0; f.index < 0x27; f.index++) {
        if ((cars[f.index].status == 5) ||
            (cars[f.index].status == 25)) {
            f.valid = 1;
        }
        else {
            f.valid = 0;
        }
        if (f.valid == 0) {
            goto scan_bottom;
        }
        f.active_count++;
        if (cars[f.index].state == 0x82) {
            f.table[f.table_count] =
                (int)(char)drivers[cars[f.index].driver].id;
            f.table_count++;
        }
        else {
            f.other_count++;
        }
    scan_bottom:
        ;
    }
    if (1 < f.table_count) {
        if (7 < f.table_count) {
            if ((rand() * 3) / 0x7fff == 0) {
                f.index = (rand() * 3) / 0x7fff;
                play_commentary(0x42, 0, 3, f.table[f.index], f.table[f.index + 1], f.table[f.index + 2], 0);
            }
            else {
                play_commentary(0x42, 0, 2, f.other_count, 0, 0, 0);
            }
        }
        else {
            play_commentary(0x42, 0, 1, f.table_count, 0, 0, 0);
        }
    }
}
