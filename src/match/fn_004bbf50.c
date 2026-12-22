// MATCH: exact
// Oracle function at virtual address 0x004bbf50.

#include "sponsor.h"

extern unsigned char DAT_005ca150;
extern unsigned char DAT_005ca154;
extern unsigned int DAT_005ca174;
extern unsigned int sponsor_order;
int sort_sponsors(void);

void FUN_004bbf50(void)
{
    int i;
    int this_count;
    int count;

    count = 0;
    sort_sponsors();
    this_count = 0;
    *(int *)(&DAT_005ca150 + count * 8) = this_count;
    for (i = 0; i < 0x1a; i = i + 1) {
        if (sponsors[(&sponsor_order)[i]].wealth != this_count) {
            *(int *)(&DAT_005ca154 + count * 8) = i - 1;
            count = count + 1;
            *(int *)(&DAT_005ca150 + count * 8) = i;
            this_count = this_count + 1;
        }
    }
    DAT_005ca174 = 0x1a;
}
