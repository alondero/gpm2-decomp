// MATCH: exact
// Oracle function at virtual address 0x0049bba0.

#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern char DAT_00645fca;
extern char DAT_00647460[];
extern unsigned char DAT_0066d188;
extern short DAT_0066d3b4;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern short DAT_0067d830;
extern char DAT_0069def2[];
extern char DAT_006b4780[];
extern int FUN_00456dc0();
extern int FUN_00482840();
extern int FUN_00487130();
extern int FUN_0049d1f0();
extern int FUN_0049d290();
extern int FUN_0049d3a0();
extern int FUN_0049d630();
extern int FUN_004b4010();
extern int FUN_005115b0();
extern int FUN_005126f0();
extern int FUN_0051f7e0();
extern int FUN_0051f8a0();
extern int FUN_00527180();
extern int FUN_00528070();
extern int FUN_0052a910();
extern int FUN_005329d0();
extern int rand();

void FUN_0049bba0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        char local_10;
        char pad_1[3];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_28 = cars[param_1].team;
    _f.local_8 = cars[param_1].seat;
    _f.local_18 = 0;
    _f.local_1c = (int)&cars[param_1].tyres[cars[param_1].tyre_set];
    _f.local_4 = (int)(chassis[_f.local_28][_f.local_8].part);
    if (cars[param_1].laps_since_pit == -1) {
    }
    else {
        _f.local_18 = FUN_0049d3a0(*(unsigned char *)(_f.local_1c), param_1);
        _f.local_10 = *(char *)(param_1 * 0x606 + DAT_00638ba8 + 0x72) - 0x17;
        if (_f.local_10 > 0) {
            if (rand() * 0x17 / 0x7fff < _f.local_10) {
                _f.local_18++;
            }
            cars[param_1].stability = cars[param_1].stability + _f.local_10 / 0xa + 1;
            if (FUN_0052a910(param_1) == 2) {
                FUN_005126f0(param_1, FUN_00527180(param_1), 0x76, 0);
            }
        }
        else {
            if (_f.local_10 < 0) {
                _f.local_10 = 0x17 - *(char *)(param_1 * 0x606 + DAT_00638ba8 + 0x72);
                if (rand() * 0x17 / 0x7fff < _f.local_10) {
                    _f.local_18 >>= 1;
                }
                cars[param_1].stability = cars[param_1].stability - _f.local_10 / 0xc;
                if (FUN_0052a910(param_1) == -2) {
                    FUN_005126f0(param_1, FUN_00527180(param_1), 0x77, 0);
                }
            }
            else {
                if (cars[param_1].stability > 0x64) {
                    (cars[param_1].stability)--;
                }
                else {
                    if (cars[param_1].stability < 0x64) {
                        (cars[param_1].stability)++;
                    }
                }
            }
        }
        if (FUN_00487130() != *(unsigned char *)(_f.local_1c)) {
            FUN_005126f0(param_1, FUN_00527180(param_1), 0x79, 0);
        }
        cars[param_1].field_5a2 = (cars[param_1].stability - 0x64) * 5 + cars[param_1].field_5a4;
        if (DAT_00645fca >= 2 && cars[param_1].stability > 0x5b) {
            (cars[param_1].stability)--;
        }
        if (cars[param_1].stability >= 0x78) {
            FUN_0051f7e0(param_1, 3);
        }
        if (cars[param_1].stability <= 0x50) {
            FUN_0051f7e0(param_1, 0xc);
        }
        if (cars[param_1].laps_since_pit >= 0 && (DAT_0066dc37 != 5 || cars[param_1].lap > 1)) {
            if (*(char *)(_f.local_1c + 2) < _f.local_18) {
                *(char *)(_f.local_1c + 2) = 0;
                cars[param_1].field_50e = rand() * (DAT_0066d3b4 - 4) / 0x7fff + 2;
                cars[param_1].pit_wish = 0x64;
                *(char *)(DAT_00647460 + param_1) = 3;
                FUN_005126f0(param_1, param_1, 0x68, 0);
            }
            else {
                *(char *)(_f.local_1c + 2) = *(char *)(_f.local_1c + 2) - _f.local_18;
            }
            if (*(char *)(_f.local_1c + 2) < 0xa && rand() * 0xa / 0x7fff == 0 && (DAT_0066e508 & 8) == 0) {
                FUN_004b4010(0x42, 0, 0xc, (char)drivers[cars[param_1].driver].id, 0, 0, 0);
            }
            (*(char *)(_f.local_1c + 1))++;
            if (cars[param_1].fuel_laps > 0) {
                (cars[param_1].fuel_laps)--;
                _f.local_10 = *(char *)(param_1 * 0x606 + DAT_00638ba8 + 0x70) - 0x17;
                if (_f.local_10 > 0) {
                    if (rand() * 0x3c / 0x7fff < _f.local_10) {
                        (cars[param_1].fuel_laps)--;
                    }
                }
                else {
                    if (_f.local_10 < 0) {
                        _f.local_10 = 0x17 - *(char *)(param_1 * 0x606 + DAT_00638ba8 + 0x70);
                        if (rand() * 0x3c / 0x7fff < _f.local_10) {
                            (cars[param_1].fuel_laps)++;
                        }
                    }
                }
                if (cars[param_1].fuel_laps < 2 && teams[cars[param_1].team].control == 1) {
                    FUN_005126f0(param_1, FUN_00527180(param_1), 0x78, 0);
                }
            }
        }
        if (cars[param_1].fuel_laps <= 0 && cars[param_1].state != 0x84 && cars[param_1].state != 0x85 && cars[param_1].state != 0x86 && ((DAT_0066dc37 == 5 && cars[param_1].lap < cars[param_1].lap_target) || DAT_0066dc37 != 5)) {
            cars[param_1].fuel_laps = 0;
            cars[param_1].state = 0x82;
            *(char *)(DAT_00647460 + param_1) = 2;
            FUN_005126f0(param_1, param_1, 0x6a, 0);
            FUN_00482840(0xffff, 1);
            if (DAT_0057b2ee != 0) {
                FUN_005329d0(1, param_1, 0x70, cars[param_1].state, cars[param_1].status);
            }
        }
        for (_f.local_24 = 0; _f.local_24 < 0x13; _f.local_24++) {
            if (FUN_005115b0(_f.local_28, _f.local_8, _f.local_24) != 0) {
                _f.local_c = (int)(DAT_006b4780 + _f.local_28 * 0x1b0 + (_f.local_24 + 0) * 2 + _f.local_8 * 0x90 + 0x2e);
                _f.local_18 = 0;
                if (_f.local_24 <= 7) {
                    _f.local_2c = FUN_00456dc0(_f.local_28, _f.local_8, _f.local_24, 0, 2);
                    if (rand() * 5 / 0x7fff == 0) {
                        _f.local_18 = 1;
                        if (rand() * 0xe6 / 0x7fff < 0x64 - _f.local_2c * 6) {
                            _f.local_18 = 2;
                        }
                    }
                }
                else {
                    if (_f.local_24 >= 0xb && rand() * 0xd / 0x7fff == 0) {
                        _f.local_18 = 1;
                    }
                }
                if (*(short *)(_f.local_c) - _f.local_18 <= 0) {
                    if (teams[cars[param_1].team].control != 1) {
                        *(short *)(_f.local_c) = rand() * 0x32 / 0x7fff + 0x14;
                    }
                    else {
                        *(short *)(_f.local_c) = 0;
                        FUN_0051f7e0(param_1, 4);
                        FUN_004b4010(0x42, 0, 9, (char)drivers[cars[param_1].driver].id, 0, 0, 0);
                    }
                }
                else {
                    *(short *)(_f.local_c) = *(short *)(_f.local_c) - _f.local_18;
                    if (*(short *)(_f.local_c) < 0x19 && teams[cars[param_1].team].control == 1) {
                        if (_f.local_24 <= 7) {
                            FUN_005126f0(param_1, param_1, 0x74, _f.local_24);
                        }
                        else {
                            if (_f.local_24 >= 0xb && _f.local_24 < 0x13) {
                                FUN_005126f0(param_1, param_1, 0x74, _f.local_24);
                            }
                        }
                    }
                }
            }
            (chassis[_f.local_28][_f.local_8].field_56[_f.local_24])++;
        }
        FUN_0049d630(param_1);
        if (cars[param_1].state != 0x84) {
            FUN_00482840(0x18, 1);
            if (teams[cars[param_1].team].control == 1 && cars[param_1].laps_since_pit >= 1) {
                FUN_00528070(param_1, 0x1c, 0);
            }
        }
        if (teams[cars[param_1].team].control != 1) {
            switch (*(unsigned char *)(_f.local_1c)) {
            case 6:
                if (DAT_00645fca <= 1 && rand() * 3 / 0x7fff == 0) {
                    if (cars[param_1].lap < 5) {
                        cars[param_1].tyres[cars[param_1].tyre_set].compound = FUN_00487130();
                    }
                    else {
                        cars[param_1].field_078 = 1;
                    }
                }
                break;
            default:
                if (DAT_00645fca > 1 && rand() * 3 / 0x7fff == 0) {
                    if (cars[param_1].lap < 5) {
                        cars[param_1].tyres[cars[param_1].tyre_set].compound = FUN_00487130();
                    }
                    else {
                        cars[param_1].field_078 = 1;
                    }
                }
                if (DAT_00645fca == 2 && rand() * 3 / 0x7fff == 1) {
                    cars[param_1].field_078 = 0;
                }
                break;
            }
            if (*(char *)(_f.local_1c + 2) <= 0xa) {
                cars[param_1].field_078 = 1;
            }
            if (cars[param_1].fuel_laps <= 2 && rand() * 2 / 0x7fff == 0) {
                cars[param_1].field_078 = 1;
            }
        }
        else {
            if (*(char *)(_f.local_1c + 2) <= 0xa) {
                FUN_005126f0(param_1, FUN_00527180(param_1), 0x65, 0);
            }
            if (cars[param_1].fuel_laps <= 2 && rand() * 2 / 0x7fff == 0) {
                FUN_005126f0(param_1, FUN_00527180(param_1), 0x66, 0);
            }
            if ((char)FUN_0051f8a0(param_1) == 1) {
                FUN_0051f7e0(param_1, 0xc);
                FUN_004b4010(0x42, 0, 9, (char)drivers[cars[param_1].driver].id, 0, 0, 0);
            }
            else {
                if (DAT_00645fca > 2 && rand() * 5 / 0x7fff == 0) {
                    switch (*(unsigned char *)(_f.local_1c)) {
                        break;
                    default:
                        FUN_0051f7e0(param_1, 0xc);
                        FUN_004b4010(0x42, 0, 9, (char)drivers[cars[param_1].driver].id, 0, 0, 0);
                        break;
                    case 6:
                        ;
                    }
                }
            }
        }
        if (DAT_0067d830 > 0xb && cars[param_1].lap > 0x2f) {
            if (FUN_0049d1f0(_f.local_28, _f.local_8, *(short *)(DAT_0069def2 + (teams[_f.local_28].engine << 5))) == 0 && ((teams[_f.local_28].control == 0 && rand() * 0x78 / 0x7fff == 1) || (teams[_f.local_28].control == 1 && rand() * 0xb / 0x7fff == 1))) {
                FUN_0051f7e0(param_1, 9);
                *(int *)(_f.local_4 + 0x84) |= 0x20;
                FUN_004b4010(0x45, 0, 0xb, (char)drivers[cars[param_1].driver].id, 0, 0, 0);
            }
            if (FUN_0049d290(_f.local_28, param_1) == 0 && ((teams[_f.local_28].control == 0 && rand() * 0x78 / 0x7fff == 1) || (teams[_f.local_28].control == 1 && rand() * 9 / 0x7fff == 1))) {
                FUN_0051f7e0(param_1, 0x47);
                *(int *)(_f.local_4 + 0x84) |= 0x40;
                FUN_004b4010(0x45, 0, 0xc, (char)drivers[cars[param_1].driver].id, 0, 0, 0);
            }
        }
        if (cars[param_1].lap == DAT_0066d188 - 0x15 && DAT_0067d830 > 0xe) {
            _f.local_20 = *(unsigned char *)(_f.local_4 + 2) * 2 + 0x1a;
            if (rand() * _f.local_20 / 0x7fff == 1 && cars[param_1].field_535 == *(short *)(_f.local_4 + 0x2a)) {
                (cars[param_1].field_535)--;
                FUN_005126f0(param_1, FUN_00527180(param_1), 0x75, 0);
            }
        }
        if (DAT_0066dc37 != 4) {
            _f.local_18 = 0;
            if (*(short *)(_f.local_4 + 0x16) == 0 || *(short *)(_f.local_4 + 0x18) == 0) {
                _f.local_18 = 0x11;
                *(int *)(_f.local_4 + 0x84) |= 0x80;
            }
            _f.local_14 = *(short *)(_f.local_4 + 0x1a);
            if (_f.local_14 < -0x5a) {
                _f.local_14 = 0xb4;
            }
            if (_f.local_14 < 0) {
                _f.local_14 = 0;
            }
            if (_f.local_14 < 0xa) {
                *(int *)(_f.local_4 + 0x84) |= 4;
                _f.local_18 = 0xc;
            }
            else {
                if (_f.local_14 > 0xaa) {
                    *(int *)(_f.local_4 + 0x84) |= 8;
                    _f.local_18 = 0xc;
                }
            }
            if (*(short *)(_f.local_4 + 0x2c) > 0x50) {
                _f.local_18 = 0xc;
                *(int *)(_f.local_4 + 0x84) |= 2;
            }
            else {
                if (*(short *)(_f.local_4 + 0x2c) < 0x1e) {
                    _f.local_18 = 0xc;
                    *(int *)(_f.local_4 + 0x84) |= 2;
                }
            }
            if (cars[param_1].fuel_laps == 0) {
                *(int *)(_f.local_4 + 0x84) |= 0x100;
                _f.local_18 = 2;
            }
            if (_f.local_18 != 0) {
                FUN_0051f7e0(param_1, _f.local_18);
            }
        }
    }
}
