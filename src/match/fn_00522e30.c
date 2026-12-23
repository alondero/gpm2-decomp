// MATCH: exact
// Oracle function at virtual address 0x00522e30.

#include "result.h"

extern char fastest_pit_times[];
extern int finisher_is_ahead();
extern int append_result();
extern int memcpy();

int insert_result(int times, int buffer)
{
    int k;
    int goes_first_4;
    int j;
    int this_flag;

    k = 0;
    this_flag = 0;
    if (*(short *)(times + 0x30c) == 0) {
        append_result(times, buffer);
    }
    else {
        *(short *)(*(short *)(times + 0x30c) * 0x1a + times + 0xe) = *(short *)(buffer + 0xe);
        *(short *)(*(short *)(times + 0x30c) * 0x1a + times + 6) = 0x270f;
        for (; *(short *)(times + 0x30c) >= k; k++) {
            if ((*(short *)(k * 0x1a + times + 0xe) == *(short *)(buffer + 0xe) && finisher_is_ahead(buffer, k * 0x1a + times) != 0) || *(short *)(k * 0x1a + times + 0xe) < *(short *)(buffer + 0xe)) {
                goes_first_4 = 1;
            }
            else {
                goes_first_4 = 0;
            }
            if (times == (int)fastest_pit_times) {
                goes_first_4 = finisher_is_ahead(buffer, k * 0x1a + times);
            }
            if (goes_first_4 != 0) {
                for (j = *(short *)(times + 0x30c); j >= k; j--) {
                    memcpy((j + 1) * 0x1a + times, j * 0x1a + times, 0x1a);
                }
                memcpy(k * 0x1a + times, buffer, 0x1a);
                if (times == (int)qualifying_times) {
                    *(short *)(k * 0x1a + times + 0x10) = 1;
                }
                (*(short *)(times + 0x30c))++;
                break;
            }
            else {
                if (*(short *)(k * 0x1a + times + 2) == *(short *)(buffer + 2)) {
                    return 0;
                }
            }
        }
    }
    for (k = 0; *(short *)(times + 0x30c) > k; k++) {
        if (*(short *)(k * 0x1a + times + 2) == *(short *)(buffer + 2)) {
            if (this_flag == 0) {
                this_flag = 1;
            }
            else {
                for (j = k; *(short *)(times + 0x30c) > j; j++) {
                    memcpy(j * 0x1a + times, (j + 1) * 0x1a + times, 0x1a);
                }
                (*(short *)(times + 0x30c))--;
                break;
            }
        }
    }
    return 1;
}
