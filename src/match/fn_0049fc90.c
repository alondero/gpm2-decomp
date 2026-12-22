// MATCH: exact
// Oracle function at virtual address 0x0049fc90.

#include "car.h"
#include "team.h"

extern int unused_0;
extern int DAT_00638ba8;
extern char DAT_00651254[];
extern char DAT_00651256[];
extern char DAT_00651258[];
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_007189d4[];
extern char DAT_007189d8[];
extern char DAT_007189ec[];
extern char DAT_007189fc[];
extern char DAT_00718a00[];
extern char DAT_00718a10[];
extern char DAT_00718a38[];
struct block_12 { char bytes[12]; };
extern int FUN_004037b0();
extern int FUN_004039a0();
extern int FUN_00407d40();
extern int FUN_004087b0();
extern int FUN_00427b70();
extern int FUN_0049fa30();
extern int FUN_004f7540();
extern int FUN_00522490();
extern int FUN_005226a0();
extern int FUN_00522750();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void FUN_0049fc90(void)
{
#pragma pack(push, 1)
    struct {
        int local_2ac;
        int local_2a8;
        char local_2a4[12];
        int local_298;
        int local_294;
        int local_290;
        int local_28c;
        int local_288;
        int local_284;
        int local_280;
        int local_27c;
        int local_278;
        int local_274;
        int local_270;
        char local_26c[4];
        char local_268[152];
        int local_1d0;
        char local_1cc[4];
        char local_1c8[152];
        int local_130;
        int local_12c;
        int local_128;
        int local_124;
        int local_120;
        int local_11c;
        int local_118;
        short local_114;
        char pad_1[10];
        char local_108;
        char pad_2[99];
        char local_a4[4];
        char local_a0[152];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_11c = (int)&_f.local_114;
    if ((DAT_0066e508 & 8) != 0 || DAT_0066dc37 != 5) {
        FUN_004f7540();
        return;
    }
    else {
        if ((DAT_0066e508 & 0x200) != 0 || DAT_0066dc37 != 5) {
        }
        else {
            FUN_0049fa30();
            return;
        }
    }
    _f.local_130 = 0x20;
    DAT_006dd4f8 = 0xa;
    for (_f.local_274 = 0; _f.local_274 < 0x27; _f.local_274++) {
        _f.local_8 = -1;
        _f.local_288 = 0;
        do {
            if (cars[_f.local_288].position == _f.local_274 && (_f.local_28c = cars[_f.local_288].status == 5 || cars[_f.local_288].status == 0x19 ? 1 : 0) != 0) {
                _f.local_8 = _f.local_288;
                goto LAB_0049fe1a;
            }
            else {
                _f.local_288++;
            }
        } while (_f.local_288 < 0x27);
    LAB_0049fe1a:
        ;
        if (_f.local_8 != -1) {
            *(int *)(_f.local_26c + _f.local_274 * 4) = _f.local_8;
            *(int *)(_f.local_1cc + _f.local_274 * 4) = (int)((unsigned int)*(short *)(DAT_00651258 + _f.local_8 * 0xe) * 0x1770 + *(short *)(DAT_0065125a + _f.local_8 * 0xe) * 0x64) + *(short *)(DAT_00651256 + _f.local_8 * 0xe) * 0x57e40 + *(short *)(DAT_0065125c + _f.local_8 * 0xe) / 0x64;
            *(int *)(_f.local_a4 + _f.local_274 * 4) = *(short *)(DAT_00651254 + _f.local_8 * 0xe);
        }
        else {
            *(int *)(_f.local_26c + _f.local_274 * 4) = _f.local_8;
            *(int *)(_f.local_1cc + _f.local_274 * 4) = -3;
            *(int *)(_f.local_a4 + _f.local_274 * 4) = -3;
        }
    }
    for (_f.local_274 = 0; _f.local_274 < 0x26; _f.local_274++) {
        for (_f.local_280 = 0; _f.local_280 < 0x26; _f.local_280++) {
            if ((*(int *)(_f.local_a0 + _f.local_280 * 4) + 0) > *(int *)(_f.local_a4 + _f.local_280 * 4)) {
                _f.local_278 = *(int *)(_f.local_1c8 + _f.local_280 * 4);
                *(int *)(_f.local_1c8 + _f.local_280 * 4) = *(int *)(_f.local_1cc + _f.local_280 * 4);
                *(int *)(_f.local_1cc + _f.local_280 * 4) = _f.local_278;
                _f.local_12c = *(int *)(_f.local_a0 + _f.local_280 * 4);
                *(int *)(_f.local_a0 + _f.local_280 * 4) = *(int *)(_f.local_a4 + _f.local_280 * 4);
                *(int *)(_f.local_a4 + _f.local_280 * 4) = _f.local_12c;
                _f.local_12c = *(int *)(_f.local_268 + _f.local_280 * 4);
                *(int *)(_f.local_268 + _f.local_280 * 4) = *(int *)(_f.local_26c + _f.local_280 * 4);
                *(int *)(_f.local_26c + _f.local_280 * 4) = _f.local_12c;
                continue;
            }
            if (*(int *)(_f.local_a0 + ((&_f.local_280)[0] + 0) * 4) == *(int *)(_f.local_a4 + _f.local_280 * 4) && *(int *)(_f.local_1c8 + ((&_f.local_280)[0] + 0) * 4) < *(int *)(_f.local_1cc + _f.local_280 * 4)) {
                _f.local_278 = *(int *)(_f.local_1c8 + _f.local_280 * 4);
                *(int *)(_f.local_1c8 + _f.local_280 * 4) = *(int *)(_f.local_1cc + _f.local_280 * 4);
                *(int *)(_f.local_1cc + _f.local_280 * 4) = _f.local_278;
                _f.local_12c = *(int *)(_f.local_a0 + _f.local_280 * 4);
                *(int *)(_f.local_a0 + _f.local_280 * 4) = *(int *)(_f.local_a4 + _f.local_280 * 4);
                *(int *)(_f.local_a4 + _f.local_280 * 4) = _f.local_12c;
                _f.local_12c = *(int *)(_f.local_268 + _f.local_280 * 4);
                *(int *)(_f.local_268 + _f.local_280 * 4) = *(int *)(_f.local_26c + _f.local_280 * 4);
                *(int *)(_f.local_26c + _f.local_280 * 4) = _f.local_12c;
                continue;
            }
        }
    }
    for (_f.local_27c = 0; _f.local_27c < 6; _f.local_27c++) {
        _f.local_130 += 0xf;
        _f.local_124 = *(int *)(_f.local_26c + _f.local_27c * 4);
        _f.local_118 = cars[_f.local_124].driver;
        if (_f.local_27c == 0) {
            _f.local_1d0 = _f.local_124;
            _f.local_128 = FUN_00522490(_f.local_1d0);
            _f.local_284 = FUN_005226a0(_f.local_1d0, _f.local_128);
        }
        FUN_004039a0(FUN_004087b0(_f.local_118), 0x2e, _f.local_130, 0);
        sprintf((int)&_f.local_108, (int)DAT_007189d4, cars[_f.local_124].lap);
        FUN_004039a0((int)&_f.local_108, 0x120 - FUN_00407d40((int)&_f.local_108, 0), _f.local_130, 0);
        FUN_004039a0((int)(DAT_0069e0f0 + teams[cars[_f.local_124].team].name * 0x14), 0x9f, _f.local_130, 0);
        if (cars[_f.local_124].state == 0x82) {
            LoadStringA(DAT_006f7348, 0x1c00, (int)DAT_006dace0, 0xff);
            _f.local_290 = (int)DAT_006dace0;
            FUN_004039a0(_f.local_290, 0x21, _f.local_130, 0);
            LoadStringA(DAT_006f7348, 0x1c01, (int)DAT_006dace0, 0xff);
            _f.local_294 = (int)DAT_006dace0;
            FUN_004039a0(_f.local_294, 0xd7, _f.local_130, 0);
        }
        else {
            FUN_004037b0(_f.local_27c + 1, 0x21, _f.local_130, 0);
            if ((cars[_f.local_124].laps_since_pit <= 1 && cars[_f.local_124].lap > 1) || cars[_f.local_124].state == 0x8d) {
                LoadStringA(DAT_006f7348, 0x1c01, (int)DAT_006dace0, 0xff);
                _f.local_298 = (int)DAT_006dace0;
                strcpy((int)&_f.local_108, _f.local_298);
            }
            else {
                if (DAT_0066dc37 != 5 || cars[_f.local_124].state == 0x87) {
                    if (DAT_0066dc37 == 5) {
                        sprintf((int)&_f.local_108, (int)DAT_007189d8, cars[_f.local_124].race_hours, cars[_f.local_124].race_minutes, cars[_f.local_124].race_seconds, cars[_f.local_124].race_fraction);
                    }
                    else {
                        sprintf((int)&_f.local_108, (int)DAT_007189ec, cars[_f.local_124].lap_minutes, cars[_f.local_124].lap_seconds, cars[_f.local_124].lap_fraction);
                    }
                }
                else {
                    if (_f.local_27c == 0) {
                        _f.local_108 = 0;
                    }
                    else {
                        *(struct block_12 *)&_f.local_114 = *(struct block_12 *)(FUN_00522750((int)_f.local_2a4, _f.local_1d0, _f.local_124));
                        if (_f.local_114 != 0) {
                            LoadStringA(DAT_006f7348, 0x2672, (int)DAT_006dace0, 0xff);
                            _f.local_2a8 = (int)DAT_006dace0;
                            strcpy((int)&_f.local_108, _f.local_2a8);
                        }
                        else {
                            _f.local_270 = *(short *)(_f.local_11c + 4);
                            _f.local_4 = *(short *)(_f.local_11c + 6);
                            _f.local_120 = *(short *)(_f.local_11c + 8);
                            FUN_004039a0((int)DAT_007189fc, 0xd2, _f.local_130, 0);
                            sprintf((int)&_f.local_108, (int)DAT_00718a00, _f.local_270, _f.local_4, _f.local_120);
                        }
                    }
                }
            }
            FUN_004039a0((int)&_f.local_108, 0xd8, _f.local_130, 0);
        }
    }
    if ((cars[_f.local_1d0].laps_since_pit <= 1 && cars[_f.local_1d0].lap > 1) || cars[_f.local_1d0].state == 0x8d) {
        LoadStringA(DAT_006f7348, 0x1c01, (int)DAT_006dace0, 0xff);
        _f.local_2ac = (int)DAT_006dace0;
        strcpy((int)&_f.local_108, _f.local_2ac);
    }
    else {
        if ((DAT_0066e508 & 8) != 0) {
            sprintf((int)&_f.local_108, (int)DAT_00718a10, cars[_f.local_1d0].lap_hours, cars[_f.local_1d0].lap_minutes, cars[_f.local_1d0].lap_seconds, cars[_f.local_1d0].lap_fraction);
        }
        else {
            if (DAT_0066dc37 == 5) {
                sprintf((int)&_f.local_108, "%d.%.2d:%.2d.%.3d", *(short *)(_f.local_284 + 2), *(short *)(_f.local_284 + 4), *(short *)(_f.local_284 + 6), *(short *)(_f.local_284 + 8));
            }
            else {
                sprintf((int)&_f.local_108, (int)DAT_00718a38, *(short *)(_f.local_284 + 4), *(short *)(_f.local_284 + 6), *(short *)(_f.local_284 + 8));
            }
        }
    }
    FUN_00427b70(0xd5, 0x2f, 0x3c, 0xf, 0xb);
    FUN_004039a0((int)&_f.local_108, 0x107 - FUN_00407d40((int)&_f.local_108, 0), 0x2f, 0);
}
