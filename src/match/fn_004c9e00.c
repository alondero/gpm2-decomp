// MATCH: exact
// Oracle function at virtual address 0x004c9e00.

extern int DAT_0057b2ee;
extern char DAT_0069d240[];
extern char DAT_0069d241[];
extern char DAT_0069d24c[];
extern char DAT_0069d254[];
extern char DAT_0069d25e[];
extern char DAT_0069dc50[];
extern short DAT_0069eb24;
extern char DAT_0069eb37[];
extern char DAT_0069eb38[];
extern char DAT_0069eb3b[];
extern char DAT_0069eee4[];
extern char DAT_0069ef18[];
extern char DAT_0069ef4c[];
extern char DAT_0069ef80[];
extern char DAT_006ac4e0[];
extern char DAT_006ac4e1[];
extern char DAT_006ac4ec[];
extern char DAT_006ac4fc[];
extern char DAT_006aceb0[];
extern char DAT_006ad150[];
extern char DAT_006ad151[];
extern char DAT_006ad15c[];
extern char DAT_006ad16c[];
extern unsigned char DAT_006adb1e;
extern char DAT_006b10e0[];
extern char DAT_006b30e0[];
extern char DAT_006b3d30[];
extern char DAT_006b3d31[];
extern char DAT_006b3d3c[];
extern char DAT_006b3d4c[];
extern char DAT_006dace0[];
extern char DAT_006e9328;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int FUN_0041de80();
extern int FUN_0041fa00();
extern int FUN_00426e40();
extern int FUN_00441650();
extern int FUN_004416b0();
extern int FUN_00441710();
extern int FUN_00441770();
extern int FUN_0044d8a0();
extern int FUN_00477ad0();
extern int FUN_004c3c40();
extern int FUN_004cbb90();
extern int FUN_004cce10();
extern int FUN_004cd1d0();
extern int FUN_004de2e0();
extern int FUN_00506c40();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004c9e00(void)
{
#pragma pack(push, 1)
    struct {
        int local_840;
        int local_83c;
        int local_838;
        int local_834;
        int local_830;
        int local_82c;
        int local_828;
        int local_824;
        int local_820;
        int local_81c;
        int local_818;
        int local_814;
        int local_810;
        int local_80c;
        int local_808;
        int local_804;
        char local_800[56];
        int local_7c8;
        int local_7c4;
        int local_7c0;
        char local_7bc[56];
        int local_784;
        char local_780[128];
        char local_700[56];
        char local_6c8[32];
        char local_6a8[56];
        char local_670[56];
        int local_638;
        char local_634[56];
        char local_5fc[56];
        char local_5c4[300];
        char local_498[56];
        char local_460[20];
        char local_44c[20];
        char local_438[20];
        char local_424[1060];
    } _f;
#pragma pack(pop)

    for (_f.local_7c4 = 0; _f.local_7c4 < 0xd; _f.local_7c4++) {
        for (_f.local_7c0 = 0; _f.local_7c0 < 5; _f.local_7c0++) {
            *(int *)(_f.local_460 + _f.local_7c4 * 0x50 + _f.local_7c0 * 4) = *(short *)(DAT_006b3d4c + _f.local_7c0 * 2 + FUN_00441650(_f.local_7c4) * 0x4c);
            *(int *)(_f.local_44c + _f.local_7c4 * 0x50 + _f.local_7c0 * 4) = *(short *)(DAT_006ac4fc + _f.local_7c0 * 2 + FUN_004416b0(_f.local_7c4) * 0x4c);
            *(int *)(_f.local_438 + _f.local_7c4 * 0x50 + _f.local_7c0 * 4) = *(short *)(DAT_006ad16c + _f.local_7c0 * 2 + FUN_00441710(_f.local_7c4) * 0x4c);
            *(int *)(_f.local_424 + _f.local_7c4 * 0x50 + _f.local_7c0 * 4) = *(short *)(DAT_0069d25e + FUN_00441770(_f.local_7c4) * 0x4e + _f.local_7c0 * 2);
        }
    }
    for (_f.local_7c4 = 0; _f.local_7c4 < 0xd; _f.local_7c4++) {
        *(int *)(_f.local_670 + _f.local_7c4 * 4) = -1;
        *(int *)(_f.local_498 + _f.local_7c4 * 4) = -1;
        *(int *)(_f.local_634 + _f.local_7c4 * 4) = -1;
        *(int *)(_f.local_7bc + _f.local_7c4 * 4) = -1;
        *(int *)(_f.local_800 + _f.local_7c4 * 4) = -1;
        *(int *)(_f.local_6a8 + _f.local_7c4 * 4) = -1;
        *(int *)(_f.local_700 + _f.local_7c4 * 4) = -1;
        *(int *)(_f.local_5fc + _f.local_7c4 * 4) = -1;
        if (*(unsigned char *)(DAT_0069eb3b + _f.local_7c4 * 0xe78) != 2) {
            _f.local_7c8 = FUN_00441650(_f.local_7c4);
            (*(char *)(DAT_006b3d3c + _f.local_7c8 * 0x4c))--;
            if (*(unsigned char *)(DAT_006b3d3c + _f.local_7c8 * 0x4c) == 0) {
                *(int *)(_f.local_670 + _f.local_7c4 * 4) = _f.local_7c8;
                if (*(unsigned char *)(DAT_0069eee4 + _f.local_7c4 * 0xe78) <= 0x20) {
                    *(int *)(_f.local_800 + _f.local_7c4 * 4) = *(unsigned char *)(DAT_0069eee4 + _f.local_7c4 * 0xe78);
                }
                *(char *)(DAT_006b3d31 + _f.local_7c8 * 0x4c) = 0xd;
            }
            else {
                *(int *)(_f.local_800 + _f.local_7c4 * 4) = _f.local_7c8;
            }
            _f.local_7c8 = FUN_004416b0(_f.local_7c4);
            (*(char *)(DAT_006ac4ec + _f.local_7c8 * 0x4c))--;
            if (*(unsigned char *)(DAT_006ac4ec + _f.local_7c8 * 0x4c) == 0) {
                *(int *)(_f.local_498 + _f.local_7c4 * 4) = _f.local_7c8;
                if (*(unsigned char *)(DAT_0069ef18 + _f.local_7c4 * 0xe78) <= 0x20) {
                    *(int *)(_f.local_6a8 + _f.local_7c4 * 4) = *(unsigned char *)(DAT_0069ef18 + _f.local_7c4 * 0xe78);
                }
                *(char *)(DAT_006ac4e1 + _f.local_7c8 * 0x4c) = 0xd;
            }
            else {
                *(int *)(_f.local_6a8 + _f.local_7c4 * 4) = _f.local_7c8;
            }
            _f.local_7c8 = FUN_00441710(_f.local_7c4);
            (*(char *)(DAT_006ad15c + _f.local_7c8 * 0x4c))--;
            if (*(unsigned char *)(DAT_006ad15c + _f.local_7c8 * 0x4c) == 0) {
                *(int *)(_f.local_634 + _f.local_7c4 * 4) = _f.local_7c8;
                if (*(unsigned char *)(DAT_0069ef4c + _f.local_7c4 * 0xe78) <= 0x20) {
                    *(int *)(_f.local_700 + _f.local_7c4 * 4) = *(unsigned char *)(DAT_0069ef4c + _f.local_7c4 * 0xe78);
                }
                *(char *)(DAT_006ad151 + _f.local_7c8 * 0x4c) = 0xd;
            }
            else {
                *(int *)(_f.local_700 + _f.local_7c4 * 4) = _f.local_7c8;
            }
            _f.local_7c8 = FUN_00441770(_f.local_7c4);
            (*(char *)(DAT_0069d24c + _f.local_7c8 * 0x4e))--;
            if (*(unsigned char *)(DAT_0069d24c + _f.local_7c8 * 0x4e) == 0) {
                *(int *)(_f.local_7bc + _f.local_7c4 * 4) = _f.local_7c8;
                if (*(unsigned char *)(DAT_0069ef80 + _f.local_7c4 * 0xe78) <= 0x20) {
                    *(int *)(_f.local_5fc + _f.local_7c4 * 4) = *(unsigned char *)(DAT_0069ef80 + _f.local_7c4 * 0xe78);
                }
                *(char *)(DAT_0069d241 + _f.local_7c8 * 0x4e) = 0xd;
            }
            else {
                *(int *)(_f.local_5fc + _f.local_7c4 * 4) = _f.local_7c8;
            }
            (*(char *)(DAT_0069eb37 + _f.local_7c4 * 0xe78))--;
            if (*(unsigned char *)(DAT_0069eb37 + _f.local_7c4 * 0xe78) == 0 && *(unsigned char *)(DAT_0069eb38 + _f.local_7c4 * 0xe78) == 0x10) {
                FUN_004de2e0(_f.local_7c4, 0, 0xe, 7, *(unsigned char *)(DAT_0069eb37 + _f.local_7c4 * 0xe78), -1);
                if (DAT_006adb1e != 9 || DAT_0069eb24 != 0) {
                    FUN_004c3c40(0x13, _f.local_7c4, 1, -1);
                    FUN_004cbb90(0x13, _f.local_7c4, 1, -1);
                }
            }
        }
    }
    for (_f.local_7c4 = 0; _f.local_7c4 < 0xd; _f.local_7c4++) {
        _f.local_638 = (int)_f.local_780;
        _f.local_784 = 0;
        if (*(unsigned char *)(DAT_0069eb3b + _f.local_7c4 * 0xe78) != 1) {
            continue;
        }
        if (DAT_006adb1e != 9 || DAT_0069eb24 != 0) {
            if (*(int *)(_f.local_670 + _f.local_7c4 * 4) != -1 && *(int *)(_f.local_800 + _f.local_7c4 * 4) == -1) {
                FUN_00477ad0((int)(DAT_006b10e0 + *(char *)(DAT_006b3d30 + *(int *)(_f.local_670 + _f.local_7c4 * 4) * 0x4c) * 0x14), (int)_f.local_6c8);
                LoadStringA(DAT_006f7348, 0x23fd, (int)DAT_006dace0, 0xff);
                _f.local_804 = (int)DAT_006dace0;
                sprintf((int)_f.local_5c4, _f.local_804, (int)_f.local_6c8);
                if (DAT_0057b2ee == 0 && *(unsigned char *)(DAT_0069eb3b + _f.local_7c4 * 0xe78) == 1) {
                    LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006dace0, 0xff);
                    _f.local_808 = (int)DAT_006dace0;
                    FUN_0044d8a0(DAT_006e932c, (int)_f.local_5c4, _f.local_808, 0);
                }
                *(int *)(_f.local_638) = 0;
                _f.local_638 += 4;
                *(int *)(_f.local_638) = *(char *)(DAT_006b3d30 + *(int *)(_f.local_670 + _f.local_7c4 * 4) * 0x4c);
                _f.local_638 += 4;
                _f.local_784++;
            }
            if (*(int *)(_f.local_498 + _f.local_7c4 * 4) != -1 && *(int *)(_f.local_6a8 + _f.local_7c4 * 4) == -1) {
                FUN_00477ad0((int)(DAT_006aceb0 + *(char *)(DAT_006ac4e0 + *(int *)(_f.local_498 + _f.local_7c4 * 4) * 0x4c) * 0x14), (int)_f.local_6c8);
                LoadStringA(DAT_006f7348, 0x23fe, (int)DAT_006dace0, 0xff);
                _f.local_80c = (int)DAT_006dace0;
                sprintf((int)_f.local_5c4, _f.local_80c, (int)_f.local_6c8);
                if (DAT_0057b2ee == 0 && *(unsigned char *)(DAT_0069eb3b + _f.local_7c4 * 0xe78) == 1) {
                    LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006dace0, 0xff);
                    _f.local_810 = (int)DAT_006dace0;
                    FUN_0044d8a0(DAT_006e932c, (int)_f.local_5c4, _f.local_810, 0);
                }
                *(int *)(_f.local_638) = 1;
                _f.local_638 += 4;
                *(int *)(_f.local_638) = *(char *)(DAT_006ac4e0 + *(int *)(_f.local_498 + _f.local_7c4 * 4) * 0x4c);
                _f.local_638 += 4;
                _f.local_784++;
            }
            if (*(int *)(_f.local_634 + _f.local_7c4 * 4) != -1 && *(int *)(_f.local_700 + _f.local_7c4 * 4) == -1) {
                FUN_00477ad0((int)(DAT_0069dc50 + *(char *)(DAT_006ad150 + *(int *)(_f.local_634 + _f.local_7c4 * 4) * 0x4c) * 0x14), (int)_f.local_6c8);
                LoadStringA(DAT_006f7348, 0x23ff, (int)DAT_006dace0, 0xff);
                _f.local_814 = (int)DAT_006dace0;
                sprintf((int)_f.local_5c4, _f.local_814, (int)_f.local_6c8);
                if (DAT_0057b2ee == 0 && *(unsigned char *)(DAT_0069eb3b + _f.local_7c4 * 0xe78) == 1) {
                    LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006dace0, 0xff);
                    _f.local_818 = (int)DAT_006dace0;
                    FUN_0044d8a0(DAT_006e932c, (int)_f.local_5c4, _f.local_818, 0);
                }
                *(int *)(_f.local_638) = 2;
                _f.local_638 += 4;
                *(int *)(_f.local_638) = *(char *)(DAT_006ad150 + *(int *)(_f.local_634 + _f.local_7c4 * 4) * 0x4c);
                _f.local_638 += 4;
                _f.local_784++;
            }
            if (*(int *)(_f.local_7bc + _f.local_7c4 * 4) != -1 && *(int *)(_f.local_5fc + _f.local_7c4 * 4) == -1) {
                FUN_00477ad0((int)(DAT_006b30e0 + *(char *)(DAT_0069d240 + *(int *)(_f.local_7bc + _f.local_7c4 * 4) * 0x4e) * 0x14), (int)_f.local_6c8);
                LoadStringA(DAT_006f7348, 0x2400, (int)DAT_006dace0, 0xff);
                _f.local_81c = (int)DAT_006dace0;
                sprintf((int)_f.local_5c4, _f.local_81c, (int)_f.local_6c8);
                if (DAT_0057b2ee == 0 && *(unsigned char *)(DAT_0069eb3b + _f.local_7c4 * 0xe78) == 1) {
                    LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006dace0, 0xff);
                    _f.local_820 = (int)DAT_006dace0;
                    FUN_0044d8a0(DAT_006e932c, (int)_f.local_5c4, _f.local_820, 0);
                }
                *(int *)(_f.local_638) = 3;
                _f.local_638 += 4;
                *(int *)(_f.local_638) = *(char *)(DAT_0069d240 + *(int *)(_f.local_7bc + _f.local_7c4 * 4) * 0x4e);
                _f.local_638 += 4;
                _f.local_784++;
            }
            if (DAT_0057b2ee != 0 && _f.local_7c4 >= 0) {
                FUN_00506c40(0x54, 0, _f.local_7c4, 0, (int)&_f.local_784, 0x84);
            }
        }
    }
    for (_f.local_7c0 = 0; _f.local_7c0 < 0xd; _f.local_7c0++) {
        if (*(int *)(_f.local_670 + _f.local_7c0 * 4) != -1 && *(int *)(_f.local_800 + _f.local_7c0 * 4) >= 0 && *(int *)(_f.local_800 + _f.local_7c0 * 4) < 0x20) {
            FUN_004cd1d0(_f.local_7c0, 4, *(int *)(_f.local_800 + _f.local_7c0 * 4));
        }
        if (*(int *)(_f.local_498 + _f.local_7c0 * 4) != -1 && *(int *)(_f.local_6a8 + _f.local_7c0 * 4) >= 0 && *(int *)(_f.local_6a8 + _f.local_7c0 * 4) < 0x20) {
            FUN_004cd1d0(_f.local_7c0, 5, *(int *)(_f.local_6a8 + _f.local_7c0 * 4));
        }
        if (*(int *)(_f.local_634 + _f.local_7c0 * 4) != -1 && *(int *)(_f.local_700 + _f.local_7c0 * 4) >= 0 && *(int *)(_f.local_700 + _f.local_7c0 * 4) < 0x20) {
            FUN_004cd1d0(_f.local_7c0, 6, *(int *)(_f.local_700 + _f.local_7c0 * 4));
        }
        if (*(int *)(_f.local_7bc + _f.local_7c0 * 4) != -1 && *(int *)(_f.local_5fc + _f.local_7c0 * 4) >= 0 && *(int *)(_f.local_5fc + _f.local_7c0 * 4) < 0x20) {
            FUN_004cd1d0(_f.local_7c0, 7, *(int *)(_f.local_5fc + _f.local_7c0 * 4));
        }
    }
    for (_f.local_7c4 = 0; _f.local_7c4 < 0xd; _f.local_7c4++) {
        if (*(unsigned char *)(DAT_0069eb3b + _f.local_7c4 * 0xe78) != 2) {
            if (*(int *)(_f.local_670 + _f.local_7c4 * 4) != -1) {
                if (*(int *)(_f.local_800 + _f.local_7c4 * 4) == -1) {
                    DAT_006e9328 = 4;
                    FUN_0041fa00();
                    _f.local_7c8 = FUN_00426e40(4, 0);
                    FUN_004cce10(_f.local_7c4, 4, _f.local_7c8);
                }
                if (*(int *)(_f.local_800 + _f.local_7c4 * 4) == 0x20) {
                    _f.local_7c8 = FUN_00426e40(4, 0);
                    FUN_004cd1d0(_f.local_7c4, 4, _f.local_7c8);
                }
            }
            if (*(int *)(_f.local_498 + _f.local_7c4 * 4) != -1) {
                if (*(int *)(_f.local_6a8 + _f.local_7c4 * 4) == -1) {
                    DAT_006e9328 = 5;
                    FUN_0041fa00();
                    _f.local_7c8 = FUN_00426e40(DAT_006e9328, 0);
                    FUN_004cce10(_f.local_7c4, 5, _f.local_7c8);
                }
                if (*(int *)(_f.local_6a8 + _f.local_7c4 * 4) == 0x20) {
                    _f.local_7c8 = FUN_00426e40(5, 0);
                    FUN_004cd1d0(_f.local_7c4, 5, _f.local_7c8);
                }
            }
            if (*(int *)(_f.local_634 + _f.local_7c4 * 4) != -1) {
                if (*(int *)(_f.local_700 + _f.local_7c4 * 4) == -1) {
                    DAT_006e9328 = 6;
                    FUN_0041fa00();
                    _f.local_7c8 = FUN_00426e40(6, 0);
                    FUN_004cce10(_f.local_7c4, 6, _f.local_7c8);
                }
                if (*(int *)(_f.local_700 + _f.local_7c4 * 4) == 0x20) {
                    _f.local_7c8 = FUN_00426e40(6, 0);
                    FUN_004cd1d0(_f.local_7c4, 6, _f.local_7c8);
                }
            }
            if (*(int *)(_f.local_7bc + _f.local_7c4 * 4) != -1) {
                if (*(int *)(_f.local_5fc + _f.local_7c4 * 4) == -1) {
                    DAT_006e9328 = 7;
                    FUN_0041fa00();
                    _f.local_7c8 = FUN_00426e40(7, 0);
                    FUN_004cce10(_f.local_7c4, 7, _f.local_7c8);
                }
                if (*(int *)(_f.local_5fc + _f.local_7c4 * 4) == 0x20) {
                    _f.local_7c8 = FUN_00426e40(7, 0);
                    FUN_004cd1d0(_f.local_7c4, 7, _f.local_7c8);
                }
            }
        }
    }
    for (_f.local_7c4 = 0; _f.local_7c4 < 0xd; _f.local_7c4++) {
        for (_f.local_7c0 = 0; _f.local_7c0 < 5; _f.local_7c0++) {
            _f.local_824 = FUN_00441650(_f.local_7c4);
            ((short (*)[38])(DAT_006b3d4c + _f.local_7c0 * 2))[_f.local_824][0] = ((int (*)[20])_f.local_460)[_f.local_7c4][((&_f.local_7c0)[0] + 0)];
            _f.local_828 = FUN_004416b0(_f.local_7c4);
            *(short *)(DAT_006ac4fc + _f.local_828 * 0x4c + _f.local_7c0 * 2) = *(int *)(_f.local_44c + _f.local_7c4 * 0x50 + _f.local_7c0 * 4);
            _f.local_82c = FUN_00441710(_f.local_7c4);
            ((short (*)[38])(DAT_006ad16c + _f.local_7c0 * 2))[_f.local_82c][0] = ((int (*)[20])_f.local_438)[_f.local_7c4][((&_f.local_7c0)[0] + 0)];
            _f.local_830 = FUN_00441770(_f.local_7c4);
            *(short *)(DAT_0069d25e + _f.local_830 * 0x4e + _f.local_7c0 * 2) = *(int *)(_f.local_424 + _f.local_7c4 * 0x50 + _f.local_7c0 * 4);
        }
    }
    for (_f.local_7c4 = 0; _f.local_7c4 < 0xd; _f.local_7c4++) {
        if (*(unsigned char *)(DAT_0069eb3b + _f.local_7c4 * 0xe78) != 2) {
            _f.local_7c8 = FUN_00441650(_f.local_7c4);
            if (*(unsigned char *)(DAT_006b3d3c + _f.local_7c8 * 0x4c) == 1) {
                *(char *)(DAT_0069eee4 + _f.local_7c4 * 0xe78) = 0x21;
            }
            _f.local_7c8 = FUN_004416b0(_f.local_7c4);
            if (*(unsigned char *)(DAT_006ac4ec + _f.local_7c8 * 0x4c) == 1) {
                *(char *)(DAT_0069ef18 + _f.local_7c4 * 0xe78) = 0x21;
            }
            _f.local_7c8 = FUN_00441710(_f.local_7c4);
            if (*(unsigned char *)(DAT_006ad15c + _f.local_7c8 * 0x4c) == 1) {
                *(char *)(DAT_0069ef4c + _f.local_7c4 * 0xe78) = 0x21;
            }
            _f.local_7c8 = FUN_00441770(_f.local_7c4);
            if (*(unsigned char *)(DAT_0069d24c + _f.local_7c8 * 0x4e) == 1) {
                *(char *)(DAT_0069ef80 + _f.local_7c4 * 0xe78) = 0x21;
            }
        }
    }
    for (_f.local_7c4 = 0; _f.local_7c4 < 0xd; _f.local_7c4++) {
        if (*(unsigned char *)(DAT_0069eb3b + _f.local_7c4 * 0xe78) != 2) {
            if ((*(int *)(_f.local_800 + _f.local_7c4 * 4) == -1 || *(int *)(_f.local_800 + _f.local_7c4 * 4) == 0x20) && FUN_0041de80(_f.local_7c4, 4) > 1) {
                for (_f.local_7c0 = 4; _f.local_7c0 >= 0; _f.local_7c0--) {
                    if (*(short *)(DAT_006b3d4c + _f.local_7c0 * 2 + FUN_00441650(_f.local_7c4) * 0x4c) != 0) {
                        _f.local_834 = FUN_00441650(_f.local_7c4);
                        (*(short *)((int)((unsigned int)(int)DAT_006b3d4c + ((_f.local_7c0 + 0) * 2)) + _f.local_834 * 0x4c))--;
                        break;
                    }
                }
            }
            if ((*(int *)(_f.local_6a8 + _f.local_7c4 * 4) == -1 || *(int *)(_f.local_6a8 + _f.local_7c4 * 4) == 0x20) && FUN_0041de80(_f.local_7c4, 5) > 2) {
                for (_f.local_7c0 = 4; _f.local_7c0 >= 0; _f.local_7c0--) {
                    if (*(short *)(DAT_006ac4fc + _f.local_7c0 * 2 + FUN_004416b0(_f.local_7c4) * 0x4c) != 0) {
                        _f.local_838 = FUN_004416b0(_f.local_7c4);
                        (*(short *)(DAT_006ac4fc + _f.local_838 * 0x4c + _f.local_7c0 * 2))--;
                        break;
                    }
                }
            }
            if ((*(int *)(_f.local_700 + _f.local_7c4 * 4) == -1 || *(int *)(_f.local_700 + _f.local_7c4 * 4) == 0x20) && FUN_0041de80(_f.local_7c4, 6) > 3) {
                for (_f.local_7c0 = 4; _f.local_7c0 >= 0; _f.local_7c0--) {
                    if (*(short *)(DAT_006ad16c + _f.local_7c0 * 2 + FUN_00441710(_f.local_7c4) * 0x4c) != 0) {
                        _f.local_83c = FUN_00441710(_f.local_7c4);
                        (*(short *)((int)((unsigned int)(int)DAT_006ad16c + ((_f.local_7c0 + 0) * 2)) + _f.local_83c * 0x4c))--;
                    }
                }
            }
            if ((*(int *)(_f.local_5fc + _f.local_7c4 * 4) == -1 || *(int *)(_f.local_5fc + _f.local_7c4 * 4) == 0x20) && FUN_0041de80(_f.local_7c4, 7) > 1) {
                for (_f.local_7c0 = 4; _f.local_7c0 >= 0; _f.local_7c0--) {
                    if (*(short *)(DAT_0069d25e + FUN_00441770(_f.local_7c4) * 0x4e + _f.local_7c0 * 2) != 0) {
                        _f.local_840 = FUN_00441770(_f.local_7c4);
                        (*(short *)(DAT_0069d25e + _f.local_840 * 0x4e + _f.local_7c0 * 2))--;
                        break;
                    }
                }
            }
        }
    }
    for (_f.local_7c0 = 0; _f.local_7c0 < 0x20; _f.local_7c0++) {
        _f.local_7c4 = *(char *)(DAT_0069d241 + _f.local_7c0 * 0x4e);
        if (_f.local_7c4 < 0xe && *(unsigned char *)(DAT_0069eb3b + _f.local_7c4 * 0xe78) != 1 && *(unsigned char *)(DAT_0069d254 + _f.local_7c0 * 0x4e) > 5) {
            *(char *)(DAT_0069d254 + _f.local_7c0 * 0x4e) = 1;
        }
    }
}
