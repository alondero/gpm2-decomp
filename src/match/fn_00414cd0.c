// MATCH: exact
// Oracle function at virtual address 0x00414cd0.

extern int DAT_0057b2ee;
extern char DAT_00692f9c[];
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069eb30[];
extern char DAT_0069eee4[];
extern char DAT_0069ef14[];
extern char DAT_0069f2a2[];
extern char DAT_006adb21[];
extern char DAT_006adb8a[];
extern char DAT_006adb8b[];
extern char DAT_006b3d28;
extern char DAT_006dace0[];
extern char DAT_006dc7e0[];
extern char DAT_006e574c[];
extern char DAT_006e8a00[];
extern int DAT_006e8b04;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
extern int FUN_00406e20();
extern int FUN_004087b0();
extern int FUN_0040d630();
extern int FUN_00414700();
extern int FUN_00414a10();
extern int FUN_004158a0();
extern int FUN_00415ee0();
extern int FUN_00416e90();
extern int FUN_00418e90();
extern int FUN_0042ae40();
extern int FUN_0042ae80();
extern int FUN_0042af30();
extern int FUN_0042b140();
extern int FUN_0042b1d0();
extern int FUN_0042b270();
extern int FUN_0042b430();
extern int FUN_004417d0();
extern int FUN_0044d760();
extern int FUN_0044ead0();
extern int FUN_00475390();
extern int FUN_004a6370();
extern int FUN_00506c40();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memcpy();
extern int sprintf();

void FUN_00414cd0(void)
{
#pragma pack(push, 1)
    struct {
        int local_140;
        int local_13c;
        int local_138;
        int local_134;
        int local_130;
        int local_12c;
        int local_128;
        int local_124;
        int local_120;
        int local_11c;
        int local_118;
        int local_114;
        int local_110;
        int local_10c;
        int local_108;
        int local_104;
        int local_100;
        int local_fc;
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        char local_e0;
        char local_df;
        char local_de[54];
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        char local_98[152];
    } _f;
#pragma pack(pop)

    _f.local_a4 = DAT_00715090;
    switch (_f.local_a4) {
    case 0:
        FUN_00406e20(0);
        return;
    case 1:
        DAT_006e8b04 = *(short *)DAT_006dc7e0;
        _f.local_a0 = FUN_004417d0(*(short *)DAT_006dc7e0, DAT_0069c998) - 1;
        if (_f.local_a0 == -1) {
            LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006e8a00, 0xff);
            _f.local_e4 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2200, (int)DAT_006dace0, 0xff);
            _f.local_e8 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_e8, _f.local_e4, 0);
        }
        else {
            if (_f.local_a0 >= 0 && FUN_0042b140(*(short *)DAT_006dc7e0, DAT_0069c998) == 0) {
                if (*(unsigned char *)(DAT_0069eee4 + *(short *)DAT_006dc7e0 * 0xe78 + (DAT_0069c998 + 4) * 0x34) == _f.local_a0) {
                    LoadStringA(DAT_006f7348, 0x3b71, (int)DAT_006dace0, 0xff);
                    _f.local_ec = (int)DAT_006dace0;
                    sprintf((int)_f.local_98, _f.local_ec, FUN_004087b0(_f.local_a0));
                }
                else {
                    LoadStringA(DAT_006f7348, 0x2206, (int)DAT_006dace0, 0xff);
                    _f.local_f0 = (int)DAT_006dace0;
                    sprintf((int)_f.local_98, _f.local_f0, FUN_004087b0(_f.local_a0));
                }
                LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006dace0, 0xff);
                _f.local_f4 = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, (int)_f.local_98, _f.local_f4, 0);
            }
            else {
                if (FUN_0042ae40(*(short *)DAT_006dc7e0, DAT_0069c998) != 0) {
                    _f.local_9c = FUN_0042b1d0(*(short *)DAT_006dc7e0, DAT_0069c998);
                    _f.local_a0 = FUN_0042ae80(*(short *)DAT_006dc7e0, DAT_0069c998);
                    LoadStringA(DAT_006f7348, 0x3af4, (int)DAT_006dace0, 0xff);
                    _f.local_f8 = (int)DAT_006dace0;
                    sprintf((int)_f.local_98, _f.local_f8, FUN_004087b0(_f.local_a0), _f.local_9c);
                    LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006dace0, 0xff);
                    _f.local_fc = (int)DAT_006dace0;
                    if (FUN_0044d760(DAT_006e932c, (int)_f.local_98, _f.local_fc, 4) == 7) {
                        return;
                    }
                }
                if (FUN_0042af30(_f.local_a0) != 0) {
                    LoadStringA(DAT_006f7348, 0x2204, (int)DAT_006dace0, 0xff);
                    _f.local_100 = (int)DAT_006dace0;
                    sprintf((int)_f.local_98, _f.local_100, FUN_004087b0(_f.local_a0));
                    LoadStringA(DAT_006f7348, 0x2205, (int)DAT_006e8a00, 0xff);
                    _f.local_104 = (int)DAT_006e8a00;
                    FUN_0044d760(DAT_006e932c, (int)_f.local_98, _f.local_104, 0);
                }
                else {
                    DAT_0069c994 = _f.local_a0;
                    FUN_00406e20(4);
                    FUN_00416e90();
                }
            }
        }
        return;
    case 2:
        _f.local_a0 = FUN_004417d0(*(short *)DAT_006dc7e0, DAT_0069c998) - 1;
        if (_f.local_a0 >= 0 && FUN_0042b140(*(short *)DAT_006dc7e0, DAT_0069c998) == 0) {
            if (*(unsigned char *)(DAT_0069eee4 + *(short *)DAT_006dc7e0 * 0xe78 + (DAT_0069c998 + 4) * 0x34) == _f.local_a0) {
                LoadStringA(DAT_006f7348, 0x3b71, (int)DAT_006dace0, 0xff);
                _f.local_108 = (int)DAT_006dace0;
                sprintf((int)_f.local_98, _f.local_108, FUN_004087b0(_f.local_a0));
            }
            else {
                LoadStringA(DAT_006f7348, 0x2206, (int)DAT_006dace0, 0xff);
                _f.local_10c = (int)DAT_006dace0;
                sprintf((int)_f.local_98, _f.local_10c, FUN_004087b0(_f.local_a0));
            }
            LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006dace0, 0xff);
            _f.local_110 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, (int)_f.local_98, _f.local_110, 0);
            return;
        }
        else {
            if (FUN_0042ae40(*(short *)DAT_006dc7e0, DAT_0069c998) != 0) {
                _f.local_9c = FUN_0042b1d0(*(short *)DAT_006dc7e0, DAT_0069c998);
                _f.local_a0 = FUN_0042ae80(*(short *)DAT_006dc7e0, DAT_0069c998);
                if (_f.local_9c != 0) {
                    LoadStringA(DAT_006f7348, 0x3af4, (int)DAT_006dace0, 0xff);
                    _f.local_114 = (int)DAT_006dace0;
                    sprintf((int)_f.local_98, _f.local_114, FUN_004087b0(_f.local_a0), _f.local_9c);
                    LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006dace0, 0xff);
                    _f.local_118 = (int)DAT_006dace0;
                    if (FUN_0044d760(DAT_006e932c, (int)_f.local_98, _f.local_118, 4) == 7) {
                        return;
                    }
                }
            }
        }
        FUN_00406e20(4);
        FUN_00415ee0();
        return;
    case 3:
        if (DAT_0069c998 == 2 && FUN_004417d0(*(short *)DAT_006dc7e0, 2) == 0) {
            LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006e8a00, 0xff);
            _f.local_11c = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x23b0, (int)DAT_006dace0, 0xff);
            _f.local_120 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_120, _f.local_11c, 0);
        }
        else {
            FUN_00406e20(4);
            FUN_004158a0();
        }
        return;
    case 4:
    case 5:
        if (DAT_006e8ef0 == 0xa) {
            _f.local_124 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_124 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        if (_f.local_124 == 1) {
            _f.local_a8 = FUN_0042b270(*(short *)DAT_006dc7e0, DAT_0069c998);
            LoadStringA(DAT_006f7348, 0x1fdf, (int)DAT_006dace0, 0xff);
            _f.local_128 = (int)DAT_006dace0;
            sprintf((int)_f.local_98, _f.local_128, FUN_004a6370(_f.local_a8));
            LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006dace0, 0xff);
            _f.local_12c = (int)DAT_006dace0;
            if (FUN_0044d760(DAT_006e932c, (int)_f.local_98, _f.local_12c, 1) == 1) {
                DAT_006b3d28 = 1;
                FUN_00475390(*(short *)DAT_006dc7e0, 0xe, _f.local_a8);
                (*(char *)(DAT_0069f2a2 + *(short *)DAT_006dc7e0 * 0xe78))++;
                *(char *)(DAT_0069ef14 + *(short *)DAT_006dc7e0 * 0xe78 + (DAT_0069c998 + 4) * 0x34) = 0;
                if (DAT_0057b2ee != 0) {
                    memcpy((int)_f.local_de, (int)(DAT_0069eb30 + *(short *)DAT_006dc7e0 * 0xe78 + (DAT_0069c998 + 4) * 0x34 + 0x3b4), 0x34);
                    _f.local_e0 = *(char *)DAT_006dc7e0;
                    _f.local_df = DAT_0069c998 + 4;
                    FUN_00506c40(0x4a, 0, 0xfe, 0, (int)&_f.local_e0, 0x36);
                }
                FUN_00406e20(4);
                FUN_0040d630(1);
                FUN_00414700(*(short *)DAT_006dc7e0, DAT_0069c998, 1);
                FUN_00414a10();
            }
        }
        else {
            if (DAT_006e8ef0 == 0xa) {
                _f.local_130 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
            }
            else {
                _f.local_130 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
            }
            if (_f.local_130 == 2) {
                _f.local_a0 = FUN_004417d0(*(short *)DAT_006dc7e0, 2) - 1;
                _f.local_a8 = FUN_00418e90(_f.local_a0);
                LoadStringA(DAT_006f7348, 0x1fde, (int)DAT_006dace0, 0xff);
                _f.local_134 = (int)DAT_006dace0;
                sprintf((int)_f.local_98, _f.local_134, FUN_004087b0(_f.local_a0), FUN_004a6370(_f.local_a8));
                LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006dace0, 0xff);
                _f.local_138 = (int)DAT_006dace0;
                if (FUN_0044d760(DAT_006e932c, (int)_f.local_98, _f.local_138, 1) == 1) {
                    DAT_006b3d28 = 1;
                    FUN_00475390(*(short *)DAT_006dc7e0, 0xe, _f.local_a8);
                    (*(char *)(DAT_0069f2a2 + *(short *)DAT_006dc7e0 * 0xe78))++;
                    *(char *)(DAT_006adb21 + _f.local_a0 * 0xae) = 0xe;
                    *(char *)(DAT_006adb8a + _f.local_a0 * 0xae) = 0;
                    *(char *)(DAT_006adb8b + _f.local_a0 * 0xae) = 0;
                    FUN_0042b430();
                    FUN_00406e20(4);
                    FUN_0044ead0(0);
                    LoadStringA(DAT_006f7348, 0x12e, (int)DAT_006e8a00, 0xff);
                    _f.local_13c = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x2768, (int)DAT_006dace0, 0xff);
                    _f.local_140 = (int)DAT_006dace0;
                    FUN_0044d760(DAT_006e932c, _f.local_140, _f.local_13c, 0);
                }
            }
        }
        return;
    }
}
