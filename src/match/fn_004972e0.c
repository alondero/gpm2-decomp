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
extern short DAT_0064745c;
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
extern short DAT_0066d40a;
extern unsigned char session_type;
extern char DAT_0066dea0;
extern char DAT_0066dea4;
extern char DAT_0066dea8;
extern unsigned short race_flags;
extern int DAT_0066e50c;
extern char DAT_0066e540;
extern short DAT_0067d82c;
extern short DAT_0067d9d6;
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
unsigned char * driver_name(int param_1);
int FUN_0046ed50(int param_1, int param_2);
int FUN_00482840(unsigned int param_1, unsigned int param_2);
int FUN_00487130();
int FUN_004952d0(int param_1);
int FUN_0049a8f0(int param_1, int param_2);
int FUN_0049bba0(int param_1);
int FUN_004a0a20(int param_1);
int FUN_004a1850(void);
int FUN_004a18f0(int param_1);
char FUN_004aba40(int param_1);
int play_commentary(int param_1, unsigned int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
unsigned int FUN_004c3230(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
int FUN_004f5770(int param_1);
int find_window(int param_1);
int FUN_004fc400(int param_1);
void FUN_0050ca80(int param_1, int param_2, int param_3);
int FUN_005126f0(int param_1, unsigned int param_2, unsigned int param_3, int param_4);
int FUN_0051f7e0(int param_1, unsigned char param_2);
int FUN_00522da0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int FUN_00527180(int param_1);
int FUN_0052e550(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0052e690(unsigned int param_1, int param_2, int param_3);
int FUN_00531b00(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00531b70(unsigned char param_1, unsigned int param_2, unsigned int param_3, char *param_4, char *param_5, unsigned char param_6);
int send_race_action(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int rand();
int sprintf();
int strcpy();

char FUN_004972e0(int param_1)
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
        char local_148 [100];
        char local_e4 [100];
        int local_80;
        int local_7c;
        int local_78;
        int local_74;
        unsigned char *local_70;
        unsigned char *local_6c;
        char local_68 [100];
    } f;

    f.local_6c = &DAT_0066e540 +
        param_1 * 0x438 + (unsigned int)cars[param_1].lap * 0xc;
    f.local_70 = &DAT_00662c80 +
        param_1 * 0x438 + (unsigned int)cars[param_1].lap * 0xc;
    if (((cars[param_1].lap_minutes < 1) &&
        (0 < cars[param_1].lap)) &&
        (cars[param_1].lap_seconds < 0x1e)) {
        return 0;
    }
    (cars[param_1].lap)++;
    (cars[param_1].laps_since_pit)++;
    (cars[param_1].laps_left)--;
    if (cars[param_1].laps_since_pit == 1) {
        FUN_0046ed50((int)cars[param_1].team,
            cars[param_1].seat);
    }
    FUN_0049bba0(param_1);
    FUN_004952d0(param_1);
    FUN_004a18f0(param_1, 1);
    if ((session_type == 5) &&
        (teams[cars[param_1].team].control == 1)) {
        f.local_74 = (rand() * 10) / 0x7fff;
        if (f.local_74 == 0) {
            if (cars[param_1].position < 0x10) {
                play_commentary(0x33, 0, 3, (int)(char)drivers[cars[param_1].driver].id, (int)cars[param_1].position, 0
                    , 0);
            }
        }
        else if (f.local_74 == 1) {
            if (cars[param_1].position < 0x10) {
                if (((int)cars[param_1].position | 0) <
                    cars[param_1].grid_slot) {
                    play_commentary(0x33, 0, 9, (int)(char)drivers[cars[param_1].driver].id,
                        (int)cars[param_1].position, 0, 0);
                }
                if (cars[param_1].grid_slot <
                    ((int)cars[param_1].position | 0)) {
                    play_commentary(0x33, 0, 10,
                        (int)(char)drivers[cars[param_1].driver].id,
                        (int)cars[param_1].position, 0, 0);
                }
            }
        }
        else if (((f.local_74 == 2) && (0x19 < cars[param_1].lap)) &&
            (cars[param_1].position < 3)) {
            play_commentary(0x33, 0, 0x13,
                teams[cars[param_1].team].name, 0, 0,
                0);
        }
        else if (f.local_74 == 3) {
            f.local_78 = (unsigned int)current_track.laps - (cars[param_1].lap - 1);
            if ((1 < f.local_78) && (f.local_78 < 0x14)) {
                play_commentary(0x33, 0, 0x16,
                    (int)(char)drivers[cars[param_1].driver].id, 0, 0,
                    f.local_78);
            }
        }
        else if (f.local_74 == 4) {
            if ((0x28 < cars[param_1].lap) &&
                (1 < cars[param_1].position)) {
                play_commentary(0x33, 0, 0x29,
                    (int)(char)drivers[cars[param_1].driver].id, 0, 0, 0);
            }
        }
        else if ((((f.local_74 == 5) && (9 < cars[param_1].lap)) &&
            (cars[param_1].lap < 0xf)) &&
            (cars[param_1].position < 6)) {
            play_commentary(0x3e, 0, 4, (int)(char)drivers[cars[param_1].driver].id,
                0, 0, 0);
        }
    }
    else if ((session_type == 5) && ((rand() * 100) / 0x7fff == 0)) {
        if ((rand() * 3) / 0x7fff == 0) {
            play_commentary(0x33, 0, 0x28,
                (int)(char)drivers[cars[param_1].driver].id,
                teams[cars[param_1].team].name, 0, 0)
                ;
        }
        else {
            play_commentary(0x33, 0, 0x1e,
                (int)(char)drivers[cars[param_1].driver].id,
                (int)cars[param_1].position, 0, 0);
        }
    }
    if ((short)DAT_00645fc6 < (short)(unsigned short)cars[param_1].lap) {
        DAT_00645fc6 = (unsigned short)cars[param_1].lap;
        if (((network_mode != 0) && (network_player == 0)) && (session_type == 5)) {
            send_race_action(1, 0, 0x65, DAT_00645fc6, 0);
            FUN_00482840(1, 1);
        }
        if (session_type == 5) {
            f.local_74 = FUN_004a0a20(cars[param_1].position + 1);
            f.local_78 = FUN_004a0a20(cars[param_1].position + 2);
            if (((FUN_004aba40(param_1) == 0) && (FUN_004aba40(f.local_78) == 0)) &&
                (FUN_004aba40(f.local_74) == 0)) {
                if (cars[param_1].lap < 1) {
                    play_commentary(0x41, 0, 1, (int)(char)drivers[cars[param_1].driver].id, 0, 0, 0);
                }
                else {
                    if (((rand() * 2) / 0x7fff == 0) &&
                        (2 < cars[param_1].lap)) {
                        if ((rand() * 2) / 0x7fff == 0) {
                            play_commentary(0x33, 0, 0xb,
                                (int)(char)drivers[cars[param_1].driver].id,
                                (int)(char)drivers[cars[f.local_74].driver].id,
                                (int)(char)drivers[cars[f.local_78].driver].id,
                                cars[param_1].lap - 1);
                        }
                        else {
                            if ((rand() * 2) / 0x7fff == 0) {
                                play_commentary(0x33, 0, 0x20,
                                    teams[cars[param_1].team].name,
                                    (int)track_number, 0,
                                    cars[param_1].lap - 1);
                            }
                            else if (cars[param_1].lap < 0x28) {
                                play_commentary(0x33, 0, 0x25, 0, 0, 0,
                                    (int)cars[param_1].lap_target -
                                    (unsigned int)cars[param_1].lap);
                            }
                        }
                    }
                    else {
                        if (((rand() * 2) / 0x7fff == 0) &&
                            (2 < cars[param_1].laps_since_pit)) {
                            play_commentary(0x33, 0, 5, teams[cars[param_1].team].name,
                                teams[cars[f.local_74].team].name,
                                teams[cars[f.local_78].team].name,
                                cars[param_1].lap - 1);
                        }
                        else if (1 < cars[param_1].lap) {
                            play_commentary(0x33, 0, 0x10,
                                (int)(char)drivers[cars[param_1].driver].id,
                                (int)current_track.country, cars[param_1].lap - 1,
                                0);
                        }
                    }
                }
            }
        }
        if ((DAT_00645fc6 == 3) && (session_type == 5)) {
            for (f.local_78 = 0; f.local_78 < 0x27; f.local_78 = f.local_78 + 1) {
                if (cars[f.local_78].status >= 8) {
                    continue;
                }
                if (cars[f.local_78].state == 0x87) {
                    continue;
                }
                if (cars[f.local_78].state == 0x82) {
                    continue;
                }
                if (cars[f.local_78].state == 0x8d) {
                    continue;
                }
                if (cars[f.local_78].state == 0x85) {
                    continue;
                }
                if (cars[f.local_78].state == 0x13) {
                    continue;
                }
                if (cars[f.local_78].state == 0x8e) {
                    continue;
                }
                f.local_74 = (char)drivers[cars[f.local_78].driver].experience * 0x14 +
                    0xb;
                if ((rand() * f.local_74) / 0x7fff == 0) {
                    cars[f.local_78].field_078 = 3;
                    FUN_0052e690(9, f.local_78, 0xffffffff);
                    LoadStringA(app_instance, 0x2309, &text_buffer, 0xff);
                    f.slot0 = &text_buffer;
                    sprintf(f.local_68, f.slot0,
                        driver_name((int)cars[f.local_78].driver));
                    if (network_mode != 0) {
                        LoadStringA(app_instance, 0x2308, &text_buffer, 0xff);
                        f.slot1 = &text_buffer;
                        FUN_00531b70(1, 0xfb, main_window, f.local_68, f.slot1, 0);
                    }
                    else {
                        if (DAT_0066d40a != 0) {
                            LoadStringA(app_instance, 0x2308, &text_buffer, 0xff);
                            f.slot2 = &text_buffer;
                            FUN_00531b00(main_window, f.local_68, f.slot2, 0);
                        }
                    }
                    play_commentary(0x3f, 0, 1, (int)(char)drivers[cars[f.local_78].driver].id, 0, 0, 0);
                }
            }
        }
    }
    *(unsigned short *)(&DAT_00638810 + param_1 * 0xe) =
        cars[param_1].driver;
    *(unsigned short *)(&DAT_00638812 + param_1 * 0xe) =
        cars[param_1].team;
    *(unsigned short *)(&DAT_00638814 + param_1 * 0xe) =
        (unsigned short)cars[param_1].lap;
    *(unsigned short *)(&DAT_00638816 + param_1 * 0xe) =
        cars[param_1].lap_hours;
    *(unsigned short *)(&DAT_00638818 + param_1 * 0xe) =
        cars[param_1].lap_minutes;
    *(unsigned short *)(&DAT_0063881a + param_1 * 0xe) =
        cars[param_1].lap_seconds;
    *(unsigned short *)(&DAT_0063881c + param_1 * 0xe) =
        cars[param_1].lap_fraction;
    *(unsigned short *)(&DAT_00651250 + param_1 * 0xe) =
        cars[param_1].driver;
    *(unsigned short *)(&DAT_00651252 + param_1 * 0xe) =
        cars[param_1].team;
    *(unsigned short *)(&DAT_00651254 + param_1 * 0xe) =
        (unsigned short)cars[param_1].lap;
    if (((network_mode != 0) && (network_player == 0)) &&
        (teams[cars[param_1].team].control == 1)) {
        send_race_action(0, param_1, 0x6b, 0, 0);
    }
    if (1 < cars[param_1].lap) {
        *(short *)(&DAT_0065125c + param_1 * 0xe) =
            (*(short *)(&DAT_0065125c + param_1 * 0xe) * 1) +
            cars[param_1].lap_fraction;
        while (*(short *)(&DAT_0065125c + param_1 * 0xe) >= 1000) {
            *(short *)(&DAT_0065125c + param_1 * 0xe) -= 1000;
            (*(short *)(&DAT_0065125a + param_1 * 0xe))++;
        }
        *(short *)(&DAT_0065125a + param_1 * 0xe) =
            (*(short *)(&DAT_0065125a + param_1 * 0xe) * 1) +
            cars[param_1].lap_seconds;
        while (*(short *)(&DAT_0065125a + param_1 * 0xe) >= 0x3c) {
            *(short *)(&DAT_0065125a + param_1 * 0xe) -= 0x3c;
            (*(short *)(&DAT_00651258 + param_1 * 0xe))++;
        }
        *(short *)(&DAT_00651258 + param_1 * 0xe) =
            (*(short *)(&DAT_00651258 + param_1 * 0xe) * 1) +
            cars[param_1].lap_minutes;
        while (*(short *)(&DAT_00651258 + param_1 * 0xe) >= 0x3c) {
            *(short *)(&DAT_00651258 + param_1 * 0xe) -= 0x3c;
            (*(short *)(&DAT_00651256 + param_1 * 0xe))++;
        }
        cars[param_1].race_hours =
            *(unsigned short *)(&DAT_00651256 + param_1 * 0xe);
        cars[param_1].race_minutes =
            *(unsigned short *)(&DAT_00651258 + param_1 * 0xe);
        cars[param_1].race_seconds =
            *(unsigned short *)(&DAT_0065125a + param_1 * 0xe);
        cars[param_1].race_fraction =
            *(unsigned short *)(&DAT_0065125c + param_1 * 0xe);
        (&DAT_0064666f)[param_1 * 0x5a + (unsigned int)cars[param_1].lap] =
            *(unsigned char *)(param_1 * 0x606 + 0xc + DAT_00638ba8);
    }
    FUN_0049a8f0(param_1, 0);
    *(unsigned short *)(f.local_70 + 2) = cars[param_1].race_hours;
    *(unsigned short *)(f.local_70 + 4) = cars[param_1].race_minutes;
    *(unsigned short *)(f.local_70 + 6) = cars[param_1].race_seconds;
    *(unsigned short *)(f.local_70 + 8) = cars[param_1].race_fraction;
    *(unsigned short *)(f.local_6c + 4) = cars[param_1].lap_minutes;
    *(unsigned short *)(f.local_6c + 6) = cars[param_1].lap_seconds;
    *(unsigned short *)(f.local_6c + 8) = cars[param_1].lap_fraction;
    if ((cars[param_1].laps_since_pit <= 0) ||
        (cars[param_1].lap <= 1)) {
        f.local_6c[0xb] = 0;
        goto lap_valid_done;
    }
    f.local_6c[0xb] = 1;
lap_valid_done:
    if (((teams[cars[param_1].team].control == 1) &&
        (3 < cars[param_1].lap)) &&
        (0x2f < cars[param_1].pit_wish)) {
        FUN_005126f0(param_1, FUN_00527180(param_1), 0x70, 0);
    }
    if ((((session_type == 5) && (cars[param_1].laps_since_pit >= 1)) ||
        ((session_type != 5 && (cars[param_1].laps_since_pit >= 1)))) &&
        (cars[param_1].state != 0x84)) {
        if ((DAT_0066d40a == 0) && (DAT_0067d9d6 == 0)) {
            cars[param_1].state = 0x8d;
            if ((race_flags & 8) != 0) {
                for (f.local_7c = 0; f.local_7c < (int)(unsigned int)teams[player_team].field_0dd;
                    f.local_7c = f.local_7c + 1) {
                    cars[param_1].tyres[(unsigned int)cars[param_1].tyre_set].condition = 100;
                    cars[param_1].fuel_laps = 10;
                    cars[param_1].stability = 100;
                    FUN_0049bba0(param_1);
                }
            }
            else {
                FUN_0049bba0(param_1);
                FUN_0049bba0(param_1);
            }
            FUN_0050ca80(param_1, FUN_00487130(), 0);
        }
        if ((FUN_004c3230(0, (int)cars[param_1].lap_minutes,
            (int)cars[param_1].lap_seconds,
            (int)cars[param_1].lap_fraction, 0,
            (int)cars[param_1].best_minutes,
            (int)cars[param_1].best_seconds,
            (int)cars[param_1].best_fraction) == 1) &&
            (0 < cars[param_1].lap_minutes)) {
            cars[param_1].best_minutes =
                cars[param_1].lap_minutes;
            cars[param_1].best_seconds =
                cars[param_1].lap_seconds;
            cars[param_1].best_fraction =
                cars[param_1].lap_fraction;
            cars[param_1].field_505 =
                (char)((unsigned int)cars[param_1].lap - 1);
            if ((DAT_0066d40a == 0) && (DAT_0067d9d6 == 0)) {
                cars[param_1].field_505 =
                    (char)((unsigned int)cars[param_1].field_505 +
                    rand() * 2 / 0x7fff);
            }
            if ((race_flags & 8) != 0) {
                for (f.local_80 = 0; f.local_80 < 4; f.local_80 = f.local_80 + 1) {
                    if ((unsigned int)(unsigned char)(&DAT_0066d3e0)[f.local_80 * 10] ==
                        (int)cars[param_1].team) {
                        break;
                    }
                }
                if (FUN_004c3230(0, (int)cars[param_1].lap_minutes,
                    (int)cars[param_1].lap_seconds,
                    (int)cars[param_1].lap_fraction, 0,
                    *(unsigned short *)(&DAT_0066d3e4 + f.local_80 * 10),
                    *(unsigned short *)(&DAT_0066d3e6 + f.local_80 * 10),
                    *(unsigned short *)(&DAT_0066d3e8 + f.local_80 * 10)) == 1) {
                    (&DAT_0066d3e2)[f.local_80 * 10] = *(unsigned char *)(param_1 * 0x606 + 0x22 + DAT_00638ba8);
                    *(unsigned short *)(&DAT_0066d3e4 + f.local_80 * 10) =
                        cars[param_1].lap_minutes;
                    *(unsigned short *)(&DAT_0066d3e6 + f.local_80 * 10) =
                        cars[param_1].lap_seconds;
                    *(unsigned short *)(&DAT_0066d3e8 + f.local_80 * 10) =
                        cars[param_1].lap_fraction;
                }
            }
            cars[param_1].field_504 = 1;
            cars[param_1].field_074 =
                (unsigned short)((int)cars[param_1].field_074 | 0x20);
            FUN_005126f0(param_1, param_1, 0x6f, 0);
            if (((rand() * 0x17) / 0x7fff == 0) && (7 < cars[param_1].lap)
                ) {
                play_commentary(0x33, 0, 0x24,
                    (int)(char)drivers[cars[param_1].driver].id, 0, 0, 0);
            }
            if (session_type == 2) {
                if (3 < cars[param_1].lap) {
                    play_commentary(0x49, 0, 3, (int)(char)drivers[cars[param_1].driver].id, 0, 0, 0);
                }
                else {
                    if ((rand() * 3) / 0x7fff == 0) {
                        play_commentary(0x49, 0, 2, (int)(char)drivers[cars[param_1].driver].id, 0, 0, 0);
                    }
                }
                FUN_00522da0(&DAT_006b1ca0, param_1, 0,
                    (int)cars[param_1].lap_minutes,
                    (int)cars[param_1].lap_seconds,
                    (int)cars[param_1].lap_fraction, 0);
                FUN_004f5770(find_window(5));
                FUN_004f5770(find_window(6));
            }
        }
        if ((((session_type == 5) && (cars[param_1].laps_since_pit >= 1)) &&
            (0 < cars[param_1].lap_minutes)) &&
            (FUN_004c3230(0, (int)*(short *)(&DAT_00638818 + param_1 * 0xe),
            (int)*(short *)(&DAT_0063881a + param_1 * 0xe),
            (int)*(short *)(&DAT_0063881c + param_1 * 0xe), 0, (int)session_track.lap_record_minutes,
            (int)session_track.lap_record_seconds, (int)session_track.lap_record_fraction) != 0)) {
            if (DAT_0067d9d6 != 0) {
                play_commentary(0x33, 0, 1, (int)(char)drivers[cars[param_1].driver].id, (int)current_track.country, 0, 0);
            }
            else {
                play_commentary(0x33, 1, 1, (int)(char)drivers[cars[param_1].driver].id, (int)current_track.country, 0, 0);
            }
            FUN_0052e690(8, param_1, 0xffffffff);
            if (session_track.lap_record_minutes == 9999) {
                LoadStringA(app_instance, 0x3b98, &text_buffer, 0xff);
                f.slot3 = &text_buffer;
                sprintf(f.local_e4, f.slot3, driver_name((int)cars[param_1].driver),
                    (int)cars[param_1].best_minutes,
                    (int)cars[param_1].best_seconds,
                    (int)cars[param_1].best_fraction);
            }
            else {
                LoadStringA(app_instance, 0x23ac, &text_buffer, 0xff);
                f.slot4 = &text_buffer;
                sprintf(f.local_e4, f.slot4, driver_name((int)cars[param_1].driver),
                    (int)session_track.lap_record_minutes, (int)session_track.lap_record_seconds, (int)session_track.lap_record_fraction,
                    (int)cars[param_1].best_minutes,
                    (int)cars[param_1].best_seconds,
                    (int)cars[param_1].best_fraction);
            }
            if (network_mode != 0) {
                LoadStringA(app_instance, 0x23ad, &text_buffer, 0xff);
                f.slot6 = &text_buffer;
                FUN_00531b70(1, 0xfb, main_window, f.local_e4, f.slot6, 0);
            }
            else {
                if (DAT_0066d40a != 0) {
                    LoadStringA(app_instance, 0x23ad, &text_buffer, 0xff);
                    f.slot5 = &text_buffer;
                    FUN_00531b00(main_window, f.local_e4, f.slot5, 0);
                }
            }
            current_track.lap_record_minutes = cars[param_1].best_minutes;
            current_track.lap_record_seconds = cars[param_1].best_seconds;
            current_track.lap_record_fraction = cars[param_1].best_fraction;
            strcpy(current_track.lap_record_driver, (char *)driver_name((int)cars[param_1].driver));
            session_track.lap_record_minutes = cars[param_1].best_minutes;
            session_track.lap_record_seconds = cars[param_1].best_seconds;
            session_track.lap_record_fraction = cars[param_1].best_fraction;
            strcpy(session_track.lap_record_driver, (char *)driver_name((int)cars[param_1].driver));
            tracks[(short)(&season_tracks)[race_index]].lap_record_minutes =
                cars[param_1].best_minutes;
            tracks[(short)(&season_tracks)[race_index]].lap_record_seconds =
                cars[param_1].best_seconds;
            tracks[(short)(&season_tracks)[race_index]].lap_record_fraction =
                cars[param_1].best_fraction;
            strcpy(tracks[(short)(&season_tracks)[race_index]].lap_record_driver, (char *)driver_name((int)cars[param_1].driver));
        }
        else if (((session_type == 2) &&
            (((cars[param_1].laps_since_pit >= 1 && (DAT_0066d40a != 0)) ||
            ((cars[param_1].laps_since_pit >= 1 && (DAT_0066d40a == 0))))))
            && (FUN_004c3230(0, (int)cars[param_1].best_minutes,
            (int)cars[param_1].best_seconds,
            (int)cars[param_1].best_fraction, 0,
            (int)session_track.qualifying_record_minutes, (int)session_track.qualifying_record_seconds, (int)session_track.qualifying_record_fraction) != 0)) {
            FUN_0052e690(0x11, param_1, 0xffffffff);
            if (session_track.qualifying_record_minutes == 9999) {
                LoadStringA(app_instance, 0x3b97, &text_buffer, 0xff);
                f.slot7 = &text_buffer;
                sprintf(f.local_148, f.slot7, driver_name((int)cars[param_1].driver),
                    (int)cars[param_1].best_minutes,
                    (int)cars[param_1].best_seconds,
                    (int)cars[param_1].best_fraction);
            }
            else {
                LoadStringA(app_instance, 0x3b03, &text_buffer, 0xff);
                f.slot8 = &text_buffer;
                sprintf(f.local_148, f.slot8, driver_name((int)cars[param_1].driver),
                    (int)session_track.qualifying_record_minutes, (int)session_track.qualifying_record_seconds, (int)session_track.qualifying_record_fraction,
                    (int)cars[param_1].best_minutes,
                    (int)cars[param_1].best_seconds,
                    (int)cars[param_1].best_fraction);
            }
            _DAT_0064604c = 1;
            if (network_mode != 0) {
                LoadStringA(app_instance, 0x23ad, &text_buffer, 0xff);
                f.slot10 = &text_buffer;
                FUN_00531b70(1, 0xfb, main_window, f.local_148, f.slot10, 0);
            }
            else {
                if (DAT_0066d40a != 0) {
                    play_commentary(0x49, 0, 0xb,
                        (int)(char)drivers[cars[param_1].driver].id, 0, 0, 0
                        );
                    LoadStringA(app_instance, 0x23ad, &text_buffer, 0xff);
                    f.slot9 = &text_buffer;
                    FUN_00531b00(main_window, f.local_148, f.slot9, 0);
                }
            }
            current_track.qualifying_record_minutes = cars[param_1].best_minutes;
            current_track.qualifying_record_seconds = cars[param_1].best_seconds;
            current_track.qualifying_record_fraction = cars[param_1].best_fraction;
            strcpy(current_track.qualifying_record_driver, (char *)driver_name((int)cars[param_1].driver));
            session_track.qualifying_record_minutes = cars[param_1].best_minutes;
            session_track.qualifying_record_seconds = cars[param_1].best_seconds;
            session_track.qualifying_record_fraction = cars[param_1].best_fraction;
            strcpy(session_track.qualifying_record_driver, (char *)driver_name((int)cars[param_1].driver));
            tracks[(short)(&season_tracks)[race_index]].qualifying_record_minutes =
                cars[param_1].best_minutes;
            tracks[(short)(&season_tracks)[race_index]].qualifying_record_seconds =
                cars[param_1].best_seconds;
            tracks[(short)(&season_tracks)[race_index]].qualifying_record_fraction =
                cars[param_1].best_fraction;
            strcpy(tracks[(short)(&season_tracks)[race_index]].qualifying_record_driver, (char *)driver_name((int)cars[param_1].driver));
        }
    }
    if ((session_type != 5) ||
        (cars[param_1].lap != 1) || 0) {
        cars[param_1].lap_fraction = 0;
        cars[param_1].lap_seconds = 0;
        cars[param_1].lap_minutes = 0;
        cars[param_1].lap_hours = 0;
    }
    if ((((race_flags & 7) != 3) && (focus_car == param_1)) &&
        (((race_flags & 7) == 1 || ((race_flags & 7) == 2)))) {
        FUN_004a1850();
    }
    if (((session_type == 2) &&
        (cars[param_1].lap_target <=
        (short)(unsigned short)cars[param_1].lap)) ||
        ((session_type != 2 &&
        (cars[param_1].lap_target <
        (short)(unsigned short)cars[param_1].lap)))) {
        if (session_type != 2) {
            (cars[param_1].lap)--;
        }
        if ((session_type != 5) && (session_type != 4)) {
            cars[focus_car].field_078 = 2;
        }
        else {
            if (session_type == 5) {
                cars[param_1].state = 0x87;
                DAT_0066d24e++;
                FUN_00522da0(&race_finishers[0], param_1, (int)cars[param_1].race_hours
                    , (int)cars[param_1].race_minutes,
                    (int)cars[param_1].race_seconds,
                    (int)cars[param_1].race_fraction,
                    cars[param_1].lap);
                if ((DAT_0064745c == -1) || 0) {
                    DAT_0064745c = (short)param_1;
                    *(unsigned int *)(&DAT_0066dea0 + DAT_0066e50c * 0x10) = 9;
                    *(int *)(&DAT_0066dea4 + DAT_0066e50c * 0x10) = param_1;
                    *(unsigned int *)(&DAT_0066dea8 + DAT_0066e50c * 0x10) = 0xffffffff;
                    DAT_0066e50c = DAT_0066e50c + 1;
                    FUN_0052e550(6, param_1, 0);
                    for (f.local_78 = 0; f.local_78 < 0x27; f.local_78 = f.local_78 + 1) {
                        if (cars[f.local_78].status >= 8) {
                            continue;
                        }
                        if (cars[f.local_78].state == 0x87) {
                            continue;
                        }
                        if (cars[f.local_78].state == 0x82) {
                            continue;
                        }
                        if (cars[f.local_78].state == 0x8d) {
                            continue;
                        }
                        if (cars[f.local_78].state == 0x13) {
                            continue;
                        }
                        if (cars[f.local_78].state == 0x8e) {
                            continue;
                        }
                        cars[f.local_78].field_008 =
                            cars[f.local_78].state;
                        cars[f.local_78].state = 0x87;
                        (&car_incident)[f.local_78] = 0;
                    }
                }
            }
        }
        if (focus_car == param_1) {
            FUN_00482840(4, 1);
        }
        return 1;
    }
    if (focus_car == param_1) {
        FUN_00482840(4, 1);
    }
    if (((((int)session_track.laps >> 1) + 0xf <
        (int)(unsigned int)cars[param_1].lap) &&
        ((teams[cars[param_1].team].field_0e1 & 0x10) == 0)
        ) && ((int)(unsigned int)cars[param_1].pit_wish <
        4 - (char)drivers[cars[param_1].driver].stamina)
        ) {
        cars[param_1].pit_wish =
            4 - (char)drivers[cars[param_1].driver].stamina;
    }
    if ((((rand() * 100) / 0x7fff <
        ((int)(unsigned int)cars[param_1].pit_wish * 1)) &&
        (cars[param_1].pit_wish < 100)) &&
        ((int)(char)drivers[cars[param_1].driver].reliability <=
        (rand() * 6) / 0x7fff)) {
        cars[param_1].pit_wish = 100;
        cars[param_1].field_50e =
            (rand() * (track_points - 4)) / 0x7fff + 2;
    }
    if (((session_type == 5) && (3 < cars[param_1].lap)) &&
        ((((cars[param_1].pit_wish < 100 &&
        ((7 < cars[param_1].position && (0xe < DAT_0067d82c)))) &&
        (5 < teams[cars[param_1].team].last_position))
        && ((rand() * 0x3d) / 0x7fff == 0)))) {
        FUN_0051f7e0(param_1, (rand() * 5) / 0x7fff + 5);
    }
    FUN_004a1850();
    if (((network_mode != 0) && (network_player == 0)) &&
        (teams[cars[param_1].team].control == 1)) {
        send_race_action(1, param_1, 0x69, 0, 0);
    }
    if ((((cars[param_1].state == 0x84) ||
        (cars[param_1].state == 0x85)) ||
        (cars[param_1].state == 0x86)) &&
        (((char)cars[param_1].tyres[(unsigned int)cars[param_1].tyre_set].condition == 0 ||
        (cars[param_1].fuel_laps == 0)))) {
        cars[param_1].pit_wish = 0;
    }
    if (((race_flags & 8) != 0) &&
        (1 <= cars[param_1].laps_since_pit)) {
        FUN_004fc400(1);
        return 1;
    }
    return 0;
}
