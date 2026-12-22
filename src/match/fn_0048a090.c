// MATCH: exact
// Oracle function at virtual address 0x0048a090.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset
#include "track.h"
#include "car.h"

extern int unused_0;
extern int DAT_00638ba8;
extern short DAT_00638bb0[];
extern unsigned char DAT_00651256;
extern unsigned char DAT_00651258;
extern unsigned char DAT_0065125a;
extern unsigned char DAT_0065125c;
extern unsigned char DAT_0066d189;
extern unsigned char session_type;
extern unsigned char DAT_00680f90;
extern unsigned char DAT_006907e0;
int FUN_0051f4e0(int param_1, int param_2);
int memset();

void FUN_0048a090(unsigned char param_1)
{
    int qq;
    int dd;
    int tt;
    int gg;
    unsigned int ww;
    int jj;
    int mm;
    int pp;

    mm = 0;
    jj = 0;
    gg = (int)cars[(unsigned int)param_1].team;
    tt = (int)cars[(unsigned int)param_1].driver;
    ww = (unsigned int)cars[(unsigned int)param_1].seat;
    pp = 0x82;
    cars[(unsigned int)param_1].track_position = DAT_00638bb0[pp];
    pp = pp + 1;
    cars[(unsigned int)param_1].x = DAT_00638bb0[pp];
    pp = pp + 1;
    cars[(unsigned int)param_1].y = DAT_00638bb0[pp];
    pp = pp + 1;
    cars[(unsigned int)param_1].heading = DAT_00638bb0[pp];
    pp = pp + 1;
    cars[(unsigned int)param_1].lane_target = DAT_00638bb0[pp];
    pp = pp + 1;
    cars[(unsigned int)param_1].lane_offset =
        cars[(unsigned int)param_1].lane_target;
    cars[(unsigned int)param_1].state = 0x85;
    cars[(unsigned int)param_1].laps_since_pit = 0;
    for (dd = 0; dd < 4; dd = dd + 1) {
        if (session_track.pit_lap[dd] == 0) {
            cars[(unsigned int)param_1].pit_lap[dd] = 0xff;
        }
        else {
            cars[(unsigned int)param_1].pit_lap[dd] =
                session_track.pit_lap[dd];
        }
    }
    FUN_0051f4e0(param_1, 0);
    cars[(unsigned int)param_1].lap_fraction = 0;
    cars[(unsigned int)param_1].lap_seconds =
        cars[(unsigned int)param_1].lap_fraction;
    cars[(unsigned int)param_1].lap_minutes =
        cars[(unsigned int)param_1].lap_seconds;
    cars[(unsigned int)param_1].lap_hours =
        cars[(unsigned int)param_1].lap_minutes;
    cars[(unsigned int)param_1].race_fraction = 0;
    cars[(unsigned int)param_1].race_seconds =
        cars[(unsigned int)param_1].race_fraction;
    cars[(unsigned int)param_1].race_minutes =
        cars[(unsigned int)param_1].race_seconds;
    cars[(unsigned int)param_1].race_hours =
        cars[(unsigned int)param_1].race_minutes;
    *(unsigned short *)(&DAT_00651256 + (unsigned int)param_1 * 0xe) = 0;
    *(unsigned short *)(&DAT_00651258 + (unsigned int)param_1 * 0xe) = 0;
    *(unsigned short *)(&DAT_0065125a + (unsigned int)param_1 * 0xe) = 0;
    *(unsigned short *)(&DAT_0065125c + (unsigned int)param_1 * 0xe) = 0;
    if ((session_type == 2) && (cars[(unsigned int)param_1].qualifying_minutes != 9999)
        ) {
        cars[(unsigned int)param_1].best_minutes =
            cars[(unsigned int)param_1].qualifying_minutes;
        cars[(unsigned int)param_1].best_seconds =
            cars[(unsigned int)param_1].qualifying_seconds;
        cars[(unsigned int)param_1].best_fraction =
            cars[(unsigned int)param_1].qualifying_fraction;
    }
    else {
        cars[(unsigned int)param_1].best_fraction = 9999;
        cars[(unsigned int)param_1].best_seconds =
            cars[(unsigned int)param_1].best_fraction;
        cars[(unsigned int)param_1].best_minutes =
            cars[(unsigned int)param_1].best_seconds;
        cars[(unsigned int)param_1].best_hours =
            cars[(unsigned int)param_1].best_minutes;
    }
    for (qq = 0; qq < 6; qq = qq + 1) {
        *(unsigned short *)((unsigned int)param_1 * 0x606 + qq * 2 - -0x3a + DAT_00638ba8) =
            *(unsigned short *)(&DAT_00680f90 + gg * 0x24 + qq * 2 + ww * 0xc);
        *(unsigned short *)((unsigned int)param_1 * 0x606 + qq * 2 - -0x52 + DAT_00638ba8) =
            *(unsigned short *)((unsigned int)param_1 * 0x606 + qq * 2 - -0x3a + DAT_00638ba8);
        *(unsigned short *)((unsigned int)param_1 * 0x606 + qq * 2 - -0x2e + DAT_00638ba8) =
            *(unsigned short *)(&DAT_006907e0 + gg * 0x24 + qq * 2 + ww * 0xc);
        *(unsigned short *)((unsigned int)param_1 * 0x606 + qq * 2 - -0x46 + DAT_00638ba8) =
            *(unsigned short *)((unsigned int)param_1 * 0x606 + qq * 2 - -0x2e + DAT_00638ba8);
    }
    cars[(unsigned int)param_1].position = (unsigned short)param_1;
    cars[(unsigned int)param_1].field_010 = (unsigned short)param_1;
    cars[(unsigned int)param_1].field_012 = 0xffff;
    cars[(unsigned int)param_1].field_02c = 0;
    cars[(unsigned int)param_1].speed_class = 0;
    cars[(unsigned int)param_1].sample_count = 0;
    cars[(unsigned int)param_1].lane_marker = 0;
    cars[(unsigned int)param_1].field_07c = 0;
    memset((void *)((int)cars[(unsigned int)param_1].lap_speed), 0, 0xdc);
    memset((void *)((int)cars[(unsigned int)param_1].lap_zone), 0, 0xdc);
}
