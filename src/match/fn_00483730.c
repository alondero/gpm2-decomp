// MATCH: exact
// Oracle function at virtual address 0x00483730.

extern char DAT_0050beb0[];
extern int DAT_0054df34;
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_005caf60;
extern char DAT_005caf64;
extern int DAT_0061b23c;
extern int DAT_0061b258;
extern int DAT_00638ba8;
extern char DAT_00638bb0[];
extern short DAT_00638cf0;
extern int DAT_00638cf4;
extern short DAT_00645d00;
extern short DAT_00645d02;
extern short DAT_00645fc6;
extern unsigned char DAT_0064604e;
extern unsigned char DAT_00661100;
extern short DAT_0066d264;
extern short DAT_0066d26a;
extern int DAT_0066d3b8;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern char DAT_0067db2b;
extern short DAT_0067db2c;
extern char DAT_006811a0[];
extern int DAT_0068ec62;
extern char DAT_0068ec6e[];
extern int DAT_00690a00;
extern char DAT_00690a10[];
extern char DAT_00692f74[];
extern char DAT_00692f9c[];
extern int DAT_0069c994;
extern int DAT_006be730;
extern char DAT_006dace0[];
extern char DAT_006e574c[];
extern char DAT_006e8a00[];
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_0071508c;
extern int DAT_00715090;
extern int DAT_00717610;
extern short DAT_00718778;
extern char DAT_00718868[];
extern int FUN_00403510();
extern int FUN_0044d760();
extern int FUN_00481050();
extern int FUN_00481810();
extern int FUN_004823f0();
extern int FUN_00482840();
extern int FUN_00484bc0();
extern int FUN_00484d80();
extern int FUN_004875a0();
extern int FUN_004875c0();
extern int FUN_00487760();
extern int FUN_0048a030();
extern int FUN_00494590();
extern int FUN_004a1850();
extern int FUN_004a1d00();
extern int FUN_004a1eb0();
extern int FUN_004a2050();
extern int FUN_004a2340();
extern int FUN_004a83c0();
extern int FUN_004b3930();
extern int FUN_004b3970();
extern int FUN_004f4b30();
extern int FUN_004f4b70();
extern int FUN_004f5770();
extern int FUN_004f5890();
extern int FUN_004f58c0();
extern int FUN_004f6310();
extern int FUN_004f6880();
extern int FUN_004f7480();
extern int FUN_004f7650();
extern int FUN_004f7d80();
extern int FUN_004f86d0();
extern int FUN_004f8830();
extern int FUN_00506c40();
extern int FUN_0050bf00();
extern int FUN_0050c600();
extern int FUN_00511840();
extern int FUN_00511b00();
extern int FUN_00511e20();
extern int FUN_00512650();
extern int FUN_00513120();
extern int FUN_005131c0();
extern int FUN_00516750();
extern int FUN_0051dfa0();
extern int FUN_0051e1a0();
extern int FUN_0051ef20();
extern int FUN_00524740();
extern int FUN_0052bcb0();
extern int FUN_0052f410();
extern int FUN_00532820();
extern int FUN_00532960();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int sprintf();

void FUN_00483730(void)
{
#pragma pack(push, 1)
    struct {
        int local_c8;
        int local_c4;
        int local_c0;
        int local_bc;
        int local_b8;
        int local_b4;
        int local_b0;
        int local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        int local_98;
        char local_94[100];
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

    _f.local_10 = 0;
    if (DAT_00717610 >= 0) {
        _f.local_4 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
    }
    switch (_f.local_4) {
    case 0x46:
        DAT_0064604e++;
        if (DAT_0064604e == 3) {
            DAT_0064604e = 0;
        }
        FUN_00481810(1);
        break;
    case 0x30:
        DAT_0069c994 = 9;
        FUN_00532820();
        break;
    case 1:
        if ((DAT_0066e508 & 8) != 0 && *(short *)(DAT_00638ba8 + 0x1a) > 0 && (DAT_0066e508 & 0x80) != 0) {
            _f.local_14 = 0x82;
            for (_f.local_c = 0; DAT_0066d26a > _f.local_c; _f.local_c++) {
                *(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 4) = *(short *)(DAT_00638bb0 + _f.local_14 * 2);
                _f.local_14++;
                *(short *)(_f.local_c * 0x606 + DAT_00638ba8) = *(short *)(DAT_00638bb0 + _f.local_14 * 2);
                _f.local_14++;
                *(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 2) = *(short *)(DAT_00638bb0 + _f.local_14 * 2);
                _f.local_14++;
                *(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 0xa) = *(short *)(DAT_00638bb0 + _f.local_14 * 2);
                _f.local_14++;
                *(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x66) = *(short *)(DAT_00638bb0 + _f.local_14 * 2);
                _f.local_14++;
                *(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x62) = *(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x66);
            }
            *(short *)(DAT_00638ba8 + 0xc26) = 0;
            *(short *)(DAT_00638ba8 + 0x620) = *(short *)(DAT_00638ba8 + 0xc26);
            *(short *)(DAT_00638ba8 + 0x1a) = *(short *)(DAT_00638ba8 + 0x620);
            *(short *)(DAT_00638ba8 + 0xc26) = 0;
            *(short *)(DAT_00638ba8 + 0x620) = *(short *)(DAT_00638ba8 + 0xc26);
            *(short *)(DAT_00638ba8 + 0x1a) = *(short *)(DAT_00638ba8 + 0x620);
            DAT_0066e508 = DAT_0066e508 & 0xff7f;
            FUN_0048a030();
            FUN_004a1850();
        }
        if ((DAT_0066e508 & 0x200) == 0) {
            DAT_0066e508 = DAT_0066e508 | 0x200;
        }
        FUN_004875c0();
        break;
    case 4:
        break;
    case 5:
        if (DAT_0057b2ee != 0) {
            break;
        }
        FUN_004a1eb0();
    case 6:
        if (_f.local_4 == 6) {
            FUN_004a1d00();
            if (DAT_0057b2ee != 0) {
                FUN_00532960(0, DAT_00645d00, 0xf, DAT_0057b2e6, 0);
            }
        }
        FUN_00484bc0(DAT_00645d00);
        FUN_004f7d80(0, DAT_006e932c);
        FUN_00482840(0xffff, 1);
        FUN_004a1850();
        FUN_00512650((int)DAT_00718868);
        if ((DAT_0066e508 & 0x100) == 0 && DAT_0066dc37 == 5) {
            FUN_00494590(0, 1);
        }
        break;
    case 7:
        if (DAT_0057b2ee != 0) {
        }
        DAT_00661100 = (DAT_006be730 - *(int *)(DAT_00692f74 + (DAT_00717610 << 6))) + 2;
        DAT_00661100 = DAT_00661100 > 8 ? DAT_00661100 : 8;
        FUN_00482840(0x20, 1);
        if (DAT_0057b2ee != 0 && !((_f.local_98 = DAT_006e8ef0 == 0xa ? DAT_0071508c & 4 : DAT_00690a00 & 4) != 0)) {
            _f.local_20 = 0;
            _f.local_1c = 0x6d;
            _f.local_18 = DAT_00661100;
            FUN_00506c40(0x33, 0, 0xfe, 0, (int)&_f.local_20, 0xc);
        }
        break;
    case 0xa:
    case 0xb:
    case 0xc:
    case 0x10:
        switch (_f.local_4) {
        case 0xa:
            if (FUN_004f5890(5) != 0) {
                FUN_004f4b70(5);
            }
            else {
                FUN_004f7480();
            }
            break;
        case 0xb:
            if (FUN_004f5890(3) != 0) {
                FUN_004f4b70(3);
            }
            else {
                FUN_004f6880();
            }
            break;
        case 0xc:
            if (FUN_004f5890(6) != 0) {
                FUN_004f4b70(6);
            }
            else {
                FUN_004f7650();
            }
            break;
        case 0x10:
            DAT_0066e508 = DAT_0066e508 ^ 0x10;
            FUN_00494590(0, 1);
            FUN_004f5770(FUN_004f58c0(1));
            break;
        }
        FUN_004f86d0(0);
        FUN_004823f0(0, 1);
        FUN_00482840(2, 1);
        FUN_004f8830();
        break;
    case 0xe:
        FUN_00524740();
        break;
    case 0x7c:
        FUN_004a83c0();
        break;
    case 0x1d:
        if ((DAT_0066e508 & 0x100) != 0) {
            FUN_00487760();
            DAT_0066d3b8 = 1;
            DAT_00638cf4 = 0;
            FUN_004b3930();
            DAT_0061b23c = 1;
        }
        else {
            FUN_004875c0();
            if (DAT_005caf64 == 1) {
                DAT_0061b23c = 0;
                DAT_0061b258 = 0;
                DAT_005caf60 = 0;
                FUN_004b3970();
            }
        }
        FUN_004823f0(0, 1);
        break;
    case 0x15:
        DAT_00661100 = DAT_00661100 - 3 > 5 ? DAT_00661100 - 3 : 5;
        FUN_00482840(0x20, 1);
        break;
    case 0x16:
        FUN_00487760();
        LoadStringA(DAT_006f7348, 0x1bf0, (int)DAT_006e8a00, 0xff);
        _f.local_9c = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1bef, (int)DAT_006dace0, 0xff);
        _f.local_a0 = (int)DAT_006dace0;
        if (FUN_0044d760(DAT_006e932c, _f.local_a0, _f.local_9c, 1) == 1) {
            FUN_004f4b30();
            if (DAT_0066dc37 == 2) {
                FUN_0050c600();
                return;
            }
            else {
                if (DAT_0066dc37 == 5) {
                }
            }
            if (DAT_0066dc37 >= 5 || (DAT_0066e508 & 8) != 0) {
                FUN_0050bf00();
            }
            else {
                FUN_004a2050((int)DAT_0050beb0, 0);
            }
        }
        else {
            if ((DAT_0066e508 & 0x200) != 0 || DAT_0066dc37 == 5) {
                FUN_004875a0();
            }
        }
        break;
    case 0x17:
        DAT_00661100 = DAT_00661100 + 3 < 0x44 ? DAT_00661100 + 3 : 0x44;
        FUN_00482840(0x20, 1);
        break;
    case 0x1a:
        DAT_0054df34 = 1;
        FUN_0052bcb0();
        break;
    case 0x1b:
        if (FUN_004f5890(1) != 0) {
            DAT_0066d264 = 0;
            FUN_004f4b70(1);
        }
        else {
            FUN_004f6310();
            DAT_0066d264 = 1;
            FUN_00481050();
        }
        FUN_004f86d0(0);
        FUN_004823f0(0, 1);
        FUN_004f8830();
        if (DAT_0057b2ee != 0 && DAT_0066d264 != 0) {
        }
        break;
    case 0x21:
        FUN_0052f410();
        break;
    case 0x1f:
        FUN_00511e20();
        break;
    case 0x23:
        FUN_0051dfa0();
        break;
    case 0x26:
    case 0x27:
    case 0x28:
        if (DAT_00645d00 >= 0 && FUN_0051ef20(DAT_00645d00) != 0) {
            _f.local_24 = 0;
            _f.local_2c = *(short *)(DAT_00645d00 * 0x606 + (_f.local_4 - 0x26) * 2 + DAT_00638ba8 + 0x6e);
            _f.local_28 = (DAT_006be730 - *(int *)(DAT_00692f74 + (DAT_00717610 << 6))) - 2;
            FUN_00511840(_f.local_4 - 0x26, _f.local_28);
            if (_f.local_2c != _f.local_28) {
                if (_f.local_2c > _f.local_28) {
                    _f.local_24 = 1;
                }
                FUN_00513120(_f.local_4 - 0x26, _f.local_24);
                FUN_00482840(1, 1);
                if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                    FUN_00532960(0, DAT_00645d00, _f.local_4 - 0x25, _f.local_28, 0);
                }
            }
        }
        break;
    case 0x29:
    case 0x2a:
        if (DAT_00645fc6 < 2) {
            FUN_00487760();
            LoadStringA(DAT_006f7348, 0x2303, (int)DAT_006e8a00, 0xff);
            _f.local_a4 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2302, (int)DAT_006dace0, 0xff);
            _f.local_a8 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_a8, _f.local_a4, 0);
            if (DAT_0066dc37 == 5 && DAT_0067db2b == 0) {
                break;
            }
            FUN_004875a0();
            break;
        }
    case 0x2b:
    case 0x2c:
        FUN_00487760();
        if (DAT_006e8ef0 == 0xa) {
            _f.local_ac = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_ac = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        DAT_0069c994 = _f.local_ac - 0x29;
        DAT_00645d02 = 1;
        FUN_00532820();
        break;
    case 0x36:
        if (DAT_0057b2ee != 0) {
            DAT_0069c994 = 7;
            FUN_00532820();
        }
        else {
            FUN_00484d80();
        }
        break;
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3a:
        _f.local_10 = DAT_00717610 - (_f.local_4 - 0x37);
        *(char *)((int)((unsigned int)_f.local_4 - 0x37) + DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x5e) = atoi((int)(DAT_00690a10 + DAT_00717610 * 0x32));
        if (DAT_0067db2b != 0) {
            FUN_004875a0();
        }
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
        if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x82 || *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) >= 8) {
            return;
        }
        if (_f.local_4 >= 0x50) {
            _f.local_c = _f.local_4 - 0x50;
            _f.local_10 = DAT_00717610 - _f.local_c;
            if (*(unsigned char *)(DAT_00645d00 * 0x606 + _f.local_c + DAT_00638ba8 + 0x5e) == 0xff && (_f.local_c == 0 || *(unsigned char *)(DAT_00645d00 * 0x606 + (int)((unsigned int)_f.local_c - 1) + DAT_00638ba8 + 0x5e) != 0xff)) {
                if (_f.local_c == 0) {
                    _f.local_30 = *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x21) + 0xa;
                }
                else {
                    _f.local_30 = *(unsigned char *)(DAT_00645d00 * 0x606 + (int)((unsigned int)_f.local_c - 1) + DAT_00638ba8 + 0x5e) + 0xa;
                }
                if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x1e) < _f.local_30) {
                    _f.local_30 = *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x1e);
                }
                *(char *)(DAT_00645d00 * 0x606 + _f.local_c + DAT_00638ba8 + 0x5e) = (char)_f.local_30;
            }
        }
        FUN_004f86d0(0);
        FUN_00516750(*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x24));
        FUN_00484bc0(DAT_00645d00);
        FUN_00482840(0x80, 1);
        FUN_004f7d80(0, DAT_006e932c);
        FUN_004f8830();
        if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
            FUN_00532960(0, DAT_00645d00, 0xb, 0, 0);
        }
        break;
    case 0x7d:
        for (_f.local_8 = 0; ((&DAT_0068ec62)[0] + 0) > _f.local_8; _f.local_8++) {
            *(short *)(DAT_0068ec6e + _f.local_8 * 0xe) >>= 1;
        }
        sprintf((int)_f.local_94, "tracks\\file%d.trd", DAT_00718778);
        FUN_00403510((int)_f.local_94, (int)DAT_006811a0, 0xf63e);
        break;
    case 0x7b:
        FUN_004a2340();
        break;
    }
    switch (_f.local_4) {
    case 0x19:
    case 0x1c:
        if (*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) >= 8) {
            LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006e8a00, 0xff);
            _f.local_b0 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2407, (int)DAT_006dace0, 0xff);
            _f.local_b4 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_b4, _f.local_b0, 0);
            return;
        }
    case 0x2d:
    case 0x2e:
    case 0x2f:
        if (_f.local_4 == 0x2d && *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x87) {
            break;
        }
        switch (_f.local_4) {
        case 0x1c:
            DAT_00645d02 = 1;
            FUN_0051e1a0();
            break;
        case 0x19:
            if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x87) {
                break;
            }
            if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x82) {
                break;
            }
            if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x8e) {
                break;
            }
            if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x86 || *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x8d) {
                if (DAT_0057b2ee != 0) {
                    FUN_00532960(0, DAT_00645d00, 0xa, 0, 0);
                }
                else {
                    FUN_005131c0(DAT_00638cf0, DAT_0067db2c, 1);
                }
            }
            else {
                if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x78) == 1) {
                    *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x78) = 0;
                    FUN_00511b00(8);
                    if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                        FUN_00532960(0, DAT_00645d00, 5, *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x78), 0);
                    }
                }
                else {
                    if (*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x21) == *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x1e)) {
                        if ((DAT_0066e508 & 8) != 0) {
                            LoadStringA(DAT_006f7348, 0x1bf2, (int)DAT_006e8a00, 0xff);
                            _f.local_b8 = (int)DAT_006e8a00;
                            LoadStringA(DAT_006f7348, 0x1bf1, (int)DAT_006dace0, 0xff);
                            _f.local_bc = (int)DAT_006dace0;
                            FUN_0044d760(DAT_006e932c, _f.local_bc, _f.local_b8, 0x30);
                        }
                        else {
                            LoadStringA(DAT_006f7348, 0x1bf4, (int)DAT_006e8a00, 0xff);
                            _f.local_c0 = (int)DAT_006e8a00;
                            LoadStringA(DAT_006f7348, 0x1bf3, (int)DAT_006dace0, 0xff);
                            _f.local_c4 = (int)DAT_006dace0;
                            FUN_0044d760(DAT_006e932c, _f.local_c4, _f.local_c0, 0x30);
                        }
                        break;
                    }
                    if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x78) == 0) {
                        *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x78) = 1;
                        FUN_00511b00(7);
                        if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                            FUN_00532960(0, DAT_00645d00, 5, *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x78), 0);
                        }
                    }
                }
            }
            break;
        case 0x2d:
        case 0x2e:
            FUN_00487760();
            if (DAT_006e8ef0 == 0xa) {
                _f.local_c8 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
            }
            else {
                _f.local_c8 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
            }
            DAT_0069c994 = _f.local_c8 - 0x29;
            DAT_00645d02 = 1;
            FUN_00532820();
            break;
        case 0x2f:
            FUN_00487760();
            DAT_0069c994 = 6;
            FUN_00532820();
            break;
        }
    }
    if (DAT_00717610 == -2) {
        FUN_00487760();
    }
}
