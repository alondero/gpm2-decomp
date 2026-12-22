// MATCH: exact
// Oracle function at virtual address 0x00511670.

#include "staff.h"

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

void FUN_00511670(int unused, char *out)
{
    struct team_order_entry entries[39];
    int index;
    int ii;

    for (ii = 0; ii < 0xd; ii++) {
        index = find_mechanic(ii);
        entries[ii].value = mechanics[index].team;
        entries[ii].score = ((mechanics[index].assistants[3] + 0) * 1) * 5 +
            (mechanics[index].assistants[2] * 1) * 2 +
            (char)mechanics[index].ability * 5 +
            *(short *)(DAT_006ad151 + index * 76 + 0x23) * 10 +
            mechanics[index].assistants[1];
    }
    qsort(entries, 0xd, 6, compare_unsigned);
    for (ii = 0; ii < 0xd; ii++) {
        *out = entries[ii].value;
        out++;
    }
}
