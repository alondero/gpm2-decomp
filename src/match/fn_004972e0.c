// MATCH: exact
// Oracle function at virtual address 0x004972e0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef rand
#undef sprintf
#undef strcpy
#include "coverage.h"
#include "lap.h"
#include "testing.h"
#include "result.h"
#include "track.h"
#include "car.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int network_player;
extern int network_mode;
extern char DAT_00638810;
extern char DAT_00638812;
extern char DAT_00638814;
extern char DAT_00638816;
extern char DAT_00638818;
extern char DAT_0063881a;
extern char DAT_0063881c;
extern int DAT_00638ba8;
extern short focus_car;
extern short leader_lap;
extern char lap_positions;
extern short first_finisher;
extern char car_incident;
extern char DAT_00651250;
extern char DAT_00651252;
extern char DAT_00651254;
extern char DAT_00651256;
extern char DAT_00651258;
extern char DAT_0065125a;
extern char DAT_0065125c;
extern char DAT_00662c80;
extern short DAT_0066d128;
extern short DAT_0066d12a;
extern short DAT_0066d12c;
extern char DAT_0066d110;
extern short DAT_0066d16e;
extern short DAT_0066d170;
extern short DAT_0066d172;
extern unsigned char DAT_0066d188;
extern short cars_finished;
extern short track_points;
extern char DAT_0066d3e0;
extern char DAT_0066d3e2;
extern char DAT_0066d3e4;
extern char DAT_0066d3e6;
extern char DAT_0066d3e8;
extern short race_view_on;
extern unsigned char session_type;
extern char DAT_0066dea0;
extern char DAT_0066dea4;
extern char DAT_0066dea8;
extern unsigned short race_flags;
extern int coverage_queue_length;
extern char DAT_0066e540;
extern short cars_on_track;
extern short two_cars_view_on;
extern char DAT_0069cbb0;
extern short season_tracks;
extern short race_index;
extern short DAT_006ac454;
extern short DAT_006ac458;
extern short DAT_006ac45a;
extern short DAT_006ac45c;
extern char DAT_006ac440;
extern short DAT_006ac49e;
extern short DAT_006ac4a0;
extern short DAT_006ac4a2;
extern unsigned char DAT_006ac4b8;
extern char DAT_006b1ca0;
extern char DAT_006b65f0;
extern char DAT_006b6608;
extern char DAT_006b660a;
extern char DAT_006b660c;
extern char DAT_006b664e;
extern char DAT_006b6650;
extern char DAT_006b6652;
extern char text_buffer;
extern short player_team;
extern int main_window;
extern int app_instance;
extern short track_number;
extern short lap_record_broken;
unsigned char * driver_name(int driver);
int setup_becomes_known(int team, int seat);
int update_race_panel(unsigned int mask, unsigned int now);
int compound_for_weather();
int work_out_car_score(int car);
int record_split_time(int car, int split);
int wear_car(int car);
int car_in_place(int place);
int refresh_windows(void);
int keep_best_lap(int car);
char car_is_in_pits(int car);
int play_commentary(int kind, unsigned int flags, int phrase, int value_1, int value_2, int value_3, int value_4);
unsigned int time_is_faster(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);
int redraw_window(int window);
int find_window(int kind);
int finish_test_run(int was_completed);
void fit_new_tyres(int car, int compound, int wear_in);
int report_car_incident(int car, unsigned int other_car, unsigned int incident, int component);
int plan_incident(int car, unsigned char incident);
int add_race_time(int times, int car, int race_hours, int race_minutes, int race_seconds, int race_fraction, int lap);
int car_number(int car);
int add_two_cars_message(unsigned int message, unsigned int car, unsigned int other_car);
int report_incident(unsigned int incident, int car, int other_car);
int show_network_message(unsigned int handle, unsigned int text, unsigned int title, unsigned int flags);
int send_race_text(unsigned char kind, unsigned int target, unsigned int unused_window, char *first, char *second, unsigned char extra);
int send_race_action(unsigned int must_be_kept, unsigned int car, unsigned int action, unsigned int param_4, unsigned int param_5);
int rand();
int sprintf();
int strcpy();

char finish_lap(int car)
{
    char *this_slot9;
    char *slot10_2;
    char *this_slot8;
    char *slot7_2;
    char *slot5_2;
    char *slot6_2;
    char *slot4_2;
    char *slot3_2;
    char *slot2_2;
    char *slot1_2;
    char *slot0_2;
    char text_d[100];
    char text_4[100];
    int k;
    int j;
    int this_car;
    int this_other_car;
    unsigned char *local_70;
    unsigned char *local_6c;
    char this_text[100];

    local_6c = &lap_times[car][(unsigned int)cars[car].lap];
    local_70 = &race_time_at_lap[car][(unsigned int)cars[car].lap];
    if (((cars[car].lap_minutes < 1) &&
        (0 < cars[car].lap)) &&
        (cars[car].lap_seconds < 0x1e)) {
        return 0;
    }
    cars[car].lap++;
    cars[car].laps_since_pit++;
    cars[car].laps_left--;
    if (cars[car].laps_since_pit == 1) {
        setup_becomes_known((int)cars[car].team,
            cars[car].seat);
    }
    wear_car(car);
    work_out_car_score(car);
    keep_best_lap(car, 1);
    if ((session_type == 5) &&
        (teams[cars[car].team].control == 1)) {
        this_other_car = (rand() * 10) / 0x7fff;
        if (this_other_car == 0) {
            if (cars[car].position < 0x10) {
                play_commentary(0x33, 0, 3, (int)(char)drivers[cars[car].driver].id, (int)cars[car].position, 0
                    , 0);
            }
        }
        else if (this_other_car == 1) {
            if (cars[car].position < 0x10) {
                if (((int)cars[car].position) <
                    cars[car].grid_slot) {
                    play_commentary(0x33, 0, 9, (int)(char)drivers[cars[car].driver].id,
                        (int)cars[car].position, 0, 0);
                }
                if (cars[car].grid_slot <
                    ((int)cars[car].position)) {
                    play_commentary(0x33, 0, 10,
                        (int)(char)drivers[cars[car].driver].id,
                        (int)cars[car].position, 0, 0);
                }
            }
        }
        else if (((this_other_car == 2) && (0x19 < cars[car].lap)) &&
            (cars[car].position < 3)) {
            play_commentary(0x33, 0, 0x13,
                teams[cars[car].team].name, 0, 0,
                0);
        }
        else if (this_other_car == 3) {
            this_car = (unsigned int)current_track.laps - (cars[car].lap - 1);
            if ((1 < this_car) && (this_car < 0x14)) {
                play_commentary(0x33, 0, 0x16,
                    (int)(char)drivers[cars[car].driver].id, 0, 0,
                    this_car);
            }
        }
        else if (this_other_car == 4) {
            if ((0x28 < cars[car].lap) &&
                (1 < cars[car].position)) {
                play_commentary(0x33, 0, 0x29,
                    (int)(char)drivers[cars[car].driver].id, 0, 0, 0);
            }
        }
        else if ((((this_other_car == 5) && (9 < cars[car].lap)) &&
            (cars[car].lap < 0xf)) &&
            (cars[car].position < 6)) {
            play_commentary(0x3e, 0, 4, (int)(char)drivers[cars[car].driver].id,
                0, 0, 0);
        }
    }
    else if ((session_type == 5) && ((rand() * 100) / 0x7fff == 0)) {
        if ((rand() * 3) / 0x7fff == 0) {
            play_commentary(0x33, 0, 0x28,
                (int)(char)drivers[cars[car].driver].id,
                teams[cars[car].team].name, 0, 0)
                ;
        }
        else {
            play_commentary(0x33, 0, 0x1e,
                (int)(char)drivers[cars[car].driver].id,
                (int)cars[car].position, 0, 0);
        }
    }
    if ((short)leader_lap < (short)(unsigned short)cars[car].lap) {
        leader_lap = (unsigned short)cars[car].lap;
        if (((network_mode != 0) && (network_player == 0)) && (session_type == 5)) {
            send_race_action(1, 0, 0x65, leader_lap, 0);
            update_race_panel(1, 1);
        }
        if (session_type == 5) {
            this_other_car = car_in_place(cars[car].position + 1);
            this_car = car_in_place(cars[car].position + 2);
            if (((car_is_in_pits(car) == 0) && (car_is_in_pits(this_car) == 0)) &&
                (car_is_in_pits(this_other_car) == 0)) {
                if (cars[car].lap < 1) {
                    play_commentary(0x41, 0, 1, (int)(char)drivers[cars[car].driver].id, 0, 0, 0);
                }
                else {
                    if (((rand() * 2) / 0x7fff == 0) &&
                        (2 < cars[car].lap)) {
                        if ((rand() * 2) / 0x7fff == 0) {
                            play_commentary(0x33, 0, 0xb,
                                (int)(char)drivers[cars[car].driver].id,
                                (int)(char)drivers[cars[this_other_car].driver].id,
                                (int)(char)drivers[cars[this_car].driver].id,
                                cars[car].lap - 1);
                        }
                        else {
                            if ((rand() * 2) / 0x7fff == 0) {
                                play_commentary(0x33, 0, 0x20,
                                    teams[cars[car].team].name,
                                    (int)track_number, 0,
                                    cars[car].lap - 1);
                            }
                            else if (cars[car].lap < 0x28) {
                                play_commentary(0x33, 0, 0x25, 0, 0, 0,
                                    (int)cars[car].lap_target -
                                    (unsigned int)cars[car].lap);
                            }
                        }
                    }
                    else {
                        if (((rand() * 2) / 0x7fff == 0) &&
                            (2 < cars[car].laps_since_pit)) {
                            play_commentary(0x33, 0, 5, teams[cars[car].team].name,
                                teams[cars[this_other_car].team].name,
                                teams[cars[this_car].team].name,
                                cars[car].lap - 1);
                        }
                        else if (1 < cars[car].lap) {
                            play_commentary(0x33, 0, 0x10,
                                (int)(char)drivers[cars[car].driver].id,
                                (int)current_track.country, cars[car].lap - 1,
                                0);
                        }
                    }
                }
            }
        }
        if ((leader_lap == 3) && (session_type == 5)) {
            for (this_car = 0; this_car < 0x27; this_car = this_car + 1) {
                if (cars[this_car].status >= 8) {
                    continue;
                }
                if (cars[this_car].state == 0x87) {
                    continue;
                }
                if (cars[this_car].state == 0x82) {
                    continue;
                }
                if (cars[this_car].state == 0x8d) {
                    continue;
                }
                if (cars[this_car].state == 0x85) {
                    continue;
                }
                if (cars[this_car].state == 0x13) {
                    continue;
                }
                if (cars[this_car].state == 0x8e) {
                    continue;
                }
                this_other_car = (char)drivers[cars[this_car].driver].experience * 0x14 +
                    0xb;
                if ((rand() * this_other_car) / 0x7fff == 0) {
                    cars[this_car].pit_request = 3;
                    report_incident(9, this_car, 0xffffffff);
                    LoadStringA(app_instance, 0x2309, &text_buffer, 0xff);
                    slot0_2 = &text_buffer;
                    sprintf(this_text, slot0_2,
                        driver_name((int)cars[this_car].driver));
                    if (network_mode != 0) {
                        LoadStringA(app_instance, 0x2308, &text_buffer, 0xff);
                        slot1_2 = &text_buffer;
                        send_race_text(1, 0xfb, main_window, this_text, slot1_2, 0);
                    }
                    else {
                        if (race_view_on != 0) {
                            LoadStringA(app_instance, 0x2308, &text_buffer, 0xff);
                            slot2_2 = &text_buffer;
                            show_network_message(main_window, this_text, slot2_2, 0);
                        }
                    }
                    play_commentary(0x3f, 0, 1, (int)(char)drivers[cars[this_car].driver].id, 0, 0, 0);
                }
            }
        }
    }
    last_lap_times[car].driver =
        cars[car].driver;
    last_lap_times[car].team =
        cars[car].team;
    last_lap_times[car].laps =
        (unsigned short)cars[car].lap;
    last_lap_times[car].hours =
        cars[car].lap_hours;
    last_lap_times[car].minutes =
        cars[car].lap_minutes;
    last_lap_times[car].seconds =
        cars[car].lap_seconds;
    last_lap_times[car].fraction =
        cars[car].lap_fraction;
    race_times[car].driver =
        cars[car].driver;
    race_times[car].team =
        cars[car].team;
    race_times[car].laps =
        (unsigned short)cars[car].lap;
    if (((network_mode != 0) && (network_player == 0)) &&
        (teams[cars[car].team].control == 1)) {
        send_race_action(0, car, 0x6b, 0, 0);
    }
    if (1 < cars[car].lap) {
        race_times[car].fraction =
            (race_times[car].fraction * 1) +
            cars[car].lap_fraction;
        while (race_times[car].fraction >= 1000) {
            race_times[car].fraction -= 1000;
            race_times[car].seconds++;
        }
        race_times[car].seconds =
            (race_times[car].seconds * 1) +
            cars[car].lap_seconds;
        while (race_times[car].seconds >= 0x3c) {
            race_times[car].seconds -= 0x3c;
            race_times[car].minutes++;
        }
        race_times[car].minutes =
            (race_times[car].minutes * 1) +
            cars[car].lap_minutes;
        while (race_times[car].minutes >= 0x3c) {
            race_times[car].minutes -= 0x3c;
            race_times[car].hours++;
        }
        cars[car].race_hours =
            race_times[car].hours;
        cars[car].race_minutes =
            race_times[car].minutes;
        cars[car].race_seconds =
            race_times[car].seconds;
        cars[car].race_fraction =
            race_times[car].fraction;
        (&lap_positions)[car * 0x5a + (unsigned int)cars[car].lap - 1] =
            *(unsigned char *)(car * 0x606 + 0xc + DAT_00638ba8);
    }
    record_split_time(car, 0);
    *(unsigned short *)(local_70 + 2) = cars[car].race_hours;
    *(unsigned short *)(local_70 + 4) = cars[car].race_minutes;
    *(unsigned short *)(local_70 + 6) = cars[car].race_seconds;
    *(unsigned short *)(local_70 + 8) = cars[car].race_fraction;
    *(unsigned short *)(local_6c + 4) = cars[car].lap_minutes;
    *(unsigned short *)(local_6c + 6) = cars[car].lap_seconds;
    *(unsigned short *)(local_6c + 8) = cars[car].lap_fraction;
    if ((cars[car].laps_since_pit <= 0) ||
        (cars[car].lap <= 1)) {
        local_6c[0xb] = 0;
        goto lap_valid_done;
    }
    local_6c[0xb] = 1;
lap_valid_done:
    if (((teams[cars[car].team].control == 1) &&
        (3 < cars[car].lap)) &&
        (0x2f < cars[car].pit_wish)) {
        report_car_incident(car, car_number(car), 0x70, 0);
    }
    if ((((session_type == 5) && (cars[car].laps_since_pit >= 1)) ||
        ((session_type != 5 && (cars[car].laps_since_pit >= 1)))) &&
        (cars[car].state != 0x84)) {
        if ((race_view_on == 0) && (two_cars_view_on == 0)) {
            cars[car].state = 0x8d;
            if ((race_flags & 8) != 0) {
                for (j = 0; j < (int)(unsigned int)teams[player_team].test_laps;
                    j = j + 1) {
                    cars[car].tyres[(unsigned int)cars[car].tyre_set].condition = 100;
                    cars[car].fuel_laps = 10;
                    cars[car].stability = 100;
                    wear_car(car);
                }
            }
            else {
                wear_car(car);
                wear_car(car);
            }
            fit_new_tyres(car, compound_for_weather(), 0);
        }
        if ((time_is_faster(0, (int)cars[car].lap_minutes,
            (int)cars[car].lap_seconds,
            (int)cars[car].lap_fraction, 0,
            (int)cars[car].best_minutes,
            (int)cars[car].best_seconds,
            (int)cars[car].best_fraction) == 1) &&
            (0 < cars[car].lap_minutes)) {
            cars[car].best_minutes =
                cars[car].lap_minutes;
            cars[car].best_seconds =
                cars[car].lap_seconds;
            cars[car].best_fraction =
                cars[car].lap_fraction;
            cars[car].best_lap_number =
                (char)((unsigned int)cars[car].lap - 1);
            if ((race_view_on == 0) && (two_cars_view_on == 0)) {
                cars[car].best_lap_number =
                    (char)((unsigned int)cars[car].best_lap_number +
                    rand() * 2 / 0x7fff);
            }
            if ((race_flags & 8) != 0) {
                for (k = 0; k < 4; k = k + 1) {
                    if ((unsigned int)test_results[k].team ==
                        (int)cars[car].team) {
                        break;
                    }
                }
                if (time_is_faster(0, (int)cars[car].lap_minutes,
                    (int)cars[car].lap_seconds,
                    (int)cars[car].lap_fraction, 0,
                    test_results[k].minutes,
                    test_results[k].seconds,
                    test_results[k].fraction) == 1) {
                    test_results[k].driver = *(unsigned char *)(car * 0x606 + 0x22 + DAT_00638ba8);
                    test_results[k].minutes =
                        cars[car].lap_minutes;
                    test_results[k].seconds =
                        cars[car].lap_seconds;
                    test_results[k].fraction =
                        cars[car].lap_fraction;
                }
            }
            cars[car].best_lap_is_new = 1;
            cars[car].flags =
                (unsigned short)((int)cars[car].flags | 0x20);
            report_car_incident(car, car, 0x6f, 0);
            if (((rand() * 0x17) / 0x7fff == 0) && (7 < cars[car].lap)
                ) {
                play_commentary(0x33, 0, 0x24,
                    (int)(char)drivers[cars[car].driver].id, 0, 0, 0);
            }
            if (session_type == 2) {
                if (3 < cars[car].lap) {
                    play_commentary(0x49, 0, 3, (int)(char)drivers[cars[car].driver].id, 0, 0, 0);
                }
                else {
                    if ((rand() * 3) / 0x7fff == 0) {
                        play_commentary(0x49, 0, 2, (int)(char)drivers[cars[car].driver].id, 0, 0, 0);
                    }
                }
                add_race_time(&qualifying_times[0], car, 0,
                    (int)cars[car].lap_minutes,
                    (int)cars[car].lap_seconds,
                    (int)cars[car].lap_fraction, 0);
                redraw_window(find_window(5));
                redraw_window(find_window(6));
            }
        }
        if ((((session_type == 5) && (cars[car].laps_since_pit >= 1)) &&
            (0 < cars[car].lap_minutes)) &&
            (time_is_faster(0, (int)last_lap_times[car].minutes,
            (int)last_lap_times[car].seconds,
            (int)last_lap_times[car].fraction, 0, (int)session_track.lap_record_minutes,
            (int)session_track.lap_record_seconds, (int)session_track.lap_record_fraction) != 0)) {
            if (two_cars_view_on != 0) {
                play_commentary(0x33, 0, 1, (int)(char)drivers[cars[car].driver].id, (int)current_track.country, 0, 0);
            }
            else {
                play_commentary(0x33, 1, 1, (int)(char)drivers[cars[car].driver].id, (int)current_track.country, 0, 0);
            }
            report_incident(8, car, 0xffffffff);
            if (session_track.lap_record_minutes == 9999) {
                LoadStringA(app_instance, 0x3b98, &text_buffer, 0xff);
                slot3_2 = &text_buffer;
                sprintf(text_4, slot3_2, driver_name((int)cars[car].driver),
                    (int)cars[car].best_minutes,
                    (int)cars[car].best_seconds,
                    (int)cars[car].best_fraction);
            }
            else {
                LoadStringA(app_instance, 0x23ac, &text_buffer, 0xff);
                slot4_2 = &text_buffer;
                sprintf(text_4, slot4_2, driver_name((int)cars[car].driver),
                    (int)session_track.lap_record_minutes, (int)session_track.lap_record_seconds, (int)session_track.lap_record_fraction,
                    (int)cars[car].best_minutes,
                    (int)cars[car].best_seconds,
                    (int)cars[car].best_fraction);
            }
            if (network_mode != 0) {
                LoadStringA(app_instance, 0x23ad, &text_buffer, 0xff);
                slot6_2 = &text_buffer;
                send_race_text(1, 0xfb, main_window, text_4, slot6_2, 0);
            }
            else {
                if (race_view_on != 0) {
                    LoadStringA(app_instance, 0x23ad, &text_buffer, 0xff);
                    slot5_2 = &text_buffer;
                    show_network_message(main_window, text_4, slot5_2, 0);
                }
            }
            current_track.lap_record_minutes = cars[car].best_minutes;
            current_track.lap_record_seconds = cars[car].best_seconds;
            current_track.lap_record_fraction = cars[car].best_fraction;
            strcpy(current_track.lap_record_driver, (char *)driver_name((int)cars[car].driver));
            session_track.lap_record_minutes = cars[car].best_minutes;
            session_track.lap_record_seconds = cars[car].best_seconds;
            session_track.lap_record_fraction = cars[car].best_fraction;
            strcpy(session_track.lap_record_driver, (char *)driver_name((int)cars[car].driver));
            tracks[(short)(&season_tracks)[race_index]].lap_record_minutes =
                cars[car].best_minutes;
            tracks[(short)(&season_tracks)[race_index]].lap_record_seconds =
                cars[car].best_seconds;
            tracks[(short)(&season_tracks)[race_index]].lap_record_fraction =
                cars[car].best_fraction;
            strcpy(tracks[(short)(&season_tracks)[race_index]].lap_record_driver, (char *)driver_name((int)cars[car].driver));
        }
        else if (((session_type == 2) &&
            (((cars[car].laps_since_pit >= 1 && (race_view_on != 0)) ||
            ((cars[car].laps_since_pit >= 1 && (race_view_on == 0))))))
            && (time_is_faster(0, (int)cars[car].best_minutes,
            (int)cars[car].best_seconds,
            (int)cars[car].best_fraction, 0,
            (int)session_track.qualifying_record_minutes, (int)session_track.qualifying_record_seconds, (int)session_track.qualifying_record_fraction) != 0)) {
            report_incident(0x11, car, 0xffffffff);
            if (session_track.qualifying_record_minutes == 9999) {
                LoadStringA(app_instance, 0x3b97, &text_buffer, 0xff);
                slot7_2 = &text_buffer;
                sprintf(text_d, slot7_2, driver_name((int)cars[car].driver),
                    (int)cars[car].best_minutes,
                    (int)cars[car].best_seconds,
                    (int)cars[car].best_fraction);
            }
            else {
                LoadStringA(app_instance, 0x3b03, &text_buffer, 0xff);
                this_slot8 = &text_buffer;
                sprintf(text_d, this_slot8, driver_name((int)cars[car].driver),
                    (int)session_track.qualifying_record_minutes, (int)session_track.qualifying_record_seconds, (int)session_track.qualifying_record_fraction,
                    (int)cars[car].best_minutes,
                    (int)cars[car].best_seconds,
                    (int)cars[car].best_fraction);
            }
            lap_record_broken = 1;
            if (network_mode != 0) {
                LoadStringA(app_instance, 0x23ad, &text_buffer, 0xff);
                slot10_2 = &text_buffer;
                send_race_text(1, 0xfb, main_window, text_d, slot10_2, 0);
            }
            else {
                if (race_view_on != 0) {
                    play_commentary(0x49, 0, 0xb,
                        (int)(char)drivers[cars[car].driver].id, 0, 0, 0
                        );
                    LoadStringA(app_instance, 0x23ad, &text_buffer, 0xff);
                    this_slot9 = &text_buffer;
                    show_network_message(main_window, text_d, this_slot9, 0);
                }
            }
            current_track.qualifying_record_minutes = cars[car].best_minutes;
            current_track.qualifying_record_seconds = cars[car].best_seconds;
            current_track.qualifying_record_fraction = cars[car].best_fraction;
            strcpy(current_track.qualifying_record_driver, (char *)driver_name((int)cars[car].driver));
            session_track.qualifying_record_minutes = cars[car].best_minutes;
            session_track.qualifying_record_seconds = cars[car].best_seconds;
            session_track.qualifying_record_fraction = cars[car].best_fraction;
            strcpy(session_track.qualifying_record_driver, (char *)driver_name((int)cars[car].driver));
            tracks[(short)(&season_tracks)[race_index]].qualifying_record_minutes =
                cars[car].best_minutes;
            tracks[(short)(&season_tracks)[race_index]].qualifying_record_seconds =
                cars[car].best_seconds;
            tracks[(short)(&season_tracks)[race_index]].qualifying_record_fraction =
                cars[car].best_fraction;
            strcpy(tracks[(short)(&season_tracks)[race_index]].qualifying_record_driver, (char *)driver_name((int)cars[car].driver));
        }
    }
    if ((session_type != 5) ||
        (cars[car].lap != 1) || 0) {
        cars[car].lap_fraction = 0;
        cars[car].lap_seconds = 0;
        cars[car].lap_minutes = 0;
        cars[car].lap_hours = 0;
    }
    if ((((race_flags & 7) != 3) && (focus_car == car)) &&
        (((race_flags & 7) == 1 || ((race_flags & 7) == 2)))) {
        refresh_windows();
    }
    if (((session_type == 2) &&
        (cars[car].lap_target <=
        (short)(unsigned short)cars[car].lap)) ||
        ((session_type != 2 &&
        (cars[car].lap_target <
        (short)(unsigned short)cars[car].lap)))) {
        if (session_type != 2) {
            cars[car].lap--;
        }
        if ((session_type != 5) && (session_type != 4)) {
            cars[focus_car].pit_request = 2;
        }
        else {
            if (session_type == 5) {
                cars[car].state = 0x87;
                cars_finished++;
                add_race_time(&race_finishers[0], car, (int)cars[car].race_hours
                    , (int)cars[car].race_minutes,
                    (int)cars[car].race_seconds,
                    (int)cars[car].race_fraction,
                    cars[car].lap);
                if ((first_finisher == -1) || 0) {
                    first_finisher = (short)car;
                    tv_events[coverage_queue_length].kind = 9;
                    tv_events[coverage_queue_length].car = car;
                    tv_events[coverage_queue_length].other_car = 0xffffffff;
                    coverage_queue_length = coverage_queue_length + 1;
                    add_two_cars_message(6, car, 0);
                    for (this_car = 0; this_car < 0x27; this_car = this_car + 1) {
                        if (cars[this_car].status >= 8) {
                            continue;
                        }
                        if (cars[this_car].state == 0x87) {
                            continue;
                        }
                        if (cars[this_car].state == 0x82) {
                            continue;
                        }
                        if (cars[this_car].state == 0x8d) {
                            continue;
                        }
                        if (cars[this_car].state == 0x13) {
                            continue;
                        }
                        if (cars[this_car].state == 0x8e) {
                            continue;
                        }
                        cars[this_car].previous_state =
                            cars[this_car].state;
                        cars[this_car].state = 0x87;
                        (&car_incident)[this_car] = 0;
                    }
                }
            }
        }
        if (focus_car == car) {
            update_race_panel(4, 1);
        }
        return 1;
    }
    if (focus_car == car) {
        update_race_panel(4, 1);
    }
    if (((((int)session_track.laps >> 1) + 0xf <
        (int)(unsigned int)cars[car].lap) &&
        ((teams[cars[car].team].test_benefits & 0x10) == 0)
        ) && ((int)(unsigned int)cars[car].pit_wish <
        4 - (char)drivers[cars[car].driver].stamina)
        ) {
        cars[car].pit_wish =
            4 - (char)drivers[cars[car].driver].stamina;
    }
    if ((((rand() * 100) / 0x7fff <
        ((int)(unsigned int)cars[car].pit_wish * 1)) &&
        (cars[car].pit_wish < 100)) &&
        ((int)(char)drivers[cars[car].driver].reliability <=
        (rand() * 6) / 0x7fff)) {
        cars[car].pit_wish = 100;
        cars[car].incident_point =
            (rand() * (track_points - 4)) / 0x7fff + 2;
    }
    if (((session_type == 5) && (3 < cars[car].lap)) &&
        ((((cars[car].pit_wish < 100 &&
        ((7 < cars[car].position && (0xe < cars_on_track)))) &&
        (5 < teams[cars[car].team].last_position))
        && ((rand() * 0x3d) / 0x7fff == 0)))) {
        plan_incident(car, (rand() * 5) / 0x7fff + 5);
    }
    refresh_windows();
    if (((network_mode != 0) && (network_player == 0)) &&
        (teams[cars[car].team].control == 1)) {
        send_race_action(1, car, 0x69, 0, 0);
    }
    if ((((cars[car].state == 0x84) ||
        (cars[car].state == 0x85)) ||
        (cars[car].state == 0x86)) &&
        (((char)cars[car].tyres[(unsigned int)cars[car].tyre_set].condition == 0 ||
        (cars[car].fuel_laps == 0)))) {
        cars[car].pit_wish = 0;
    }
    if (((race_flags & 8) != 0) &&
        (1 <= cars[car].laps_since_pit)) {
        finish_test_run(1);
        return 1;
    }
    return 0;
}
