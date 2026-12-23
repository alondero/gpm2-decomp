// MATCH: exact
// Oracle function at virtual address 0x00531c30.

#include "network_state.h"
#include "lap.h"
#include "result.h"
#include "car.h"
#include "chassis.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern char player_focus_cars[];
extern char lap_positions[];
extern char car_incident[];
extern char laps_to_run;
extern char coverage_flags[];
extern int send_packet();
extern int choose_race_drivers();
extern int memcpy();

void send_race_panel(int target, int team, int car_4)
{
#pragma pack(push, 1)
    struct {
        int lap;
        int car;
        int other_car;
        int car_team;
        int data;
        int buffer;
        int car_seat;
        unsigned char target;
        char car_3;
        char lap_2;
        char buffer_2;
        char packet[796];
        int target_2;
    } _f;
#pragma pack(pop)

    _f.car_team = car_4 / 3;
    _f.car_seat = car_4 % 3;
    for (_f.target_2 = 0; network.players > _f.target_2; _f.target_2++) {
        _f.target = (char)target;
        _f.car = *(unsigned char *)(player_focus_cars + _f.target_2);
        if (((&target)[0] + 0) == _f.target_2) {
            _f.car = car_4;
        }
        switch (team) {
        case 0:
            _f.lap_2 = laps_to_run;
            _f.buffer_2 = 0x27;
            _f.buffer = (int)_f.packet;
            for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
                *(char *)(_f.buffer) = cars[_f.other_car].status;
                _f.buffer++;
                *(char *)(_f.buffer) = race_times[_f.other_car].laps;
                _f.buffer++;
                *(char *)(_f.buffer) = race_times[_f.other_car].minutes;
                _f.buffer++;
                *(char *)(_f.buffer) = race_times[_f.other_car].seconds;
                _f.buffer++;
                *(char *)(_f.buffer) = race_times[_f.other_car].fraction >> 8;
                _f.buffer++;
                *(char *)(_f.buffer) = race_times[_f.other_car].fraction;
                _f.buffer++;
            }
            _f.data = (int)&_f.target;
            _f.lap = _f.buffer - (int)&_f.target;
            break;
        case 1:
            _f.lap_2 = laps_to_run;
            _f.buffer_2 = 0x27;
            _f.buffer = (int)_f.packet;
            for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
                *(char *)(_f.buffer) = cars[_f.other_car].status;
                _f.buffer++;
                *(char *)(_f.buffer) = cars[_f.other_car].state;
                _f.buffer++;
                *(char *)(_f.buffer) = cars[_f.other_car].lap;
                _f.buffer++;
                *(char *)(_f.buffer) = *(char *)(car_incident + _f.other_car);
                _f.buffer++;
                *(char *)(_f.buffer) = race_times[_f.other_car].minutes;
                _f.buffer++;
                *(char *)(_f.buffer) = race_times[_f.other_car].seconds;
                _f.buffer++;
                *(char *)(_f.buffer) = race_times[_f.other_car].fraction >> 8;
                _f.buffer++;
                *(char *)(_f.buffer) = race_times[_f.other_car].fraction;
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
                *(char *)(_f.buffer) = cars[_f.other_car].best_minutes;
                _f.buffer++;
                *(char *)(_f.buffer) = cars[_f.other_car].best_seconds;
                _f.buffer++;
                *(char *)(_f.buffer) = cars[_f.other_car].best_fraction >> 8;
                _f.buffer++;
                *(char *)(_f.buffer) = cars[_f.other_car].best_fraction;
                _f.buffer++;
            }
            _f.lap = _f.buffer - (int)&_f.target;
            break;
        case 4:
        case 0xb:
            if (((&target)[0] + 0) == _f.target_2) {
                _f.car = car_4;
            }
            _f.lap = cars[_f.car].lap * 0xc;
            _f.lap_2 = cars[_f.car].lap;
            memcpy((int)&_f.buffer_2, (int)(lap_times[_f.car]), _f.lap);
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
            *(char *)(_f.buffer) = cars[_f.car].lap_target;
            _f.buffer++;
            *(char *)(_f.buffer) = cars[_f.car].lap;
            _f.buffer++;
            *(char *)(_f.buffer) = cars[_f.car].race_hours;
            _f.buffer++;
            *(char *)(_f.buffer) = cars[_f.car].race_minutes;
            _f.buffer++;
            *(char *)(_f.buffer) = (unsigned char)cars[_f.car].race_fraction >> 8;
            _f.buffer++;
            *(char *)(_f.buffer) = cars[_f.car].race_fraction;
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
                *(char *)(_f.buffer) = cars[_f.other_car].state;
                _f.buffer++;
                *(char *)(_f.buffer) = cars[_f.other_car].position;
                _f.buffer++;
            }
            break;
        case 7:
            _f.data = (int)&_f.target;
            _f.buffer = (int)&_f.lap_2;
            _f.lap = 0x75;
            for (_f.other_car = 0; _f.other_car < 0x27; _f.other_car++) {
                *(char *)(_f.buffer) = cars[_f.other_car].state;
                _f.buffer++;
                *(char *)(_f.buffer) = cars[_f.other_car].position;
                _f.buffer++;
                *(char *)(_f.buffer) = cars[_f.other_car].status;
                _f.buffer++;
            }
            break;
        case 9:
            _f.data = (int)&_f.target;
            memcpy((int)&_f.lap_2, (int)&fastest_pit_times, 0x30e);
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
