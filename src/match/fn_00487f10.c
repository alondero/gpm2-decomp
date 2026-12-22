// MATCH: exact
// Oracle function at virtual address 0x00487f10.

#include "car.h"
#include "team.h"

extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern char DAT_00638bb0[];
extern unsigned char DAT_00651240;
extern char DAT_006515fa[];
extern char DAT_00661137;
extern unsigned char DAT_0066d188;
extern short DAT_0066d252;
extern short DAT_0066d26a;
extern unsigned char DAT_0066dc37;
extern int FUN_004870a0();
extern int FUN_00514530();
extern int FUN_0051f690();
extern int FUN_00520720();
extern int rand();

void FUN_00487f10(void)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_18 = 0;
    _f.local_c = 0;
    _f.local_10 = 0;
    for (_f.local_18 = 0; _f.local_18 < 0xd; _f.local_18++) {
        *(char *)(DAT_006515fa + _f.local_18 * 0x62) = 0;
    }
    DAT_0066d252 = DAT_0066d188;
    for (_f.local_4 = 0; _f.local_4 < 0x1a; _f.local_4++) {
        for (_f.local_18 = 0; _f.local_18 < 0x27; _f.local_18++) {
            if (cars[_f.local_18].grid_slot == _f.local_4 && cars[_f.local_18].status < 8) {
                break;
            }
        }
        if (_f.local_18 < 0x27) {
            if (cars[_f.local_18].status != 5 && cars[_f.local_18].status < 8) {
            }
            (*(char *)(DAT_006515fa + cars[_f.local_18].team * 0x62))++;
            _f.local_10++;
            cars[_f.local_18].field_068 = 0;
            cars[_f.local_18].track_position = *(short *)(DAT_00638bb0 + _f.local_c * 2);
            _f.local_c++;
            cars[_f.local_18].x = *(short *)(DAT_00638bb0 + _f.local_c * 2);
            _f.local_c++;
            cars[_f.local_18].y = *(short *)(DAT_00638bb0 + _f.local_c * 2);
            _f.local_c++;
            cars[_f.local_18].heading = *(short *)(DAT_00638bb0 + _f.local_c * 2) * 2;
            _f.local_c++;
            cars[_f.local_18].lane_target = *(short *)(DAT_00638bb0 + _f.local_c * 2);
            cars[_f.local_18].lane_offset = cars[_f.local_18].lane_target;
            _f.local_c++;
            cars[_f.local_18].speed_class = 0;
            cars[_f.local_18].laps_since_pit = 0;
            cars[_f.local_18].laps_left = DAT_0066d252;
            cars[_f.local_18].lap_target = DAT_0066d252;
            cars[_f.local_18].position = _f.local_4;
            cars[_f.local_18].lap_fraction = 0;
            cars[_f.local_18].lap_seconds = cars[_f.local_18].lap_fraction;
            cars[_f.local_18].lap_minutes = cars[_f.local_18].lap_seconds;
            cars[_f.local_18].lap_hours = cars[_f.local_18].lap_minutes;
            cars[_f.local_18].race_fraction = 0;
            cars[_f.local_18].race_seconds = cars[_f.local_18].race_fraction;
            cars[_f.local_18].race_minutes = cars[_f.local_18].race_seconds;
            cars[_f.local_18].race_hours = cars[_f.local_18].race_minutes;
            cars[_f.local_18].best_fraction = 0x270f;
            cars[_f.local_18].best_seconds = cars[_f.local_18].best_fraction;
            cars[_f.local_18].best_minutes = cars[_f.local_18].best_seconds;
            cars[_f.local_18].best_hours = cars[_f.local_18].best_minutes;
            if (teams[cars[_f.local_18].team].control != 1) {
                cars[_f.local_18].fuel_laps = 0x14;
                cars[_f.local_18].field_510 = 0;
                cars[_f.local_18].tyre_set = 0;
                cars[_f.local_18].sample_count = 0;
                cars[_f.local_18].field_512 = 0;
            }
            if (DAT_00661137 == 0) {
                if (cars[_f.local_18].fuel_laps < 0xa) {
                    cars[_f.local_18].fuel_laps = 0x14;
                }
                cars[_f.local_18].field_510 = 0;
                cars[_f.local_18].tyre_set = 0;
                cars[_f.local_18].sample_count = 0;
                cars[_f.local_18].field_512 = 0;
            }
            if (teams[cars[_f.local_18].team].control != 1) {
                FUN_004870a0(_f.local_18);
                _f.local_14 = DAT_0066d188;
            }
            if (DAT_00661137 == 0 || DAT_00651240 == 1) {
                for (_f.local_8 = 0; _f.local_8 < 4; _f.local_8++) {
                    ((char (*)[1542])(DAT_00638ba8 + 0x5e))[_f.local_18][_f.local_8] = 0xff;
                }
                _f.local_14 = DAT_0066d188;
                if (rand() * 3 / 0x7fff == 0 && _f.local_14 > 0x32) {
                    _f.local_14 = _f.local_14 / 4;
                    cars[_f.local_18].pit_lap[0] = _f.local_14 - rand() * 3 / 0x7fff;
                    cars[_f.local_18].pit_lap[1] = _f.local_14 * 2 - rand() * 3 / 0x7fff;
                    cars[_f.local_18].pit_lap[2] = _f.local_14 * 3 - rand() * 3 / 0x7fff;
                }
                else {
                    _f.local_14 = _f.local_14 / 3;
                    cars[_f.local_18].pit_lap[0] = (char)_f.local_14;
                    cars[_f.local_18].pit_lap[1] = _f.local_14 * 2 - rand() * 3 / 0x7fff;
                }
                if (cars[_f.local_18].seat == 1) {
                    for (_f.local_14 = 0; _f.local_14 < 4; _f.local_14++) {
                        if (((unsigned char (*)[1542])(DAT_00638ba8 + 0x5e))[_f.local_18][_f.local_14] != 0xff) {
                            ((char (*)[1542])(DAT_00638ba8 + 0x5e))[_f.local_18][_f.local_14] = ((unsigned char (*)[1542])(DAT_00638ba8 + 0x5e))[_f.local_18][_f.local_14] - 3;
                        }
                    }
                }
                cars[_f.local_18].fuel_laps = FUN_00514530(_f.local_18);
            }
        }
    }
    if (DAT_0057b2ee != 0) {
    }
    DAT_0066d26a = 0x27;
    if (DAT_0066dc37 == 5) {
        FUN_0051f690();
        FUN_00520720();
    }
    DAT_00661137 = 1;
}
