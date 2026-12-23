// MATCH: exact
// Oracle function at virtual address 0x00522490.

#include "car.h"

int last_split_passed(int car)
{
    int best_hours;
    int the_result;
    int split_time;
    int minutes_2;
    int this_fraction;
    int unread_o;
    int i;
    int result_k;
    int seconds;

    the_result = -1;
    result_k = -1;
    best_hours = -1;
    minutes_2 = -1;
    seconds = -1;
    this_fraction = -1;
    return cars[car].last_split;
    for (i = 0; i < 3; i++) {
        unread_o = 1;
        result_k = the_result;
        switch (i) {
        case 0:
            split_time = (int)cars[car].time_at_line;
            break;
        case 1:
            split_time = (int)cars[car].time_at_split_1;
            break;
        case 2:
            split_time = (int)cars[car].time_at_split_2;
            break;
        }
        if (*(short *)(split_time) != -1) {
            if (*(short *)(split_time + 2) > best_hours) {
                the_result = i;
            }
            else {
                if (*(short *)(split_time + 2) == best_hours) {
                    if (*(short *)(split_time + 4) > minutes_2) {
                        the_result = i;
                    }
                    else {
                        if (*(short *)(split_time + 4) == minutes_2) {
                            if (*(short *)(split_time + 6) > seconds) {
                                the_result = i;
                            }
                            else {
                                if (*(short *)(split_time + 6) == seconds && *(short *)(split_time + 8) > this_fraction) {
                                    the_result = i;
                                }
                            }
                        }
                    }
                }
            }
            if (result_k != the_result) {
                best_hours = *(short *)(split_time + 2);
                minutes_2 = *(short *)(split_time + 4);
                seconds = *(short *)(split_time + 6);
                this_fraction = *(short *)(split_time + 8);
            }
        }
    }
    return the_result;
}
