// MATCH: exact
// Oracle function at virtual address 0x00521730.

#include "result.h"
#include "car.h"

extern int unused_0;
extern char car_incident;
extern short laps_to_run;
extern short car_count;
int rand();

void sort_running_order(void)
{
    int the_inner;
    int this_final_loop;
    int the_row;
    int the_temp_time;
    int indices_6[39];
    int valid_count_9;
    int times_7[39];
    int temp_swap_2;
    int pass_a;
    int scores_8[39];

    valid_count_9 = 0;
    pass_a = 0;
    for (the_row = 0; the_row < 0x27; the_row = the_row + 1) {
        indices_6[the_row] = the_row;
        if (8 <= cars[the_row].status) {
            times_7[the_row] = -3;
            scores_8[the_row] = -3;
            goto row_valid_done;
        }
        valid_count_9 = valid_count_9 + 1;
        times_7[the_row] =
            (((race_times[the_row].minutes * 6000 + race_times[the_row].seconds * 100) * 1 + race_times[the_row].hours * 360000) * 1 + (int)race_times[the_row].fraction / 100) * 1;
        scores_8[the_row] = (int)race_times[the_row].laps;
        if ((cars[the_row].state == 0x82) &&
            (laps_to_run <= race_times[the_row].laps)) {
            scores_8[the_row] = scores_8[the_row] - 1;
        }
        if (cars[the_row].state == 0x87) {
            scores_8[the_row] = scores_8[the_row] + 10;
        }
    row_valid_done:
        ;
    }
    do {
    sort_outer_start:
        for (the_row = 0; the_row < 0x26; the_row = the_row + 1) {
            for (the_inner = 0; the_inner < 0x26; the_inner = the_inner + 1) {
                if (scores_8[the_inner] < scores_8[the_inner + 1]) {
                    the_temp_time = times_7[the_inner + 1];
                    times_7[the_inner + 1] = times_7[the_inner];
                    times_7[the_inner] = the_temp_time;
                    temp_swap_2 = scores_8[the_inner + 1];
                    scores_8[the_inner + 1] = scores_8[the_inner];
                    scores_8[the_inner] = temp_swap_2;
                    temp_swap_2 = indices_6[the_inner + 1];
                    indices_6[the_inner + 1] = indices_6[the_inner];
                    indices_6[the_inner] = temp_swap_2;
                    continue;
                }
                if ((scores_8[the_inner] == scores_8[the_inner + 1]) &&
                    (times_7[the_inner + 1] < times_7[the_inner])) {
                    the_temp_time = times_7[the_inner + 1];
                    times_7[the_inner + 1] = times_7[the_inner];
                    times_7[the_inner] = the_temp_time;
                    temp_swap_2 = scores_8[the_inner + 1];
                    scores_8[the_inner + 1] = scores_8[the_inner];
                    scores_8[the_inner] = temp_swap_2;
                    temp_swap_2 = indices_6[the_inner + 1];
                    indices_6[the_inner + 1] = indices_6[the_inner];
                    indices_6[the_inner] = temp_swap_2;
                    continue;
                }
            }
        }
        if (scores_8[1] + 4 < scores_8[0]) {
            scores_8[0] = scores_8[1] - 2;
            race_times[indices_6[0]].laps = (short)scores_8[0];
            pass_a = pass_a + 1;
            if (pass_a < 3) {
                goto sort_outer_start;
            }
        }
    } while (0);
    for (the_inner = 0; the_inner < 0x27; the_inner = the_inner + 1) {
        cars[indices_6[the_inner]].position = (short)the_inner;
    }
    for (this_final_loop = 0; this_final_loop < car_count; this_final_loop = this_final_loop + 1) {
        if ((cars[this_final_loop].state == 0x96) &&
            ((int)race_times[this_final_loop].laps < laps_to_run - 4)) {
            (&car_incident)[this_final_loop] = (char)((rand() << 4) / 0x7fff);
            if (((&car_incident)[this_final_loop] == 0) ||
                ((((&car_incident)[this_final_loop] == '\r' || ((&car_incident)[this_final_loop] == 14)) ||
                ((&car_incident)[this_final_loop] == 'G')))) {
                (&car_incident)[this_final_loop] = 10;
            }
            cars[this_final_loop].state = 0x82;
        }
    }
}
