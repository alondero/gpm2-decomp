// MATCH: exact
// Oracle function at virtual address 0x004fc400.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define rand rand_hidden
#define strcpy strcpy_hidden
#define strrchr strrchr_hidden
#include <windows.h>
#undef atoi
#undef rand
#undef strcpy
#undef strrchr
#include "control.h"
#include "result.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int testing_car;
extern int DAT_0058a5fc;
extern unsigned short race_flags;
extern unsigned char page_text;
extern char DAT_00692fac;
extern unsigned char DAT_0069eb30;
extern char DAT_006b47d6;
extern char DAT_006b4804;
extern short player_team;
extern int window_handle;
extern int control_count;
extern int current_window;
int setup_becomes_known(int team, int seat);
int stop_race_clock(void);
unsigned int time_is_faster(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);
int part_can_be_changed(int team, int seat, int component);
int store_window(int window, unsigned int handle);
int show_test_report_page();
int set_cursor(int cursor_id);
int atoi();
int rand();
int strcpy();
int strrchr();

void FUN_004fc400(int param_1)
{
    unsigned int training_area_3;
    short *rec_4;
    unsigned short *out_3;
    char *the_cache;
    char this_text[200];
    short *this_rowptr;
    int the_counter;
    int car_2;
    int this_flag;

    stop_race_clock();
    race_flags = race_flags | 0x20;
    for (the_counter = 0; the_counter < control_count; the_counter = the_counter + 1) {
        *(unsigned int *)(&DAT_00692fac + the_counter * 0x40) =
            *(unsigned int *)(&DAT_00692fac + the_counter * 0x40) & 0xfffffffc;
    }
    store_window(current_window, window_handle);
    stop_race_clock();
    rec_4 = (short *)(teams[(int)player_team].tests[teams[(int)player_team].test_count].value);
    ((char *)rec_4)[0xc] = 0;
    out_3 = (unsigned short *)((char *)rec_4 + 0x1a);
    *rec_4 = cars[testing_car].driver;
    car_2 = (int)*rec_4;
    strcpy(this_text, (char *)(teams[(int)player_team].setup_name[DAT_0058a5fc]));
    the_cache = strrchr(this_text, 0x5c);
    if (the_cache == (char *)0x0) {
        the_cache = strrchr(this_text, 0x3a);
        if (the_cache == (char *)0x0) {
            strcpy((char *)rec_4 + 2, this_text);
        }
    }
    if (the_cache != (char *)0x0) {
        strcpy((char *)rec_4 + 2, the_cache + 1);
    }
    the_cache = strrchr((char *)rec_4 + 2, 0x2e);
    if (the_cache != (char *)0x0) {
        *the_cache = 0;
    }
    rec_4[9] = last_lap_times[testing_car].minutes;
    rec_4[10] = last_lap_times[testing_car].seconds;
    rec_4[0xb] = last_lap_times[testing_car].fraction;
    rec_4[0x15] = (short)param_1;
    if (*(int *)(&DAT_006b4804 + DAT_0058a5fc * 0x90 + (int)player_team * 0x1b0) != 0) {
        *out_3 = 0x2723;
        out_3 = out_3 + 2;
    }
    if (param_1 != 0) {
        training_area_3 = (unsigned int)teams[(int)player_team].training_area;
        teams[(int)player_team].training_result[training_area_3] =
            teams[(int)player_team].training_result[training_area_3] + 4;
        setup_becomes_known((int)player_team, drivers[car_2].seat);
        switch(training_area_3) {
        case 1:
            if ((teams[(int)player_team].test_laps > 10) &&
                ((rand() * 3) / 0x7fff == 0)) {
                *out_3 = 0x3b40;
            }
            else {
                *out_3 = 0x3b41;
            }
            out_3 = out_3 + 2;
            break;
        case 2:
            if (((rand() * 10) / 0x7fff == 0) &&
                (0x1e < teams[(int)player_team].test_laps)) {
                if ((char)drivers[car_2].quickness < 4) {
                    drivers[car_2].quickness++;
                }
                *out_3 = 0x3b42;
            }
            else {
                *out_3 = 0x3b43;
            }
            out_3 = out_3 + 2;
            break;
        case 3:
            if (((rand() * 10) / 0x7fff == 0) ||
                (teams[(int)player_team].training_result[3] != 0)) {
                *out_3 = 0x3b44;
            }
            else {
                *out_3 = 0x3b45;
            }
            out_3 = out_3 + 2;
            break;
        case 4:
            if ((rand() * 10) / 0x7fff == 0) {
                if ((char)drivers[car_2].stamina < 4) {
                    drivers[car_2].stamina++;
                }
                *out_3 = 0x3b49;
            }
            else {
                *out_3 = 0x3b4a;
            }
            out_3 = out_3 + 2;
            break;
        case 5:
            if ((teams[(int)player_team].test_laps < 10) ||
                ((rand() * 2) / 0x7fff == 0)) {
                *out_3 = 0x3b4c;
            }
            else {
                *out_3 = 0x3b4b;
            }
            out_3 = out_3 + 2;
        default:
            break;
        }
    }
    for (the_counter = 0; the_counter < 0x13; the_counter = the_counter + 1) {
        if ((part_can_be_changed((int)player_team, DAT_0058a5fc, the_counter) != 0) &&
            ((unsigned char)(&DAT_006b47d6)[the_counter + (int)player_team * 0x1b0 + DAT_0058a5fc * 0x90] == 0)) {
            *out_3 = 0x2724;
            *(short *)(out_3 + 1) = (short)the_counter;
            out_3 = out_3 + 2;
            the_counter = 100;
            break;
        }
    }
    if ((drivers[car_2].races != 0) &&
        (0x32 < atoi(&page_text + 0x1c2))) {
        *out_3 = 0x2725;
        out_3 = out_3 + 2;
    }
    this_flag = 0;
    if (0 < teams[(int)player_team].test_count) {
        this_flag = 1;
        for (the_counter = 0; the_counter < teams[(int)player_team].test_count;
            the_counter = the_counter + 1) {
            this_rowptr = (short *)((char *)((int (*)[926])0)[(int)player_team] + the_counter * 0x34 + (int)&DAT_0069eb30 + 0xbd4);
            if (time_is_faster(0, (int)rec_4[9], (int)rec_4[10], (int)rec_4[0xb], 0,
                (int)this_rowptr[2], (int)this_rowptr[3], (int)this_rowptr[4]) != 0) {
            }
            else {
                this_flag = 0;
            }
        }
    }
    if (this_flag == 1) {
        *out_3 = 0x2726;
        out_3 = out_3 + 2;
    }
    if (chassis[(int)player_team][DAT_0058a5fc].season_built ==
        teams[(int)player_team].newest_chassis) {
        if (teams[(int)player_team].chassis_test_laps < 300) {
            *out_3 = 0x2727;
        }
        else {
            *out_3 = 0x2728;
        }
        out_3 = out_3 + 2;
    }
    else {
        if (teams[(int)player_team].engine_test_laps < 100) {
            *out_3 = 0x272a;
        }
        else {
            *out_3 = 0x2729;
        }
        out_3 = out_3 + 2;
    }
    ((char *)rec_4)[0xc] = (char)((int)out_3 - (int)((char *)rec_4 + 0x1a) >> 2);
    ++teams[(int)player_team].test_count;
    show_test_report_page();
    set_cursor(0x7f00);
}
