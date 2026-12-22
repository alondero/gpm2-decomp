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
        int local_288;
        int local_284;
        int local_280;
        int local_27c;
        int local_278;
        int local_274;
        int local_270;
        int local_26c;
        unsigned char local_268;
        char pad_1[231];
        int local_180;
        int local_17c;
        int local_178;
        int local_174;
        int local_170;
        int local_16c;
        char local_168[156];
        int local_cc;
        int local_c8;
        int local_c4;
        int local_c0;
        int local_bc;
        unsigned char local_b8;
        char pad_2[3];
        char local_b4[156];
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        unsigned char local_8;
        char pad_3[3];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_288 = 0;
    _f.local_180 = 0;
    _f.local_8 = 0;
    if (network_mode != 0 && network_player != 0) {
    }
    else {
        _f.local_180 = car_in_place(0);
        if (first_finisher != -1 && cars[first_finisher].race_hours >= 2) {
            FUN_0050ffe0(_f.local_180);
            return;
        }
        else {
            if (cars[_f.local_180].lap + 3 >= cars[_f.local_180].lap_target || first_finisher != -1) {
                if (first_finisher != -1) {
                    _f.local_180 = first_finisher;
                    cars[_f.local_180].track_position = DAT_006811a0 * 2;
                    cars[_f.local_180].state = 0x87;
                    *(char *)(car_incident + _f.local_180) = 0;
                }
                FUN_0050f5f0(_f.local_180);
                return;
            }
        }
        for (_f.local_18 = 0; _f.local_18 < 0x27; _f.local_18++) {
            if (cars[_f.local_18].grid_slot == 0) {
                break;
            }
        }
        for (_f.local_bc = 0; _f.local_bc < 0x27; _f.local_bc++) {
            if (cars[_f.local_bc].grid_slot == 8) {
                break;
            }
        }
        for (_f.local_180 = 0; (car_count + 0) > _f.local_180; _f.local_180++) {
            FUN_0049d630(_f.local_180);
            *(char *)((char *)&_f.local_268 + _f.local_180 * 6) = (char)_f.local_180;
            *(int *)((char *)&_f.local_26c + _f.local_180 * 6) = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x3a) + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x2e) * 2;
            _f.local_16c = *(short *)(DAT_006b4802 + cars[_f.local_180].seat * 0x90 + cars[_f.local_180].team * 0x1b0);
            *(int *)((char *)&_f.local_26c + _f.local_180 * 6) = (unsigned int)_f.local_16c / 0x64 * 2 - (unsigned int)cars[_f.local_180].field_5a2 / 0xa;
            if ((unsigned int)*(int *)((char *)&_f.local_26c + _f.local_180 * 6) < 0) {
                *(int *)((char *)&_f.local_26c + _f.local_180 * 6) = 1;
            }
            *(int *)((char *)&_f.local_26c + _f.local_180 * 6) += FUN_00511300(_f.local_180);
            *(int *)((char *)&_f.local_26c + _f.local_180 * 6) -= FUN_005111e0(_f.local_180);
            if (cars[_f.local_180].lap > 0x32) {
                *(int *)((char *)&_f.local_26c + _f.local_180 * 6) += (0x30 - cars[_f.local_180].position) * 0x32;
            }
            else {
                if (cars[_f.local_180].lap > 0x1e) {
                    *(int *)((char *)&_f.local_26c + _f.local_180 * 6) += (0x30 - cars[_f.local_180].position) * 0x14;
                }
                else {
                    if (cars[_f.local_180].lap > 0xa) {
                        *(int *)((char *)&_f.local_26c + _f.local_180 * 6) += (0x30 - cars[_f.local_180].position) * 5;
                    }
                }
            }
            if (cars[_f.local_180].grid_slot < 8) {
                *(int *)((char *)&_f.local_26c + _f.local_180 * 6) += (cars[_f.local_bc].qualifying_seconds - cars[_f.local_180].qualifying_seconds) * 0x32;
            }
            if (teams[cars[_f.local_180].team].last_position < 4) {
                *(int *)((char *)&_f.local_26c + _f.local_180 * 6) += 0x64;
            }
            if (cars[_f.local_180].lap < 0x23 && teams[cars[_f.local_180].team].last_position > 5) {
                *(int *)((char *)&_f.local_26c + _f.local_180 * 6) -= 0x32;
            }
            if ((unsigned int)*(int *)((char *)&_f.local_26c + _f.local_180 * 6) < 0xa) {
                *(int *)((char *)&_f.local_26c + _f.local_180 * 6) = 0xa;
            }
            *(int *)((char *)&_f.local_26c + _f.local_180 * 6) = -1 - *(int *)((char *)&_f.local_26c + _f.local_180 * 6);
        }
        qsort((int)&_f.local_26c, car_count, 6, (int)compare_unsigned);
        _f.local_8 = 0;
        for (_f.local_180 = 0; _f.local_180 < 0x27; _f.local_180++) {
            if (cars[_f.local_180].status < 8 || cars[_f.local_180].status == 0x19) {
                _f.local_8++;
            }
        }
        session_track = tracks[*(short *)(season_tracks + race_index * 2)];
        _f.local_284 = session_track.race_hours;
        _f.local_178 = session_track.race_minutes;
        _f.local_10 = session_track.race_seconds;
        _f.local_c8 = (unsigned short)session_track.race_fraction;
        _f.local_c8 += rand() * 0x5dc / 0x7fff;
        while ((unsigned int)_f.local_c8 >= 0x3e8) {
            _f.local_c8 -= 0x3e8;
            _f.local_10++;
            if (_f.local_10 == 0x3c) {
                _f.local_10 = 0;
                _f.local_178++;
                if (_f.local_178 == 0x3c) {
                    _f.local_178 = 0;
                    _f.local_284++;
                }
            }
        }
        _f.local_280 = ((_f.local_284 * 0x3c + _f.local_178) * 0x3c + _f.local_10) * 0x3e8 + _f.local_c8;
        for (_f.local_180 = 0; (car_count + 0) > _f.local_180; _f.local_180++) {
            if (cars[_f.local_180].position == 0) {
                _f.local_b8 = cars[_f.local_180].lap;
                break;
            }
        }
        memset((int)_f.local_b4, 0, 0x9c);
        for (_f.local_288 = 0; car_count > _f.local_288; _f.local_288++) {
            _f.local_180 = *(unsigned char *)((char *)&_f.local_268 + _f.local_288 * 6);
            _f.local_cc = _f.local_280 + (unsigned int)((_f.local_26c - *(int *)((char *)&_f.local_26c + _f.local_288 * 6)) * _f.local_280) / _f.local_280;
            if (cars[_f.local_180].state != 0x82 && cars[_f.local_180].state != 0x80 && cars[_f.local_180].state != 0x87 && cars[_f.local_180].state != 0x8e && cars[_f.local_180].status < 8) {
                _f.local_c8 = cars[_f.local_180].race_fraction + ((cars[_f.local_180].race_hours * 0x3c + cars[_f.local_180].race_minutes) * 0x3c + cars[_f.local_180].race_seconds) * 0x3e8;
                if (cars[_f.local_180].lap <= *(short *)DAT_0066d252) {
                    _f.local_cc = (*(short *)DAT_0066d252 - cars[_f.local_180].lap) * _f.local_cc;
                    _f.local_cc = (unsigned int)_f.local_cc / *(short *)DAT_0066d252;
                }
                _f.local_cc += _f.local_c8;
                _f.local_c8 = (unsigned int)_f.local_cc % 0x3e8;
                _f.local_cc = (unsigned int)_f.local_cc / 0x3e8;
                _f.local_10 = (unsigned int)_f.local_cc % 0x3c;
                _f.local_cc = (unsigned int)_f.local_cc / 0x3c;
                _f.local_178 = (unsigned int)_f.local_cc % 0x3c;
                _f.local_cc = (unsigned int)_f.local_cc / 0x3c;
                _f.local_284 = (unsigned int)_f.local_cc % 0x3c;
                _f.local_c8 += rand() * 0x3e8 / 0x7fff;
                while ((unsigned int)_f.local_c8 >= 0x3e8) {
                    _f.local_c8 -= 0x3e8;
                    _f.local_10++;
                    if (_f.local_10 == 0x3c) {
                        _f.local_10 = 0;
                        _f.local_178++;
                        if (_f.local_178 == 0x3c) {
                            _f.local_178 = 0;
                            _f.local_284++;
                        }
                    }
                }
                _f.local_10 += rand() * _f.local_288 * 5 / 0x7fff;
                while (_f.local_10 >= 0x3c) {
                    _f.local_10 -= 0x3c;
                    _f.local_178++;
                    if (_f.local_178 == 0x3c) {
                        _f.local_178 = 0;
                        _f.local_284++;
                    }
                }
                if (teams[cars[_f.local_180].team].last_position > 3 && rand() * 2 / 0x7fff == 0) {
                    _f.local_178++;
                    if (_f.local_178 >= 0x3c) {
                        _f.local_178 = 0;
                        _f.local_284++;
                    }
                }
                else {
                    if (teams[cars[_f.local_180].team].last_position > 5) {
                        _f.local_178++;
                        if (_f.local_178 >= 0x3c) {
                            _f.local_178 = 0;
                            _f.local_284++;
                        }
                        _f.local_178++;
                        if (_f.local_178 >= 0x3c) {
                            _f.local_178 = 0;
                            _f.local_284++;
                        }
                        _f.local_178++;
                        if (_f.local_178 >= 0x3c) {
                            _f.local_178 = 0;
                            _f.local_284++;
                        }
                    }
                }
                cars[_f.local_180].race_hours = _f.local_284;
                cars[_f.local_180].race_minutes = _f.local_178;
                cars[_f.local_180].race_seconds = _f.local_10;
                cars[_f.local_180].race_fraction = _f.local_c8;
                *(int *)(_f.local_b4 + _f.local_180 * 4) = cars[_f.local_180].lap;
                cars[_f.local_180].lap = *(char *)DAT_0066d252;
                cars[_f.local_180].state = 0x96;
            }
        }
        _f.local_288 = rand() * 6 / 0x7fff + 6;
        if (_f.local_b8 != 0) {
            _f.local_288 = rand() * 5 / 0x7fff + 5;
        }
        for (_f.local_180 = 0; _f.local_180 < _f.local_288; _f.local_180++) {
            do {
                *(int *)(_f.local_168 + _f.local_180 * 4) = rand() * car_count / 0x7fff;
            } while (cars[*(int *)(_f.local_168 + _f.local_180 * 4)].team == 0xe);
        }
        _f.local_c4 = 0;
        for (_f.local_180 = 0; _f.local_180 < 0x27; _f.local_180++) {
            if (*(int *)(_f.local_b4 + _f.local_180 * 4) >= *(short *)DAT_0066d252) {
                continue;
            }
            if (cars[_f.local_180].state == 0x87) {
                continue;
            }
            if (cars[_f.local_180].state == 0x8e) {
                continue;
            }
            _f.local_17c = cars[_f.local_180].team;
            _f.local_270 = cars[_f.local_180].seat;
            if (teams[_f.local_17c].difficulty > 0) {
                _f.local_14 = 0x55d4a80 - teams[_f.local_17c].difficulty * 0xf4240;
                if ((unsigned int)teams[drivers[cars[_f.local_180].driver].team].cash >= _f.local_14) {
                    *(int *)(_f.local_168 + _f.local_c4 * 4) = _f.local_180;
                    _f.local_c4++;
                }
                else {
                    if (teams[_f.local_17c].control == 1 && teams[_f.local_17c].engine_test_laps < 0x32) {
                        *(int *)(_f.local_168 + _f.local_c4 * 4) = _f.local_180;
                        _f.local_c4++;
                    }
                    else {
                        if (teams[_f.local_17c].control == 1 && teams[_f.local_17c].chassis_test_laps < 0x32) {
                            *(int *)(_f.local_168 + _f.local_c4 * 4) = _f.local_180;
                            _f.local_c4++;
                        }
                        else {
                            if (drivers[cars[_f.local_180].driver].season_wins >= 0xa) {
                                *(int *)(_f.local_168 + _f.local_c4 * 4) = _f.local_180;
                                _f.local_c4++;
                            }
                        }
                    }
                }
            }
            if ((char)FUN_0051f8a0(_f.local_180) == 1) {
                *(int *)(_f.local_168 + _f.local_c4 * 4) = _f.local_180;
                _f.local_c4++;
            }
            else {
                _f.local_c0 = (int)(chassis[_f.local_17c][_f.local_270].condition);
                for (_f.local_4 = 0; _f.local_4 < 0x13; _f.local_4++) {
                    if (FUN_005115b0(_f.local_17c, _f.local_270, _f.local_4) != 0) {
                        if (*(short *)(_f.local_c0) == 0) {
                            *(int *)(_f.local_168 + _f.local_c4 * 4) = _f.local_180;
                            _f.local_c4++;
                            break;
                        }
                        else {
                            _f.local_c0 += 2;
                        }
                    }
                    else {
                        _f.local_c0 += 2;
                    }
                }
            }
        }
        if (_f.local_8 - _f.local_288 > 8) {
            for (_f.local_180 = 0; _f.local_180 < _f.local_288; _f.local_180++) {
                _f.local_10 = *(int *)(_f.local_168 + _f.local_180 * 4);
                if (_f.local_10 < 0) {
                    continue;
                }
                if (_f.local_10 >= 0x27) {
                    continue;
                }
                if (cars[_f.local_10].lap >= *(short *)DAT_0066d252 && cars[_f.local_10].state == 0x96 && cars[_f.local_10].state != 0x8e) {
                    _f.local_170 = *(short *)DAT_0066d252 - *(int *)(_f.local_b4 + _f.local_10 * 4);
                    if (_f.local_170 > 2) {
                        _f.local_170 = rand() * _f.local_170 / 0x7fff + 1;
                    }
                    if (_f.local_170 < 1) {
                        _f.local_170 = 1;
                    }
                    cars[_f.local_10].lap = cars[_f.local_10].lap - _f.local_170;
                    if (_f.local_170 < 4) {
                        *(char *)(car_incident + _f.local_10) = (rand() << 4) / 0x7fff;
                        if (*(char *)(car_incident + _f.local_10) == 0 || *(char *)(car_incident + _f.local_10) == 0xd || *(char *)(car_incident + _f.local_10) == 0xe || *(char *)(car_incident + _f.local_10) == 0x47 || *(char *)(car_incident + _f.local_10) == 0x10) {
                            *(char *)(car_incident + _f.local_10) = 0xa;
                        }
                        cars[_f.local_10].state = 0x82;
                    }
                    _f.local_cc = cars[_f.local_10].race_fraction + ((cars[_f.local_10].race_hours * 0x3c + cars[_f.local_10].race_minutes) * 0x3c + cars[_f.local_10].race_seconds) * 0x3e8;
                    _f.local_27c = _f.local_cc;
                    _f.local_cc -= ((unsigned short)session_track.pole_fraction + (session_track.pole_minutes * 0x3c + session_track.pole_seconds) * 0x3e8) * _f.local_170;
                    cars[_f.local_10].race_fraction = (unsigned int)_f.local_cc % 0x3e8;
                    cars[_f.local_10].race_seconds = (unsigned int)((unsigned int)_f.local_cc / 0x3e8) % 0x3c;
                    cars[_f.local_10].race_minutes = (unsigned int)((unsigned int)_f.local_cc / 0xea60) % 0x3c;
                    cars[_f.local_10].race_hours = (unsigned int)((unsigned int)_f.local_cc / 0x36ee80) % 0x3c;
                    if (cars[_f.local_10].race_hours > 1) {
                    }
                    _f.local_8--;
                }
            }
        }
        _f.local_288 = 0;
        for (_f.local_180 = 0; (car_count + 0) > _f.local_180; _f.local_180++) {
            cars[_f.local_180].laps_since_pit = cars[_f.local_180].lap;
            if (cars[_f.local_180].laps_since_pit == *(short *)DAT_0066d252) {
                *(char *)((char *)&_f.local_268 + _f.local_288 * 6) = (char)_f.local_180;
                *(int *)((char *)&_f.local_26c + _f.local_288 * 6) = cars[_f.local_180].race_fraction + ((cars[_f.local_180].race_hours * 0x3c + cars[_f.local_180].race_minutes) * 0x3c + cars[_f.local_180].race_seconds) * 0x3e8;
                _f.local_288++;
            }
        }
        _f.local_8 = (char)_f.local_288;
        qsort((int)&_f.local_26c, _f.local_288, 6, (int)compare_unsigned);
        for (_f.local_180 = 0; _f.local_180 < _f.local_288; _f.local_180++) {
            cars[*(unsigned char *)((char *)&_f.local_268 + _f.local_180 * 6)].position = _f.local_180;
        }
        if (_f.local_b8 == 0) {
            _f.local_180 = _f.local_268;
        }
        else {
            if (first_finisher == -1) {
                _f.local_180 = DAT_0066d200;
            }
            else {
                _f.local_180 = first_finisher;
            }
        }
        _f.local_278 = cars[_f.local_180].race_fraction + ((cars[_f.local_180].race_hours * 0x3c + cars[_f.local_180].race_minutes) * 0x3c + cars[_f.local_180].race_seconds) * 0x3e8;
        if (_f.local_8 != car_count) {
            _f.local_288 = 0;
            for (_f.local_180 = 0; (car_count + 0) > _f.local_180; _f.local_180++) {
                if (cars[_f.local_180].laps_since_pit != *(short *)DAT_0066d252) {
                    *(char *)((char *)&_f.local_268 + _f.local_288 * 6) = (char)_f.local_180;
                    *(int *)((char *)&_f.local_26c + _f.local_288 * 6) = *(short *)DAT_0066d252 - cars[_f.local_180].lap;
                    _f.local_288++;
                }
            }
            qsort((int)&_f.local_26c, _f.local_288, 6, (int)compare_unsigned);
            _f.local_c = 0;
            _f.local_c4 = _f.local_c;
            for (_f.local_180 = 0; _f.local_180 < _f.local_288; _f.local_180++) {
                for (_f.local_c4 = _f.local_180; (_f.local_288 + 0) > _f.local_c4; _f.local_c4++) {
                    if (cars[_f.local_c4].lap == cars[_f.local_180].lap) {
                        _f.local_c = _f.local_c4;
                        *(int *)((char *)&_f.local_26c + _f.local_180 * 6) = 0x8000 - (cars[_f.local_c4].race_fraction + ((cars[_f.local_c4].race_hours * 0x3c + cars[_f.local_c4].race_minutes) * 0x3c + cars[_f.local_c4].race_seconds) * 0x3e8);
                    }
                    else {
                        break;
                    }
                }
                _f.local_c4--;
                if (_f.local_c != _f.local_c4) {
                    qsort((int)((char *)&_f.local_26c + _f.local_180 * 6), _f.local_c - _f.local_c4, 6, (int)compare_unsigned);
                }
            }
            for (_f.local_180 = 0; _f.local_180 < _f.local_288; _f.local_180++) {
                cars[*(unsigned char *)((char *)&_f.local_268 + _f.local_180 * 6)].position = _f.local_8 + _f.local_180;
            }
        }
        for (_f.local_180 = 0; _f.local_180 < _f.local_288; _f.local_180++) {
            if (cars[_f.local_180].position == 0) {
                _f.local_278 = cars[_f.local_180].race_fraction + ((cars[_f.local_180].race_hours * 0x3c + cars[_f.local_180].race_minutes) * 0x3c + cars[_f.local_180].race_seconds) * 0x3e8;
                break;
            }
        }
        _f.local_274 = (unsigned short)session_track.pole_fraction + (session_track.pole_minutes * 0x3c + session_track.pole_seconds) * 0x3e8;
        for (_f.local_180 = 0; (car_count + 0) > _f.local_180; _f.local_180++) {
            if (cars[_f.local_180].laps_since_pit == *(short *)DAT_0066d252 && cars[_f.local_180].state == 0x96) {
                _f.local_cc = cars[_f.local_180].race_fraction + ((cars[_f.local_180].race_hours * 0x3c + cars[_f.local_180].race_minutes) * 0x3c + cars[_f.local_180].race_seconds) * 0x3e8;
                if ((unsigned int)_f.local_278 < _f.local_cc) {
                    if (teams[cars[_f.local_180].team].last_position > 5 && cars[_f.local_180].position < 4) {
                        cars[_f.local_180].lap = cars[_f.local_180].lap - 2;
                    }
                    _f.local_c8 = _f.local_cc - _f.local_278;
                    while ((unsigned int)_f.local_274 < _f.local_c8) {
                        (cars[_f.local_180].lap)--;
                        _f.local_c8 -= _f.local_274;
                        if (cars[_f.local_180].lap < 2) {
                            break;
                        }
                        if (cars[_f.local_180].lap >= *(short *)DAT_0066d252) {
                            break;
                        }
                    }
                }
                else {
                    if (_f.local_278 != _f.local_cc) {
                        if (teams[cars[_f.local_180].team].last_position >= 4) {
                            cars[_f.local_180].lap = cars[_f.local_180].lap - 2;
                        }
                        _f.local_c8 = _f.local_278 - _f.local_cc;
                        while ((unsigned int)_f.local_274 < _f.local_c8) {
                            (cars[_f.local_180].lap)--;
                            _f.local_c8 -= _f.local_274;
                            if (cars[_f.local_180].lap < 2) {
                                break;
                            }
                            if (cars[_f.local_180].lap >= *(short *)DAT_0066d252) {
                                break;
                            }
                        }
                    }
                }
                cars[_f.local_180].race_fraction = (unsigned int)_f.local_cc % 0x3e8;
                cars[_f.local_180].race_seconds = (unsigned int)((unsigned int)_f.local_cc / 0x3e8) % 0x3c;
                cars[_f.local_180].race_minutes = (unsigned int)((unsigned int)_f.local_cc / 0xea60) % 0x3c;
                cars[_f.local_180].race_hours = (unsigned int)((unsigned int)_f.local_cc / 0x36ee80) % 0x3c;
            }
        }
        for (_f.local_180 = 0; (car_count + 0) > _f.local_180; _f.local_180++) {
            race_times[_f.local_180].hours = cars[_f.local_180].race_hours;
            race_times[_f.local_180].minutes = cars[_f.local_180].race_minutes;
            race_times[_f.local_180].seconds = cars[_f.local_180].race_seconds;
            race_times[_f.local_180].fraction = cars[_f.local_180].race_fraction;
            race_times[_f.local_180].laps = cars[_f.local_180].lap;
            race_times[_f.local_180].driver = cars[_f.local_180].driver;
            race_times[_f.local_180].team = cars[_f.local_180].team;
        }
        for (_f.local_180 = 0; _f.local_180 < 0x27; _f.local_180++) {
            if (cars[_f.local_180].status < 8 || cars[_f.local_180].status == 0x19) {
                FUN_00522da0((int)DAT_0069cbb0, _f.local_180, cars[_f.local_180].race_hours, cars[_f.local_180].race_minutes, cars[_f.local_180].race_seconds, cars[_f.local_180].race_fraction, cars[_f.local_180].lap);
                for (_f.local_4 = 0; _f.local_4 < 0x13; _f.local_4++) {
                    if (FUN_005115b0(cars[_f.local_180].team, cars[_f.local_180].seat, _f.local_4) != 0 && teams[cars[_f.local_180].team].control == 1) {
                        _f.local_c0 = (int)(&chassis[cars[_f.local_180].team][cars[_f.local_180].seat].condition[_f.local_4]);
                        _f.local_174 = cars[_f.local_180].lap - *(int *)(_f.local_b4 + _f.local_180 * 4);
                        if (_f.local_4 <= 7) {
                            *(short *)(_f.local_c0) = *(short *)(_f.local_c0) - (_f.local_174 + rand() * 0xf / 0x7fff);
                        }
                        else {
                            if (_f.local_4 >= 0xb) {
                                *(short *)(_f.local_c0) = *(short *)(_f.local_c0) - (rand() * 5 / 0x7fff + _f.local_174 / 2);
                            }
                        }
                        if (*(short *)(_f.local_c0) < 0) {
                            *(short *)(_f.local_c0) = 0;
                        }
                    }
                }
            }
        }
        FUN_00521730();
    }
}
