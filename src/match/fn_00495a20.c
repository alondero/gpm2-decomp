// MATCH: exact
// Oracle function at virtual address 0x00495a20.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "track.h"
#include "car.h"
#include "driver.h"
#include "team.h"

extern unsigned int network_player;
extern unsigned int network_mode;
extern short focus_car;
extern short DAT_00645dd8;
extern char car_incident;
extern char DAT_006515a0;
extern short race_view_on;
extern unsigned char session_type;
extern unsigned short race_flags;
extern short DAT_006811a0;
extern int DAT_0068ec62;
extern short DAT_0068ec6a;
extern short DAT_0068ec6c;
extern unsigned char DAT_0068ec6e;
extern unsigned char DAT_006907c2;
extern unsigned char text_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned char * driver_name(int param_1);
int FUN_004816c0(unsigned char param_1);
int FUN_004816f0(void);
int update_race_panel(unsigned int param_1, unsigned int param_2);
unsigned int FUN_00487130(void);
unsigned int FUN_004972e0(int param_1);
char FUN_0049b730(int param_1, int param_2, int param_3);
int FUN_0049de50(void);
unsigned int FUN_004a1b80(int param_1, int param_2);
int play_commentary(int param_1, unsigned int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_005126f0(int param_1, unsigned int param_2, unsigned int param_3, int param_4);
int FUN_005207e0(int param_1);
int FUN_00520980(int param_1);
int FUN_005209f0(int param_1, int param_2, int param_3);
int FUN_00524aa0(int param_1, int param_2);
int FUN_00528bb0(int param_1);
int FUN_0052e690(unsigned int param_1, int param_2, int param_3);
unsigned int FUN_0052fd50(int param_1, int param_2, int param_3);
int FUN_0052ffd0(int param_1, int param_2);
int FUN_00530560(int param_1);
int FUN_00531b00(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00531b70(unsigned char param_1, unsigned int param_2, unsigned int param_3, char *param_4, char *param_5, unsigned char param_6);
int FUN_005329d0(int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int rand();
int sprintf();

void FUN_00495a20(int param_1)
{
    struct frame {
        char *local_str3;
        char *local_str2;
        char *local_str1;
        char local_bc[2];
        int local_b8;
        union { unsigned int dword; unsigned short word[2]; } local_b4;
        union { unsigned int dword; short word[2]; } local_b0;
        unsigned char *local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        char local_9c[152];
    } f;

    if (cars[param_1].stop_counter == 0) {
        ++cars[param_1].pit_progress;
        f.local_a8 = (int)cars[param_1].pit_position;
        cars[param_1].pit_position =
            (short)(((int)(int)cars[param_1].pit_progress *
            (int)DAT_0068ec62 & 0xffffffffU) / 0xbe);
        if ((race_view_on != 0) &&
            (FUN_0049b730(param_1, (short)(&DAT_0068ec6a)
            [cars[param_1].pit_position * 7]
            - 4,
            (short)(&DAT_0068ec6c)
            [cars[param_1].pit_position * 7] - 4) == 1) &&
            (cars[param_1].state == 0x85)) {
            if (cars[param_1].track_position <
                cars[DAT_00645dd8].track_position) {
                --cars[param_1].pit_progress;
                cars[param_1].pit_position = (short)f.local_a8;
                goto LAB_00495e91;
            }
            if ((cars[DAT_00645dd8].track_position ==
                cars[param_1].track_position) && (DAT_00645dd8 < param_1)) {
                --cars[param_1].pit_progress;
                cars[param_1].pit_position = (short)f.local_a8;
                goto LAB_00495e91;
            }
        }
        if (cars[param_1].pit_position < DAT_0068ec62) {
            cars[param_1].x =
                (&DAT_0068ec6a)[cars[param_1].pit_position * 7] - 4;
            cars[param_1].y =
                (&DAT_0068ec6c)[cars[param_1].pit_position * 7] - 4;
            cars[param_1].heading =
                *(unsigned short *)(&DAT_0068ec6e + cars[param_1].pit_position * 0xe);
        }
        if ((session_type == 5) && (cars[param_1].state == 0x84) &&
            ((rand() * 300) / 0x7fff == 0) &&
            (cars[param_1].position < 6)) {
            play_commentary(0x3e, 0, 0x13,
                (int)(char)drivers[cars[param_1].driver].id,
                teams[cars[param_1].team].name, 0, 0);
        }
    }
LAB_00495e91:
    f.local_a0 = (int)cars[param_1].x;
    f.local_a4 = (int)cars[param_1].y;
    if ((cars[param_1].state == 0x85) &&
        (0 < cars[param_1].stop_counter)) {
        --cars[param_1].stop_counter;
        if (cars[param_1].stop_counter <= 0) {
            if ((rand() * 100) / 0x7fff <
                4 - (int)(char)drivers[cars[param_1].driver].reliability) {
                cars[param_1].stop_counter = 0x32;
                return;
            }
            {
                if (cars[param_1].pit_request == 3) {
                    FUN_0052e690(0x10, param_1, 0);
                    FUN_005209f0(param_1, 0, 8);
                }
                cars[param_1].stop_counter = 0;
                (&DAT_006515a0)[cars[param_1].team] = 0;
                cars[param_1].field_506 = 0;
                cars[param_1].pit_request = 0;
                cars[param_1].x =
                    (&DAT_0068ec6a)[cars[param_1].pit_position * 7] - 4;
                cars[param_1].y =
                    (&DAT_0068ec6c)[cars[param_1].pit_position * 7] - 4;
                if (focus_car == param_1) {
                    update_race_panel(0x18, 1);
                }
                if (cars[param_1].fuel_laps <= 0) {
                    cars[param_1].fuel_laps = 0;
                    cars[param_1].state = 0x82;
                    (&car_incident)[param_1] = 2;
                    if ((cars[param_1].status < 8) && (session_type == 5)) {
                        cars[param_1].status =
                            cars[param_1].status + 0x14;
                    }
                    if (focus_car == param_1) {
                        update_race_panel(0xffff, 1);
                    }
                    if ((network_mode != 0) &&
                        (teams[cars[param_1].team].control == 1))
                    {
                        FUN_005329d0(1, param_1, 0x70, (int)cars[param_1].state,
                            cars[param_1].status);
                    }
                    FUN_005126f0(param_1, param_1, 0x6a, 0);
                }
            }
        }
        return;
    }
    if ((cars[param_1].state == 0x84) &&
        (*(short *)(&DAT_006907c2 + cars[param_1].team * 2) <=
        cars[param_1].pit_position)) {
        FUN_004972e0(param_1);
        if ((&DAT_006515a0)[cars[param_1].team] == 1) {
            cars[param_1].state = 0x85;
            cars[param_1].field_506 = 0;
            (&DAT_006515a0)[cars[param_1].team] = 0;
            cars[param_1].laps_since_pit = 0xffff;
            if (session_type == 5) {
                play_commentary(0x3e, 0, 0x18,
                    (int)(char)drivers[cars[param_1].driver].id, 0, 0, 0);
            }
            return;
        }
        {
            if (session_type == 5) {
                if (cars[param_1].pit_request == 2) {
                    cars[param_1].state = 0x82;
                    (&car_incident)[param_1] = 0xd;
                    FUN_005126f0(param_1, param_1, 0x69, 0);
                    play_commentary(0x3d, 0, 0xb,
                        (int)(char)drivers[cars[param_1].driver].id, 0, 0, 0);
                    return;
                }
                FUN_005126f0(param_1, param_1, 0x6c, 0);
                (&DAT_006515a0)[cars[param_1].team] = 1;
                cars[param_1].state = 0x85;
                if (cars[param_1].pit_request == 3) {
                    cars[param_1].stop_counter = 0x23;
                    FUN_0052e690(0x10, param_1, 0);
                }
                else {
                    cars[param_1].stop_counter = 0;
                }
                if ((session_type == 5) && ((rand() * 3) / 0x7fff == 0)) {
                    play_commentary(0x3e, 0, 0xe,
                        (int)(char)drivers[cars[param_1].driver].id, 0, 0, 0);
                }
                else if (session_type == 2) {
                    play_commentary(0x3e, 0, 0xe,
                        (int)(char)drivers[cars[param_1].driver].id, 0, 0, 0);
                }
            }
            else {
                cars[param_1].state = 0x8d;
                if (((network_mode != 0) && (network_player == 0)) && ((race_flags & 8) == 0)) {
                    f.local_bc[0] = (char)param_1;
                    f.local_bc[1] = 0x8d;
                    send_packet(0x6b, 0, 0xfe, 0, &f.local_bc, 2);
                }
            }
            f.local_b4.dword = FUN_004a1b80(param_1, (int)session_track.field_90);
            cars[param_1].field_508 = f.local_b4.word[0];
            cars[param_1].x =
                cars[param_1].field_508;
            cars[param_1].field_50a = f.local_b4.word[1];
            cars[param_1].y =
                cars[param_1].field_50a;
            if (teams[cars[param_1].team].control == 1) {
                if (cars[param_1].pit_request != 3) {
                    if ((network_mode != 0) && (network_player == 0) && (FUN_004816f0() != 0))
                    {
                        --cars[param_1].pit_progress;
                        cars[param_1].pit_position =
                            (short)(((int)(int)cars[param_1].pit_progress *
                            (int)DAT_0068ec62 & 0xffffffffU) / 0xbe);
                        cars[param_1].field_508 =
                            (&DAT_0068ec6a)[cars[param_1].pit_position * 7] - 4;
                        cars[param_1].x =
                            cars[param_1].field_508;
                        cars[param_1].field_50a =
                            (&DAT_0068ec6c)[cars[param_1].pit_position * 7] - 4;
                        cars[param_1].y =
                            cars[param_1].field_50a;
                        (&DAT_006515a0)[cars[param_1].team] = 0;
                        cars[param_1].state = 0x84;
                        cars[param_1].stop_counter = 0;
                    }
                    else {
                        FUN_004816c0(param_1);
                        cars[param_1].stop_counter = 0x96;
                    }
                }
            }
            else {
                f.local_ac = (unsigned char *)((int)&cars[param_1].tyres[(unsigned int)cars[param_1].tyre_set]);
                f.local_ac[2] = 100;
                cars[param_1].stop_counter = 0x96;
                if (session_type == 5) {
                    f.local_a8 = (int)cars[param_1].fuel_laps;
                    FUN_005207e0(param_1);
                    FUN_00520980(param_1);
                    f.local_b0.dword = FUN_0052fd50((int)cars[param_1].driver, 1,
                        cars[param_1].fuel_laps - f.local_a8);
                    cars[param_1].stop_time = f.local_b0.word[0];
                    cars[param_1].stop_counter =
                        (unsigned short)FUN_00530560((int)f.local_b0.word[0]);
                    FUN_00528bb0(param_1);
                    if (cars[param_1].pit_request != 3) {
                        FUN_0052ffd0(param_1, (int)f.local_b0.word[0]);
                    }
                }
                else {
                    cars[param_1].fuel_laps = 0x1e;
                }
                *f.local_ac = FUN_00487130();
            }
        }
        return;
    }
    if (cars[param_1].pit_position >= DAT_0068ec62) {
        cars[param_1].x = (short)f.local_a0;
        cars[param_1].y = (short)f.local_a4;
        f.local_a0 = (int)(&DAT_0068ec6a)[(DAT_0068ec62 - 1) * 7] - 4;
        f.local_a4 = (int)(&DAT_0068ec6c)[(DAT_0068ec62 - 1) * 7] - 4;
        cars[param_1].state = 8;
        cars[param_1].speed_step = 0;
        cars[param_1].track_position =
            (short)(FUN_00524aa0(f.local_a0 + 4, f.local_a4 + 4) * 2);
        cars[param_1].laps_since_pit = 0xffff;
        if ((cars[param_1].lap < 1) && (session_type < 4)) {
            cars[param_1].lap_minutes = 0;
            cars[param_1].lap_seconds = 0;
            cars[param_1].lap_fraction = 0;
            cars[param_1].lap_hours = 0;
        }
        cars[param_1].speed = 7000;
        cars[param_1].revs = 16000;
        cars[param_1].sample_count =
            (short)((cars[param_1].track_position * 0xdc) / (int)DAT_006811a0);
        if (cars[param_1].fuel_laps <= 0) {
            if (((session_type == 5) &&
                ((short)(unsigned short)cars[param_1].lap <
                cars[param_1].lap_target)) || (session_type != 5)) {
                cars[param_1].fuel_laps = 0;
                cars[param_1].state = 0x82;
                (&car_incident)[param_1] = 2;
                FUN_005126f0(param_1, param_1, 0x6a, 0);
            }
        }
        else {
            if (((&car_incident)[param_1] == 2) &&
                (0 < cars[param_1].fuel_laps)) goto LAB_00496fcd;
            if ((&car_incident)[param_1] != 0) {
                cars[param_1].pit_wish = 99;
            }
        LAB_00496fcd:
            (&car_incident)[param_1] = 0;
            f.local_b8 = (char)drivers[cars[param_1].driver].reliability *
                0x14 + 0xb;
            if (((rand() * f.local_b8) / 0x7fff == 0) && (session_type == 5)) {
                cars[param_1].pit_request = 3;
                play_commentary(0x3e, 0, 1, (int)(char)drivers[cars[param_1].driver].id,
                    0, 0, 0);
                FUN_0052e690(7, param_1, 0xffffffff);
                LoadStringA(app_instance, 0x238f, &text_buffer, 0xff);
                f.local_str1 = &text_buffer;
                sprintf(f.local_9c, f.local_str1, driver_name((int)cars[param_1].driver));
                if (network_mode != 0) {
                    LoadStringA(app_instance, 0x2308, &text_buffer, 0xff);
                    f.local_str2 = &text_buffer;
                    FUN_00531b70(1, 0xfb, main_window, f.local_9c, f.local_str2, 0);
                }
                else if (race_view_on != 0) {
                    LoadStringA(app_instance, 0x2308, &text_buffer, 0xff);
                    f.local_str3 = &text_buffer;
                    FUN_00531b00(main_window, f.local_9c, f.local_str3, 0);
                }
            }
        }
        if ((session_type == 5) && ((rand() * 3) / 0x7fff == 0)) {
            play_commentary(0x3e, 0, 0x11,
                (int)(char)drivers[cars[param_1].driver].id, 0, 0, 0);
        }
        FUN_0049de50();
        if ((network_mode != 0) &&
            (teams[cars[param_1].team].control == 1)) {
            FUN_005329d0(1, param_1, 0x70, (int)cars[param_1].state,
                cars[param_1].status);
        }
        return;
    }
}
