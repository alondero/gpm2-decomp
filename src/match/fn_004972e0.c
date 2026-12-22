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
extern short DAT_00645fc6;
extern char DAT_0064666f;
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
extern short DAT_0066d24e;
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
extern int DAT_0066e50c;
extern char DAT_0066e540;
extern short DAT_0067d82c;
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
extern short _DAT_0064604c;
unsigned char * driver_name(int driver);
int FUN_0046ed50(int team, int seat);
int update_race_panel(unsigned int mask, unsigned int now);
int FUN_00487130();
int FUN_004952d0(int car);
int FUN_0049a8f0(int car, int param_2);
int FUN_0049bba0(int car);
int car_in_place(int place);
int FUN_004a1850(void);
int FUN_004a18f0(int car);
char FUN_004aba40(int car);
int play_commentary(int kind, unsigned int flags, int param_3, int param_4, int param_5, int param_6, int param_7);
unsigned int FUN_004c3230(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
int redraw_window(int window);
int find_window(int kind);
int FUN_004fc400(int param_1);
void FUN_0050ca80(int car, int param_2, int param_3);
int FUN_005126f0(int car, unsigned int other_car, unsigned int incident, int component);
int FUN_0051f7e0(int car, unsigned char param_2);
int FUN_00522da0(int param_1, int car, int race_hours, int race_minutes, int race_seconds, int race_fraction, int lap);
int car_number(int car);
int FUN_0052e550(unsigned int car, unsigned int other_car, unsigned int pit_request);
int FUN_0052e690(unsigned int incident, int car, int other_car);
int FUN_00531b00(unsigned int handle, unsigned int text, unsigned int title, unsigned int flags);
int FUN_00531b70(unsigned char param_1, unsigned int target, unsigned int unused, char *first, char *second, unsigned char extra);
int send_race_action(unsigned int param_1, unsigned int car, unsigned int action, unsigned int param_4, unsigned int param_5);
int rand();
int sprintf();
int strcpy();

char FUN_004972e0(int car)
{
    struct frame {
        char *slot9;
        char *slot10;
        char *slot8;
        char *slot7;
        char *slot5;
        char *slot6;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        char text [100];
        char text_2 [100];
        int i;
        int j;
        int car;
        int other_car;
        unsigned char *local_70;
        unsigned char *local_6c;
        char text_3 [100];
    } f;

    f.local_6c = &DAT_0066e540 +
        car * 0x438 + (unsigned int)cars[car].lap * 0xc;
    f.local_70 = &DAT_00662c80 +
        car * 0x438 + (unsigned int)cars[car].lap * 0xc;
    if (((cars[car].lap_minutes < 1) &&
        (0 < cars[car].lap)) &&
        (cars[car].lap_seconds < 0x1e)) {
        return 0;
    }
    (cars[car].lap)++;
    (cars[car].laps_since_pit)++;
    (cars[car].laps_left)--;
    if (cars[car].laps_since_pit == 1) {
        FUN_0046ed50((int)cars[car].team,
            cars[car].seat);
    }
    FUN_0049bba0(car);
    FUN_004952d0(car);
    FUN_004a18f0(car, 1);
    if ((session_type == 5) &&
        (teams[cars[car].team].control == 1)) {
        f.other_car = (rand() * 10) / 0x7fff;
        if (f.other_car == 0) {
            if (cars[car].position < 0x10) {
                play_commentary(0x33, 0, 3, (int)(char)drivers[cars[car].driver].id, (int)cars[car].position, 0
                    , 0);
            }
        }
        else if (f.other_car == 1) {
            if (cars[car].position < 0x10) {
                if (((int)cars[car].position | 0) <
                    cars[car].grid_slot) {
                    play_commentary(0x33, 0, 9, (int)(char)drivers[cars[car].driver].id,
                        (int)cars[car].position, 0, 0);
                }
                if (cars[car].grid_slot <
                    ((int)cars[car].position | 0)) {
                    play_commentary(0x33, 0, 10,
                        (int)(char)drivers[cars[car].driver].id,
                        (int)cars[car].position, 0, 0);
                }
            }
        }
        else if (((f.other_car == 2) && (0x19 < cars[car].lap)) &&
            (cars[car].position < 3)) {
            play_commentary(0x33, 0, 0x13,
                teams[cars[car].team].name, 0, 0,
                0);
        }
        else if (f.other_car == 3) {
            f.car = (unsigned int)current_track.laps - (cars[car].lap - 1);
            if ((1 < f.car) && (f.car < 0x14)) {
                play_commentary(0x33, 0, 0x16,
                    (int)(char)drivers[cars[car].driver].id, 0, 0,
                    f.car);
            }
        }
        else if (f.other_car == 4) {
            if ((0x28 < cars[car].lap) &&
                (1 < cars[car].position)) {
                play_commentary(0x33, 0, 0x29,
                    (int)(char)drivers[cars[car].driver].id, 0, 0, 0);
            }
        }
        else if ((((f.other_car == 5) && (9 < cars[car].lap)) &&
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
    if ((short)DAT_00645fc6 < (short)(unsigned short)cars[car].lap) {
        DAT_00645fc6 = (unsigned short)cars[car].lap;
        if (((network_mode != 0) && (network_player == 0)) && (session_type == 5)) {
            send_race_action(1, 0, 0x65, DAT_00645fc6, 0);
            update_race_panel(1, 1);
        }
        if (session_type == 5) {
            f.other_car = car_in_place(cars[car].position + 1);
            f.car = car_in_place(cars[car].position + 2);
            if (((FUN_004aba40(car) == 0) && (FUN_004aba40(f.car) == 0)) &&
                (FUN_004aba40(f.other_car) == 0)) {
                if (cars[car].lap < 1) {
                    play_commentary(0x41, 0, 1, (int)(char)drivers[cars[car].driver].id, 0, 0, 0);
                }
                else {
                    if (((rand() * 2) / 0x7fff == 0) &&
                        (2 < cars[car].lap)) {
                        if ((rand() * 2) / 0x7fff == 0) {
                            play_commentary(0x33, 0, 0xb,
                                (int)(char)drivers[cars[car].driver].id,
                                (int)(char)drivers[cars[f.other_car].driver].id,
                                (int)(char)drivers[cars[f.car].driver].id,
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
                                teams[cars[f.other_car].team].name,
                                teams[cars[f.car].team].name,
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
        if ((DAT_00645fc6 == 3) && (session_type == 5)) {
            for (f.car = 0; f.car < 0x27; f.car = f.car + 1) {
                if (cars[f.car].status >= 8) {
                    continue;
                }
                if (cars[f.car].state == 0x87) {
                    continue;
                }
                if (cars[f.car].state == 0x82) {
                    continue;
                }
                if (cars[f.car].state == 0x8d) {
                    continue;
                }
                if (cars[f.car].state == 0x85) {
                    continue;
                }
                if (cars[f.car].state == 0x13) {
                    continue;
                }
                if (cars[f.car].state == 0x8e) {
                    continue;
                }
                f.other_car = (char)drivers[cars[f.car].driver].experience * 0x14 +
                    0xb;
                if ((rand() * f.other_car) / 0x7fff == 0) {
                    cars[f.car].pit_request = 3;
                    FUN_0052e690(9, f.car, 0xffffffff);
                    LoadStringA(app_instance, 0x2309, &text_buffer, 0xff);
                    f.slot0 = &text_buffer;
                    sprintf(f.text_3, f.slot0,
                        driver_name((int)cars[f.car].driver));
                    if (network_mode != 0) {
                        LoadStringA(app_instance, 0x2308, &text_buffer, 0xff);
                        f.slot1 = &text_buffer;
                        FUN_00531b70(1, 0xfb, main_window, f.text_3, f.slot1, 0);
                    }
                    else {
                        if (race_view_on != 0) {
                            LoadStringA(app_instance, 0x2308, &text_buffer, 0xff);
                            f.slot2 = &text_buffer;
                            FUN_00531b00(main_window, f.text_3, f.slot2, 0);
                        }
                    }
                    play_commentary(0x3f, 0, 1, (int)(char)drivers[cars[f.car].driver].id, 0, 0, 0);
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
            (race_times[car].seconds)++;
        }
        race_times[car].seconds =
            (race_times[car].seconds * 1) +
            cars[car].lap_seconds;
        while (race_times[car].seconds >= 0x3c) {
            race_times[car].seconds -= 0x3c;
            (race_times[car].minutes)++;
        }
        race_times[car].minutes =
            (race_times[car].minutes * 1) +
            cars[car].lap_minutes;
        while (race_times[car].minutes >= 0x3c) {
            race_times[car].minutes -= 0x3c;
            (race_times[car].hours)++;
        }
        cars[car].race_hours =
            race_times[car].hours;
        cars[car].race_minutes =
            race_times[car].minutes;
        cars[car].race_seconds =
            race_times[car].seconds;
        cars[car].race_fraction =
            race_times[car].fraction;
        (&DAT_0064666f)[car * 0x5a + (unsigned int)cars[car].lap] =
            *(unsigned char *)(car * 0x606 + 0xc + DAT_00638ba8);
    }
    FUN_0049a8f0(car, 0);
    *(unsigned short *)(f.local_70 + 2) = cars[car].race_hours;
    *(unsigned short *)(f.local_70 + 4) = cars[car].race_minutes;
    *(unsigned short *)(f.local_70 + 6) = cars[car].race_seconds;
    *(unsigned short *)(f.local_70 + 8) = cars[car].race_fraction;
    *(unsigned short *)(f.local_6c + 4) = cars[car].lap_minutes;
    *(unsigned short *)(f.local_6c + 6) = cars[car].lap_seconds;
    *(unsigned short *)(f.local_6c + 8) = cars[car].lap_fraction;
    if ((cars[car].laps_since_pit <= 0) ||
        (cars[car].lap <= 1)) {
        f.local_6c[0xb] = 0;
        goto lap_valid_done;
    }
    f.local_6c[0xb] = 1;
lap_valid_done:
    if (((teams[cars[car].team].control == 1) &&
        (3 < cars[car].lap)) &&
        (0x2f < cars[car].pit_wish)) {
        FUN_005126f0(car, car_number(car), 0x70, 0);
    }
    if ((((session_type == 5) && (cars[car].laps_since_pit >= 1)) ||
        ((session_type != 5 && (cars[car].laps_since_pit >= 1)))) &&
        (cars[car].state != 0x84)) {
        if ((race_view_on == 0) && (two_cars_view_on == 0)) {
            cars[car].state = 0x8d;
            if ((race_flags & 8) != 0) {
                for (f.j = 0; f.j < (int)(unsigned int)teams[player_team].test_laps;
                    f.j = f.j + 1) {
                    cars[car].tyres[(unsigned int)cars[car].tyre_set].condition = 100;
                    cars[car].fuel_laps = 10;
                    cars[car].stability = 100;
                    FUN_0049bba0(car);
                }
            }
            else {
                FUN_0049bba0(car);
                FUN_0049bba0(car);
            }
            FUN_0050ca80(car, FUN_00487130(), 0);
        }
        if ((FUN_004c3230(0, (int)cars[car].lap_minutes,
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
                for (f.i = 0; f.i < 4; f.i = f.i + 1) {
                    if ((unsigned int)(unsigned char)(&DAT_0066d3e0)[f.i * 10] ==
                        (int)cars[car].team) {
                        break;
                    }
                }
                if (FUN_004c3230(0, (int)cars[car].lap_minutes,
                    (int)cars[car].lap_seconds,
                    (int)cars[car].lap_fraction, 0,
                    *(unsigned short *)(&DAT_0066d3e4 + f.i * 10),
                    *(unsigned short *)(&DAT_0066d3e6 + f.i * 10),
                    *(unsigned short *)(&DAT_0066d3e8 + f.i * 10)) == 1) {
                    (&DAT_0066d3e2)[f.i * 10] = *(unsigned char *)(car * 0x606 + 0x22 + DAT_00638ba8);
                    *(unsigned short *)(&DAT_0066d3e4 + f.i * 10) =
                        cars[car].lap_minutes;
                    *(unsigned short *)(&DAT_0066d3e6 + f.i * 10) =
                        cars[car].lap_seconds;
                    *(unsigned short *)(&DAT_0066d3e8 + f.i * 10) =
                        cars[car].lap_fraction;
                }
            }
            cars[car].best_lap_is_new = 1;
            cars[car].flags =
                (unsigned short)((int)cars[car].flags | 0x20);
            FUN_005126f0(car, car, 0x6f, 0);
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
                FUN_00522da0(&qualifying_times[0], car, 0,
                    (int)cars[car].lap_minutes,
                    (int)cars[car].lap_seconds,
                    (int)cars[car].lap_fraction, 0);
                redraw_window(find_window(5));
                redraw_window(find_window(6));
            }
        }
        if ((((session_type == 5) && (cars[car].laps_since_pit >= 1)) &&
            (0 < cars[car].lap_minutes)) &&
            (FUN_004c3230(0, (int)last_lap_times[car].minutes,
            (int)last_lap_times[car].seconds,
            (int)last_lap_times[car].fraction, 0, (int)session_track.lap_record_minutes,
            (int)session_track.lap_record_seconds, (int)session_track.lap_record_fraction) != 0)) {
            if (two_cars_view_on != 0) {
                play_commentary(0x33, 0, 1, (int)(char)drivers[cars[car].driver].id, (int)current_track.country, 0, 0);
            }
            else {
                play_commentary(0x33, 1, 1, (int)(char)drivers[cars[car].driver].id, (int)current_track.country, 0, 0);
            }
            FUN_0052e690(8, car, 0xffffffff);
            if (session_track.lap_record_minutes == 9999) {
                LoadStringA(app_instance, 0x3b98, &text_buffer, 0xff);
                f.slot3 = &text_buffer;
                sprintf(f.text_2, f.slot3, driver_name((int)cars[car].driver),
                    (int)cars[car].best_minutes,
                    (int)cars[car].best_seconds,
                    (int)cars[car].best_fraction);
            }
            else {
                LoadStringA(app_instance, 0x23ac, &text_buffer, 0xff);
                f.slot4 = &text_buffer;
                sprintf(f.text_2, f.slot4, driver_name((int)cars[car].driver),
                    (int)session_track.lap_record_minutes, (int)session_track.lap_record_seconds, (int)session_track.lap_record_fraction,
                    (int)cars[car].best_minutes,
                    (int)cars[car].best_seconds,
                    (int)cars[car].best_fraction);
            }
            if (network_mode != 0) {
                LoadStringA(app_instance, 0x23ad, &text_buffer, 0xff);
                f.slot6 = &text_buffer;
                FUN_00531b70(1, 0xfb, main_window, f.text_2, f.slot6, 0);
            }
            else {
                if (race_view_on != 0) {
                    LoadStringA(app_instance, 0x23ad, &text_buffer, 0xff);
                    f.slot5 = &text_buffer;
                    FUN_00531b00(main_window, f.text_2, f.slot5, 0);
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
            && (FUN_004c3230(0, (int)cars[car].best_minutes,
            (int)cars[car].best_seconds,
            (int)cars[car].best_fraction, 0,
            (int)session_track.qualifying_record_minutes, (int)session_track.qualifying_record_seconds, (int)session_track.qualifying_record_fraction) != 0)) {
            FUN_0052e690(0x11, car, 0xffffffff);
            if (session_track.qualifying_record_minutes == 9999) {
                LoadStringA(app_instance, 0x3b97, &text_buffer, 0xff);
                f.slot7 = &text_buffer;
                sprintf(f.text, f.slot7, driver_name((int)cars[car].driver),
                    (int)cars[car].best_minutes,
                    (int)cars[car].best_seconds,
                    (int)cars[car].best_fraction);
            }
            else {
                LoadStringA(app_instance, 0x3b03, &text_buffer, 0xff);
                f.slot8 = &text_buffer;
                sprintf(f.text, f.slot8, driver_name((int)cars[car].driver),
                    (int)session_track.qualifying_record_minutes, (int)session_track.qualifying_record_seconds, (int)session_track.qualifying_record_fraction,
                    (int)cars[car].best_minutes,
                    (int)cars[car].best_seconds,
                    (int)cars[car].best_fraction);
            }
            _DAT_0064604c = 1;
            if (network_mode != 0) {
                LoadStringA(app_instance, 0x23ad, &text_buffer, 0xff);
                f.slot10 = &text_buffer;
                FUN_00531b70(1, 0xfb, main_window, f.text, f.slot10, 0);
            }
            else {
                if (race_view_on != 0) {
                    play_commentary(0x49, 0, 0xb,
                        (int)(char)drivers[cars[car].driver].id, 0, 0, 0
                        );
                    LoadStringA(app_instance, 0x23ad, &text_buffer, 0xff);
                    f.slot9 = &text_buffer;
                    FUN_00531b00(main_window, f.text, f.slot9, 0);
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
        FUN_004a1850();
    }
    if (((session_type == 2) &&
        (cars[car].lap_target <=
        (short)(unsigned short)cars[car].lap)) ||
        ((session_type != 2 &&
        (cars[car].lap_target <
        (short)(unsigned short)cars[car].lap)))) {
        if (session_type != 2) {
            (cars[car].lap)--;
        }
        if ((session_type != 5) && (session_type != 4)) {
            cars[focus_car].pit_request = 2;
        }
        else {
            if (session_type == 5) {
                cars[car].state = 0x87;
                DAT_0066d24e++;
                FUN_00522da0(&race_finishers[0], car, (int)cars[car].race_hours
                    , (int)cars[car].race_minutes,
                    (int)cars[car].race_seconds,
                    (int)cars[car].race_fraction,
                    cars[car].lap);
                if ((first_finisher == -1) || 0) {
                    first_finisher = (short)car;
                    *(unsigned int *)(&DAT_0066dea0 + DAT_0066e50c * 0x10) = 9;
                    *(int *)(&DAT_0066dea4 + DAT_0066e50c * 0x10) = car;
                    *(unsigned int *)(&DAT_0066dea8 + DAT_0066e50c * 0x10) = 0xffffffff;
                    DAT_0066e50c = DAT_0066e50c + 1;
                    FUN_0052e550(6, car, 0);
                    for (f.car = 0; f.car < 0x27; f.car = f.car + 1) {
                        if (cars[f.car].status >= 8) {
                            continue;
                        }
                        if (cars[f.car].state == 0x87) {
                            continue;
                        }
                        if (cars[f.car].state == 0x82) {
                            continue;
                        }
                        if (cars[f.car].state == 0x8d) {
                            continue;
                        }
                        if (cars[f.car].state == 0x13) {
                            continue;
                        }
                        if (cars[f.car].state == 0x8e) {
                            continue;
                        }
                        cars[f.car].previous_state =
                            cars[f.car].state;
                        cars[f.car].state = 0x87;
                        (&car_incident)[f.car] = 0;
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
        ((teams[cars[car].team].field_0e1 & 0x10) == 0)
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
        ((7 < cars[car].position && (0xe < DAT_0067d82c)))) &&
        (5 < teams[cars[car].team].last_position))
        && ((rand() * 0x3d) / 0x7fff == 0)))) {
        FUN_0051f7e0(car, (rand() * 5) / 0x7fff + 5);
    }
    FUN_004a1850();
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
        FUN_004fc400(1);
        return 1;
    }
    return 0;
}
