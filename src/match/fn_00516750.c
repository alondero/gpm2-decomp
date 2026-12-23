// MATCH: exact
// Oracle function at virtual address 0x00516750.

#include "car.h"

int team_car(int, int);
int compare_unsigned(unsigned int *, unsigned int *);
void qsort(void *base, int count, int size, int (*compare)());

#pragma pack(push, 1)
struct session_order_entry {
    int score;
    unsigned char value;
    unsigned char unused;
};
#pragma pack(pop)

void sort_pit_laps(int team)
{
    int outer;
    int inner_3;
    int result_2;
    struct session_order_entry entries[4];

    for (outer = 0; outer < 2; outer++) {
        result_2 = team_car(outer, team);
        for (inner_3 = 0; inner_3 < 4; inner_3++) {
            entries[inner_3].value = inner_3;
            entries[inner_3].score = cars[result_2].pit_lap[inner_3];
        }
        qsort(entries, 4, 6, compare_unsigned);
        for (inner_3 = 0; inner_3 < 4; inner_3++) {
            if (inner_3 < 3 && entries[inner_3 + 1].score == entries[inner_3].score &&
                entries[inner_3 + 1].score != 0xff) {
                entries[inner_3 + 1].score++;
            } else if (entries[inner_3].score == 0) {
                entries[inner_3].score = 0xff;
            }
        }
        qsort(entries, 4, 6, compare_unsigned);
        for (inner_3 = 0; inner_3 < 4; inner_3++) {
            cars[result_2].pit_lap[inner_3] = entries[inner_3].score;
        }
    }
}
