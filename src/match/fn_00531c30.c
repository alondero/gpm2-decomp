// MATCH: exact
// Oracle function at virtual address 0x00531c30.

#include "result.h"
#include "car.h"
#include "chassis.h"

extern int network_players;
extern int DAT_00638ba8;
extern char player_focus_cars[];
extern char lap_positions[];
extern char car_incident[];
extern char DAT_00651254[];
extern char DAT_00651258[];
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern char laps_to_run;
extern char coverage_flags[];
extern char DAT_0066e540[];
extern char fastest_pit_times[];
extern int send_packet();
extern int choose_race_drivers();
extern int memcpy();

void FUN_00531c30(int target, int team, int param_3)
{
#pragma pack(push, 1)
    struct {
        int lap;
        int car;
        int other_car;
        int local_334;
        int data;
        int buffer;
        int local_328;
        unsigned char target;
        char car_3;
        char lap_2;
        char buffer_2;
        char local_320[796];
        int target_2;
    } _f;
#pragma pack(pop)

    _f.local_334 = param_3 / 3;
    _f.local_328 = param_3 % 3;
    for (_f.target_2 = 0; ((&network_players)[0] + 0) > _f.target_2; _f.target_2++) {
        _f.target = (char)target;
        _f.car = *(unsigned char *)(player_focus_cars + _f.target_2);
        if (((&target)[0] + 0) == _f.target_2) {
            _f.car = param_3;
        }
        switch (team) {
        case 0:
            _f.lap_2 = laps_to_run;
            _f.buffer_2 = 0x27;
            _f.buffer = (int)_f.local_320;
            for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
                *(char *)(_f.buffer) = cars[_f.other_car].status;
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(DAT_00651254 + _f.other_car * 0xe);
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(DAT_00651258 + _f.other_car * 0xe);
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(DAT_0065125a + _f.other_car * 0xe);
                _f.buffer++;
                *(char *)(_f.buffer) = race_times[_f.other_car].fraction >> 8;
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(DAT_0065125c + _f.other_car * 0xe);
                _f.buffer++;
            }
            _f.data = (int)&_f.target;
            _f.lap = _f.buffer - (int)&_f.target;
            break;
        case 1:
            _f.lap_2 = laps_to_run;
            _f.buffer_2 = 0x27;
            _f.buffer = (int)_f.local_320;
            for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
                *(char *)(_f.buffer) = cars[_f.other_car].status;
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(_f.other_car * 0x606 + DAT_00638ba8 + 6);
                _f.buffer++;
                *(char *)(_f.buffer) = cars[_f.other_car].lap;
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(car_incident + _f.other_car);
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(DAT_00651258 + _f.other_car * 0xe);
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(DAT_0065125a + _f.other_car * 0xe);
                _f.buffer++;
                *(char *)(_f.buffer) = race_times[_f.other_car].fraction >> 8;
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(DAT_0065125c + _f.other_car * 0xe);
                _f.buffer++;
            }
            _f.data = (int)&_f.target;
            _f.lap = _f.buffer - (int)&_f.target;
            break;
        case 2:
            _f.data = (int)&_f.target;
            _f.lap = 2;
            break;
        case 3:
            _f.data = (int)&_f.target;
            _f.buffer = (int)&_f.lap_2;
            for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
                *(char *)(_f.buffer) = cars[_f.other_car].status;
                _f.buffer++;
                *(char *)(_f.buffer) = cars[_f.other_car].best_lap_number;
                _f.buffer++;
                *(char *)(_f.buffer) = cars[_f.other_car].lap;
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(_f.other_car * 0x606 + DAT_00638ba8 + 0x4f4);
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(_f.other_car * 0x606 + DAT_00638ba8 + 0x4f6);
                _f.buffer++;
                *(char *)(_f.buffer) = cars[_f.other_car].best_fraction >> 8;
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(_f.other_car * 0x606 + DAT_00638ba8 + 0x4f8);
                _f.buffer++;
            }
            _f.lap = _f.buffer - (int)&_f.target;
            break;
        case 4:
        case 0xb:
            if (((&target)[0] + 0) == _f.target_2) {
                _f.car = param_3;
            }
            _f.lap = cars[_f.car].lap * 0xc;
            _f.lap_2 = cars[_f.car].lap;
            memcpy((int)&_f.buffer_2, (int)(DAT_0066e540 + _f.car * 0x438), _f.lap);
            _f.data = (int)&_f.target;
            _f.lap += 3;
            break;
        case 5:
            _f.lap = cars[_f.car].lap;
            _f.lap_2 = cars[_f.car].lap;
            memcpy((int)&_f.buffer_2, (int)(lap_positions + _f.car * 0x5a), _f.lap);
            _f.data = (int)&_f.target;
            _f.lap += 3;
            break;
        case 6:
            _f.data = (int)&_f.target;
            _f.buffer = (int)&_f.lap_2;
            *(char *)(_f.buffer) = (char)_f.car;
            _f.buffer++;
            *(char *)(_f.buffer) = cars[_f.car].status;
            _f.buffer++;
            *(char *)(_f.buffer) = cars[_f.car].fuel_laps;
            _f.buffer++;
            *(char *)(_f.buffer) = *(char *)(_f.car * 0x606 + DAT_00638ba8 + 0x1e);
            _f.buffer++;
            *(char *)(_f.buffer) = cars[_f.car].lap;
            _f.buffer++;
            *(char *)(_f.buffer) = *(char *)(_f.car * 0x606 + DAT_00638ba8 + 0x4ea);
            _f.buffer++;
            *(char *)(_f.buffer) = *(char *)(_f.car * 0x606 + DAT_00638ba8 + 0x4ec);
            _f.buffer++;
            *(char *)(_f.buffer) = *(unsigned char *)(_f.car * 0x606 + DAT_00638ba8 + 0x4f0) >> 8;
            _f.buffer++;
            *(char *)(_f.buffer) = *(char *)(_f.car * 0x606 + DAT_00638ba8 + 0x4f0);
            _f.buffer++;
            *(char *)(_f.buffer) = cars[_f.car].pit_lap[0];
            _f.buffer++;
            *(char *)(_f.buffer) = cars[_f.car].pit_lap[1];
            _f.buffer++;
            *(char *)(_f.buffer) = cars[_f.car].pit_lap[2];
            _f.buffer++;
            *(char *)(_f.buffer) = cars[_f.car].pit_lap[3];
            _f.buffer++;
            *(char *)(_f.buffer) = *(char *)(car_incident + _f.car);
            _f.buffer++;
            memcpy(_f.buffer, (int)(chassis[cars[_f.car].team][cars[_f.car].seat].condition), 0x28);
            _f.buffer += 0x28;
            _f.lap = _f.buffer - (int)&_f.target;
            break;
        case 8:
            _f.data = (int)&_f.target;
            _f.buffer = (int)&_f.lap_2;
            _f.lap = 0x4e;
            for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
                *(char *)(_f.buffer) = *(char *)(_f.other_car * 0x606 + DAT_00638ba8 + 6);
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(_f.other_car * 0x606 + DAT_00638ba8 + 0xc);
                _f.buffer++;
            }
            break;
        case 7:
            _f.data = (int)&_f.target;
            _f.buffer = (int)&_f.lap_2;
            _f.lap = 0x75;
            for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
                *(char *)(_f.buffer) = *(char *)(_f.other_car * 0x606 + DAT_00638ba8 + 6);
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(_f.other_car * 0x606 + DAT_00638ba8 + 0xc);
                _f.buffer++;
                *(char *)(_f.buffer) = cars[_f.other_car].status;
                _f.buffer++;
            }
            break;
        case 9:
            _f.data = (int)&_f.target;
            memcpy((int)&_f.lap_2, (int)fastest_pit_times, 0x30e);
            _f.lap = 0x310;
            break;
        case 0xa:
            choose_race_drivers();
            _f.data = (int)coverage_flags;
            _f.buffer = (int)&_f.lap_2;
            memcpy(_f.buffer, (int)coverage_flags, 0x27);
            _f.lap = 0x29;
            _f.target = 0x78;
            break;
        }
        _f.car_3 = (char)_f.car;
        if (_f.lap < 2) {
            _f.lap = 2;
        }
        if (_f.target == 0x78) {
            send_packet(team + 0x22, 0, target, 0, _f.data, _f.lap);
            return;
        }
        else {
            send_packet(team + 0x22, 0, _f.target_2, 0, _f.data, _f.lap);
        }
    }
}
