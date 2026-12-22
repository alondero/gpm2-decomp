// MATCH: exact
// Oracle function at virtual address 0x00528120.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "lap.h"
#include "result.h"
#include "car.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern short announced_fastest_car;
extern char car_out_text;
extern short DAT_006b1cb2;
extern short qualifying_count;
extern char text_buffer;
extern int app_instance;
unsigned char * driver_name(int driver);
int play_commentary(int kind, unsigned int flags, int param_3, int param_4, int param_5, int param_6, int param_7);
unsigned int time_is_faster(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);
int add_car_out(int car, int kind, unsigned int value);
int sprintf();
int strcpy();

void show_qualifying_news(void)
{
    int format_2;
    int this_format;
    int format_6;
    int format;
    int format_5;
    int the_format;
    int b;
    int this_team;
    int p;
    int local_8;
    int car_2;
    char text_9[200];

    local_8 = 0;
    text_9[0] = 0;
    this_team = 0;
    for (; (this_team < 0xe && (!local_8)); this_team = this_team + 1) {
        if (teams[this_team].control == 1) {
            b = 0;
            for (; (b < 3 && (!local_8)); b = b + 1) {
                car_2 = (int)teams[this_team].race_driver[b];
                if (0 <= car_2) {
                    if (((cars[car_2].told_not_qualifying == 0) &&
                        (cars[car_2].grid_slot < 0x1e)) &&
                        ((&DAT_006b1cb2)[cars[car_2].grid_slot * 0xd] == 2)) {
                        LoadStringA(app_instance, 0x2702, &text_buffer, 0xff);
                        the_format = (int)&text_buffer;
                        sprintf(text_9, the_format, driver_name((int)cars[car_2].driver));
                        cars[car_2].told_not_qualifying = 1;
                        local_8 = 1;
                    }
                    else if ((cars[car_2].provisional_grid_slot <
                        cars[car_2].grid_slot) &&
                        (cars[car_2].provisional_grid_slot != 9999)) {
                        LoadStringA(app_instance, 0x2706, &text_buffer, 0xff);
                        format_5 = (int)&text_buffer;
                        sprintf(text_9, format_5, driver_name((int)cars[car_2].driver));
                        local_8 = 1;
                    }
                    else if ((cars[car_2].grid_slot <
                        cars[car_2].provisional_grid_slot) &&
                        (cars[car_2].provisional_grid_slot != 9999)) {
                        LoadStringA(app_instance, 0x2705, &text_buffer, 0xff);
                        format = (int)&text_buffer;
                        sprintf(text_9, format, driver_name((int)cars[car_2].driver));
                        local_8 = 1;
                    }
                    else {
                        if ((time_is_faster(0, (int)last_lap_times[car_2].minutes,
                            (int)last_lap_times[car_2].seconds,
                            (int)last_lap_times[car_2].fraction, 0,
                            (int)cars[car_2].reported_minutes,
                            (int)cars[car_2].reported_seconds,
                            (int)cars[car_2].reported_fraction) != 0) &&
                            (cars[car_2].reported_minutes != 9999) &&
                            (0 < cars[car_2].lap) &&
                            (lap_times[car_2][(unsigned int)cars[car_2].lap - 1].is_clean == 1)) {
                            LoadStringA(app_instance, 0x2704, &text_buffer, 0xff);
                            format_6 = (int)&text_buffer;
                            sprintf(text_9, format_6, driver_name((int)cars[car_2].driver));
                            local_8 = 1;
                        }
                    }
                    if ((cars[car_2].grid_slot < 0x1e) &&
                        ((&DAT_006b1cb2)[cars[car_2].grid_slot * 0xd] != 0)) {
                        cars[car_2].provisional_grid_slot =
                            cars[car_2].grid_slot;
                        cars[car_2].reported_minutes =
                            last_lap_times[car_2].minutes;
                        cars[car_2].reported_seconds =
                            last_lap_times[car_2].seconds;
                        cars[car_2].reported_fraction =
                            last_lap_times[car_2].fraction;
                    }
                }
            }
        }
    }
    if ((3 < qualifying_count) && (qualifying_times[0].car != announced_fastest_car)) {
        LoadStringA(app_instance, 0x2707, &text_buffer, 0xff);
        this_format = (int)&text_buffer;
        sprintf(text_9, this_format, driver_name((int)qualifying_times[0].driver));
        announced_fastest_car = qualifying_times[0].car;
        local_8 = 1;
        play_commentary(0x49, 0, 9, (int)(char)drivers[qualifying_times[0].driver].id, 0, 0, 0);
    }
    for (this_team = 0; (this_team < 0xe && (!local_8)); this_team = this_team + 1) {
        if (teams[this_team].control == 1) {
            b = 0;
            for (; (b < 3 && (!local_8)); b = b + 1) {
                car_2 = (int)teams[this_team].race_driver[b];
                if ((0 <= car_2) &&
                    ((cars[car_2].grid_slot < 0x1e &&
                    ((&DAT_006b1cb2)[cars[car_2].grid_slot * 0xd] != 0)))) {
                    for (p = 0; p < cars[car_2].grid_slot;
                        p = p + 1) {
                        if ((teams[qualifying_times[p].team].control == 0) &&
                            (cars[car_2].told_beaten_by[qualifying_times[p].car] == 0)) {
                            cars[car_2].told_beaten_by[qualifying_times[p].car] = 1;
                            LoadStringA(app_instance, 0x2703, &text_buffer, 0xff);
                            format_2 = (int)&text_buffer;
                            sprintf(text_9, format_2, driver_name((int)qualifying_times[p].driver),
                                driver_name((int)cars[car_2].driver));
                            local_8 = 1;
                        }
                    }
                }
            }
        }
        else {
            break;
        }
    }
    if ((local_8) && (text_9[0] != 0)) {
        strcpy(&car_out_text, text_9);
        add_car_out(car_2, 0x1b, 0);
    }
}
