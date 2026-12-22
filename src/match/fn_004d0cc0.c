// MATCH: exact
// Oracle function at virtual address 0x004d0cc0.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern short DAT_00645d02;
extern char DAT_00692f9c[];
extern char DAT_0069def6[];
extern char DAT_0069eb35[];
extern char DAT_0069eb66[];
extern char DAT_0069eb68[];
extern char DAT_0069eb6c[];
extern char DAT_0069f4ec[];
extern unsigned char DAT_006adb1e;
extern char DAT_006b47fa[];
extern char DAT_006b4808[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e574c[];
extern char DAT_006e8a00[];
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_00715080;
extern int DAT_00715090;
extern short DAT_00716120;
extern int DAT_00717610;
extern char DAT_00719a08[];
extern char DAT_00719a0c[];
extern int FUN_00409dc0();
extern int FUN_0044d760();
extern int FUN_0044ead0();
extern int FUN_00450ad0();
extern int FUN_004695a0();
extern int FUN_00475390();
extern int FUN_004a63f0();
extern int FUN_004c3df0();
extern int FUN_004d0030();
extern int FUN_004d0200();
extern int FUN_004d15d0();
extern int FUN_004d1de0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004d0cc0(void)
{
#pragma pack(push, 1)
    struct {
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
        int local_d4;
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    _f.local_cc = DAT_00716120;
    _f.local_d0 = DAT_006adb1e;
    switch (DAT_00717610) {
    case 0:
        if (DAT_00645d02 != 0xa) {
            FUN_00409dc0(0);
        }
        return;
    case 1:
        _f.local_e0 = 0;
        for (_f.local_d8 = 0; _f.local_d8 < 3; _f.local_d8++) {
            if (((short (*)[72])(DAT_006b47fa + DAT_006dc7e0 * 0x1b0))[_f.local_d8][0] < _f.local_d0) {
                _f.local_e0++;
            }
        }
        if (*(unsigned char *)(DAT_0069eb6c + DAT_006dc7e0 * 0xe78) >= 0x64 && _f.local_e0 == 0 && *(unsigned short *)(DAT_0069eb66 + DAT_006dc7e0 * 0xe78) < _f.local_cc) {
            *(char *)(DAT_0069eb6c + DAT_006dc7e0 * 0xe78) = 0;
            *(short *)(DAT_0069eb68 + DAT_006dc7e0 * 0xe78) = 0;
            *(short *)(DAT_0069eb66 + DAT_006dc7e0 * 0xe78) = _f.local_cc;
            FUN_004d15d0(DAT_006dc7e0);
            LoadStringA(DAT_006f7348, 0x26ef, (int)DAT_006e8a00, 0xff);
            _f.local_e4 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x26f8, (int)DAT_006dace0, 0xff);
            _f.local_e8 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_e8, _f.local_e4, 0);
        }
        if (DAT_00645d02 == 0xa) {
            if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                FUN_004d1de0(0xfe, DAT_006dc7e0);
            }
            FUN_004c3df0();
        }
        else {
            DAT_00715080 = 0xff;
            FUN_004695a0();
        }
        return;
    default:
        if (DAT_006e8ef0 == 0xa) {
            _f.local_ec = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_ec = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        if (_f.local_ec < 0x64) {
            if (DAT_006e8ef0 == 0xa) {
                _f.local_e0 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
            }
            else {
                _f.local_e0 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
            }
            if ((DAT_00717610 & 1) != 0) {
                if (((unsigned char (*)[144])(DAT_006b4808 + DAT_006dc7e0 * 0x1b0))[_f.local_e0][0] != 0) {
                    LoadStringA(DAT_006f7348, 0x26ef, (int)DAT_006e8a00, 0xff);
                    _f.local_f0 = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x26ee, (int)DAT_006dace0, 0xff);
                    _f.local_f4 = (int)DAT_006dace0;
                    if (FUN_0044d760(DAT_006e932c, _f.local_f4, _f.local_f0, 1) == 2) {
                        return;
                    }
                }
                _f.local_d4 = *(int *)(DAT_0069def6 + (*(unsigned char *)(DAT_0069eb35 + DAT_006dc7e0 * 0xe78) << 5));
                if ((unsigned int)*(int *)(DAT_0069f4ec + DAT_006dc7e0 * 0xe78) > _f.local_d4) {
                    LoadStringA(DAT_006f7348, 0x26f3, (int)DAT_006dace0, 0xff);
                    _f.local_f8 = (int)DAT_006dace0;
                    sprintf((int)_f.local_c8, _f.local_f8, FUN_004a63f0((int)DAT_00719a08, _f.local_d4));
                    LoadStringA(DAT_006f7348, 0x26ef, (int)DAT_006e8a00, 0xff);
                    _f.local_fc = (int)DAT_006e8a00;
                    if (FUN_0044d760(DAT_006e932c, (int)_f.local_c8, _f.local_fc, 1) == 1) {
                        ((char (*)[144])(DAT_006b4808 + DAT_006dc7e0 * 0x1b0))[_f.local_e0][0] = 1;
                        FUN_00475390(DAT_006dc7e0, 0x10, _f.local_d4);
                        FUN_0044ead0(0);
                    }
                }
                else {
                    LoadStringA(DAT_006f7348, 0x26ef, (int)DAT_006e8a00, 0xff);
                    _f.local_100 = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x26f1, (int)DAT_006dace0, 0xff);
                    _f.local_104 = (int)DAT_006dace0;
                    FUN_0044d760(DAT_006e932c, _f.local_104, _f.local_100, 0);
                }
            }
            else {
                if (((short (*)[72])(DAT_006b47fa + DAT_006dc7e0 * 0x1b0))[_f.local_e0][0] == _f.local_d0) {
                    LoadStringA(DAT_006f7348, 0x26ef, (int)DAT_006e8a00, 0xff);
                    _f.local_108 = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x26f0, (int)DAT_006dace0, 0xff);
                    _f.local_10c = (int)DAT_006dace0;
                    if (FUN_0044d760(DAT_006e932c, _f.local_10c, _f.local_108, 1) == 2) {
                        return;
                    }
                }
                if (*(unsigned char *)(DAT_0069eb6c + DAT_006dc7e0 * 0xe78) >= 0x64) {
                    _f.local_dc = _f.local_d0;
                }
                else {
                    _f.local_dc = *(unsigned short *)(DAT_0069eb66 + DAT_006dc7e0 * 0xe78) - 0x7cc;
                }
                _f.local_d4 = FUN_004d0030(DAT_006dc7e0, 1);
                if ((unsigned int)*(int *)(DAT_0069f4ec + DAT_006dc7e0 * 0xe78) > _f.local_d4) {
                    LoadStringA(DAT_006f7348, 0x26f2, (int)DAT_006dace0, 0xff);
                    _f.local_110 = (int)DAT_006dace0;
                    sprintf((int)_f.local_c8, _f.local_110, _f.local_dc + 0x7cc, FUN_004a63f0((int)DAT_00719a0c, _f.local_d4));
                    LoadStringA(DAT_006f7348, 0x26ef, (int)DAT_006e8a00, 0xff);
                    _f.local_114 = (int)DAT_006e8a00;
                    if (FUN_0044d760(DAT_006e932c, (int)_f.local_c8, _f.local_114, 1) == 1) {
                        FUN_004d0200(DAT_006dc7e0, _f.local_e0, _f.local_dc);
                        FUN_00475390(DAT_006dc7e0, 0xf, _f.local_d4);
                        FUN_0044ead0(0);
                    }
                }
                else {
                    LoadStringA(DAT_006f7348, 0x26ef, (int)DAT_006e8a00, 0xff);
                    _f.local_118 = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x26f1, (int)DAT_006dace0, 0xff);
                    _f.local_11c = (int)DAT_006dace0;
                    FUN_0044d760(DAT_006e932c, _f.local_11c, _f.local_118, 0);
                }
            }
        }
        else {
            FUN_00450ad0();
        }
        return;
    }
}
