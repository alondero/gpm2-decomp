// MATCH: exact
// Oracle function at virtual address 0x0046b130.

extern char DAT_0046d3d0[];
extern int DAT_0057b294;
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00589fdc;
extern short DAT_00645d02;
extern int DAT_0066d1a4;
extern int DAT_00680f60;
extern int DAT_0068118c;
extern char DAT_006909d8;
extern int DAT_00690a00;
extern char DAT_00690a10[];
extern char DAT_00692f74[];
extern char DAT_00692f7c[];
extern char DAT_00692f9c[];
extern int DAT_006973c0;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069f136[];
extern char DAT_006b3d28;
extern char DAT_006b4780[];
extern char DAT_006b4796[];
extern char DAT_006b4798[];
extern char DAT_006b47aa[];
extern char DAT_006b47f2[];
extern char DAT_006b47f6[];
extern int DAT_006be730;
extern int DAT_006be734;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e574c[];
extern char DAT_006e8a00[];
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern double DAT_00714078;
extern double DAT_007140a0;
extern double DAT_007140a8;
extern double DAT_007140b0;
extern int DAT_0071508c;
extern int DAT_00715090;
extern int DAT_00715094;
extern int DAT_00717610;
extern char DAT_00717c78[];
extern char DAT_00717c7c[];
extern char DAT_00717c80[];
extern char DAT_00717c84[];
extern char DAT_00717c88[];
extern char DAT_00717c8c[];
extern char DAT_00717c90[];
extern int FUN_00409dc0();
extern int FUN_0040b0a0();
extern int FUN_0040b590();
extern int FUN_004417d0();
extern int FUN_00448b50();
extern int FUN_0044d760();
extern int FUN_0044ea90();
extern int FUN_0044eb90();
extern int FUN_0044ff50();
extern int FUN_00450620();
extern int FUN_00450770();
extern int FUN_00450ad0();
extern int FUN_004555a0();
extern int FUN_00455c60();
extern int FUN_00455db0();
extern int FUN_00455f10();
extern int FUN_00457b20();
extern int FUN_00457ed0();
extern int FUN_00459df0();
extern int FUN_0045a1d0();
extern int FUN_0045d3f0();
extern int FUN_0045f220();
extern int FUN_00464f30();
extern int FUN_00465780();
extern int FUN_00467da0();
extern int FUN_0046aad0();
extern int FUN_0046af70();
extern int FUN_0046afe0();
extern int FUN_0046d020();
extern int FUN_0046d070();
extern int FUN_0046ec70();
extern int FUN_0046edc0();
extern int FUN_0046f080();
extern int FUN_0046f100();
extern int FUN_0046f160();
extern int FUN_00477b50();
extern int FUN_004ac150();
extern int FUN_004c1760();
extern int FUN_004c17b0();
extern int FUN_004f9f00();
extern int FUN_005135d0();
extern int FUN_00518c80();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int abs();
extern double atan2();
extern int atoi();
extern int sprintf();

void FUN_0046b130(void)
{
#pragma pack(push, 1)
    struct {
        int local_b0;
        int local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        int local_98;
        int local_94;
        int local_90;
        char local_8c[4];
        int local_88;
        char local_84[4];
        int local_80;
        char local_7c[4];
        int local_78;
        int local_74;
        int local_70;
        char local_6c[4];
        int local_68;
        char local_64[4];
        int local_60;
        char local_5c[4];
        int local_58;
        int local_54;
        int local_50;
        int local_4c;
        int local_48;
        int local_44;
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        short local_20;
        char pad_1[2];
        int local_1c;
        short local_18;
        char pad_2[2];
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_14 = 0;
    if (DAT_006e8ef0 == 0xa) {
        _f.local_c = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
    }
    else {
        _f.local_c = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
    }
    _f.local_8 = 0;
    switch (DAT_00717610) {
    case -1:
        break;
    case 0:
        if (DAT_00645d02 != 5 && DAT_00645d02 != 7) {
            FUN_00409dc0(0);
        }
        return;
    case 1:
        if (DAT_00645d02 == 0) {
            FUN_0040b0a0();
        }
        else {
            if (DAT_00645d02 == 5) {
                if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                    DAT_0057b294 = 0;
                }
                FUN_005135d0(DAT_006dc7e0, DAT_0069c998, 0);
            }
            else {
                if (DAT_00645d02 == 7) {
                    if (DAT_00589fdc != 0) {
                        FUN_004f9f00();
                    }
                    else {
                        FUN_00467da0();
                    }
                }
                else {
                    if (DAT_00645d02 == 6) {
                        FUN_00477b50();
                    }
                }
            }
        }
        return;
    case 2:
        FUN_004ac150(0x100, (int)DAT_00717c78);
        return;
    case 3:
        if (DAT_00645d02 == 6) {
            FUN_0045f220();
        }
        else {
            if (FUN_004ac150(0x200, (int)DAT_00717c7c) == 0) {
                FUN_0046aad0();
                FUN_0044ea90(0);
                if (DAT_0057b2ee != 0) {
                    FUN_0046d070(0xfe, DAT_006dc7e0, DAT_0069c998);
                }
            }
        }
        return;
    case 4:
        if (FUN_00459df0(DAT_0069c998) != 0) {
            FUN_0046aad0();
            FUN_0044ea90(0);
        }
        return;
    case 5:
        FUN_0045f220();
        return;
    case 6:
        DAT_0066d1a4 = 1;
        if ((unsigned char)FUN_0040b590(DAT_006dc7e0, 3) != 0) {
            FUN_00518c80();
        }
        return;
    case 7:
        DAT_006909d8 = 1;
        FUN_0045d3f0();
        return;
    case 8:
        if (FUN_004417d0(DAT_006dc7e0, DAT_0069c998) != 0) {
            FUN_00465780(4);
        }
        else {
            LoadStringA(DAT_006f7348, 0x3b6b, (int)DAT_006e8a00, 0xff);
            _f.local_2c = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x3b6c, (int)DAT_006dace0, 0xff);
            _f.local_30 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_30, _f.local_2c, 0);
        }
        return;
    default:
        FUN_00450ad0();
        break;
    }
    if (DAT_00645d02 == 6) {
        FUN_00450770();
        LoadStringA(DAT_006f7348, 0x1a05, (int)DAT_006e8a00, 0xff);
        _f.local_34 = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1a06, (int)DAT_006dace0, 0xff);
        _f.local_38 = (int)DAT_006dace0;
        FUN_0044d760(DAT_006e932c, _f.local_38, _f.local_34, 0);
    }
    else {
        DAT_006b3d28 = 1;
        FUN_0046ec70(DAT_006dc7e0, DAT_0069c998);
        switch (_f.local_c) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (DAT_006e8ef0 == 0xa) {
                _f.local_3c = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
            }
            else {
                _f.local_3c = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
            }
            if (_f.local_3c == 1 && *(short *)(DAT_006b47aa + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) < 7) {
                if (FUN_004c17b0(DAT_006dc7e0, 0x19) != 0) {
                    (*(short *)(DAT_006b47aa + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90))++;
                    if (*(short *)(DAT_006b47aa + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) == 7) {
                        FUN_00450770();
                    }
                    FUN_00455c60();
                    _f.local_14 = 1;
                }
                else {
                    FUN_00450770();
                }
            }
            else {
                if (DAT_006e8ef0 == 0xa) {
                    _f.local_40 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
                }
                else {
                    _f.local_40 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
                }
                if (_f.local_40 == 2 && *(short *)(DAT_006b47aa + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) > 4) {
                    if (FUN_004c17b0(DAT_006dc7e0, 0x19) != 0) {
                        (*(short *)(DAT_006b47aa + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90))--;
                        if (*(short *)(DAT_006b47aa + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) == 4) {
                            FUN_00450770();
                        }
                        FUN_00455c60();
                        _f.local_14 = 1;
                    }
                    else {
                        FUN_00450770();
                    }
                }
                else {
                    if (DAT_006e8ef0 == 0xa) {
                        _f.local_44 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
                    }
                    else {
                        _f.local_44 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
                    }
                    if (_f.local_44 == 3) {
                        if (!((_f.local_48 = DAT_006e8ef0 == 0xa ? DAT_0071508c & 1 : DAT_00690a00 & 1) != 0) || ((_f.local_4c = DAT_006e8ef0 == 0xa ? DAT_0071508c & 1 : DAT_00690a00 & 1) != 0 && FUN_004c1760(DAT_006dc7e0, 1) != 0)) {
                            FUN_00455f10(1);
                        }
                        else {
                            FUN_00450770();
                        }
                    }
                    else {
                        if (DAT_006e8ef0 == 0xa) {
                            _f.local_50 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
                        }
                        else {
                            _f.local_50 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
                        }
                        if (_f.local_50 == 4) {
                            _f.local_10 = atoi((int)(DAT_00690a10 + DAT_00717610 * 0x32));
                            _f.local_10 = (_f.local_10 < 7 ? _f.local_10 : 7) > 4 ? (_f.local_10 < 7 ? _f.local_10 : 7) : 4;
                            if (*(short *)(DAT_006b47aa + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) != _f.local_10 && FUN_004c17b0(DAT_006dc7e0, 0x19) != 0) {
                                *(short *)(DAT_006b47aa + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) = _f.local_10;
                                FUN_00455c60();
                            }
                            _f.local_14 = 1;
                        }
                    }
                }
            }
            if (_f.local_14 == 1) {
                _f.local_28 = 0;
                _f.local_24 = 0x69 / (*(short *)(DAT_006b47aa + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) - 1);
                FUN_00455db0(1);
                _f.local_28 = FUN_0044ff50(4);
                sprintf((int)(DAT_00690a10 + _f.local_28 * 0x32), (int)DAT_00717c80, *(short *)(DAT_006b47aa + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90));
                FUN_0044eb90(_f.local_28, 0);
                FUN_004555a0(0x56, 0x3a, 1);
                FUN_0046edc0(DAT_0069c994, DAT_0069c998, 1);
                if (DAT_0057b2ee != 0) {
                    FUN_0046f160(DAT_0069c994, DAT_0069c998);
                }
            }
            return;
        case 0xb:
        case 0xc:
        case 0xd:
        case 0xe:
            if (_f.local_c == 0xb && *(short *)(DAT_006b4796 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) < 0x5a) {
                if (FUN_004c17b0(DAT_006dc7e0, 1) != 0) {
                    (*(short *)(DAT_006b4796 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90))++;
                    _f.local_8 = 1;
                }
                else {
                    FUN_0044eb90(DAT_00717610, 0);
                    FUN_00450770();
                }
            }
            else {
                if (_f.local_c == 0xc && *(short *)(DAT_006b4796 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) > 0) {
                    if (FUN_004c17b0(DAT_006dc7e0, 1) != 0) {
                        (*(short *)(DAT_006b4796 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90))--;
                        _f.local_8 = 1;
                    }
                    else {
                        FUN_0044eb90(DAT_00717610, 0);
                        FUN_00450770();
                    }
                }
                else {
                    if (_f.local_c == 0xd && FUN_004c17b0(DAT_006dc7e0, 1) != 0) {
                        _f.local_10 = atoi((int)(DAT_00690a10 + DAT_00717610 * 0x32));
                        _f.local_10 = (_f.local_10 < 0x5a ? _f.local_10 : 0x5a) > 0 ? (_f.local_10 < 0x5a ? _f.local_10 : 0x5a) : 0;
                        *(short *)(DAT_006b4796 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) = _f.local_10;
                        _f.local_8 = 1;
                    }
                    else {
                        if (_f.local_c == 0xe) {
                            if (((_f.local_54 = DAT_006e8ef0 == 0xa ? DAT_0071508c & 1 : DAT_00690a00 & 1) != 0 && FUN_004c17b0(DAT_006dc7e0, 1) != 0) || *(int *)(DAT_0069f136 + DAT_0069c994 * 0xe78) != 0) {
                                if (atan2((double)(DAT_006be734 - 0xef), (double)(DAT_006be730 - 0xc3)) * DAT_007140b0 >= DAT_007140a8) {
                                    *(int *)_f.local_64 = 0;
                                    _f.local_60 = 0x40568000;
                                }
                                else {
                                    *(double *)_f.local_64 = atan2((double)(DAT_006be734 - 0xef), (double)(DAT_006be730 - 0xc3)) * DAT_007140b0;
                                }
                                if (*(double *)_f.local_64 > DAT_00714078) {
                                    if (atan2((double)(DAT_006be734 - 0xef), (double)(DAT_006be730 - 0xc3)) * DAT_007140b0 >= DAT_007140a8) {
                                        *(int *)_f.local_6c = 0;
                                        _f.local_68 = 0x40568000;
                                    }
                                    else {
                                        *(double *)_f.local_6c = atan2((double)(DAT_006be734 - 0xef), (double)(DAT_006be730 - 0xc3)) * DAT_007140b0;
                                    }
                                    _f.local_58 = _f.local_68;
                                    *(int *)_f.local_5c = *(int *)_f.local_6c;
                                }
                                else {
                                    *(int *)_f.local_5c = 0;
                                    _f.local_58 = 0;
                                }
                                *(short *)(DAT_006b4796 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) = (int)*(double *)_f.local_5c;
                                _f.local_8 = 1;
                            }
                            else {
                                FUN_00450770();
                            }
                        }
                    }
                }
            }
            if (_f.local_8 != 0) {
                FUN_00457ed0(4, 1);
                _f.local_10 = FUN_0044ff50(0xd);
                sprintf((int)(DAT_00690a10 + _f.local_10 * 0x32), (int)DAT_00717c84, *(short *)(DAT_006b4796 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90));
                FUN_0044eb90(_f.local_10, 0);
                FUN_004555a0(0x56, 0x3a, 1);
                FUN_0046edc0(DAT_0069c994, DAT_0069c998, 0);
                if (DAT_0057b2ee == 2 || ((_f.local_70 = DAT_006e8ef0 == 0xa ? DAT_00715094 == 4 : DAT_006973c0 == 4) != 0 && _f.local_c == 0xe)) {
                    FUN_0046f080(DAT_0069c994, DAT_0069c998);
                }
            }
            return;
        case 0x15:
        case 0x16:
        case 0x17:
            if (_f.local_c == 0x15 && *(short *)(DAT_006b4798 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) < 0x5a) {
                if (FUN_004c17b0(DAT_006dc7e0, 1) != 0) {
                    (*(short *)(DAT_006b4798 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90))++;
                    _f.local_8 = 1;
                }
                else {
                    FUN_0044eb90(DAT_00717610, 0);
                    FUN_00450770();
                }
            }
            else {
                if (_f.local_c == 0x16 && *(short *)(DAT_006b4798 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) > 0) {
                    if (FUN_004c17b0(DAT_006dc7e0, 1) != 0) {
                        (*(short *)(DAT_006b4798 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90))--;
                        _f.local_8 = 1;
                    }
                    else {
                        FUN_0044eb90(DAT_00717610, 0);
                        FUN_00450770();
                    }
                }
                else {
                    if (_f.local_c == 0x17 && FUN_004c17b0(DAT_006dc7e0, 1) != 0) {
                        _f.local_10 = atoi((int)(DAT_00690a10 + DAT_00717610 * 0x32));
                        _f.local_10 = (_f.local_10 < 0x5a ? _f.local_10 : 0x5a) > 0 ? (_f.local_10 < 0x5a ? _f.local_10 : 0x5a) : 0;
                        *(short *)(DAT_006b4798 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) = _f.local_10;
                        _f.local_8 = 1;
                    }
                }
            }
        case 0x18:
            if (_f.local_c == 0x18) {
                if (((_f.local_74 = DAT_006e8ef0 == 0xa ? DAT_0071508c & 1 : DAT_00690a00 & 1) != 0 && FUN_004c17b0(DAT_006dc7e0, 1) != 0) || *(int *)(DAT_0069f136 + DAT_0069c994 * 0xe78) != 0) {
                    if (atan2((double)(DAT_006be734 - 0xef), (double)(DAT_006be730 - 0x178)) * DAT_007140b0 >= DAT_007140a8) {
                        *(int *)_f.local_84 = 0;
                        _f.local_80 = 0x40568000;
                    }
                    else {
                        *(double *)_f.local_84 = atan2((double)(DAT_006be734 - 0xef), (double)(DAT_006be730 - 0x178)) * DAT_007140b0;
                    }
                    if (*(double *)_f.local_84 > DAT_00714078) {
                        if (atan2((double)(DAT_006be734 - 0xef), (double)(DAT_006be730 - 0x178)) * DAT_007140b0 >= DAT_007140a8) {
                            *(int *)_f.local_8c = 0;
                            _f.local_88 = 0x40568000;
                        }
                        else {
                            *(double *)_f.local_8c = atan2((double)(DAT_006be734 - 0xef), (double)(DAT_006be730 - 0x178)) * DAT_007140b0;
                        }
                        _f.local_78 = _f.local_88;
                        *(int *)_f.local_7c = *(int *)_f.local_8c;
                    }
                    else {
                        *(int *)_f.local_7c = 0;
                        _f.local_78 = 0;
                    }
                    *(short *)(DAT_006b4798 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) = (int)*(double *)_f.local_7c;
                    _f.local_8 = 1;
                }
                else {
                    FUN_00450770();
                }
            }
            if (_f.local_8 != 0) {
                FUN_00457ed0(4, 1);
                _f.local_10 = FUN_0044ff50(0x17);
                sprintf((int)(DAT_00690a10 + _f.local_10 * 0x32), (int)DAT_00717c88, *(short *)(DAT_006b4798 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90));
                FUN_0044eb90(_f.local_10, 0);
                FUN_004555a0(0x56, 0x3a, 1);
                FUN_0046edc0(DAT_0069c994, DAT_0069c998, 0);
                if (DAT_0057b2ee == 2 || ((_f.local_90 = DAT_006e8ef0 == 0xa ? DAT_00715094 == 4 : DAT_006973c0 == 4) != 0 && _f.local_c == 0x18)) {
                    FUN_0046f080(DAT_0069c994, DAT_0069c998);
                }
            }
            return;
        case 0x1e:
        case 0x1f:
        case 0x20:
            _f.local_4 = (int)(DAT_006b4780 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90 + 0x1a);
            _f.local_20 = *(short *)(_f.local_4);
            if (_f.local_c == 0x1e) {
                (*(short *)(_f.local_4))--;
                if (*(short *)(_f.local_4) < -0xb4) {
                    *(short *)(_f.local_4) = *(short *)(_f.local_4) + 0x168;
                }
            }
            else {
                if (_f.local_c == 0x1f) {
                    (*(short *)(_f.local_4))++;
                    if (*(short *)(_f.local_4) > 0xb4) {
                        *(short *)(_f.local_4) = *(short *)(_f.local_4) - 0x169;
                    }
                }
                else {
                    if (((_f.local_94 = DAT_006e8ef0 == 0xa ? DAT_0071508c & 1 : DAT_00690a00 & 1) != 0 && FUN_004c17b0(DAT_006dc7e0, 1) != 0) || *(int *)(DAT_0069f136 + DAT_0069c994 * 0xe78) != 0) {
                        *(short *)(_f.local_4) = (int)(atan2((double)(DAT_006be734 - 0x12d), (double)(DAT_006be730 - 0x1ed)) * DAT_007140a0);
                    }
                }
            }
            if (*(short *)(_f.local_4) > -0x69 && *(short *)(_f.local_4) < -0x46) {
                if (_f.local_20 < -0x69) {
                    *(short *)(_f.local_4) = 0xff97;
                }
                else {
                    if (_f.local_20 > -0x46) {
                        *(short *)(_f.local_4) = 0xffba;
                    }
                    else {
                        *(short *)(_f.local_4) = _f.local_20;
                    }
                }
            }
            FUN_00457b20(4, 1);
            FUN_004555a0(0x56, 0x3a, 1);
            FUN_0046edc0(DAT_0069c994, DAT_0069c998, 4);
            if (DAT_0057b2ee != 0 && (DAT_0057b2ee == 2 || ((_f.local_98 = DAT_006e8ef0 == 0xa ? DAT_00715094 == 4 : DAT_006973c0 == 4) != 0 && _f.local_c == 0x20))) {
                FUN_0046f100(DAT_0069c994, DAT_0069c998);
            }
            return;
        case 0x23:
        case 0x24:
        case 0x25:
            _f.local_1c = (int)(DAT_006b4780 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90 + 0x2c);
            _f.local_20 = *(short *)(_f.local_1c);
            if (_f.local_c == 0x23) {
                DAT_0068118c = DAT_006be730 - 8;
            }
            else {
                if (_f.local_c == 0x25 && _f.local_20 > 0) {
                    DAT_0068118c -= 3;
                }
                else {
                    if (_f.local_c == 0x24 && _f.local_20 < 0x80) {
                        DAT_0068118c += 3;
                    }
                }
            }
            DAT_0068118c = (DAT_0068118c < 0x214 ? DAT_0068118c : 0x214) > 0x1b ? (DAT_0068118c < 0x214 ? DAT_0068118c : 0x214) : 0x1b;
            _f.local_20 = (DAT_0068118c - 0x18 << 7) / 0x1fc;
            _f.local_20 = (_f.local_20 < 0x80 ? _f.local_20 : 0x80) > 0 ? (_f.local_20 < 0x80 ? _f.local_20 : 0x80) : 0;
            *(short *)(_f.local_1c) = _f.local_20;
            FUN_0046afe0(1);
            FUN_0046edc0(DAT_0069c994, DAT_0069c998, 3);
            if (DAT_0057b2ee != 0) {
                FUN_0046d070(0xfe, DAT_0069c994, DAT_0069c998);
            }
            return;
        case 0x28:
        case 0x29:
        case 0x2a:
            _f.local_8 = 0;
            if (_f.local_c == 0x28 && *(short *)(DAT_006b47f6 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) < 0x3e7) {
                if (FUN_004c17b0(DAT_006dc7e0, 5) != 0) {
                    (*(short *)(DAT_006b47f6 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90))++;
                    _f.local_8 = 1;
                }
                else {
                    FUN_0044eb90(DAT_00717610, 0);
                    FUN_00450770();
                }
            }
            else {
                if (_f.local_c == 0x29 && *(short *)(DAT_006b47f6 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) > 0) {
                    if (FUN_004c17b0(DAT_006dc7e0, 5) != 0) {
                        (*(short *)(DAT_006b47f6 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90))--;
                        _f.local_8 = 1;
                    }
                    else {
                        FUN_0044eb90(DAT_00717610, 0);
                        FUN_00450770();
                    }
                }
                else {
                    if (_f.local_c == 0x2a && *(short *)(DAT_006b47f6 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) != atoi((int)(DAT_00690a10 + DAT_00717610 * 0x32))) {
                        _f.local_10 = atoi((int)(DAT_00690a10 + DAT_00717610 * 0x32));
                        _f.local_18 = abs(_f.local_10 - *(short *)(DAT_006b47f6 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90));
                        if (FUN_004c17b0(DAT_006dc7e0, _f.local_18 * 5) != 0) {
                            _f.local_8 = 1;
                            *(short *)(DAT_006b47f6 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) = _f.local_10;
                        }
                        else {
                            sprintf((int)(DAT_00690a10 + DAT_00717610 * 0x32), (int)DAT_00717c8c, *(short *)(DAT_006b47f6 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90));
                            FUN_0044eb90(DAT_00717610, 0);
                        }
                    }
                }
            }
            if (_f.local_8 != 0) {
                _f.local_10 = FUN_0044ff50(0x2a);
                sprintf((int)(DAT_00690a10 + _f.local_10 * 0x32), (int)DAT_00717c90, *(short *)(DAT_006b47f6 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90));
                FUN_0044eb90(_f.local_10, 0);
                FUN_0045a1d0(DAT_0069c994, DAT_0069c998, 0x15b, 0x19b, 1);
                FUN_004555a0(0x56, 0x3a, 1);
                if (*(short *)(DAT_006b47f6 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) == 0) {
                    *(short *)(DAT_006b47f2 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) = FUN_0046d020(DAT_0069c994, DAT_0069c998);
                    FUN_0046aad0();
                    FUN_0046af70(1);
                    FUN_0046edc0(DAT_0069c994, DAT_0069c998, 2);
                }
                if (DAT_0057b2ee != 0) {
                    FUN_0046d070(0xfe, DAT_0069c994, DAT_0069c998);
                }
            }
            return;
        case 0x32:
        case 0x33:
        case 0x34:
            if (*(short *)(DAT_006b47f6 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) == 0) {
                FUN_00450620();
                FUN_0044eb90(DAT_00717610, 0);
                DAT_00717610 = 0x270f;
                LoadStringA(DAT_006f7348, 0x1ef2, (int)DAT_006e8a00, 0xff);
                _f.local_9c = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x852, (int)DAT_006dace0, 0xff);
                _f.local_a0 = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_a0, _f.local_9c, 0);
            }
            else {
                if (_f.local_c == 0x34) {
                    if (((_f.local_a4 = DAT_006e8ef0 == 0xa ? DAT_0071508c & 1 : DAT_00690a00 & 1) != 0 && FUN_004c17b0(DAT_006dc7e0, 5) != 0) || FUN_004c1760(DAT_006dc7e0, 0) != 0) {
                        DAT_00680f60 = DAT_006be734 - 6;
                    }
                }
                else {
                    if (FUN_004c17b0(DAT_006dc7e0, 5) != 0) {
                        if (_f.local_c == 0x32) {
                            DAT_00680f60--;
                        }
                        else {
                            if (_f.local_c == 0x33) {
                                DAT_00680f60++;
                            }
                        }
                    }
                    else {
                        FUN_0044eb90(DAT_00717610, 0);
                        FUN_00450770();
                    }
                }
                DAT_00680f60 = (DAT_00680f60 < 0x152 ? DAT_00680f60 : 0x152) > 0xce ? (DAT_00680f60 < 0x152 ? DAT_00680f60 : 0x152) : 0xce;
                *(short *)(DAT_006b47f2 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) = 0x152 - DAT_00680f60;
                FUN_0046af70(1);
                FUN_004555a0(0x56, 0x3a, 1);
                FUN_0046edc0(DAT_0069c994, DAT_0069c998, 2);
                if (DAT_0057b2ee != 0) {
                    FUN_0046d070(0xfe, DAT_0069c994, DAT_0069c998);
                }
            }
            return;
        case 0x3c:
            FUN_00464f30(2);
            return;
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
            if (FUN_004c1760(DAT_006dc7e0, 0xa) != 0) {
                _f.local_18 = *(int *)(DAT_00692f7c + (DAT_00717610 << 6));
                *(int *)(DAT_00692f7c + (DAT_00717610 << 6)) = *(int *)(DAT_00692f74 + (DAT_00717610 << 6)) + 0x5a;
                if (DAT_006e8ef0 == 0xa) {
                    _f.local_a8 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
                }
                else {
                    _f.local_a8 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
                }
                FUN_00448b50(DAT_00717610, _f.local_a8 - 0x36, (int)DAT_0046d3d0);
                *(int *)(DAT_00692f7c + (DAT_00717610 << 6)) = _f.local_18;
            }
            else {
                LoadStringA(DAT_006f7348, 0x1aff, (int)DAT_006e8a00, 0xff);
                _f.local_ac = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x1afe, (int)DAT_006dace0, 0xff);
                _f.local_b0 = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_b0, _f.local_ac, 0);
            }
            return;
        }
    }
}
