// MATCH: exact
// Oracle function at virtual address 0x0050cd80.

#include "result.h"
#include "track.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_0;
extern char compare_unsigned[];
extern int network_player;
extern int network_mode;
extern int DAT_00638ba8;
extern short first_finisher;
extern char car_incident[];
extern char DAT_00651250[];
extern char DAT_00651252[];
extern char DAT_00651254[];
extern char DAT_00651256[];
extern char DAT_00651258[];
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern char DAT_0066d110[];
extern unsigned char DAT_0066d18d;
extern unsigned char DAT_0066d18e;
extern unsigned short DAT_0066d190;
extern unsigned char DAT_0066d192;
extern unsigned char DAT_0066d193;
extern unsigned char DAT_0066d194;
extern unsigned short DAT_0066d196;
extern short DAT_0066d200;
extern char DAT_0066d252[];
extern short car_count;
extern short DAT_006811a0;
extern char DAT_0069cbb0[];
extern char season_tracks[];
extern short race_index;
extern char DAT_006b4802[];
extern char DAT_006b65f0[];
struct block_148 { char bytes[148]; };
extern int FUN_0049d630();
extern int car_in_place();
extern int FUN_0050f5f0();
extern int FUN_0050ffe0();
extern int FUN_005111e0();
extern int FUN_00511300();
extern int FUN_005115b0();
extern int FUN_0051f8a0();
extern int FUN_00521730();
extern int FUN_00522da0();
extern int memset();
extern int qsort();
extern int rand();

void FUN_0050cd80(void)
{
#pragma pack(push, 1)
    struct {
        int roll;
        int local_284;
        int local_280;
        int local_27c;
        int local_278;
        int local_274;
        int seat;
        int local_26c;
        unsigned char local_268;
        char pad_1[231];
        int car;
        int team;
        int count;
        int local_174;
        int roll_2;
        int local_16c;
        char local_168[156];
        int local_cc;
        int local_c8;
        int other_car;
        int condition;
        int car_3;
        unsigned char lap;
        char pad_2[3];
        char buffer[156];
        int car_4;
        int local_14;
        int car_5;
        int car_6;
        unsigned char count_2;
        char pad_3[3];
        int i;
    } _f;
#pragma pack(pop)

    _f.roll = 0;
    _f.car = 0;
    _f.count_2 = 0;
    if (network_mode != 0 && network_player != 0) {
    }
    else {
        _f.car = car_in_place(0);
        if (first_finisher != -1 && cars[first_finisher].race_hours >= 2) {
            FUN_0050ffe0(_f.car);
            return;
        }
        else {
            if (cars[_f.car].lap + 3 >= cars[_f.car].lap_target || first_finisher != -1) {
                if (first_finisher != -1) {
                    _f.car = first_finisher;
                    cars[_f.car].track_position = DAT_006811a0 * 2;
                    cars[_f.car].state = 0x87;
                    *(char *)(car_incident + _f.car) = 0;
                }
                FUN_0050f5f0(_f.car);
                return;
            }
        }
        for (_f.car_4 = 0; _f.car_4 < 0x27; _f.car_4++) {
            if (cars[_f.car_4].grid_slot == 0) {
                break;
            }
        }
        for (_f.car_3 = 0; _f.car_3 < 0x27; _f.car_3++) {
            if (cars[_f.car_3].grid_slot == 8) {
                break;
            }
        }
        for (_f.car = 0; (car_count + 0) > _f.car; _f.car++) {
            FUN_0049d630(_f.car);
            *(char *)((char *)&_f.local_268 + _f.car * 6) = (char)_f.car;
            *(int *)((char *)&_f.local_26c + _f.car * 6) = *(short *)(_f.car * 0x606 + DAT_00638ba8 + 0x3a) + *(short *)(_f.car * 0x606 + DAT_00638ba8 + 0x2e) * 2;
            _f.local_16c = *(short *)(DAT_006b4802 + cars[_f.car].seat * 0x90 + cars[_f.car].team * 0x1b0);
            *(int *)((char *)&_f.local_26c + _f.car * 6) = (unsigned int)_f.local_16c / 0x64 * 2 - (unsigned int)cars[_f.car].field_5a2 / 0xa;
            if ((unsigned int)*(int *)((char *)&_f.local_26c + _f.car * 6) < 0) {
                *(int *)((char *)&_f.local_26c + _f.car * 6) = 1;
            }
            *(int *)((char *)&_f.local_26c + _f.car * 6) += FUN_00511300(_f.car);
            *(int *)((char *)&_f.local_26c + _f.car * 6) -= FUN_005111e0(_f.car);
            if (cars[_f.car].lap > 0x32) {
                *(int *)((char *)&_f.local_26c + _f.car * 6) += (0x30 - cars[_f.car].position) * 0x32;
            }
            else {
                if (cars[_f.car].lap > 0x1e) {
                    *(int *)((char *)&_f.local_26c + _f.car * 6) += (0x30 - cars[_f.car].position) * 0x14;
                }
                else {
                    if (cars[_f.car].lap > 0xa) {
                        *(int *)((char *)&_f.local_26c + _f.car * 6) += (0x30 - cars[_f.car].position) * 5;
                    }
                }
            }
            if (cars[_f.car].grid_slot < 8) {
                *(int *)((char *)&_f.local_26c + _f.car * 6) += (cars[_f.car_3].qualifying_seconds - cars[_f.car].qualifying_seconds) * 0x32;
            }
            if (teams[cars[_f.car].team].last_position < 4) {
                *(int *)((char *)&_f.local_26c + _f.car * 6) += 0x64;
            }
            if (cars[_f.car].lap < 0x23 && teams[cars[_f.car].team].last_position > 5) {
                *(int *)((char *)&_f.local_26c + _f.car * 6) -= 0x32;
            }
            if ((unsigned int)*(int *)((char *)&_f.local_26c + _f.car * 6) < 0xa) {
                *(int *)((char *)&_f.local_26c + _f.car * 6) = 0xa;
            }
            *(int *)((char *)&_f.local_26c + _f.car * 6) = -1 - *(int *)((char *)&_f.local_26c + _f.car * 6);
        }
        qsort((int)&_f.local_26c, car_count, 6, (int)compare_unsigned);
        _f.count_2 = 0;
        for (_f.car = 0; _f.car < 0x27; _f.car++) {
            if (cars[_f.car].status < 8 || cars[_f.car].status == 0x19) {
                _f.count_2++;
            }
        }
        session_track = tracks[*(short *)(season_tracks + race_index * 2)];
        _f.local_284 = session_track.race_hours;
        _f.count = session_track.race_minutes;
        _f.car_5 = session_track.race_seconds;
        _f.local_c8 = (unsigned short)session_track.race_fraction;
        _f.local_c8 += rand() * 0x5dc / 0x7fff;
        while ((unsigned int)_f.local_c8 >= 0x3e8) {
            _f.local_c8 -= 0x3e8;
            _f.car_5++;
            if (_f.car_5 == 0x3c) {
                _f.car_5 = 0;
                _f.count++;
                if (_f.count == 0x3c) {
                    _f.count = 0;
                    _f.local_284++;
                }
            }
        }
        _f.local_280 = ((_f.local_284 * 0x3c + _f.count) * 0x3c + _f.car_5) * 0x3e8 + _f.local_c8;
        for (_f.car = 0; (car_count + 0) > _f.car; _f.car++) {
            if (cars[_f.car].position == 0) {
                _f.lap = cars[_f.car].lap;
                break;
            }
        }
        memset((int)_f.buffer, 0, 0x9c);
        for (_f.roll = 0; car_count > _f.roll; _f.roll++) {
            _f.car = *(unsigned char *)((char *)&_f.local_268 + _f.roll * 6);
            _f.local_cc = _f.local_280 + (unsigned int)((_f.local_26c - *(int *)((char *)&_f.local_26c + _f.roll * 6)) * _f.local_280) / _f.local_280;
            if (cars[_f.car].state != 0x82 && cars[_f.car].state != 0x80 && cars[_f.car].state != 0x87 && cars[_f.car].state != 0x8e && cars[_f.car].status < 8) {
                _f.local_c8 = cars[_f.car].race_fraction + ((cars[_f.car].race_hours * 0x3c + cars[_f.car].race_minutes) * 0x3c + cars[_f.car].race_seconds) * 0x3e8;
                if (cars[_f.car].lap <= *(short *)DAT_0066d252) {
                    _f.local_cc = (*(short *)DAT_0066d252 - cars[_f.car].lap) * _f.local_cc;
                    _f.local_cc = (unsigned int)_f.local_cc / *(short *)DAT_0066d252;
                }
                _f.local_cc += _f.local_c8;
                _f.local_c8 = (unsigned int)_f.local_cc % 0x3e8;
                _f.local_cc = (unsigned int)_f.local_cc / 0x3e8;
                _f.car_5 = (unsigned int)_f.local_cc % 0x3c;
                _f.local_cc = (unsigned int)_f.local_cc / 0x3c;
                _f.count = (unsigned int)_f.local_cc % 0x3c;
                _f.local_cc = (unsigned int)_f.local_cc / 0x3c;
                _f.local_284 = (unsigned int)_f.local_cc % 0x3c;
                _f.local_c8 += rand() * 0x3e8 / 0x7fff;
                while ((unsigned int)_f.local_c8 >= 0x3e8) {
                    _f.local_c8 -= 0x3e8;
                    _f.car_5++;
                    if (_f.car_5 == 0x3c) {
                        _f.car_5 = 0;
                        _f.count++;
                        if (_f.count == 0x3c) {
                            _f.count = 0;
                            _f.local_284++;
                        }
                    }
                }
                _f.car_5 += rand() * _f.roll * 5 / 0x7fff;
                while (_f.car_5 >= 0x3c) {
                    _f.car_5 -= 0x3c;
                    _f.count++;
                    if (_f.count == 0x3c) {
                        _f.count = 0;
                        _f.local_284++;
                    }
                }
                if (teams[cars[_f.car].team].last_position > 3 && rand() * 2 / 0x7fff == 0) {
                    _f.count++;
                    if (_f.count >= 0x3c) {
                        _f.count = 0;
                        _f.local_284++;
                    }
                }
                else {
                    if (teams[cars[_f.car].team].last_position > 5) {
                        _f.count++;
                        if (_f.count >= 0x3c) {
                            _f.count = 0;
                            _f.local_284++;
                        }
                        _f.count++;
                        if (_f.count >= 0x3c) {
                            _f.count = 0;
                            _f.local_284++;
                        }
                        _f.count++;
                        if (_f.count >= 0x3c) {
                            _f.count = 0;
                            _f.local_284++;
                        }
                    }
                }
                cars[_f.car].race_hours = _f.local_284;
                cars[_f.car].race_minutes = _f.count;
                cars[_f.car].race_seconds = _f.car_5;
                cars[_f.car].race_fraction = _f.local_c8;
                *(int *)(_f.buffer + _f.car * 4) = cars[_f.car].lap;
                cars[_f.car].lap = *(char *)DAT_0066d252;
                cars[_f.car].state = 0x96;
            }
        }
        _f.roll = rand() * 6 / 0x7fff + 6;
        if (_f.lap != 0) {
            _f.roll = rand() * 5 / 0x7fff + 5;
        }
        for (_f.car = 0; _f.car < _f.roll; _f.car++) {
            do {
                *(int *)(_f.local_168 + _f.car * 4) = rand() * car_count / 0x7fff;
            } while (cars[*(int *)(_f.local_168 + _f.car * 4)].team == 0xe);
        }
        _f.other_car = 0;
        for (_f.car = 0; _f.car < 0x27; _f.car++) {
            if (*(int *)(_f.buffer + _f.car * 4) >= *(short *)DAT_0066d252) {
                continue;
            }
            if (cars[_f.car].state == 0x87) {
                continue;
            }
            if (cars[_f.car].state == 0x8e) {
                continue;
            }
            _f.team = cars[_f.car].team;
            _f.seat = cars[_f.car].seat;
            if (teams[_f.team].difficulty > 0) {
                _f.local_14 = 0x55d4a80 - teams[_f.team].difficulty * 0xf4240;
                if ((unsigned int)teams[drivers[cars[_f.car].driver].team].cash >= _f.local_14) {
                    *(int *)(_f.local_168 + _f.other_car * 4) = _f.car;
                    _f.other_car++;
                }
                else {
                    if (teams[_f.team].control == 1 && teams[_f.team].engine_test_laps < 0x32) {
                        *(int *)(_f.local_168 + _f.other_car * 4) = _f.car;
                        _f.other_car++;
                    }
                    else {
                        if (teams[_f.team].control == 1 && teams[_f.team].chassis_test_laps < 0x32) {
                            *(int *)(_f.local_168 + _f.other_car * 4) = _f.car;
                            _f.other_car++;
                        }
                        else {
                            if (drivers[cars[_f.car].driver].season_wins >= 0xa) {
                                *(int *)(_f.local_168 + _f.other_car * 4) = _f.car;
                                _f.other_car++;
                            }
                        }
                    }
                }
            }
            if ((char)FUN_0051f8a0(_f.car) == 1) {
                *(int *)(_f.local_168 + _f.other_car * 4) = _f.car;
                _f.other_car++;
            }
            else {
                _f.condition = (int)(chassis[_f.team][_f.seat].condition);
                for (_f.i = 0; _f.i < 0x13; _f.i++) {
                    if (FUN_005115b0(_f.team, _f.seat, _f.i) != 0) {
                        if (*(short *)(_f.condition) == 0) {
                            *(int *)(_f.local_168 + _f.other_car * 4) = _f.car;
                            _f.other_car++;
                            break;
                        }
                        else {
                            _f.condition += 2;
                        }
                    }
                    else {
                        _f.condition += 2;
                    }
                }
            }
        }
        if (_f.count_2 - _f.roll > 8) {
            for (_f.car = 0; _f.car < _f.roll; _f.car++) {
                _f.car_5 = *(int *)(_f.local_168 + _f.car * 4);
                if (_f.car_5 < 0) {
                    continue;
                }
                if (_f.car_5 >= 0x27) {
                    continue;
                }
                if (cars[_f.car_5].lap >= *(short *)DAT_0066d252 && cars[_f.car_5].state == 0x96 && cars[_f.car_5].state != 0x8e) {
                    _f.roll_2 = *(short *)DAT_0066d252 - *(int *)(_f.buffer + _f.car_5 * 4);
                    if (_f.roll_2 > 2) {
                        _f.roll_2 = rand() * _f.roll_2 / 0x7fff + 1;
                    }
                    if (_f.roll_2 < 1) {
                        _f.roll_2 = 1;
                    }
                    cars[_f.car_5].lap = cars[_f.car_5].lap - _f.roll_2;
                    if (_f.roll_2 < 4) {
                        *(char *)(car_incident + _f.car_5) = (rand() << 4) / 0x7fff;
                        if (*(char *)(car_incident + _f.car_5) == 0 || *(char *)(car_incident + _f.car_5) == 0xd || *(char *)(car_incident + _f.car_5) == 0xe || *(char *)(car_incident + _f.car_5) == 0x47 || *(char *)(car_incident + _f.car_5) == 0x10) {
                            *(char *)(car_incident + _f.car_5) = 0xa;
                        }
                        cars[_f.car_5].state = 0x82;
                    }
                    _f.local_cc = cars[_f.car_5].race_fraction + ((cars[_f.car_5].race_hours * 0x3c + cars[_f.car_5].race_minutes) * 0x3c + cars[_f.car_5].race_seconds) * 0x3e8;
                    _f.local_27c = _f.local_cc;
                    _f.local_cc -= ((unsigned short)session_track.pole_fraction + (session_track.pole_minutes * 0x3c + session_track.pole_seconds) * 0x3e8) * _f.roll_2;
                    cars[_f.car_5].race_fraction = (unsigned int)_f.local_cc % 0x3e8;
                    cars[_f.car_5].race_seconds = (unsigned int)((unsigned int)_f.local_cc / 0x3e8) % 0x3c;
                    cars[_f.car_5].race_minutes = (unsigned int)((unsigned int)_f.local_cc / 0xea60) % 0x3c;
                    cars[_f.car_5].race_hours = (unsigned int)((unsigned int)_f.local_cc / 0x36ee80) % 0x3c;
                    if (cars[_f.car_5].race_hours > 1) {
                    }
                    _f.count_2--;
                }
            }
        }
        _f.roll = 0;
        for (_f.car = 0; (car_count + 0) > _f.car; _f.car++) {
            cars[_f.car].laps_since_pit = cars[_f.car].lap;
            if (cars[_f.car].laps_since_pit == *(short *)DAT_0066d252) {
                *(char *)((char *)&_f.local_268 + _f.roll * 6) = (char)_f.car;
                *(int *)((char *)&_f.local_26c + _f.roll * 6) = cars[_f.car].race_fraction + ((cars[_f.car].race_hours * 0x3c + cars[_f.car].race_minutes) * 0x3c + cars[_f.car].race_seconds) * 0x3e8;
                _f.roll++;
            }
        }
        _f.count_2 = (char)_f.roll;
        qsort((int)&_f.local_26c, _f.roll, 6, (int)compare_unsigned);
        for (_f.car = 0; _f.car < _f.roll; _f.car++) {
            cars[*(unsigned char *)((char *)&_f.local_268 + _f.car * 6)].position = _f.car;
        }
        if (_f.lap == 0) {
            _f.car = _f.local_268;
        }
        else {
            if (first_finisher == -1) {
                _f.car = DAT_0066d200;
            }
            else {
                _f.car = first_finisher;
            }
        }
        _f.local_278 = cars[_f.car].race_fraction + ((cars[_f.car].race_hours * 0x3c + cars[_f.car].race_minutes) * 0x3c + cars[_f.car].race_seconds) * 0x3e8;
        if (_f.count_2 != car_count) {
            _f.roll = 0;
            for (_f.car = 0; (car_count + 0) > _f.car; _f.car++) {
                if (cars[_f.car].laps_since_pit != *(short *)DAT_0066d252) {
                    *(char *)((char *)&_f.local_268 + _f.roll * 6) = (char)_f.car;
                    *(int *)((char *)&_f.local_26c + _f.roll * 6) = *(short *)DAT_0066d252 - cars[_f.car].lap;
                    _f.roll++;
                }
            }
            qsort((int)&_f.local_26c, _f.roll, 6, (int)compare_unsigned);
            _f.car_6 = 0;
            _f.other_car = _f.car_6;
            for (_f.car = 0; _f.car < _f.roll; _f.car++) {
                for (_f.other_car = _f.car; (_f.roll + 0) > _f.other_car; _f.other_car++) {
                    if (cars[_f.other_car].lap == cars[_f.car].lap) {
                        _f.car_6 = _f.other_car;
                        *(int *)((char *)&_f.local_26c + _f.car * 6) = 0x8000 - (cars[_f.other_car].race_fraction + ((cars[_f.other_car].race_hours * 0x3c + cars[_f.other_car].race_minutes) * 0x3c + cars[_f.other_car].race_seconds) * 0x3e8);
                    }
                    else {
                        break;
                    }
                }
                _f.other_car--;
                if (_f.car_6 != _f.other_car) {
                    qsort((int)((char *)&_f.local_26c + _f.car * 6), _f.car_6 - _f.other_car, 6, (int)compare_unsigned);
                }
            }
            for (_f.car = 0; _f.car < _f.roll; _f.car++) {
                cars[*(unsigned char *)((char *)&_f.local_268 + _f.car * 6)].position = _f.count_2 + _f.car;
            }
        }
        for (_f.car = 0; _f.car < _f.roll; _f.car++) {
            if (cars[_f.car].position == 0) {
                _f.local_278 = cars[_f.car].race_fraction + ((cars[_f.car].race_hours * 0x3c + cars[_f.car].race_minutes) * 0x3c + cars[_f.car].race_seconds) * 0x3e8;
                break;
            }
        }
        _f.local_274 = (unsigned short)session_track.pole_fraction + (session_track.pole_minutes * 0x3c + session_track.pole_seconds) * 0x3e8;
        for (_f.car = 0; (car_count + 0) > _f.car; _f.car++) {
            if (cars[_f.car].laps_since_pit == *(short *)DAT_0066d252 && cars[_f.car].state == 0x96) {
                _f.local_cc = cars[_f.car].race_fraction + ((cars[_f.car].race_hours * 0x3c + cars[_f.car].race_minutes) * 0x3c + cars[_f.car].race_seconds) * 0x3e8;
                if ((unsigned int)_f.local_278 < _f.local_cc) {
                    if (teams[cars[_f.car].team].last_position > 5 && cars[_f.car].position < 4) {
                        cars[_f.car].lap = cars[_f.car].lap - 2;
                    }
                    _f.local_c8 = _f.local_cc - _f.local_278;
                    while ((unsigned int)_f.local_274 < _f.local_c8) {
                        (cars[_f.car].lap)--;
                        _f.local_c8 -= _f.local_274;
                        if (cars[_f.car].lap < 2) {
                            break;
                        }
                        if (cars[_f.car].lap >= *(short *)DAT_0066d252) {
                            break;
                        }
                    }
                }
                else {
                    if (_f.local_278 != _f.local_cc) {
                        if (teams[cars[_f.car].team].last_position >= 4) {
                            cars[_f.car].lap = cars[_f.car].lap - 2;
                        }
                        _f.local_c8 = _f.local_278 - _f.local_cc;
                        while ((unsigned int)_f.local_274 < _f.local_c8) {
                            (cars[_f.car].lap)--;
                            _f.local_c8 -= _f.local_274;
                            if (cars[_f.car].lap < 2) {
                                break;
                            }
                            if (cars[_f.car].lap >= *(short *)DAT_0066d252) {
                                break;
                            }
                        }
                    }
                }
                cars[_f.car].race_fraction = (unsigned int)_f.local_cc % 0x3e8;
                cars[_f.car].race_seconds = (unsigned int)((unsigned int)_f.local_cc / 0x3e8) % 0x3c;
                cars[_f.car].race_minutes = (unsigned int)((unsigned int)_f.local_cc / 0xea60) % 0x3c;
                cars[_f.car].race_hours = (unsigned int)((unsigned int)_f.local_cc / 0x36ee80) % 0x3c;
            }
        }
        for (_f.car = 0; (car_count + 0) > _f.car; _f.car++) {
            race_times[_f.car].hours = cars[_f.car].race_hours;
            race_times[_f.car].minutes = cars[_f.car].race_minutes;
            race_times[_f.car].seconds = cars[_f.car].race_seconds;
            race_times[_f.car].fraction = cars[_f.car].race_fraction;
            race_times[_f.car].laps = cars[_f.car].lap;
            race_times[_f.car].driver = cars[_f.car].driver;
            race_times[_f.car].team = cars[_f.car].team;
        }
        for (_f.car = 0; _f.car < 0x27; _f.car++) {
            if (cars[_f.car].status < 8 || cars[_f.car].status == 0x19) {
                FUN_00522da0((int)DAT_0069cbb0, _f.car, cars[_f.car].race_hours, cars[_f.car].race_minutes, cars[_f.car].race_seconds, cars[_f.car].race_fraction, cars[_f.car].lap);
                for (_f.i = 0; _f.i < 0x13; _f.i++) {
                    if (FUN_005115b0(cars[_f.car].team, cars[_f.car].seat, _f.i) != 0 && teams[cars[_f.car].team].control == 1) {
                        _f.condition = (int)(&chassis[cars[_f.car].team][cars[_f.car].seat].condition[_f.i]);
                        _f.local_174 = cars[_f.car].lap - *(int *)(_f.buffer + _f.car * 4);
                        if (_f.i <= 7) {
                            *(short *)(_f.condition) = *(short *)(_f.condition) - (_f.local_174 + rand() * 0xf / 0x7fff);
                        }
                        else {
                            if (_f.i >= 0xb) {
                                *(short *)(_f.condition) = *(short *)(_f.condition) - (rand() * 5 / 0x7fff + _f.local_174 / 2);
                            }
                        }
                        if (*(short *)(_f.condition) < 0) {
                            *(short *)(_f.condition) = 0;
                        }
                    }
                }
            }
        }
        FUN_00521730();
    }
}
