// MATCH: exact
// Oracle function at virtual address 0x00486220.

#include "car.h"
#include "team.h"

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern char DAT_00638810[];
extern char DAT_00638812[];
extern char DAT_00638814[];
extern char DAT_00638816[];
extern char DAT_00638818[];
extern char DAT_0063881a[];
extern char DAT_0063881c[];
extern short DAT_00638cf0;
extern short DAT_00645fc6;
extern char DAT_00646670[];
extern short DAT_0064745a;
extern char DAT_00647460[];
extern short DAT_006510d2;
extern char DAT_00651250[];
extern char DAT_00651252[];
extern char DAT_00651254[];
extern char DAT_00651256[];
extern char DAT_00651258[];
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern char DAT_006515a0[];
extern char DAT_006515c0[];
extern char DAT_006515ee[];
extern char DAT_00651b10[];
extern short DAT_0066120a;
extern short DAT_0066d1ac;
extern char DAT_0066d252[];
extern short DAT_0066d266;
extern unsigned char DAT_0066d268;
extern short DAT_0066d26a;
extern char DAT_0066d3e0[];
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern char DAT_006ad160[];
extern short DAT_006dc7e0;
extern int DAT_0071877c;
extern int DAT_00718780;
extern int FUN_00441710();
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
        int local_54;
        int local_50;
        int local_4c;
        int local_48;
        char local_44[56];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_48 = 0;
    FUN_00486160();
    FUN_00489770();
    for (_f.local_4c = 0; _f.local_4c < 0xd; _f.local_4c++) {
        *(int *)(_f.local_44 + _f.local_4c * 4) = teams[_f.local_4c].position;
    }
    if ((DAT_0066e508 & 8) != 0) {
        for (_f.local_4c = 0; _f.local_4c < 3; _f.local_4c++) {
            *(char *)(DAT_00651b10 + _f.local_4c) = *(char *)(DAT_0066d3e0 + (_f.local_4c + 1) * 0xa);
        }
        DAT_006510d2 = *(unsigned char *)DAT_00651b10;
        DAT_0066120a = DAT_006510d2;
    }
    else {
        _f.local_4 = 0;
        for (_f.local_4c = 0; _f.local_4c < 0xd; _f.local_4c++) {
            if (teams[_f.local_4c].control == 0) {
                *(char *)(DAT_00651b10 + _f.local_4) = (char)_f.local_4c;
                _f.local_4++;
            }
        }
    }
    DAT_006510d2 = *(unsigned char *)DAT_00651b10;
    DAT_0066120a = DAT_006510d2;
    DAT_0064745a = 0;
    DAT_0066d266 = 0;
    if ((DAT_0066e508 & 8) != 0) {
        DAT_00638cf0 = DAT_006dc7e0;
        DAT_0066d1ac = 3;
    }
    else {
        if (DAT_0057b2ee != 0) {
            DAT_00638cf0 = DAT_0057b2e6;
        }
        else {
            DAT_00638cf0 = 0;
        }
        DAT_006dc7e0 = DAT_00638cf0;
        DAT_0066d1ac = _f.local_4;
    }
    for (_f.local_4c = 0; _f.local_4c < 0x10; _f.local_4c++) {
        *(char *)(DAT_006515a0 + _f.local_4c) = 0;
    }
    if ((DAT_0066dc37 != 5 && DAT_0066dc37 != 4) || (DAT_0066e508 & 8) != 0) {
        for (_f.local_4c = 0; _f.local_4c < 0x27; _f.local_4c++) {
            if (cars[_f.local_4c].status < 8) {
                cars[_f.local_4c].position = _f.local_48;
                _f.local_48++;
            }
            cars[_f.local_4c].pit_wish = 0;
            cars[_f.local_4c].field_50e = 0;
            cars[_f.local_4c].field_076 = 0;
            cars[_f.local_4c].field_078 = 0;
            cars[_f.local_4c].sample_count = 0;
            cars[_f.local_4c].field_504 = 0;
            FUN_0048a090(_f.local_4c);
            cars[_f.local_4c].state = 0x8d;
            cars[_f.local_4c].field_074 = cars[_f.local_4c].field_074 & -0x20;
            cars[_f.local_4c].field_020 = 0xc;
            cars[_f.local_4c].laps_left = 0xc;
            cars[_f.local_4c].lap_target = 0xc;
            if (DAT_0066dc37 == 1) {
                cars[_f.local_4c].lap_target = 0x3c;
                cars[_f.local_4c].laps_left = 0x3c;
                cars[_f.local_4c].field_020 = 0x3c;
            }
            cars[_f.local_4c].field_02a = 0;
            cars[_f.local_4c].lap = 0;
            cars[_f.local_4c].laps_since_pit = 0;
            cars[_f.local_4c].speed_step = 0;
            cars[_f.local_4c].lane_marker = 0x73;
            cars[_f.local_4c].braking = 1;
            cars[_f.local_4c].speed_class = 4;
            cars[_f.local_4c].stop_counter = 0;
            cars[_f.local_4c].field_078 = 0;
            cars[_f.local_4c].pit_lap[0] = 5;
            cars[_f.local_4c].pit_lap[1] = 0xff;
            cars[_f.local_4c].pit_lap[2] = 0xff;
            cars[_f.local_4c].pit_lap[3] = 0xff;
            if (teams[cars[_f.local_4c].team].control == 0) {
                cars[_f.local_4c].lap_target = 5;
                cars[_f.local_4c].fuel_laps = 7;
                FUN_004870a0(_f.local_4c);
            }
        }
    }
    else {
        _f.local_58 = 0x27;
        _f.local_54 = 0;
        for (_f.local_4c = 0; _f.local_4c < 0x27; _f.local_4c++) {
            if (cars[_f.local_4c].status < 8 && cars[_f.local_4c].grid_slot < 0x1a) {
                _f.local_54++;
                cars[_f.local_4c].position = cars[_f.local_4c].grid_slot;
                cars[_f.local_4c].field_02a = 0;
                cars[_f.local_4c].field_074 = cars[_f.local_4c].field_074 & 0x220;
                cars[_f.local_4c].lap = 0;
                cars[_f.local_4c].laps_since_pit = 0;
                cars[_f.local_4c].speed_step = 0;
                cars[_f.local_4c].lane_marker = 0x73;
                cars[_f.local_4c].braking = 1;
                cars[_f.local_4c].speed_class = 4;
                cars[_f.local_4c].state = 0xf;
                cars[_f.local_4c].field_008 = 0;
                cars[_f.local_4c].stop_counter = 0;
                cars[_f.local_4c].field_078 = 0;
                cars[_f.local_4c].best_minutes = 0x270f;
                cars[_f.local_4c].best_seconds = 0x270f;
                cars[_f.local_4c].best_fraction = 0x270f;
            }
            else {
                cars[_f.local_4c].state = 0x8e;
                cars[_f.local_4c].position = _f.local_58;
            }
        }
    }
    if (DAT_0066d268 == 0) {
        for (_f.local_4c = 0; _f.local_4c < 0x27; _f.local_4c++) {
            cars[_f.local_4c].field_06e = 0x17;
            cars[_f.local_4c].field_070 = 0x17;
            cars[_f.local_4c].field_072 = 0x17;
            cars[_f.local_4c].field_016 = 0;
        }
    }
    FUN_00511a30();
    DAT_0066d26a = 0x27;
    if ((DAT_0066e508 & 8) != 0) {
        cars[2].seat = 2;
        DAT_0066d26a = 0xc;
        for (_f.local_4c = 0xd; _f.local_4c < 0x27; _f.local_4c++) {
            cars[_f.local_4c].team = 0xffff;
            cars[_f.local_4c].driver = 0xffff;
        }
        *(short *)DAT_0066d252 = 0x5a;
        for (_f.local_4c = 0; _f.local_4c < 0x27; _f.local_4c++) {
            cars[_f.local_4c].field_020 = *(char *)DAT_0066d252;
            cars[_f.local_4c].laps_left = *(short *)DAT_0066d252;
            cars[_f.local_4c].lap_target = *(short *)DAT_0066d252;
            cars[_f.local_4c].fuel_laps = 0x14;
        }
    }
    for (_f.local_4c = 0; _f.local_4c < 0xd; _f.local_4c++) {
        if (*(short *)(DAT_006515c0 + _f.local_4c * 0x62) > 0 && (DAT_0066e508 & 8) == 0) {
            _f.local_8 = FUN_00441710(_f.local_4c);
            if (_f.local_8 < 0 || _f.local_8 >= 0x20) {
                _f.local_8 = 0;
            }
            _f.local_c = *(char *)(DAT_006ad160 + _f.local_8 * 0x4c) * 0x32;
            for (_f.local_50 = 1; _f.local_50 < 6; _f.local_50++) {
                _f.local_c += *(short *)(DAT_006515ee + _f.local_4c * 0x62 + _f.local_50 * 2) * (_f.local_50 + 1) * 0x14;
            }
            teams[_f.local_4c].mechanics.available = _f.local_c >> 2;
        }
        else {
            teams[_f.local_4c].mechanics.available = FUN_004c1580(FUN_00441710(_f.local_4c)) >> 2;
        }
    }
    DAT_00645fc6 = 0;
    if (DAT_0066dc37 == 2) {
        for (_f.local_4c = 0; _f.local_4c < 0x27; _f.local_4c++) {
            for (_f.local_50 = 0; _f.local_50 < 0x5a; _f.local_50++) {
                *(char *)(DAT_00646670 + _f.local_50 + _f.local_4c * 0x5a) = 0x63;
            }
            *(char *)(DAT_00647460 + _f.local_4c) = 0;
            *(short *)(DAT_00651250 + _f.local_4c * 0xe) = cars[_f.local_4c].driver;
            *(short *)(DAT_00651252 + _f.local_4c * 0xe) = cars[_f.local_4c].team;
            *(short *)(DAT_00651254 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_00651256 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_00651258 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_0065125a + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_0065125c + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_00638810 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_00638812 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_00638814 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_00638816 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_00638818 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_0063881a + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_0063881c + _f.local_4c * 0xe) = 0;
            cars[_f.local_4c].field_018 = 0;
            cars[_f.local_4c].field_512 = 0;
            cars[_f.local_4c].field_5a6 = 0;
        }
    }
    FUN_00487020();
    DAT_0071877c = 0x63;
    DAT_00718780 = 0;
}
