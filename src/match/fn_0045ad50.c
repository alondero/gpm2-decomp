// MATCH: exact
// Oracle function at virtual address 0x0045ad50.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern short DAT_00645d02;
extern int DAT_006909e0;
extern int DAT_00690a00;
extern char DAT_00692f9c[];
extern int DAT_006973c0;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_0069f16c[];
extern char DAT_006b2250[];
extern char DAT_006b3d28;
extern char DAT_006e574c[];
extern char DAT_006e8ef0;
extern int DAT_0071508c;
extern int DAT_00715090;
extern int DAT_00715094;
extern int DAT_00717610;
extern int FUN_00406e20();
extern int FUN_0040d630();
extern int FUN_00453a20();
extern int FUN_00453b20();
extern int FUN_00454760();
extern int FUN_004548b0();
extern int FUN_00456290();
extern int FUN_00456dc0();
extern int FUN_0045a1d0();
extern int FUN_0045aa80();
extern int FUN_0045b1e0();
extern int FUN_0045bae0();
extern int FUN_00532960();
extern int FUN_005329d0();

void FUN_0045ad50(void)
{
#pragma pack(push, 1)
    struct {
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if (DAT_006e8ef0 == 0xa) {
        _f.local_c = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
    }
    else {
        _f.local_c = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
    }
    switch (DAT_00715090) {
    case 0:
        _f.local_c = DAT_006909e0;
        FUN_00406e20(0);
        _f.local_c = ((unsigned char (*)[16])(DAT_0069f16c + DAT_0069c994 * 0xe78 + _f.local_c))[DAT_0069c99c][0];
        if (_f.local_c != 0x10 && *(int *)(DAT_006b2250 + ((DAT_0069c99c << 4) + _f.local_c) * 6) >= 0) {
            if (FUN_0045bae0(DAT_0069c994, DAT_0069c998, DAT_0069c99c, _f.local_c, 1) == 0) {
            }
            else {
                DAT_006b3d28 = 1;
                FUN_00456dc0(DAT_0069c994, DAT_0069c998, DAT_0069c99c, _f.local_c, 1);
                if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0 && DAT_00645d02 == 5) {
                    _f.local_10 = DAT_0069c994 * 3 + DAT_0069c998;
                    FUN_00532960(0, _f.local_10, 6, DAT_0069c99c, _f.local_c);
                }
                else {
                    if (DAT_0057b2ee != 0 && DAT_00645d02 == 0) {
                        _f.local_10 = DAT_0069c994 * 3 + DAT_0069c998;
                        FUN_005329d0(0, _f.local_10, 0xc9, DAT_0069c99c, _f.local_c);
                    }
                }
            }
            if (DAT_0069c99c >= 0xb) {
                FUN_00453a20();
                FUN_004548b0(DAT_0069c99c - 0xb, 1);
                FUN_0045a1d0(DAT_0069c994, DAT_0069c998, 0x191, 0x19b, 1);
            }
            else {
                FUN_00453b20();
                FUN_00454760(DAT_0069c99c, 1);
                FUN_0045a1d0(DAT_0069c994, DAT_0069c998, 0x191, 0x19b, 1);
            }
            FUN_0040d630(1);
        }
        return;
    case 1:
        FUN_00406e20(0);
        return;
    case 2:
        FUN_00406e20(4);
        FUN_00456290(DAT_0069c99c);
        return;
    default:
        if (*(int *)(DAT_006b2250 + ((DAT_0069c99c << 4) + _f.local_c) * 6) < 0) {
            return;
        }
        if (DAT_006e8ef0 == 0xa) {
            if (DAT_00715094 == 3) {
                _f.local_14 = 1;
            }
            else {
                _f.local_14 = 0;
            }
        }
        else {
            if (DAT_006973c0 == 3) {
                _f.local_14 = 1;
            }
            else {
                _f.local_14 = 0;
            }
        }
        if (_f.local_14 != 0) {
            FUN_0045b1e0(0, 1);
        }
        else {
            if (DAT_006e8ef0 == 0xa) {
                if (DAT_00715094 == 1) {
                    _f.local_18 = 1;
                }
                else {
                    _f.local_18 = 0;
                }
            }
            else {
                if (DAT_006973c0 == 1) {
                    _f.local_18 = 1;
                }
                else {
                    _f.local_18 = 0;
                }
            }
            if (_f.local_18 != 0) {
                FUN_0045b1e0(DAT_00715090 - 1, 1);
            }
            else {
                if (DAT_006e8ef0 == 0xa) {
                    _f.local_1c = DAT_0071508c & 1;
                }
                else {
                    _f.local_1c = DAT_00690a00 & 1;
                }
                if (_f.local_1c != 0) {
                    FUN_0045b1e0(DAT_00715090 - 1, 1);
                    for (_f.local_8 = 0; _f.local_8 < 0x10; _f.local_8++) {
                        if (*(unsigned char *)(DAT_0069f16c + DAT_0069c994 * 0xe78 + _f.local_8 + DAT_0069c99c * 0x10) == _f.local_c) {
                            break;
                        }
                    }
                    if (((&DAT_006909e0)[0] + 0) != _f.local_8) {
                        _f.local_4 = DAT_006909e0;
                        DAT_006909e0 = -1;
                        FUN_0045aa80(_f.local_4);
                        DAT_006909e0 = _f.local_8;
                        FUN_0045aa80(_f.local_8);
                    }
                }
            }
        }
        return;
    }
}
