// MATCH: exact
// Oracle function at virtual address 0x00531c30.

#include "result.h"
#include "car.h"
#include "chassis.h"

extern int network_players;
extern int DAT_00638ba8;
extern char DAT_00646057[];
extern char DAT_00646670[];
extern char car_incident[];
extern char DAT_00651254[];
extern char DAT_00651258[];
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern char DAT_0066d252;
extern char DAT_0066e4e0[];
extern char DAT_0066e540[];
extern char DAT_0069cf30[];
extern int send_packet();
extern int FUN_00526e60();
extern int memcpy();

void FUN_00531c30(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        int local_340;
        int local_33c;
        int local_338;
        int local_334;
        int local_330;
        int local_32c;
        int local_328;
        unsigned char local_324;
        char local_323;
        char local_322;
        char local_321;
        char local_320[796];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_334 = param_3 / 3;
    _f.local_328 = param_3 % 3;
    for (_f.local_4 = 0; ((&network_players)[0] + 0) > _f.local_4; _f.local_4++) {
        _f.local_324 = (char)param_1;
        _f.local_33c = *(unsigned char *)(DAT_00646057 + _f.local_4);
        if (((&param_1)[0] + 0) == _f.local_4) {
            _f.local_33c = param_3;
        }
        switch (param_2) {
        case 0:
            _f.local_322 = DAT_0066d252;
            _f.local_321 = 0x27;
            _f.local_32c = (int)_f.local_320;
            for (_f.local_338 = 0; _f.local_338 < 0x27; _f.local_338++) {
                *(char *)(_f.local_32c) = cars[_f.local_338].status;
                _f.local_32c++;
                *(char *)(_f.local_32c) = *(char *)(DAT_00651254 + _f.local_338 * 0xe);
                _f.local_32c++;
                *(char *)(_f.local_32c) = *(char *)(DAT_00651258 + _f.local_338 * 0xe);
                _f.local_32c++;
                *(char *)(_f.local_32c) = *(char *)(DAT_0065125a + _f.local_338 * 0xe);
                _f.local_32c++;
                *(char *)(_f.local_32c) = race_times[_f.local_338].fraction >> 8;
                _f.local_32c++;
                *(char *)(_f.local_32c) = *(char *)(DAT_0065125c + _f.local_338 * 0xe);
                _f.local_32c++;
            }
            _f.local_330 = (int)&_f.local_324;
            _f.local_340 = _f.local_32c - (int)&_f.local_324;
            break;
        case 1:
            _f.local_322 = DAT_0066d252;
            _f.local_321 = 0x27;
            _f.local_32c = (int)_f.local_320;
            for (_f.local_338 = 0; _f.local_338 < 0x27; _f.local_338++) {
                *(char *)(_f.local_32c) = cars[_f.local_338].status;
                _f.local_32c++;
                *(char *)(_f.local_32c) = *(char *)(_f.local_338 * 0x606 + DAT_00638ba8 + 6);
                _f.local_32c++;
                *(char *)(_f.local_32c) = cars[_f.local_338].lap;
                _f.local_32c++;
                *(char *)(_f.local_32c) = *(char *)(car_incident + _f.local_338);
                _f.local_32c++;
                *(char *)(_f.local_32c) = *(char *)(DAT_00651258 + _f.local_338 * 0xe);
                _f.local_32c++;
                *(char *)(_f.local_32c) = *(char *)(DAT_0065125a + _f.local_338 * 0xe);
                _f.local_32c++;
                *(char *)(_f.local_32c) = race_times[_f.local_338].fraction >> 8;
                _f.local_32c++;
                *(char *)(_f.local_32c) = *(char *)(DAT_0065125c + _f.local_338 * 0xe);
                _f.local_32c++;
            }
            _f.local_330 = (int)&_f.local_324;
            _f.local_340 = _f.local_32c - (int)&_f.local_324;
            break;
        case 2:
            _f.local_330 = (int)&_f.local_324;
            _f.local_340 = 2;
            break;
        case 3:
            _f.local_330 = (int)&_f.local_324;
            _f.local_32c = (int)&_f.local_322;
            for (_f.local_338 = 0; _f.local_338 < 0x27; _f.local_338++) {
                *(char *)(_f.local_32c) = cars[_f.local_338].status;
                _f.local_32c++;
                *(char *)(_f.local_32c) = cars[_f.local_338].best_lap_number;
                _f.local_32c++;
                *(char *)(_f.local_32c) = cars[_f.local_338].lap;
                _f.local_32c++;
                *(char *)(_f.local_32c) = *(char *)(_f.local_338 * 0x606 + DAT_00638ba8 + 0x4f4);
                _f.local_32c++;
                *(char *)(_f.local_32c) = *(char *)(_f.local_338 * 0x606 + DAT_00638ba8 + 0x4f6);
                _f.local_32c++;
                *(char *)(_f.local_32c) = cars[_f.local_338].best_fraction >> 8;
                _f.local_32c++;
                *(char *)(_f.local_32c) = *(char *)(_f.local_338 * 0x606 + DAT_00638ba8 + 0x4f8);
                _f.local_32c++;
            }
            _f.local_340 = _f.local_32c - (int)&_f.local_324;
            break;
        case 4:
        case 0xb:
            if (((&param_1)[0] + 0) == _f.local_4) {
                _f.local_33c = param_3;
            }
            _f.local_340 = cars[_f.local_33c].lap * 0xc;
            _f.local_322 = cars[_f.local_33c].lap;
            memcpy((int)&_f.local_321, (int)(DAT_0066e540 + _f.local_33c * 0x438), _f.local_340);
            _f.local_330 = (int)&_f.local_324;
            _f.local_340 += 3;
            break;
        case 5:
            _f.local_340 = cars[_f.local_33c].lap;
            _f.local_322 = cars[_f.local_33c].lap;
            memcpy((int)&_f.local_321, (int)(DAT_00646670 + _f.local_33c * 0x5a), _f.local_340);
            _f.local_330 = (int)&_f.local_324;
            _f.local_340 += 3;
            break;
        case 6:
            _f.local_330 = (int)&_f.local_324;
            _f.local_32c = (int)&_f.local_322;
            *(char *)(_f.local_32c) = (char)_f.local_33c;
            _f.local_32c++;
            *(char *)(_f.local_32c) = cars[_f.local_33c].status;
            _f.local_32c++;
            *(char *)(_f.local_32c) = cars[_f.local_33c].fuel_laps;
            _f.local_32c++;
            *(char *)(_f.local_32c) = *(char *)(_f.local_33c * 0x606 + DAT_00638ba8 + 0x1e);
            _f.local_32c++;
            *(char *)(_f.local_32c) = cars[_f.local_33c].lap;
            _f.local_32c++;
            *(char *)(_f.local_32c) = *(char *)(_f.local_33c * 0x606 + DAT_00638ba8 + 0x4ea);
            _f.local_32c++;
            *(char *)(_f.local_32c) = *(char *)(_f.local_33c * 0x606 + DAT_00638ba8 + 0x4ec);
            _f.local_32c++;
            *(char *)(_f.local_32c) = *(unsigned char *)(_f.local_33c * 0x606 + DAT_00638ba8 + 0x4f0) >> 8;
            _f.local_32c++;
            *(char *)(_f.local_32c) = *(char *)(_f.local_33c * 0x606 + DAT_00638ba8 + 0x4f0);
            _f.local_32c++;
            *(char *)(_f.local_32c) = cars[_f.local_33c].pit_lap[0];
            _f.local_32c++;
            *(char *)(_f.local_32c) = cars[_f.local_33c].pit_lap[1];
            _f.local_32c++;
            *(char *)(_f.local_32c) = cars[_f.local_33c].pit_lap[2];
            _f.local_32c++;
            *(char *)(_f.local_32c) = cars[_f.local_33c].pit_lap[3];
            _f.local_32c++;
            *(char *)(_f.local_32c) = *(char *)(car_incident + _f.local_33c);
            _f.local_32c++;
            memcpy(_f.local_32c, (int)(chassis[cars[_f.local_33c].team][cars[_f.local_33c].seat].condition), 0x28);
            _f.local_32c += 0x28;
            _f.local_340 = _f.local_32c - (int)&_f.local_324;
            break;
        case 8:
            _f.local_330 = (int)&_f.local_324;
            _f.local_32c = (int)&_f.local_322;
            _f.local_340 = 0x4e;
            for (_f.local_338 = 0; _f.local_338 < 0x27; _f.local_338++) {
                *(char *)(_f.local_32c) = *(char *)(_f.local_338 * 0x606 + DAT_00638ba8 + 6);
                _f.local_32c++;
                *(char *)(_f.local_32c) = *(char *)(_f.local_338 * 0x606 + DAT_00638ba8 + 0xc);
                _f.local_32c++;
            }
            break;
        case 7:
            _f.local_330 = (int)&_f.local_324;
            _f.local_32c = (int)&_f.local_322;
            _f.local_340 = 0x75;
            for (_f.local_338 = 0; _f.local_338 < 0x27; _f.local_338++) {
                *(char *)(_f.local_32c) = *(char *)(_f.local_338 * 0x606 + DAT_00638ba8 + 6);
                _f.local_32c++;
                *(char *)(_f.local_32c) = *(char *)(_f.local_338 * 0x606 + DAT_00638ba8 + 0xc);
                _f.local_32c++;
                *(char *)(_f.local_32c) = cars[_f.local_338].status;
                _f.local_32c++;
            }
            break;
        case 9:
            _f.local_330 = (int)&_f.local_324;
            memcpy((int)&_f.local_322, (int)DAT_0069cf30, 0x30e);
            _f.local_340 = 0x310;
            break;
        case 0xa:
            FUN_00526e60();
            _f.local_330 = (int)DAT_0066e4e0;
            _f.local_32c = (int)&_f.local_322;
            memcpy(_f.local_32c, (int)DAT_0066e4e0, 0x27);
            _f.local_340 = 0x29;
            _f.local_324 = 0x78;
            break;
        }
        _f.local_323 = (char)_f.local_33c;
        if (_f.local_340 < 2) {
            _f.local_340 = 2;
        }
        if (_f.local_324 == 0x78) {
            send_packet(param_2 + 0x22, 0, param_1, 0, _f.local_330, _f.local_340);
            return;
        }
        else {
            send_packet(param_2 + 0x22, 0, _f.local_4, 0, _f.local_330, _f.local_340);
        }
    }
}
