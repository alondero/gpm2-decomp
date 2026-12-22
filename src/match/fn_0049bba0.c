// MATCH: exact
// Oracle function at virtual address 0x0049bba0.

#include "engine.h"
#include "track.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_0;
extern int unused_1;
extern int network_mode;
extern int DAT_00638ba8;
extern char weather_now;
extern char car_incident[];
extern short track_points;
extern unsigned char session_type;
extern unsigned short race_flags;
extern short DAT_0067d830;
extern char DAT_006b4780[];
extern int fitted_part();
extern int update_race_panel();
extern int FUN_00487130();
extern int FUN_0049d1f0();
extern int FUN_0049d290();
extern int FUN_0049d3a0();
extern int FUN_0049d630();
extern int play_commentary();
extern int FUN_005115b0();
extern int FUN_005126f0();
extern int FUN_0051f7e0();
extern int FUN_0051f8a0();
extern int car_number();
extern int FUN_00528070();
extern int FUN_0052a910();
extern int send_car_action();
extern int rand();

void FUN_0049bba0(int car)
{
#pragma pack(push, 1)
    struct {
        int part;
        int team;
        int component;
        int local_20;
        int tyres;
        int count;
        int local_14;
        char local_10;
        char pad_1[3];
        int local_c;
        int seat;
        int other_part;
    } _f;
#pragma pack(pop)

    _f.team = cars[car].team;
    _f.seat = cars[car].seat;
    _f.count = 0;
    _f.tyres = (int)&cars[car].tyres[cars[car].tyre_set];
    _f.other_part = (int)(chassis[_f.team][_f.seat].part);
    if (cars[car].laps_since_pit == -1) {
    }
    else {
        _f.count = FUN_0049d3a0(*(unsigned char *)(_f.tyres), car);
        _f.local_10 = *(char *)(car * 0x606 + DAT_00638ba8 + 0x72) - 0x17;
        if (_f.local_10 > 0) {
            if (rand() * 0x17 / 0x7fff < _f.local_10) {
                _f.count++;
            }
            cars[car].stability = cars[car].stability + _f.local_10 / 0xa + 1;
            if (FUN_0052a910(car) == 2) {
                FUN_005126f0(car, car_number(car), 0x76, 0);
            }
        }
        else {
            if (_f.local_10 < 0) {
                _f.local_10 = 0x17 - *(char *)(car * 0x606 + DAT_00638ba8 + 0x72);
                if (rand() * 0x17 / 0x7fff < _f.local_10) {
                    _f.count >>= 1;
                }
                cars[car].stability = cars[car].stability - _f.local_10 / 0xc;
                if (FUN_0052a910(car) == -2) {
                    FUN_005126f0(car, car_number(car), 0x77, 0);
                }
            }
            else {
                if (cars[car].stability > 0x64) {
                    (cars[car].stability)--;
                }
                else {
                    if (cars[car].stability < 0x64) {
                        (cars[car].stability)++;
                    }
                }
            }
        }
        if (FUN_00487130() != *(unsigned char *)(_f.tyres)) {
            FUN_005126f0(car, car_number(car), 0x79, 0);
        }
        cars[car].field_5a2 = (cars[car].stability - 0x64) * 5 + cars[car].field_5a4;
        if (weather_now >= 2 && cars[car].stability > 0x5b) {
            (cars[car].stability)--;
        }
        if (cars[car].stability >= 0x78) {
            FUN_0051f7e0(car, 3);
        }
        if (cars[car].stability <= 0x50) {
            FUN_0051f7e0(car, 0xc);
        }
        if (cars[car].laps_since_pit >= 0 && (session_type != 5 || cars[car].lap > 1)) {
            if (*(char *)(_f.tyres + 2) < _f.count) {
                *(char *)(_f.tyres + 2) = 0;
                cars[car].incident_point = rand() * (track_points - 4) / 0x7fff + 2;
                cars[car].pit_wish = 0x64;
                *(char *)(car_incident + car) = 3;
                FUN_005126f0(car, car, 0x68, 0);
            }
            else {
                *(char *)(_f.tyres + 2) = *(char *)(_f.tyres + 2) - _f.count;
            }
            if (*(char *)(_f.tyres + 2) < 0xa && rand() * 0xa / 0x7fff == 0 && (race_flags & 8) == 0) {
                play_commentary(0x42, 0, 0xc, (char)drivers[cars[car].driver].id, 0, 0, 0);
            }
            (*(char *)(_f.tyres + 1))++;
            if (cars[car].fuel_laps > 0) {
                (cars[car].fuel_laps)--;
                _f.local_10 = *(char *)(car * 0x606 + DAT_00638ba8 + 0x70) - 0x17;
                if (_f.local_10 > 0) {
                    if (rand() * 0x3c / 0x7fff < _f.local_10) {
                        (cars[car].fuel_laps)--;
                    }
                }
                else {
                    if (_f.local_10 < 0) {
                        _f.local_10 = 0x17 - *(char *)(car * 0x606 + DAT_00638ba8 + 0x70);
                        if (rand() * 0x3c / 0x7fff < _f.local_10) {
                            (cars[car].fuel_laps)++;
                        }
                    }
                }
                if (cars[car].fuel_laps < 2 && teams[cars[car].team].control == 1) {
                    FUN_005126f0(car, car_number(car), 0x78, 0);
                }
            }
        }
        if (cars[car].fuel_laps <= 0 && cars[car].state != 0x84 && cars[car].state != 0x85 && cars[car].state != 0x86 && ((session_type == 5 && cars[car].lap < cars[car].lap_target) || session_type != 5)) {
            cars[car].fuel_laps = 0;
            cars[car].state = 0x82;
            *(char *)(car_incident + car) = 2;
            FUN_005126f0(car, car, 0x6a, 0);
            update_race_panel(0xffff, 1);
            if (network_mode != 0) {
                send_car_action(1, car, 0x70, cars[car].state, cars[car].status);
            }
        }
        for (_f.component = 0; _f.component < 0x13; _f.component++) {
            if (FUN_005115b0(_f.team, _f.seat, _f.component) != 0) {
                _f.local_c = (int)(DAT_006b4780 + _f.team * 0x1b0 + (_f.component + 0) * 2 + _f.seat * 0x90 + 0x2e);
                _f.count = 0;
                if (_f.component <= 7) {
                    _f.part = fitted_part(_f.team, _f.seat, _f.component, 0, 2);
                    if (rand() * 5 / 0x7fff == 0) {
                        _f.count = 1;
                        if (rand() * 0xe6 / 0x7fff < 0x64 - _f.part * 6) {
                            _f.count = 2;
                        }
                    }
                }
                else {
                    if (_f.component >= 0xb && rand() * 0xd / 0x7fff == 0) {
                        _f.count = 1;
                    }
                }
                if (*(short *)(_f.local_c) - _f.count <= 0) {
                    if (teams[cars[car].team].control != 1) {
                        *(short *)(_f.local_c) = rand() * 0x32 / 0x7fff + 0x14;
                    }
                    else {
                        *(short *)(_f.local_c) = 0;
                        FUN_0051f7e0(car, 4);
                        play_commentary(0x42, 0, 9, (char)drivers[cars[car].driver].id, 0, 0, 0);
                    }
                }
                else {
                    *(short *)(_f.local_c) = *(short *)(_f.local_c) - _f.count;
                    if (*(short *)(_f.local_c) < 0x19 && teams[cars[car].team].control == 1) {
                        if (_f.component <= 7) {
                            FUN_005126f0(car, car, 0x74, _f.component);
                        }
                        else {
                            if (_f.component >= 0xb && _f.component < 0x13) {
                                FUN_005126f0(car, car, 0x74, _f.component);
                            }
                        }
                    }
                }
            }
            (chassis[_f.team][_f.seat].field_56[_f.component])++;
        }
        FUN_0049d630(car);
        if (cars[car].state != 0x84) {
            update_race_panel(0x18, 1);
            if (teams[cars[car].team].control == 1 && cars[car].laps_since_pit >= 1) {
                FUN_00528070(car, 0x1c, 0);
            }
        }
        if (teams[cars[car].team].control != 1) {
            switch (*(unsigned char *)(_f.tyres)) {
            case 6:
                if (weather_now <= 1 && rand() * 3 / 0x7fff == 0) {
                    if (cars[car].lap < 5) {
                        cars[car].tyres[cars[car].tyre_set].compound = FUN_00487130();
                    }
                    else {
                        cars[car].pit_request = 1;
                    }
                }
                break;
            default:
                if (weather_now > 1 && rand() * 3 / 0x7fff == 0) {
                    if (cars[car].lap < 5) {
                        cars[car].tyres[cars[car].tyre_set].compound = FUN_00487130();
                    }
                    else {
                        cars[car].pit_request = 1;
                    }
                }
                if (weather_now == 2 && rand() * 3 / 0x7fff == 1) {
                    cars[car].pit_request = 0;
                }
                break;
            }
            if (*(char *)(_f.tyres + 2) <= 0xa) {
                cars[car].pit_request = 1;
            }
            if (cars[car].fuel_laps <= 2 && rand() * 2 / 0x7fff == 0) {
                cars[car].pit_request = 1;
            }
        }
        else {
            if (*(char *)(_f.tyres + 2) <= 0xa) {
                FUN_005126f0(car, car_number(car), 0x65, 0);
            }
            if (cars[car].fuel_laps <= 2 && rand() * 2 / 0x7fff == 0) {
                FUN_005126f0(car, car_number(car), 0x66, 0);
            }
            if ((char)FUN_0051f8a0(car) == 1) {
                FUN_0051f7e0(car, 0xc);
                play_commentary(0x42, 0, 9, (char)drivers[cars[car].driver].id, 0, 0, 0);
            }
            else {
                if (weather_now > 2 && rand() * 5 / 0x7fff == 0) {
                    switch (*(unsigned char *)(_f.tyres)) {
                        break;
                    default:
                        FUN_0051f7e0(car, 0xc);
                        play_commentary(0x42, 0, 9, (char)drivers[cars[car].driver].id, 0, 0, 0);
                        break;
                    case 6:
                        ;
                    }
                }
            }
        }
        if (DAT_0067d830 > 0xb && cars[car].lap > 0x2f) {
            if (FUN_0049d1f0(_f.team, _f.seat, engines[teams[_f.team].engine].horsepower) == 0 && ((teams[_f.team].control == 0 && rand() * 0x78 / 0x7fff == 1) || (teams[_f.team].control == 1 && rand() * 0xb / 0x7fff == 1))) {
                FUN_0051f7e0(car, 9);
                *(int *)(_f.other_part + 0x84) |= 0x20;
                play_commentary(0x45, 0, 0xb, (char)drivers[cars[car].driver].id, 0, 0, 0);
            }
            if (FUN_0049d290(_f.team, car) == 0 && ((teams[_f.team].control == 0 && rand() * 0x78 / 0x7fff == 1) || (teams[_f.team].control == 1 && rand() * 9 / 0x7fff == 1))) {
                FUN_0051f7e0(car, 0x47);
                *(int *)(_f.other_part + 0x84) |= 0x40;
                play_commentary(0x45, 0, 0xc, (char)drivers[cars[car].driver].id, 0, 0, 0);
            }
        }
        if (cars[car].lap == session_track.laps - 0x15 && DAT_0067d830 > 0xe) {
            _f.local_20 = *(unsigned char *)(_f.other_part + 2) * 2 + 0x1a;
            if (rand() * _f.local_20 / 0x7fff == 1 && cars[car].top_gear == *(short *)(_f.other_part + 0x2a)) {
                (cars[car].top_gear)--;
                FUN_005126f0(car, car_number(car), 0x75, 0);
            }
        }
        if (session_type != 4) {
            _f.count = 0;
            if (*(short *)(_f.other_part + 0x16) == 0 || *(short *)(_f.other_part + 0x18) == 0) {
                _f.count = 0x11;
                *(int *)(_f.other_part + 0x84) |= 0x80;
            }
            _f.local_14 = *(short *)(_f.other_part + 0x1a);
            if (_f.local_14 < -0x5a) {
                _f.local_14 = 0xb4;
            }
            if (_f.local_14 < 0) {
                _f.local_14 = 0;
            }
            if (_f.local_14 < 0xa) {
                *(int *)(_f.other_part + 0x84) |= 4;
                _f.count = 0xc;
            }
            else {
                if (_f.local_14 > 0xaa) {
                    *(int *)(_f.other_part + 0x84) |= 8;
                    _f.count = 0xc;
                }
            }
            if (*(short *)(_f.other_part + 0x2c) > 0x50) {
                _f.count = 0xc;
                *(int *)(_f.other_part + 0x84) |= 2;
            }
            else {
                if (*(short *)(_f.other_part + 0x2c) < 0x1e) {
                    _f.count = 0xc;
                    *(int *)(_f.other_part + 0x84) |= 2;
                }
            }
            if (cars[car].fuel_laps == 0) {
                *(int *)(_f.other_part + 0x84) |= 0x100;
                _f.count = 2;
            }
            if (_f.count != 0) {
                FUN_0051f7e0(car, _f.count);
            }
        }
    }
}
