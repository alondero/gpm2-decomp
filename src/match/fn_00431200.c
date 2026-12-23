// MATCH: exact
// Oracle function at virtual address 0x00431200.

#include "sponsor.h"

extern int rand();

void roll_sponsor_wealth(void)
{
    int group_sizes[5] = {6, 5, 4, 5, 6};
    int roll_8;
    int roll;
    int roll_3;
    int n;

    for (n = 0; n < 0x1a; n++) {
        do {
            roll_8 = rand() * 5 / 0x7fff;
        } while (group_sizes[roll_8] == 0);
        group_sizes[roll_8]--;
        roll = rand() * 3 / 0x7fff - 1;
        roll_3 = rand() * 3 / 0x7fff - 1;
        switch (roll_8) {
        case 0:
            sponsors[n].field_0a = roll + 5;
            sponsors[n].field_0c = roll_3 + 0xd;
            break;
        case 1:
            sponsors[n].field_0a = roll + 3;
            sponsors[n].field_0c = roll_3 + 0xb;
            break;
        case 2:
            sponsors[n].field_0a = roll + 7;
            sponsors[n].field_0c = roll_3 + 7;
            break;
        case 3:
            sponsors[n].field_0a = roll + 0xa;
            sponsors[n].field_0c = roll_3 + 5;
            break;
        default:
            sponsors[n].field_0a = roll + 0xd;
            sponsors[n].field_0c = roll_3 + 2;
            roll_8 = 4;
            break;
        }
        sponsors[n].wealth = roll_8;
    }
}
