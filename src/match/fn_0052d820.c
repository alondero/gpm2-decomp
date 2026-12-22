// MATCH: exact
// Oracle function at virtual address 0x0052d820.

extern int DAT_0054df34;
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern short DAT_00638cf0;
extern short DAT_00645d00;
extern short DAT_00645d02;
extern short DAT_00645fc6;
extern char DAT_0067d9d0[];
extern short DAT_0067d9d6;
extern char DAT_0067db2b;
extern char DAT_00690a10[];
extern char DAT_00692f74[];
extern char DAT_00692f78[];
extern char DAT_00692f9c[];
extern int DAT_0069c994;
extern int DAT_006be730;
extern char DAT_006dace0[];
extern char DAT_006e574c[];
extern char DAT_006e8a00[];
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
extern char DAT_0071c658[];
extern int FUN_0044d6a0();
extern int FUN_0044d760();
extern int FUN_0044ff50();
extern int FUN_00450010();
extern int FUN_00450270();
extern int FUN_00451620();
extern int FUN_00480420();
extern int FUN_004875a0();
extern int FUN_00487760();
extern int FUN_004a1eb0();
extern int FUN_004f7d80();
extern int FUN_0050bf00();
extern int FUN_00511840();
extern int FUN_00516750();
extern int FUN_0051e1a0();
extern int FUN_00523150();
extern int FUN_00525ac0();
extern int FUN_0052bcb0();
extern int FUN_0052c5d0();
extern int FUN_0052e550();
extern int FUN_0052e910();
extern int FUN_00532820();
extern int FUN_00532960();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int sprintf();

void FUN_0052d820(void)
{
#pragma pack(push, 1)
    struct {
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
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

    if (DAT_00717610 >= 0) {
        if (DAT_006e8ef0 == 0xa) {
            _f.local_4 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_4 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        _f.local_c = _f.local_4 & 1;
        if (_f.local_4 >= 0x28 && _f.local_4 <= 0x3c) {
            if (_f.local_4 % 0xa < 5) {
                _f.local_c = 0;
            }
            else {
                _f.local_c = 1;
            }
        }
        _f.local_1c = *(short *)(DAT_0067d9d0 + _f.local_c * 2);
        DAT_00645d00 = _f.local_1c;
    }
    else {
        _f.local_4 = 0;
    }
    if (_f.local_1c != -1) {
        switch (_f.local_4) {
        case 0xa:
        case 0xb:
            if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x82 || *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) >= 8) {
                return;
            }
            if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x78) == 0) {
                *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x78) = 1;
                FUN_0052e550(0xf, _f.local_1c, *(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 0x78));
            }
            else {
                if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x78) == 1) {
                    *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x78) = 0;
                    FUN_0052e550(0xf, _f.local_1c, *(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 0x78));
                }
            }
            if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                FUN_00532960(0, DAT_00645d00, 5, *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x78), 0);
            }
            break;
        case 0xc:
        case 0xd:
            DAT_00645d02 = 1;
            FUN_0051e1a0();
            break;
        case 0xe:
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            DAT_0069c994 = (_f.local_4 - 0xe) / 2 + 4;
            FUN_00532820();
            break;
        case 0x1e:
            if (DAT_0057b2ee != 0) {
                break;
            }
            _f.local_10 = DAT_00638cf0;
            FUN_004a1eb0();
            if ((DAT_00638cf0 + 0) != _f.local_10) {
                FUN_0052bcb0();
            }
            break;
        case 0x28:
        case 0x29:
        case 0x2a:
        case 0x2b:
        case 0x2d:
        case 0x2e:
        case 0x2f:
        case 0x30:
        case 0x32:
        case 0x33:
        case 0x34:
        case 0x35:
        case 0x37:
        case 0x38:
        case 0x39:
        case 0x3a:
            _f.local_14 = FUN_0044ff50(_f.local_c * 5 + 0x28);
            if (_f.local_4 < 0x32) {
                *(char *)((int)((unsigned int)((_f.local_4 + 0)) - 0x28) + _f.local_c * 5 + DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x5e) = atoi((int)(DAT_00690a10 + DAT_00717610 * 0x32));
            }
            else {
                if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x82 || *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) >= 8) {
                    return;
                }
                _f.local_8 = 0;
                for (_f.local_18 = 0; _f.local_18 < 4; _f.local_18++) {
                    if (*(unsigned char *)(DAT_00645d00 * 0x606 + _f.local_18 + DAT_00638ba8 + 0x5e) == 0xff) {
                        if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x1e) < _f.local_8 + 0xa) {
                            *(char *)(DAT_00645d00 * 0x606 + _f.local_18 + DAT_00638ba8 + 0x5e) = *(char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x1e);
                        }
                        else {
                            *(char *)(DAT_00645d00 * 0x606 + _f.local_18 + DAT_00638ba8 + 0x5e) = _f.local_8 + 0xa;
                        }
                        break;
                    }
                    else {
                        _f.local_8 = *(unsigned char *)(DAT_00645d00 * 0x606 + _f.local_18 + DAT_00638ba8 + 0x5e);
                    }
                }
            }
            _f.local_8 = FUN_0044ff50(_f.local_c * 5 + 0x32);
            FUN_00516750(*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x24));
            _f.local_18 = 0;
            _f.local_10 = _f.local_14;
            for (; _f.local_18 < 4; _f.local_10++, _f.local_18++, _f.local_8++) {
                sprintf((int)(DAT_00690a10 + _f.local_10 * 0x32), (int)DAT_0071c658, *(unsigned char *)(DAT_00645d00 * 0x606 + _f.local_18 + DAT_00638ba8 + 0x5e));
                if (*(unsigned char *)(DAT_00645d00 * 0x606 + _f.local_18 + DAT_00638ba8 + 0x5e) == 0xff) {
                    FUN_00450010(_f.local_10);
                    FUN_00450270(_f.local_8, 0);
                    FUN_00451620(_f.local_8, 0);
                }
                else {
                    FUN_00450010(_f.local_8);
                    FUN_00450270(_f.local_10, 0);
                }
            }
            FUN_0044d6a0(*(int *)(DAT_00692f74 + (_f.local_14 << 6)), *(int *)(DAT_00692f78 + (_f.local_14 << 6)), 0x87, 0x14);
            FUN_004f7d80(0, DAT_006e932c);
            if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                FUN_00532960(0, DAT_00645d00, 0xb, DAT_00645d00, 0);
            }
            if (DAT_0067db2b != 0) {
                FUN_004875a0();
            }
            break;
        case 0x3c:
        case 0x3d:
        case 0x3e:
        case 0x3f:
        case 0x40:
        case 0x41:
        case 0x50:
            _f.local_20 = 0;
            _f.local_10 = (_f.local_4 - 0x3c) / 2;
            _f.local_28 = ((short (*)[771])(DAT_00638ba8 + 0x6e))[((&DAT_00645d00)[0] + 0)][_f.local_10];
            _f.local_24 = (DAT_006be730 - *(int *)(DAT_00692f74 + (DAT_00717610 << 6))) - 2;
            if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                FUN_00532960(0, DAT_00645d00, _f.local_10 + 1, _f.local_24, 0);
            }
            FUN_00511840(_f.local_10, _f.local_24);
            if (_f.local_28 != _f.local_24) {
                FUN_0052c5d0(1, 1);
            }
            break;
        }
    }
    switch (_f.local_4) {
    case 2:
        FUN_00487760();
        LoadStringA(DAT_006f7348, 0x1bf0, (int)DAT_006e8a00, 0xff);
        _f.local_2c = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1bef, (int)DAT_006dace0, 0xff);
        _f.local_30 = (int)DAT_006dace0;
        if (FUN_0044d760(DAT_006e932c, _f.local_30, _f.local_2c, 1) == 1) {
            FUN_0050bf00();
        }
        else {
            FUN_004875a0();
        }
        break;
    case 1:
        FUN_00532960(0, 0, 0xe, 0, 0);
        DAT_0067d9d6 = 0;
        DAT_0054df34 = 0;
        DAT_0067d9d6 = 0;
        FUN_00480420();
        FUN_004875a0();
        if (DAT_0057b2ee != 0) {
            FUN_00523150();
        }
        break;
    case 3:
        FUN_0052e550(0xe, 0xa, 1);
        break;
    case 5:
        FUN_0052e910();
        break;
    case 0x21:
        DAT_0069c994 = 9;
        FUN_00532820();
        break;
    case 0x1f:
        if (DAT_00645fc6 < 2) {
            LoadStringA(DAT_006f7348, 0x2303, (int)DAT_006e8a00, 0xff);
            _f.local_34 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2302, (int)DAT_006dace0, 0xff);
            _f.local_38 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_38, _f.local_34, 0);
        }
        else {
            DAT_0069c994 = 1;
            FUN_00532820();
        }
        break;
    case 0x20:
        if (DAT_00645fc6 < 2) {
            LoadStringA(DAT_006f7348, 0x2303, (int)DAT_006e8a00, 0xff);
            _f.local_3c = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2302, (int)DAT_006dace0, 0xff);
            _f.local_40 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_40, _f.local_3c, 0);
        }
        else {
            DAT_0069c994 = 0;
            FUN_00532820();
        }
        break;
    case 0x22:
        DAT_00645d02 = 1;
        DAT_0069c994 = 2;
        FUN_00532820();
        break;
    case 0x23:
        DAT_0069c994 = 3;
        FUN_00532820();
        break;
    case 0x24:
        FUN_00525ac0();
        break;
    case 0x25:
        FUN_0052e550(0xb, -1, -1);
        break;
    }
    if (DAT_00717610 == -2) {
        FUN_00487760();
    }
}
