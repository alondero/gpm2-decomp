// MATCH: exact
// Oracle function at virtual address 0x00423180.

extern int DAT_0069c998;
extern char DAT_0069d241[];
extern char DAT_0069d244[];
extern char DAT_0069d24c[];
extern char DAT_0069d24e[];
extern char DAT_0069d250[];
extern char DAT_0069d252[];
extern char DAT_0069d256[];
extern char DAT_0069d25a[];
extern char DAT_0069eb30[];
extern char DAT_0069ed00[];
extern char DAT_0069f2a2[];
extern char DAT_0069f2a6[];
extern char DAT_0069f2a8[];
extern char DAT_006ac4e1[];
extern char DAT_006ac4e4[];
extern char DAT_006ac4ec[];
extern char DAT_006ac4ee[];
extern char DAT_006ac4f0[];
extern char DAT_006ac4f2[];
extern char DAT_006ac4f4[];
extern char DAT_006ac4f8[];
extern char DAT_006ad151[];
extern char DAT_006ad154[];
extern char DAT_006ad15c[];
extern char DAT_006ad15e[];
extern char DAT_006ad160[];
extern char DAT_006ad162[];
extern char DAT_006ad164[];
extern char DAT_006ad168[];
extern char DAT_006b3d31[];
extern char DAT_006b3d34[];
extern char DAT_006b3d3c[];
extern char DAT_006b3d3e[];
extern char DAT_006b3d40[];
extern char DAT_006b3d42[];
extern char DAT_006b3d44[];
extern char DAT_006b3d48[];
extern int DAT_006b74a8;
extern int DAT_006b74b0;
extern int DAT_006b74b8;
extern int DAT_006b74d0;
extern short DAT_006dc7e0;
extern char DAT_006e9328;
extern int FUN_0041de80();
extern int FUN_0041e2a0();

int FUN_00423180(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
#pragma pack(push, 1)
    struct {
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    FUN_0041e2a0();
    switch (param_2) {
    case 4:
        _f.local_8 = (int)(DAT_0069eb30 + param_1 * 0xe78 + param_3 + 0x785);
        _f.local_10 = *(int *)(DAT_006b3d34 + param_3 * 0x4c);
        _f.local_20 = *(unsigned char *)(DAT_006b3d3c + param_3 * 0x4c);
        _f.local_1c = *(char *)(DAT_006b3d31 + param_3 * 0x4c);
        _f.local_28 = *(int *)(DAT_006b3d44 + param_3 * 0x4c);
        _f.local_14 = *(int *)(DAT_006b3d48 + param_3 * 0x4c);
        _f.local_24 = *(short *)(DAT_006b3d42 + param_3 * 0x4c);
        _f.local_4 = *(char *)(DAT_006b3d40 + param_3 * 0x4c);
        _f.local_c = *(short *)(DAT_006b3d3e + param_3 * 0x4c);
        break;
    case 5:
        _f.local_8 = (int)(DAT_0069eb30 + param_1 * 0xe78 + param_3 + 0x7c7);
        _f.local_10 = *(int *)(DAT_006ac4e4 + param_3 * 0x4c);
        _f.local_20 = *(unsigned char *)(DAT_006ac4ec + param_3 * 0x4c);
        _f.local_1c = *(char *)(DAT_006ac4e1 + param_3 * 0x4c);
        _f.local_28 = *(int *)(DAT_006ac4f4 + param_3 * 0x4c);
        _f.local_14 = *(int *)(DAT_006ac4f8 + param_3 * 0x4c);
        _f.local_24 = *(short *)(DAT_006ac4f2 + param_3 * 0x4c);
        _f.local_4 = *(char *)(DAT_006ac4f0 + param_3 * 0x4c);
        _f.local_c = *(short *)(DAT_006ac4ee + param_3 * 0x4c);
        break;
    case 6:
        _f.local_8 = (int)(DAT_0069eb30 + param_1 * 0xe78 + param_3 + 0x7a6);
        _f.local_10 = *(int *)(DAT_006ad154 + param_3 * 0x4c);
        _f.local_20 = *(unsigned char *)(DAT_006ad15c + param_3 * 0x4c);
        _f.local_1c = *(char *)(DAT_006ad151 + param_3 * 0x4c);
        _f.local_28 = *(int *)(DAT_006ad164 + param_3 * 0x4c);
        _f.local_14 = *(int *)(DAT_006ad168 + param_3 * 0x4c);
        _f.local_24 = *(short *)(DAT_006ad162 + param_3 * 0x4c);
        _f.local_4 = *(char *)(DAT_006ad160 + param_3 * 0x4c);
        _f.local_c = *(short *)(DAT_006ad15e + param_3 * 0x4c);
        break;
    case 7:
        _f.local_8 = (int)(DAT_0069eb30 + param_1 * 0xe78 + param_3 + 0x7e8);
        _f.local_10 = *(int *)(DAT_0069d244 + param_3 * 0x4e);
        _f.local_20 = *(unsigned char *)(DAT_0069d24c + param_3 * 0x4e);
        _f.local_1c = *(char *)(DAT_0069d241 + param_3 * 0x4e);
        _f.local_28 = *(int *)(DAT_0069d256 + param_3 * 0x4e);
        _f.local_14 = *(int *)(DAT_0069d25a + param_3 * 0x4e);
        _f.local_24 = *(short *)(DAT_0069d252 + param_3 * 0x4e);
        _f.local_4 = *(char *)(DAT_0069d250 + param_3 * 0x4e);
        _f.local_c = *(short *)(DAT_0069d24e + param_3 * 0x4e);
        break;
    }
    if (*(unsigned char *)(_f.local_8) >= 3) {
        if ((param_1 + 0) == _f.local_1c && _f.local_20 == 0) {
            return 0x47;
        }
        else {
            return -1;
        }
    }
    if (*(unsigned char *)(_f.local_8) >= 2) {
        DAT_0069c998 = 1;
    }
    else {
        DAT_0069c998 = 0;
    }
    (*(char *)(_f.local_8))++;
    if (param_5 > 5) {
        return 0xe;
    }
    if ((param_1 + 0) == _f.local_1c) {
        if (_f.local_10 < param_4) {
            DAT_006e9328 = (char)param_2;
            FUN_0041e2a0();
            _f.local_18 = DAT_006b74b0 >> 2;
            _f.local_18 = (*(unsigned char *)(DAT_0069f2a6 + _f.local_1c * 0xe78) >> 2) * _f.local_18;
            _f.local_18 = _f.local_18 / 0x20;
            _f.local_18 += DAT_006b74a8;
            if (((&param_4)[0] + 0) < _f.local_18) {
                return 7;
            }
            _f.local_18 = (*(unsigned char *)(DAT_0069f2a6 + _f.local_1c * 0xe78) - *(unsigned char *)(DAT_0069f2a8 + _f.local_1c * 0xe78)) + 1;
            if (_f.local_18 > 0 && (_f.local_18 * 5 + 0x64) * _f.local_10 / 0x64 > param_4) {
                return 1;
            }
            return 0;
        }
        return 7;
    }
    if (_f.local_10 > param_4) {
        if (param_4 * 0x64 / 0x5a >= _f.local_10) {
            return 7;
        }
        if (param_4 * 0x64 / 0x4b >= _f.local_10) {
            return 8;
        }
        if (_f.local_24 < 2) {
            return 9;
        }
        return 1;
    }
    if ((param_1 + 0) == _f.local_1c) {
        if (param_5 < 1) {
            return 0xa;
        }
        if (((&param_6)[0] + 0) < _f.local_28 || ((&param_7)[0] + 0) < _f.local_14) {
            return 5;
        }
    }
    if (param_5 < 1) {
        return 2;
    }
    switch (_f.local_24) {
    case 0:
        _f.local_18 = 0x32;
        break;
    case 1:
        _f.local_18 = 0x64;
        break;
    case 2:
        _f.local_18 = 0x66;
        break;
    case 3:
        _f.local_18 = 0x69;
        break;
    case 4:
        _f.local_18 = 0x6e;
        break;
    }
    if (param_1 == 0xd) {
        _f.local_18 = _f.local_4 * 0x14 + 0x14;
    }
    _f.local_18 += (*(unsigned char *)(DAT_0069f2a6 + _f.local_1c * 0xe78) - *(unsigned char *)(DAT_0069f2a6 + param_1 * 0xe78)) * 0xa;
    _f.local_18 = _f.local_18 > 1 ? _f.local_18 : 1;
    if (_f.local_10 * _f.local_18 / 0x64 >= param_4) {
        if (_f.local_24 >= 2) {
            return 8;
        }
        if (_f.local_24 > 1 && FUN_0041de80(_f.local_1c, param_2) >= FUN_0041de80(param_1, param_2)) {
            return 6;
        }
    }
    if (*(unsigned char *)(DAT_0069f2a6 + param_1 * 0xe78) - *(unsigned char *)(DAT_0069f2a6 + _f.local_1c * 0xe78) > 5) {
        return 4;
    }
    if (_f.local_24 > 2) {
        _f.local_18 = 2;
        if (*(unsigned char *)(DAT_0069f2a6 + _f.local_1c * 0xe78) < *(unsigned char *)(DAT_0069f2a6 + param_1 * 0xe78)) {
            _f.local_18 = 3;
        }
        if (((&param_5)[0] + 0) < _f.local_18) {
            return 3;
        }
    }
    if (*(unsigned char *)(DAT_0069f2a6 + _f.local_1c * 0xe78) < 3) {
        DAT_006e9328 = (char)param_2;
        FUN_0041e2a0();
        if (param_2 == 7) {
            if (param_6 > 9) {
            }
            else {
                if ((unsigned int)((unsigned int)(*(int *)(DAT_0069ed00 + _f.local_1c * 0xe78) * param_6) / 0x64) < DAT_006b74b8 * 0x4b / 0x64) {
                    return 5;
                }
            }
        }
        else {
            if (DAT_006b74b8 * 0x4b / 0x64 > param_6 || DAT_006b74d0 * 0x4b / 0x64 > param_7) {
                return 5;
            }
        }
    }
    if (DAT_006e9328 == 7) {
    }
    else {
        if (((&param_6)[0] + 0) < _f.local_28 || ((&param_7)[0] + 0) < _f.local_14) {
            return 5;
        }
    }
    if (*(unsigned char *)(DAT_0069f2a2 + DAT_006dc7e0 * 0xe78) > 5) {
        return 0xc;
    }
    if (_f.local_c >= 0x41) {
        return 0xd;
    }
    return 0;
}
