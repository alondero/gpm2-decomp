// MATCH: exact
// Oracle function at virtual address 0x00462210.

extern char DAT_00692f74[];
extern char DAT_00692f9c[];
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069eb30[];
extern char DAT_0069eb5c[];
extern char DAT_0069eb5e[];
extern char DAT_0069eb6d[];
extern char DAT_0069ebf2[];
extern char DAT_0069f16c[];
extern char DAT_006b2250[];
extern char DAT_006b3d28;
extern int DAT_006be730;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e574c[];
extern char DAT_006e8a00[];
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern char DAT_00715f80[];
extern int DAT_00717610;
extern int FUN_00409dc0();
extern int FUN_0040d630();
extern int FUN_0044d760();
extern int FUN_00450650();
extern int FUN_00450770();
extern int FUN_00450ad0();
extern int FUN_00453950();
extern int FUN_00461900();
extern int FUN_00461de0();
extern int FUN_00461ed0();
extern int FUN_00461fe0();
extern int FUN_00462050();
extern int FUN_00475390();
extern int FUN_004a6370();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_00462210(void)
{
#pragma pack(push, 1)
    struct {
        int local_174;
        int local_170;
        int local_16c;
        int local_168;
        int local_164;
        int local_160;
        int local_15c;
        int local_158;
        int local_154;
        int local_150;
        int local_14c;
        int local_148;
        int local_144;
        int local_140;
        int local_13c;
        int local_138;
        int local_134;
        int local_130;
        char local_12c[300];
    } _f;
#pragma pack(pop)

    _f.local_148 = DAT_00717610 - 5;
    _f.local_13c = _f.local_148 % 3;
    if (DAT_006e8ef0 == 0xa) {
        _f.local_150 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
    }
    else {
        _f.local_150 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
    }
    _f.local_134 = _f.local_150 + DAT_0069c994;
    _f.local_144 = (int)(DAT_0069eb30 + DAT_006dc7e0 * 0xe78 + _f.local_134 + 0x9c);
    _f.local_138 = (int)(DAT_0069eb30 + DAT_006dc7e0 * 0xe78 + 0x384);
    _f.local_140 = 0;
    _f.local_14c = 0;
    _f.local_130 = DAT_00717610;
    switch (DAT_00717610) {
    case 0:
        FUN_00409dc0(0);
        return;
    case 1:
        FUN_00453950();
        return;
    case 2:
        if (DAT_0069c994 == 0) {
            DAT_0069c994 = 0xb;
            DAT_0069c998 = 7;
        }
        else {
            DAT_0069c994 = 0;
            DAT_0069c998 = 9;
        }
        FUN_00461900();
        return;
    case 3:
        if (*(short *)(_f.local_138) > 0) {
            (*(short *)(_f.local_138))--;
        }
        FUN_00461de0(1);
        return;
    case 4:
        if (*(short *)(_f.local_138) < 0x64) {
            (*(short *)(_f.local_138))++;
        }
        FUN_00461de0(1);
        return;
    default:
        if (DAT_006e8ef0 == 0xa) {
            _f.local_15c = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_15c = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        if (_f.local_15c >= 0x64) {
            FUN_00450ad0();
        }
        else {
            if (*(unsigned char *)(DAT_0069f16c + (int)((unsigned int)*(unsigned char *)(DAT_00715f80 + _f.local_134) - 1 + DAT_006dc7e0 * 0xe78) + _f.local_134 * 0x10) == *(unsigned char *)(DAT_00715f80 + _f.local_134) - 1) {
                FUN_00450770();
                DAT_00717610 = 0x270f;
                LoadStringA(DAT_006f7348, 0x67, (int)DAT_006e8a00, 0xff);
                _f.local_160 = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x1f2c, (int)DAT_006dace0, 0xff);
                _f.local_164 = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_164, _f.local_160, 0);
                return;
            }
            else {
                if (*(unsigned char *)(DAT_0069eb6d + _f.local_134 + DAT_006dc7e0 * 0xe78) >= 0xa) {
                    FUN_00450770();
                    DAT_00717610 = 0x270f;
                    LoadStringA(DAT_006f7348, 0x67, (int)DAT_006e8a00, 0xff);
                    _f.local_168 = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x23a6, (int)DAT_006dace0, 0xff);
                    _f.local_16c = (int)DAT_006dace0;
                    FUN_0044d760(DAT_006e932c, _f.local_16c, _f.local_168, 0);
                    return;
                }
            }
            if (*(unsigned char *)(DAT_0069ebf2 + _f.local_134 + DAT_006dc7e0 * 0xe78) == 1) {
                _f.local_140 = 1;
            }
            else {
                if (_f.local_134 <= 7) {
                    if (*(unsigned char *)(DAT_0069eb5e + DAT_006dc7e0 * 0xe78) != 2) {
                        _f.local_140 = 2;
                    }
                    else {
                        _f.local_140 = 1;
                    }
                }
                else {
                    if (*(unsigned char *)(DAT_0069eb5c + DAT_006dc7e0 * 0xe78) != 2) {
                        _f.local_140 = 2;
                    }
                    else {
                        _f.local_140 = 1;
                    }
                }
            }
            if (_f.local_140 == 2) {
                _f.local_14c = *(int *)(DAT_006b2250 + (*(unsigned char *)(DAT_00715f80 + _f.local_134) + (_f.local_134 << 4) - 1) * 6) * 2;
                if ((unsigned int)_f.local_14c < 0x3e8) {
                    _f.local_14c = 0x3e8;
                }
                LoadStringA(DAT_006f7348, 0x1d27, (int)DAT_006dace0, 0xff);
                _f.local_170 = (int)DAT_006dace0;
                sprintf((int)_f.local_12c, _f.local_170, FUN_004a6370(_f.local_14c));
                _f.local_130 = DAT_00717610;
                FUN_00450770();
                DAT_00717610 = 0x270f;
                LoadStringA(DAT_006f7348, 0x1d28, (int)DAT_006dace0, 0xff);
                _f.local_174 = (int)DAT_006dace0;
                if (FUN_0044d760(DAT_006e932c, (int)_f.local_12c, _f.local_174, 4) == 6) {
                    FUN_00475390(DAT_006dc7e0, 0xf, _f.local_14c);
                    *(char *)(DAT_0069ebf2 + _f.local_134 + DAT_006dc7e0 * 0xe78) = 1;
                    FUN_0040d630(1);
                    DAT_00717610 = _f.local_130;
                    FUN_00450650();
                }
                else {
                    _f.local_140 = 0;
                    FUN_00450770();
                }
            }
            if (_f.local_140 != 0) {
                DAT_006b3d28 = 1;
                if (_f.local_13c == 2) {
                    _f.local_158 = (DAT_006be730 - *(int *)(DAT_00692f74 + (DAT_00717610 << 6))) - 0x19;
                    _f.local_154 = FUN_00461fe0(DAT_006dc7e0) + *(unsigned char *)(_f.local_144);
                    _f.local_158 = ((&_f.local_154)[0] < _f.local_158 ? (&_f.local_154)[0] : _f.local_158) > 0 ? ((&_f.local_154)[0] < _f.local_158 ? (&_f.local_154)[0] : _f.local_158) : 0;
                    if (_f.local_154 - _f.local_158 > 0) {
                        *(char *)(_f.local_144) = (char)_f.local_158;
                    }
                    else {
                        *(char *)(_f.local_144) = (char)_f.local_154;
                    }
                }
                else {
                    if (_f.local_13c == 0 && FUN_00461fe0(DAT_006dc7e0) > 0) {
                        (*(char *)(_f.local_144))++;
                    }
                    else {
                        if (_f.local_13c == 1 && *(unsigned char *)(_f.local_144) > 0) {
                            (*(char *)(_f.local_144))--;
                        }
                    }
                }
                FUN_00462050(_f.local_150, 1);
                FUN_00461ed0(1);
                if (_f.local_140 == 2) {
                    FUN_00450770();
                }
            }
        }
        return;
    }
}
