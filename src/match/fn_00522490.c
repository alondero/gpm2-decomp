// MATCH: exact
// Oracle function at virtual address 0x00522490.

#include "car.h"

int last_split_passed(int car)
{
    int local_8;
    int result_2;
    int local_9;
    int local_14;
    int local_12;
    int unread_k;
    int i;
    int result_k;
    int local_1;

    result_2 = -1;
    result_k = -1;
    local_8 = -1;
    local_14 = -1;
    local_1 = -1;
    local_12 = -1;
    return cars[car].last_split;
    for (i = 0; i < 3; i++) {
        unread_k = 1;
        result_k = result_2;
        switch (i) {
        case 0:
            local_9 = (int)cars[car].time_at_line;
            break;
        case 1:
            local_9 = (int)cars[car].time_at_split_1;
            break;
        case 2:
            local_9 = (int)cars[car].time_at_split_2;
            break;
        }
        if (*(short *)(local_9) != -1) {
            if (*(short *)(local_9 + 2) > local_8) {
                result_2 = i;
            }
            else {
                if (*(short *)(local_9 + 2) == local_8) {
                    if (*(short *)(local_9 + 4) > local_14) {
                        result_2 = i;
                    }
                    else {
                        if (*(short *)(local_9 + 4) == local_14) {
                            if (*(short *)(local_9 + 6) > local_1) {
                                result_2 = i;
                            }
                            else {
                                if (*(short *)(local_9 + 6) == local_1 && *(short *)(local_9 + 8) > local_12) {
                                    result_2 = i;
                                }
                            }
                        }
                    }
                }
            }
            if (result_k != result_2) {
                local_8 = *(short *)(local_9 + 2);
                local_14 = *(short *)(local_9 + 4);
                local_1 = *(short *)(local_9 + 6);
                local_12 = *(short *)(local_9 + 8);
            }
        }
    }
    return result_2;
}
