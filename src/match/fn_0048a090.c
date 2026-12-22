// MATCH: exact
// Oracle function at virtual address 0x0048a090.

#include "result.h"
#include "track.h"
#include "car.h"

extern int unused_0;
extern int DAT_00638ba8;
extern short grid_slots[];
extern unsigned char session_type;
extern unsigned char DAT_00680f90;
extern unsigned char DAT_006907e0;
int FUN_0051f4e0(int car, int team);
int memset();

void FUN_0048a090(unsigned char car)
{
    int n;
    int stop;
    int driver;
    int team;
    unsigned int seat_index;
    int jj;
    int mm;
    int pp;

    mm = 0;
    jj = 0;
    team = (int)cars[(unsigned int)car].team;
    driver = (int)cars[(unsigned int)car].driver;
    seat_index = (unsigned int)cars[(unsigned int)car].seat;
    pp = 0x82;
    cars[(unsigned int)car].track_position = grid_slots[pp];
    pp = pp + 1;
    cars[(unsigned int)car].x = grid_slots[pp];
    pp = pp + 1;
    cars[(unsigned int)car].y = grid_slots[pp];
    pp = pp + 1;
    cars[(unsigned int)car].heading = grid_slots[pp];
    pp = pp + 1;
    cars[(unsigned int)car].lane_target = grid_slots[pp];
    pp = pp + 1;
    cars[(unsigned int)car].lane_offset =
        cars[(unsigned int)car].lane_target;
    cars[(unsigned int)car].state = 0x85;
    cars[(unsigned int)car].laps_since_pit = 0;
    for (stop = 0; stop < 4; stop = stop + 1) {
        if (session_track.pit_lap[stop] == 0) {
            cars[(unsigned int)car].pit_lap[stop] = 0xff;
        }
        else {
            cars[(unsigned int)car].pit_lap[stop] =
                session_track.pit_lap[stop];
        }
    }
    FUN_0051f4e0(car, 0);
    cars[(unsigned int)car].lap_fraction = 0;
    cars[(unsigned int)car].lap_seconds =
        cars[(unsigned int)car].lap_fraction;
    cars[(unsigned int)car].lap_minutes =
        cars[(unsigned int)car].lap_seconds;
    cars[(unsigned int)car].lap_hours =
        cars[(unsigned int)car].lap_minutes;
    cars[(unsigned int)car].race_fraction = 0;
    cars[(unsigned int)car].race_seconds =
        cars[(unsigned int)car].race_fraction;
    cars[(unsigned int)car].race_minutes =
        cars[(unsigned int)car].race_seconds;
    cars[(unsigned int)car].race_hours =
        cars[(unsigned int)car].race_minutes;
    race_times[(unsigned int)car].hours = 0;
    race_times[(unsigned int)car].minutes = 0;
    race_times[(unsigned int)car].seconds = 0;
    race_times[(unsigned int)car].fraction = 0;
    if ((session_type == 2) && (cars[(unsigned int)car].qualifying_minutes != 9999)
        ) {
        cars[(unsigned int)car].best_minutes =
            cars[(unsigned int)car].qualifying_minutes;
        cars[(unsigned int)car].best_seconds =
            cars[(unsigned int)car].qualifying_seconds;
        cars[(unsigned int)car].best_fraction =
            cars[(unsigned int)car].qualifying_fraction;
    }
    else {
        cars[(unsigned int)car].best_fraction = 9999;
        cars[(unsigned int)car].best_seconds =
            cars[(unsigned int)car].best_fraction;
        cars[(unsigned int)car].best_minutes =
            cars[(unsigned int)car].best_seconds;
        cars[(unsigned int)car].best_hours =
            cars[(unsigned int)car].best_minutes;
    }
    for (n = 0; n < 6; n = n + 1) {
        *(unsigned short *)((unsigned int)car * 0x606 + n * 2 - -0x3a + DAT_00638ba8) =
            *(unsigned short *)(&DAT_00680f90 + team * 0x24 + n * 2 + seat_index * 0xc);
        *(unsigned short *)((unsigned int)car * 0x606 + n * 2 - -0x52 + DAT_00638ba8) =
            *(unsigned short *)((unsigned int)car * 0x606 + n * 2 - -0x3a + DAT_00638ba8);
        *(unsigned short *)((unsigned int)car * 0x606 + n * 2 - -0x2e + DAT_00638ba8) =
            *(unsigned short *)(&DAT_006907e0 + team * 0x24 + n * 2 + seat_index * 0xc);
        *(unsigned short *)((unsigned int)car * 0x606 + n * 2 - -0x46 + DAT_00638ba8) =
            *(unsigned short *)((unsigned int)car * 0x606 + n * 2 - -0x2e + DAT_00638ba8);
    }
    cars[(unsigned int)car].position = (unsigned short)car;
    cars[(unsigned int)car].field_010 = (unsigned short)car;
    cars[(unsigned int)car].field_012 = 0xffff;
    cars[(unsigned int)car].field_02c = 0;
    cars[(unsigned int)car].speed_class = 0;
    cars[(unsigned int)car].sample_count = 0;
    cars[(unsigned int)car].lane_marker = 0;
    cars[(unsigned int)car].field_07c = 0;
    memset((void *)((int)cars[(unsigned int)car].lap_speed), 0, 0xdc);
    memset((void *)((int)cars[(unsigned int)car].lap_zone), 0, 0xdc);
}
