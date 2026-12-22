// MATCH: exact
// Oracle function at virtual address 0x00514fd0.

extern char DAT_00516bb0[];
extern int DAT_0054dfa4;
extern int DAT_0054e12c;
extern int DAT_0054e138;
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00589fdc;
extern char DAT_0058abc0[];
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern short DAT_00645d02;
extern unsigned char DAT_0066dc37;
extern int DAT_0067d828;
extern char DAT_0067db2b;
extern char DAT_00690a10[];
extern char DAT_00692f7c[];
extern char DAT_00692f90[];
extern char DAT_00692f94[];
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern int DAT_00717610;
extern char DAT_0071bfa8[];
extern char DAT_0071bfac[];
extern char DAT_0071bfb0[];
extern char DAT_0071bfb4[];
extern char DAT_0071bfb8[];
extern int FUN_00448b50();
extern int FUN_0044d760();
extern int FUN_0044d8a0();
extern int FUN_0044eb90();
extern int FUN_00450160();
extern int FUN_00450270();
extern int FUN_00450620();
extern int FUN_00453c40();
extern int FUN_00457140();
extern int FUN_00458c60();
extern int FUN_0046a170();
extern int FUN_004a1f20();
extern int FUN_00506c40();
extern int FUN_0050bb50();
extern int FUN_005135d0();
extern int FUN_005144a0();
extern int FUN_005146b0();
extern int FUN_00514a50();
extern int FUN_00514b30();
extern int FUN_00516460();
extern int FUN_00516750();
extern int FUN_00516bb0();
extern int FUN_00516ca0();
extern int FUN_00516d50();
extern int FUN_0051e1a0();
extern int FUN_00523150();
extern int FUN_00528bb0();
extern int FUN_0052fd50();
extern int FUN_0052ffd0();
extern int FUN_00530560();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int memcpy();
extern int sprintf();
extern int strcat();
extern int strcpy();

void FUN_00514fd0(void)
{
#pragma pack(push, 1)
    struct {
        int local_150;
        int local_14c;
        int local_148;
        int local_144;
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
        int local_e0;
        int local_dc;
        int local_d8;
        char local_d4[200];
        int local_c;
        char local_8[2];
        short local_6;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0;
    switch (DAT_00717610) {
    case 0:
        return;
    case 1:
        *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x510) = atoi((int)(DAT_00690a10 + 0x96)) - *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x7e);
        _f.local_dc = FUN_004a1f20(0, DAT_006dc7e0);
        if (*(unsigned char *)(*(unsigned char *)(_f.local_dc * 0x606 + DAT_00638ba8 + 0x511) * 3 + _f.local_dc * 0x606 + DAT_00638ba8 + 0x517) == 0) {
            LoadStringA(DAT_006f7348, 0x1cb6, (int)DAT_006e8a00, 0xff);
            _f.local_f8 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x92e, (int)DAT_006dace0, 0xff);
            _f.local_fc = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_fc, _f.local_f8, 0);
            return;
        }
        _f.local_dc = FUN_004a1f20(1, DAT_006dc7e0);
        if (*(unsigned char *)(*(unsigned char *)(_f.local_dc * 0x606 + DAT_00638ba8 + 0x511) * 3 + _f.local_dc * 0x606 + DAT_00638ba8 + 0x517) == 0) {
            LoadStringA(DAT_006f7348, 0x1cb6, (int)DAT_006e8a00, 0xff);
            _f.local_100 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x92e, (int)DAT_006dace0, 0xff);
            _f.local_104 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_104, _f.local_100, 0);
            return;
        }
        *(int *)_f.local_8 = FUN_0052fd50(*(short *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x22), *(unsigned char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x511) - DAT_0054dfa4 == 0 ? 0 : 1, *(unsigned char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x510));
        *(short *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x512) = *(short *)_f.local_8;
        if (DAT_0067d828 != 0) {
            *(short *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x512) = *(unsigned short *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x512) + (DAT_0054e12c * 0x64 & 0xffff);
        }
        *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x7e) = *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x7e) + *(unsigned char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x510);
        *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x510) = 0;
        FUN_00516750(DAT_0069c994);
    case 0x16:
        if (DAT_00717610 == 0x16) {
            memcpy(DAT_0069c99c * 0x606 + DAT_00638ba8, DAT_00713cf0 + 0x7bc0, 0x606);
        }
        LoadStringA(DAT_006f7348, 0x1cb7, (int)DAT_006dace0, 0xff);
        _f.local_108 = (int)DAT_006dace0;
        sprintf((int)_f.local_d4, _f.local_108, *(unsigned short *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x512) / 0x3e8, *(unsigned short *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x512) % 0x3e8 / 0x64);
        if (DAT_00717610 == 1 && DAT_0067db2b != 0 && DAT_0066dc37 == 5) {
            if (_f.local_6 != 0) {
                strcat((int)_f.local_d4, (int)DAT_0071bfa8);
                LoadStringA(DAT_006f7348, _f.local_6 + 0x92f, (int)DAT_006dace0, 0xff);
                _f.local_10c = (int)DAT_006dace0;
                strcat((int)_f.local_d4, _f.local_10c);
            }
            if (DAT_00717610 == 1) {
                FUN_0052ffd0(DAT_0069c99c, *(short *)_f.local_8);
            }
            LoadStringA(DAT_006f7348, 0x1cb8, (int)DAT_006dace0, 0xff);
            _f.local_110 = (int)DAT_006dace0;
            FUN_0044d8a0(DAT_006e932c, (int)_f.local_d4, _f.local_110, 0);
        }
        else {
            *(short *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x512) = 0;
        }
        *(short *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x64) = FUN_00530560(*(unsigned short *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x512));
        *(short *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x512) = 0;
        FUN_00528bb0(DAT_0069c99c);
        if (DAT_0057b2ee != 0 && DAT_0066dc37 == 5 && DAT_0057b2e6 != 0) {
            _f.local_f4 = DAT_00717610;
            _f.local_f0 = DAT_0069c99c;
            _f.local_ec = *(short *)_f.local_8;
            _f.local_e8 = *(unsigned char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x21);
            _f.local_e4 = *(short *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x64);
            _f.local_e0 = *(unsigned short *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x512);
            FUN_00506c40(0x74, 0, 0xfc, 0, (int)&_f.local_f4, 0x18);
        }
        if (DAT_0057b2ee != 0) {
            FUN_00523150();
        }
        FUN_00516460();
        return;
    case 2:
        *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x7e) = atoi((int)(DAT_00690a10 + 0x96));
        *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x510) = 0;
        FUN_00516750(DAT_0069c994);
        FUN_005135d0(DAT_0069c994, FUN_0050bb50(DAT_0069c994, DAT_0069c998), DAT_0069c998 == 0 ? 1 : 0);
        return;
    case 3:
    case 4:
    case 5:
        if (*(unsigned char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x514) >= 8) {
            LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006e8a00, 0xff);
            _f.local_114 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2407, (int)DAT_006dace0, 0xff);
            _f.local_118 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_118, _f.local_114, 0);
        }
        else {
            _f.local_c = atoi((int)(DAT_00690a10 + 0x96));
            if (DAT_00717610 == 4) {
                _f.local_c++;
            }
            else {
                if (DAT_00717610 == 5) {
                    if (DAT_0066dc37 != 5 || DAT_0067db2b == 0 || *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x7e) < _f.local_c) {
                        if (DAT_0066dc37 == 5 || _f.local_c != 0) {
                            _f.local_c--;
                        }
                    }
                    else {
                        FUN_0044eb90(DAT_00717610, 0);
                        FUN_00450620();
                        DAT_00717610 = 0x270f;
                        LoadStringA(DAT_006f7348, 0x1cb8, (int)DAT_006e8a00, 0xff);
                        _f.local_11c = (int)DAT_006e8a00;
                        LoadStringA(DAT_006f7348, 0x277d, (int)DAT_006dace0, 0xff);
                        _f.local_120 = (int)DAT_006dace0;
                        FUN_0044d760(DAT_006e932c, _f.local_120, _f.local_11c, 0);
                    }
                }
                else {
                    if (DAT_0066dc37 == 5 && DAT_0067db2b != 0 && *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x7e) > _f.local_c) {
                        LoadStringA(DAT_006f7348, 0x1cb8, (int)DAT_006e8a00, 0xff);
                        _f.local_124 = (int)DAT_006e8a00;
                        LoadStringA(DAT_006f7348, 0x277d, (int)DAT_006dace0, 0xff);
                        _f.local_128 = (int)DAT_006dace0;
                        FUN_0044d760(DAT_006e932c, _f.local_128, _f.local_124, 0);
                        _f.local_c = *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x7e);
                        sprintf((int)(DAT_00690a10 + DAT_00717610 * 0x32), (int)DAT_0071bfac, _f.local_c);
                        strcpy((int)(DAT_0058abc0 + DAT_00717610 * 0x32 + 0x300e), (int)(DAT_00690a10 + DAT_00717610 * 0x32));
                        FUN_0044eb90(DAT_00717610, 0);
                    }
                }
            }
            _f.local_c = *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x7f) < _f.local_c ? *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x7f) : _f.local_c;
            sprintf((int)(DAT_00690a10 + 0x96), (int)DAT_0071bfb0, _f.local_c);
            FUN_0044eb90(3, 0);
        }
        return;
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xa:
    case 0xb:
    case 0xc:
    case 0xd:
        if (*(unsigned char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x514) >= 8) {
            LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006e8a00, 0xff);
            _f.local_12c = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2407, (int)DAT_006dace0, 0xff);
            _f.local_130 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_130, _f.local_12c, 0);
        }
        else {
            if (DAT_00717610 == 0xd) {
                *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x52c) = 6;
                *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x52d) = 0;
                *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x52e) = 0x64;
                FUN_00516ca0(DAT_0069c99c);
            }
            if ((*(unsigned char *)((DAT_00717610 - 6) * 3 + DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x517) == 0 || *(char *)((DAT_00717610 - 6) * 3 + DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x519) == 0x64) && DAT_00717610 != 0xd) {
                DAT_0054e138 = DAT_00717610 - 6;
                FUN_00516bb0(2, 0xe);
                goto LAB_00515cd1;
                DAT_0054e138 = DAT_00717610 - 6;
                _f.local_dc = *(int *)(DAT_00692f7c + (DAT_00717610 << 6));
                *(int *)(DAT_00692f7c + (DAT_00717610 << 6)) = 0x104;
                FUN_00448b50(DAT_00717610, 0xe, (int)DAT_00516bb0);
                *(int *)(DAT_00692f7c + (DAT_00717610 << 6)) = _f.local_dc;
            LAB_00515cd1:
                ;
            }
            else {
                *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x511) = DAT_00717610 - 6;
                FUN_00516ca0(DAT_0069c99c);
                FUN_00514b30(1);
                FUN_005146b0(1);
            }
        }
        return;
    case 0x17:
        FUN_00516d50();
        return;
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
        if (*(unsigned char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x514) >= 8) {
            LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006e8a00, 0xff);
            _f.local_134 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2407, (int)DAT_006dace0, 0xff);
            _f.local_138 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_138, _f.local_134, 0);
        }
        else {
            DAT_00645d02 = 5;
            DAT_006dc7e0 = DAT_0069c994;
            *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x7e) = atoi((int)(DAT_00690a10 + 0x96));
            *(char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x510) = 0;
            FUN_00516750(DAT_0069c994);
            switch (DAT_00717610) {
            case 0x18:
                FUN_00453c40();
                break;
            case 0x19:
                FUN_00457140();
                break;
            case 0x1b:
                DAT_00589fdc = 0;
                FUN_0046a170();
                break;
            case 0x1a:
                FUN_00458c60();
                break;
            }
        }
        return;
    case 0x1c:
        if (*(unsigned char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x514) >= 8) {
            LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006e8a00, 0xff);
            _f.local_13c = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2407, (int)DAT_006dace0, 0xff);
            _f.local_140 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_140, _f.local_13c, 0);
        }
        else {
            DAT_00645d02 = 5;
            DAT_00645d00 = DAT_0069c99c;
            FUN_0051e1a0();
        }
        return;
    default:
        if (*(unsigned char *)(DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x514) >= 8) {
            LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006e8a00, 0xff);
            _f.local_144 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2407, (int)DAT_006dace0, 0xff);
            _f.local_148 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_148, _f.local_144, 0);
        }
        else {
            if (DAT_00717610 != -1) {
                if ((DAT_00717610 & 1) != 0) {
                    *(char *)((DAT_00717610 - 0xf >> 1) + DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x5e) = atoi((int)(DAT_00690a10 + DAT_00717610 * 0x32));
                }
                else {
                    _f.local_d8 = (DAT_00717610 - 0xe >> 1) + DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x5e;
                    if (*(unsigned char *)(_f.local_d8) == 0xff) {
                        if (DAT_00717610 < 0x10 || *(unsigned char *)((DAT_00717610 - 0x10 >> 1) + DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x5e) != 0xff) {
                            *(char *)(_f.local_d8) = (DAT_00717610 - 0xe >> 1) * 0xa + 0xa;
                            if (*(unsigned char *)((DAT_00717610 - 0x10 >> 1) + DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x5e) > *(unsigned char *)(_f.local_d8)) {
                                *(char *)(_f.local_d8) = *(unsigned char *)((DAT_00717610 - 0x10 >> 1) + DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x5e) + 1;
                            }
                            sprintf((int)(DAT_00690a10 + (DAT_00717610 + 1) * 0x32), (int)DAT_0071bfb4, *(unsigned char *)(_f.local_d8));
                            *(int *)(DAT_00692f90 + (DAT_00717610 << 6)) = 0xc;
                            *(int *)(DAT_00692f94 + (DAT_00717610 << 6)) = 0xd;
                            FUN_0044eb90(DAT_00717610, 0);
                        }
                        else {
                            LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006e8a00, 0xff);
                            _f.local_14c = (int)DAT_006e8a00;
                            LoadStringA(DAT_006f7348, 0x25ed, (int)DAT_006dace0, 0xff);
                            _f.local_150 = (int)DAT_006dace0;
                            FUN_0044d760(DAT_006e932c, _f.local_150, _f.local_14c, 0);
                        }
                    }
                    else {
                        if (DAT_00717610 > 0x12 || *(unsigned char *)((DAT_00717610 - 0xc >> 1) + DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x5e) == 0xff) {
                            *(char *)(_f.local_d8) = 0xff;
                            *(int *)(DAT_00692f90 + (DAT_00717610 << 6)) = 0xa;
                            *(int *)(DAT_00692f94 + (DAT_00717610 << 6)) = 0xb;
                            FUN_0044eb90(DAT_00717610, 0);
                        }
                    }
                }
            }
            FUN_00516750(DAT_0069c994);
            for (_f.local_dc = 0; _f.local_dc < 4; _f.local_dc++) {
                sprintf((int)(DAT_00690a10 + ((_f.local_dc * 2 + 0xf) * 5) * 0xa), (int)DAT_0071bfb8, *(unsigned char *)(_f.local_dc + DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x5e));
                if (*(unsigned char *)(_f.local_dc + DAT_0069c99c * 0x606 + DAT_00638ba8 + 0x5e) == 0xff) {
                    FUN_00450160(_f.local_dc * 2 + 0xf, 0);
                }
                else {
                    FUN_00450270(_f.local_dc * 2 + 0xf, 0);
                }
            }
            FUN_00514a50(1);
            FUN_005144a0(1);
            return;
        }
    }
}
