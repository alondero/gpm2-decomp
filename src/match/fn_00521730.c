// MATCH: exact
// Oracle function at virtual address 0x00521730.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand
#include "result.h"
#include "car.h"

extern int unused_0;
extern int DAT_00638ba8;
extern char car_incident;
extern char DAT_00651254;
extern char DAT_00651256;
extern char DAT_00651258;
extern char DAT_0065125a;
extern char DAT_0065125c;
extern short DAT_0066d252;
extern short car_count;
int rand();

void FUN_00521730(void)
{
    struct {
        int inner;
        int final_loop;
        int row;
        int temp_time;
        int indices[39];
        int valid_count;
        int times[39];
        int temp_swap;
        int pass;
        int scores[39];
    } f;

    f.valid_count = 0;
    f.pass = 0;
    for (f.row = 0; f.row < 0x27; f.row = f.row + 1) {
        f.indices[f.row] = f.row;
        if (8 <= cars[f.row].status) {
            f.times[f.row] = -3;
            f.scores[f.row] = -3;
            goto row_valid_done;
        }
        f.valid_count = f.valid_count + 1;
        f.times[f.row] =
            (((race_times[f.row].minutes * 6000 + race_times[f.row].seconds * 100) * 1 + race_times[f.row].hours * 360000) * 1 + (int)race_times[f.row].fraction / 100) * 1;
        f.scores[f.row] = (int)race_times[f.row].laps;
        if ((cars[f.row].state == 0x82) &&
            (DAT_0066d252 <= race_times[f.row].laps)) {
            f.scores[f.row] = f.scores[f.row] - 1;
        }
        if (cars[f.row].state == 0x87) {
            f.scores[f.row] = f.scores[f.row] + 10;
        }
    row_valid_done:
        ;
    }
    do {
    sort_outer_start:
        for (f.row = 0; f.row < 0x26; f.row = f.row + 1) {
            for (f.inner = 0; f.inner < 0x26; f.inner = f.inner + 1) {
                if (f.scores[f.inner] < f.scores[f.inner + 1]) {
                    f.temp_time = f.times[f.inner + 1];
                    f.times[f.inner + 1] = f.times[f.inner];
                    f.times[f.inner] = f.temp_time;
                    f.temp_swap = f.scores[f.inner + 1];
                    f.scores[f.inner + 1] = f.scores[f.inner];
                    f.scores[f.inner] = f.temp_swap;
                    f.temp_swap = f.indices[f.inner + 1];
                    f.indices[f.inner + 1] = f.indices[f.inner];
                    f.indices[f.inner] = f.temp_swap;
                    continue;
                }
                if ((f.scores[f.inner] == f.scores[f.inner + 1]) &&
                    (f.times[f.inner + 1] < f.times[f.inner])) {
                    f.temp_time = f.times[f.inner + 1];
                    f.times[f.inner + 1] = f.times[f.inner];
                    f.times[f.inner] = f.temp_time;
                    f.temp_swap = f.scores[f.inner + 1];
                    f.scores[f.inner + 1] = f.scores[f.inner];
                    f.scores[f.inner] = f.temp_swap;
                    f.temp_swap = f.indices[f.inner + 1];
                    f.indices[f.inner + 1] = f.indices[f.inner];
                    f.indices[f.inner] = f.temp_swap;
                    continue;
                }
            }
        }
        if (f.scores[1] + 4 < f.scores[0]) {
            f.scores[0] = f.scores[1] - 2;
            race_times[f.indices[0]].laps = (short)f.scores[0];
            f.pass = f.pass + 1;
            if (f.pass < 3) {
                goto sort_outer_start;
            }
        }
    } while (0);
    for (f.inner = 0; f.inner < 0x27; f.inner = f.inner + 1) {
        cars[f.indices[f.inner]].position = (short)f.inner;
    }
    for (f.final_loop = 0; f.final_loop < car_count; f.final_loop = f.final_loop + 1) {
        if ((cars[f.final_loop].state == 0x96) &&
            ((int)race_times[f.final_loop].laps < DAT_0066d252 - 4)) {
            (&car_incident)[f.final_loop] = (char)((rand() << 4) / 0x7fff);
            if (((&car_incident)[f.final_loop] == 0) ||
                ((((&car_incident)[f.final_loop] == '\r' || ((&car_incident)[f.final_loop] == 14)) ||
                ((&car_incident)[f.final_loop] == 'G')))) {
                (&car_incident)[f.final_loop] = 10;
            }
            cars[f.final_loop].state = 0x82;
        }
    }
}
