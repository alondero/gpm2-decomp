// MATCH: exact
// Oracle function at virtual address 0x00486220.

#include "result.h"
#include "staff.h"
#include "car.h"
#include "team.h"

extern int network_player;
extern int network_mode;
extern short race_team;
extern short DAT_00645fc6;
extern char DAT_00646670[];
extern short DAT_0064745a;
extern char car_incident[];
extern short DAT_006510d2;
extern char DAT_006515a0[];
extern char DAT_006515c0[];
extern char DAT_006515ee[];
extern char DAT_00651b10[];
extern short DAT_0066120a;
extern short DAT_0066d1ac;
extern char DAT_0066d252[];
extern short DAT_0066d266;
extern unsigned char DAT_0066d268;
extern short car_count;
extern char DAT_0066d3e0[];
extern unsigned char session_type;
extern unsigned short race_flags;
extern short player_team;
extern int DAT_0071877c;
extern int DAT_00718780;
extern int find_mechanic();
extern int FUN_00486160();
extern int FUN_00487020();
extern int FUN_004870a0();
extern int FUN_00489770();
extern int FUN_0048a090();
extern int FUN_004c1580();
extern int FUN_00511a30();

void FUN_00486220(void)
{
#pragma pack(push, 1)
    struct {
        int local_58;
        int count;
        int i;
        int car;
        int count_2;
        char local_44[56];
        int local_c;
        int mechanic;
        int count_3;
    } _f;
#pragma pack(pop)

    _f.count_2 = 0;
    FUN_00486160();
    FUN_00489770();
    for (_f.car = 0; _f.car < 0xd; _f.car++) {
        *(int *)(_f.local_44 + _f.car * 4) = teams[_f.car].position;
    }
    if ((race_flags & 8) != 0) {
        for (_f.car = 0; _f.car < 3; _f.car++) {
            *(char *)(DAT_00651b10 + _f.car) = *(char *)(DAT_0066d3e0 + (_f.car + 1) * 0xa);
        }
        DAT_006510d2 = *(unsigned char *)DAT_00651b10;
        DAT_0066120a = DAT_006510d2;
    }
    else {
        _f.count_3 = 0;
        for (_f.car = 0; _f.car < 0xd; _f.car++) {
            if (teams[_f.car].control == 0) {
                *(char *)(DAT_00651b10 + _f.count_3) = (char)_f.car;
                _f.count_3++;
            }
        }
    }
    DAT_006510d2 = *(unsigned char *)DAT_00651b10;
    DAT_0066120a = DAT_006510d2;
    DAT_0064745a = 0;
    DAT_0066d266 = 0;
    if ((race_flags & 8) != 0) {
        race_team = player_team;
        DAT_0066d1ac = 3;
    }
    else {
        if (network_mode != 0) {
            race_team = network_player;
        }
        else {
            race_team = 0;
        }
        player_team = race_team;
        DAT_0066d1ac = _f.count_3;
    }
    for (_f.car = 0; _f.car < 0x10; _f.car++) {
        *(char *)(DAT_006515a0 + _f.car) = 0;
    }
    if ((session_type != 5 && session_type != 4) || (race_flags & 8) != 0) {
        for (_f.car = 0; _f.car < 0x27; _f.car++) {
            if (cars[_f.car].status < 8) {
                cars[_f.car].position = _f.count_2;
                _f.count_2++;
            }
            cars[_f.car].pit_wish = 0;
            cars[_f.car].incident_point = 0;
            cars[_f.car].field_076 = 0;
            cars[_f.car].pit_request = 0;
            cars[_f.car].sample_count = 0;
            cars[_f.car].best_lap_is_new = 0;
            FUN_0048a090(_f.car);
            cars[_f.car].state = 0x8d;
            cars[_f.car].flags = cars[_f.car].flags & -0x20;
            cars[_f.car].lap_limit = 0xc;
            cars[_f.car].laps_left = 0xc;
            cars[_f.car].lap_target = 0xc;
            if (session_type == 1) {
                cars[_f.car].lap_target = 0x3c;
                cars[_f.car].laps_left = 0x3c;
                cars[_f.car].lap_limit = 0x3c;
            }
            cars[_f.car].field_02a = 0;
            cars[_f.car].lap = 0;
            cars[_f.car].laps_since_pit = 0;
            cars[_f.car].speed_step = 0;
            cars[_f.car].lane_marker = 0x73;
            cars[_f.car].braking = 1;
            cars[_f.car].speed_class = 4;
            cars[_f.car].stop_counter = 0;
            cars[_f.car].pit_request = 0;
            cars[_f.car].pit_lap[0] = 5;
            cars[_f.car].pit_lap[1] = 0xff;
            cars[_f.car].pit_lap[2] = 0xff;
            cars[_f.car].pit_lap[3] = 0xff;
            if (teams[cars[_f.car].team].control == 0) {
                cars[_f.car].lap_target = 5;
                cars[_f.car].fuel_laps = 7;
                FUN_004870a0(_f.car);
            }
        }
    }
    else {
        _f.local_58 = 0x27;
        _f.count = 0;
        for (_f.car = 0; _f.car < 0x27; _f.car++) {
            if (cars[_f.car].status < 8 && cars[_f.car].grid_slot < 0x1a) {
                _f.count++;
                cars[_f.car].position = cars[_f.car].grid_slot;
                cars[_f.car].field_02a = 0;
                cars[_f.car].flags = cars[_f.car].flags & 0x220;
                cars[_f.car].lap = 0;
                cars[_f.car].laps_since_pit = 0;
                cars[_f.car].speed_step = 0;
                cars[_f.car].lane_marker = 0x73;
                cars[_f.car].braking = 1;
                cars[_f.car].speed_class = 4;
                cars[_f.car].state = 0xf;
                cars[_f.car].previous_state = 0;
                cars[_f.car].stop_counter = 0;
                cars[_f.car].pit_request = 0;
                cars[_f.car].best_minutes = 0x270f;
                cars[_f.car].best_seconds = 0x270f;
                cars[_f.car].best_fraction = 0x270f;
            }
            else {
                cars[_f.car].state = 0x8e;
                cars[_f.car].position = _f.local_58;
            }
        }
    }
    if (DAT_0066d268 == 0) {
        for (_f.car = 0; _f.car < 0x27; _f.car++) {
            cars[_f.car].field_06e = 0x17;
            cars[_f.car].fuel_mix = 0x17;
            cars[_f.car].tyre_use = 0x17;
            cars[_f.car].orders = 0;
        }
    }
    FUN_00511a30();
    car_count = 0x27;
    if ((race_flags & 8) != 0) {
        cars[2].seat = 2;
        car_count = 0xc;
        for (_f.car = 0xd; _f.car < 0x27; _f.car++) {
            cars[_f.car].team = 0xffff;
            cars[_f.car].driver = 0xffff;
        }
        *(short *)DAT_0066d252 = 0x5a;
        for (_f.car = 0; _f.car < 0x27; _f.car++) {
            cars[_f.car].lap_limit = *(char *)DAT_0066d252;
            cars[_f.car].laps_left = *(short *)DAT_0066d252;
            cars[_f.car].lap_target = *(short *)DAT_0066d252;
            cars[_f.car].fuel_laps = 0x14;
        }
    }
    for (_f.car = 0; _f.car < 0xd; _f.car++) {
        if (*(short *)(DAT_006515c0 + _f.car * 0x62) > 0 && (race_flags & 8) == 0) {
            _f.mechanic = find_mechanic(_f.car);
            if (_f.mechanic < 0 || _f.mechanic >= 0x20) {
                _f.mechanic = 0;
            }
            _f.local_c = (char)mechanics[_f.mechanic].ability * 0x32;
            for (_f.i = 1; _f.i < 6; _f.i++) {
                _f.local_c += *(short *)(DAT_006515ee + _f.car * 0x62 + _f.i * 2) * (_f.i + 1) * 0x14;
            }
            teams[_f.car].mechanics.available = _f.local_c >> 2;
        }
        else {
            teams[_f.car].mechanics.available = FUN_004c1580(find_mechanic(_f.car)) >> 2;
        }
    }
    DAT_00645fc6 = 0;
    if (session_type == 2) {
        for (_f.car = 0; _f.car < 0x27; _f.car++) {
            for (_f.i = 0; _f.i < 0x5a; _f.i++) {
                *(char *)(DAT_00646670 + _f.i + _f.car * 0x5a) = 0x63;
            }
            *(char *)(car_incident + _f.car) = 0;
            race_times[_f.car].driver = cars[_f.car].driver;
            race_times[_f.car].team = cars[_f.car].team;
            race_times[_f.car].laps = 0;
            race_times[_f.car].hours = 0;
            race_times[_f.car].minutes = 0;
            race_times[_f.car].seconds = 0;
            race_times[_f.car].fraction = 0;
            last_lap_times[_f.car].driver = 0;
            last_lap_times[_f.car].team = 0;
            last_lap_times[_f.car].laps = 0;
            last_lap_times[_f.car].hours = 0;
            last_lap_times[_f.car].minutes = 0;
            last_lap_times[_f.car].seconds = 0;
            last_lap_times[_f.car].fraction = 0;
            cars[_f.car].hidden = 0;
            cars[_f.car].stop_time = 0;
            cars[_f.car].field_5a6 = 0;
        }
    }
    FUN_00487020();
    DAT_0071877c = 0x63;
    DAT_00718780 = 0;
}
