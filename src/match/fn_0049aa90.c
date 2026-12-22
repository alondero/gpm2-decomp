// MATCH: exact
// Oracle function at virtual address 0x0049aa90.

#include "car.h"
#include "driver.h"

extern int DAT_0057b2ee;
extern short DAT_00645dd8;
extern char DAT_00647460[];
extern short DAT_0066d26a;
extern short DAT_0066d3b4;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern short DAT_00678a00;
extern int DAT_0067d820;
extern char DAT_006811a2[];
extern char DAT_006811a4[];
extern char DAT_006dace0[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int FUN_00403710();
extern int FUN_004087b0();
extern int FUN_004972e0();
extern int FUN_004a1b80();
extern int FUN_004b4010();
extern int FUN_0052e690();
extern int FUN_00531b00();
extern int FUN_00531b70();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();

int FUN_0049aa90(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        int local_88;
        int local_84;
        int local_80;
        int local_7c;
        int local_78;
        int local_74;
        char local_70[2];
        short local_6e;
        char local_6c;
        char pad_1[3];
        char local_68[100];
        int local_4;
    } _f;
#pragma pack(pop)

    for (_f.local_7c = 0; (DAT_0066d26a + 0) > _f.local_7c; _f.local_7c++) {
        if (cars[_f.local_7c].status >= 8) {
            continue;
        }
        if (cars[_f.local_7c].state == 0xf) {
            continue;
        }
        if (cars[_f.local_7c].state == 0x87) {
            continue;
        }
        if (cars[_f.local_7c].state == 0x82) {
            continue;
        }
        if (cars[_f.local_7c].state == 0x8d) {
            continue;
        }
        if (cars[_f.local_7c].state == 0x85) {
            continue;
        }
        if (cars[_f.local_7c].state == 0x13) {
            continue;
        }
        if (cars[_f.local_7c].state == 0x8e) {
            continue;
        }
        if (_f.local_7c == param_1) {
            continue;
        }
        if (cars[_f.local_7c].field_018 != 0) {
            continue;
        }
        if (FUN_00403710(cars[_f.local_7c].x, cars[_f.local_7c].y, param_2, param_3, 9) == 1) {
            if (cars[_f.local_7c].track_position > cars[param_1].track_position) {
                _f.local_78 = cars[_f.local_7c].track_position - cars[param_1].track_position;
            }
            else {
                _f.local_78 = cars[param_1].track_position - cars[_f.local_7c].track_position;
            }
            if (_f.local_78 > 0x1f4 && cars[param_1].track_position > 0x32 && cars[_f.local_7c].track_position > 0x32) {
                continue;
            }
            if (DAT_0066dc37 != 5 && DAT_0066d40a == 0) {
                return 0;
            }
            if (DAT_0066dc37 == 5) {
                if (cars[_f.local_7c].position < cars[param_1].position) {
                    DAT_00645dd8 = _f.local_7c;
                    return 1;
                }
            }
            else {
            }
            if (cars[_f.local_7c].track_position > cars[param_1].track_position) {
                if ((char)drivers[cars[_f.local_7c].driver].experience >= rand() * 0x39 / 0x7fff || cars[_f.local_7c].lap < 2 || cars[_f.local_7c].field_016 == 2 || _f.local_78 <= 0x10) {
                    _f.local_4 = 0;
                    if (DAT_0066d40a != 0) {
                        _f.local_74 = cars[_f.local_7c].track_position;
                        cars[_f.local_7c].track_position = cars[param_1].track_position + 0x12;
                        if (cars[_f.local_7c].track_position < 0xc8 && DAT_0066d3b4 - 0x1f4 < _f.local_74) {
                            FUN_004972e0(_f.local_7c);
                        }
                        if (cars[_f.local_7c].track_position >= DAT_00678a00 * 2) {
                            cars[_f.local_7c].track_position = (cars[_f.local_7c].track_position - DAT_00678a00 * 2) + 2;
                        }
                        cars[_f.local_7c].x = *(short *)(DAT_006811a2 + (cars[_f.local_7c].track_position >> 1) * 0xe);
                        cars[_f.local_7c].y = *(short *)(DAT_006811a4 + (cars[_f.local_7c].track_position >> 1) * 0xe);
                        if (cars[_f.local_7c].lane_marker == 0x72 || cars[_f.local_7c].lane_marker == 0x71 || cars[_f.local_7c].lane_marker == 0x3e8) {
                            _f.local_4 = 1;
                        }
                    }
                    if (_f.local_4 != 0) {
                        *(int *)_f.local_70 = FUN_004a1b80(_f.local_7c, 7);
                        _f.local_6c = 1;
                        _f.local_78 = ((unsigned char (*)[640])(*(short *)_f.local_70 + 3))[_f.local_6e + 3][DAT_0067d820];
                        if (_f.local_78 < 0x60 || _f.local_78 > 0x75) {
                            _f.local_6c = 0;
                        }
                        _f.local_78 = ((unsigned char (*)[640])(*(short *)_f.local_70 - 3))[_f.local_6e - 3][DAT_0067d820];
                        if (_f.local_78 < 0x60 || _f.local_78 > 0x75) {
                            _f.local_6c = 0;
                        }
                        if (_f.local_6c == 0) {
                            *(int *)_f.local_70 = FUN_004a1b80(_f.local_7c, -7);
                            _f.local_6c = 1;
                            _f.local_78 = ((unsigned char (*)[640])(*(short *)_f.local_70 + 3))[_f.local_6e + 3][DAT_0067d820];
                            if (_f.local_78 < 0x60 || _f.local_78 > 0x75) {
                                _f.local_6c = 0;
                            }
                            _f.local_78 = ((unsigned char (*)[640])(*(short *)_f.local_70 - 3))[_f.local_6e - 3][DAT_0067d820];
                            if (_f.local_78 < 0x60 || _f.local_78 > 0x75) {
                                _f.local_6c = 0;
                            }
                            if (_f.local_6c == 0) {
                                DAT_00645dd8 = _f.local_7c;
                                return 1;
                            }
                        }
                        if (cars[_f.local_7c].field_016 == 1) {
                            DAT_00645dd8 = _f.local_7c;
                            FUN_004b4010(0x3d, 0, 1, (char)drivers[cars[DAT_00645dd8].driver].id, 0, 0, 0);
                            if (rand() * 0x64 / 0x7fff == 0) {
                                cars[_f.local_7c].field_078 = 3;
                                FUN_0052e690(0xa, _f.local_7c, -1);
                                LoadStringA(DAT_006f7348, 0x230a, (int)DAT_006dace0, 0xff);
                                _f.local_80 = (int)DAT_006dace0;
                                sprintf((int)_f.local_68, _f.local_80, FUN_004087b0(cars[_f.local_7c].driver));
                                if (DAT_0057b2ee != 0) {
                                    LoadStringA(DAT_006f7348, 0x2308, (int)DAT_006dace0, 0xff);
                                    _f.local_84 = (int)DAT_006dace0;
                                    FUN_00531b70(1, 0xfb, DAT_006e932c, (int)_f.local_68, _f.local_84, 0);
                                }
                                else {
                                    if (DAT_0066d40a != 0) {
                                        LoadStringA(DAT_006f7348, 0x2308, (int)DAT_006dace0, 0xff);
                                        _f.local_88 = (int)DAT_006dace0;
                                        FUN_00531b00(DAT_006e932c, (int)_f.local_68, _f.local_88, 0);
                                    }
                                }
                            }
                            return 1;
                        }
                        cars[_f.local_7c].x = *(short *)_f.local_70;
                        cars[_f.local_7c].y = _f.local_6e;
                        cars[_f.local_7c].lane_marker = 0x73;
                        if (cars[_f.local_7c].field_534 > 0) {
                            (cars[_f.local_7c].field_534)--;
                        }
                        if (cars[DAT_00645dd8].position > 5 && *(char *)(DAT_00647460 + DAT_00645dd8) == 0 && rand() * 0x1f / 0x7fff == 0 && cars[DAT_00645dd8].state != 0x84 && cars[DAT_00645dd8].state != 0x85 && cars[DAT_00645dd8].lap > 0xa) {
                            FUN_004b4010(0x3d, 0, 2, (char)drivers[cars[DAT_00645dd8].driver].id, 0, 0, 0);
                        }
                    }
                    else {
                        if (DAT_0066dc37 == 5 && rand() * 0x33 / 0x7fff == 0 && cars[param_1].lap > 0xa && *(char *)(DAT_00647460 + param_1) == 0 && *(char *)(DAT_00647460 + _f.local_7c) == 0) {
                            FUN_004b4010(0x43, 0, 5, (char)drivers[cars[param_1].driver].id, (char)drivers[cars[_f.local_7c].driver].id, 0, 0);
                        }
                    }
                }
                else {
                    DAT_00645dd8 = _f.local_7c;
                    return 1;
                }
            }
        }
    }
    return 0;
}
