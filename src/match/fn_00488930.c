// MATCH: exact
// Oracle function at virtual address 0x00488930.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset
#include "track.h"
#include "car.h"
#include "chassis.h"

extern int unused_0;
extern int unused_1;
extern int unused_0;
extern unsigned int DAT_0054df34;
extern int network_player;
extern int network_mode;
extern unsigned short DAT_00645fe0;
extern unsigned short DAT_00645fe2;
extern unsigned short DAT_0064604a;
extern unsigned char car_incident;
extern unsigned char DAT_006515a0;
extern unsigned char DAT_006515b6;
extern unsigned char DAT_006515b8;
extern unsigned char DAT_006515d4;
extern unsigned char DAT_006515fa;
extern unsigned char DAT_00661137;
extern unsigned short DAT_00661208;
extern unsigned short DAT_00662c78;
extern short car_count;
extern unsigned char DAT_0066d1c0;
extern short DAT_0066d262;
extern unsigned char DAT_0066d3b2;
extern short track_points;
extern unsigned char session_type;
extern short DAT_00678a00;
extern unsigned char DAT_00678a02;
extern unsigned short DAT_0067d82c;
extern unsigned int DAT_0067dbd0;
extern unsigned char DAT_006811a6;
extern unsigned short DAT_0069d23c;
extern unsigned short DAT_006b1cb2;
extern unsigned short _DAT_00645dac;
extern unsigned short _DAT_00645fc8;
extern unsigned short _DAT_0064604c;
extern unsigned short _DAT_006514d0;
extern unsigned short _DAT_0066d3b0;
extern unsigned int _DAT_0066d40c;
extern char s_racepan_pcx_0071889c[];
unsigned int load_page_picture(LPCSTR param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6);
int find_driver(unsigned int param_1, unsigned int param_2);
int FUN_00481270(int param_1);
unsigned int FUN_00489540(int param_1);
int FUN_00489770(void);
int FUN_00489800(void);
int FUN_00489940(int param_1);
unsigned int FUN_004a1b80(int param_1, int param_2);
int FUN_00516ca0(int param_1);
int FUN_00526e60(void);
int memset();

void FUN_00488930(int param_1)
{
    struct {
        int inner;
        int row;
        int coordinate_pair;
        unsigned int total_time;
        int initial_seed;
    } f;

    f.row = 0;
    f.initial_seed = (int)car_count;
    FUN_00489800();
    DAT_00661208 = (unsigned short)(((unsigned int)session_track.lap_length * 100) / (unsigned int)(int)DAT_00678a00);
    f.total_time = (unsigned int)session_track.fastest_lap_minutes * 60000;
    f.total_time += (unsigned int)session_track.fastest_lap_seconds * 1000 + 5000;
    f.total_time += (unsigned int)session_track.fastest_lap_fraction;
    f.total_time = f.total_time / (unsigned int)(int)DAT_00678a00;
    DAT_0067dbd0 = f.total_time;
    for (f.row = 0; (int)f.row < 0x10; f.row = f.row + 1) {
        (&DAT_006515a0)[f.row] = 0;
    }
    _DAT_0066d40c = (unsigned int)session_track.fastest_lap_minutes * 6000 + (unsigned int)session_track.fastest_lap_seconds * 100 + session_track.fastest_lap_fraction / 10;
    DAT_00645fe0 = 1;
    if ((network_mode != 0) && (network_player != 0)) {
        DAT_00645fe2 = network_player * 3;
    }
    else {
        DAT_00645fe2 = 0;
    }
    _DAT_0064604c = 0;
    DAT_0067d82c = 0;
    DAT_0054df34 = 0;
    DAT_0066d3b2 = 0;
    DAT_00661137 = 0;
    FUN_00489770();
    if (session_type != 5) {
        for (f.row = 0; (int)f.row < 0xd; f.row = f.row + 1) {
            (&DAT_006515fa)[f.row * 0x62] = 0;
        }
    }
    DAT_0069d23c = 0;
    for (f.row = 0; f.row < 0x27; f.row = f.row + 1) {
        cars[f.row].team = (short)((int)f.row / 3);
        cars[f.row].seat = (char)((int)f.row % 3);
        cars[f.row].driver =
            find_driver((int)cars[f.row].team,
            cars[f.row].seat) - 1;
        cars[f.row].field_02a = 0;
        cars[f.row].field_074 =
            cars[f.row].field_074 & 0x220;
        cars[f.row].lap = 0;
        cars[f.row].field_018 = 0;
        cars[f.row].speed_step = 0;
        cars[f.row].lane_marker = 0x73;
        cars[f.row].braking = 1;
        cars[f.row].speed_class = 4;
        cars[f.row].field_576 =
            chassis[cars[f.row].team][(unsigned int)cars[f.row].seat].weight;
        cars[f.row].field_50e = 0;
        cars[f.row].pit_wish = 0;
        (&car_incident)[f.row] = 0;
        cars[f.row].stop_counter = 0;
        cars[f.row].field_078 = 0;
        cars[f.row].fuel_laps = 5;
        cars[f.row].field_510 = 0;
        FUN_00489940(f.row);
        if (param_1 != 1) {
            cars[f.row].qualifying_minutes = 9999;
            cars[f.row].qualifying_seconds = 9999;
            cars[f.row].qualifying_fraction = 9999;
            cars[f.row].grid_slot = 0;
        }
        if (DAT_0066d262 == 0) {
            cars[f.row].track_position = track_points - (f.row * 10 + 2);
            cars[f.row].x =
                (&DAT_00678a00)[cars[f.row].track_position] - 4;
            cars[f.row].y =
                *(short *)(&DAT_00678a02 + cars[f.row].track_position * 2) - 4;
            cars[f.row].heading =
                *(unsigned short *)((int)&DAT_006811a6 +
                ((int)cars[f.row].track_position >> 1) * 0xe);
            if ((f.row & 1) != 0) {
                cars[f.row].lane_offset = 4;
                cars[f.row].lane_target = 4;
            }
            else {
                cars[f.row].lane_offset = 0xfffc;
                cars[f.row].lane_target = 0xfffc;
            }
            f.coordinate_pair = (int)FUN_004a1b80(f.row, (int)cars[f.row].lane_target);
            cars[f.row].x = *(unsigned short *)&f.coordinate_pair;
            cars[f.row].y = *(unsigned short *)((int)&f.coordinate_pair + 2);
        }
        cars[f.row].field_06e = 0x17;
        cars[f.row].field_070 = 0x17;
        cars[f.row].field_072 = 0x17;
        if (param_1 != 1) {
            cars[f.row].best_fraction = 9999;
            cars[f.row].best_seconds =
                cars[f.row].best_fraction;
            cars[f.row].best_minutes =
                cars[f.row].best_seconds;
        }
        memset((void *)((int)cars[f.row].best_zone), 0, 0xdc);
        memset((void *)((int)cars[f.row].best_speed), 0, 0xdc);
        if (param_1 != 1) {
            for (f.inner = 1; f.inner < 8; f.inner = f.inner + 1) {
                cars[f.row].tyres[f.inner].compound = 0;
            }
            cars[f.row].tyres[0].compound = 9;
            cars[f.row].tyres[0].condition = 100;
            cars[f.row].tyres[0].laps = 0;
            cars[f.row].tyre_set = 0;
            cars[f.row].field_510 = 0;
            FUN_00516ca0(f.row);
            if ((((*(short *)(&DAT_006515d4 + cars[f.row].team * 0x62)
                & 1) != 0) ||
                (*(short *)(&DAT_006515b6 + cars[f.row].team * 0x62) <=
                (short)(unsigned short)cars[f.row].seat) ||
                (*(short *)(&DAT_006515b8 + cars[f.row].team * 0x62) <=
                (short)(unsigned short)cars[f.row].seat) ||
                (FUN_00489540(f.row) == 0))) {
                cars[f.row].state = 0x8e;
                cars[f.row].status = 100;
                goto LAB_00488afd;
            }
            cars[f.row].status = 0;
        }
    LAB_00488afd:
        cars[f.row].field_5b0 = 9999;
        cars[f.row].field_5b2 = 9999;
        cars[f.row].field_5b4 = 9999;
        cars[f.row].field_5aa = 9999;
        memset((void *)((int)cars[f.row].field_5b8), 0, 0x4e);
    }
    for (f.row = 0; (int)f.row < 0x1e; f.row = f.row + 1) {
        (&DAT_006b1cb2)[f.row * 0xd] = 0;
    }
    load_page_picture(s_racepan_pcx_0071889c, 0, 0, 0x280, 0x1cc, 0x14);
    DAT_00662c78 = track_points / 0xdc / 2;
    FUN_00526e60();
    DAT_0064604a = 0xffff;
    _DAT_0066d3b0 = 0;
    _DAT_006514d0 = 0;
    _DAT_00645dac = 0;
    _DAT_00645fc8 = 0;
    for (f.row = 0; (int)f.row < 0x32; f.row = f.row + 1) {
        (&DAT_0066d1c0)[f.row] = 0;
    }
    FUN_00481270(0);
}
