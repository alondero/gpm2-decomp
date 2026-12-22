// MATCH: exact
// Oracle function at virtual address 0x00511670.

#include "staff.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern signed char DAT_006ad151[];
int find_mechanic();
int compare_unsigned();
void qsort(void *base, int count, int size, int (*compare)());

#pragma pack(push, 1)
struct team_order_entry {
    int score;
    unsigned char value;
    unsigned char unused;
};
#pragma pack(pop)

void rank_mechanics(int unused, char *out)
{
    struct team_order_entry entries[39];
    int index;
    int other_team;

    for (other_team = 0; other_team < 0xd; other_team++) {
        index = find_mechanic(other_team);
        entries[other_team].value = mechanics[index].team;
        entries[other_team].score = (mechanics[index].assistants[3]) * 5 +
            mechanics[index].assistants[2] * 2 +
            (char)mechanics[index].ability * 5 +
            *(short *)(DAT_006ad151 + index * 76 + 0x23) * 10 +
            mechanics[index].assistants[1];
    }
    qsort(entries, 0xd, 6, compare_unsigned);
    for (other_team = 0; other_team < 0xd; other_team++) {
        *out = entries[other_team].value;
        out++;
    }
}
