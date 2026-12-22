// MATCH: exact
// Oracle function at virtual address 0x004a68a0.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern char DAT_006514e0[];
extern char DAT_006514ec[];
extern char DAT_006515b0[];
extern char DAT_006515b2[];
extern char DAT_006515b4[];
extern char DAT_006515b6[];
extern char DAT_006515b8[];
extern char DAT_006515bc[];
extern char DAT_006515be[];
extern char DAT_006515c0[];
extern char DAT_006515c2[];
extern char DAT_006515c4[];
extern char DAT_006515d4[];
extern char DAT_00651610[];
extern char DAT_0066dc37;
extern int DAT_0069c994;
extern char DAT_0069eb3b[];
extern char DAT_0069eccc[];
extern char DAT_0069f4ec[];
extern char DAT_0069f512[];
extern char DAT_006adb34[];
extern char DAT_006b2e34[];
extern char DAT_006b2e40[];
extern char DAT_006b3d28;
extern int DAT_006be730;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
extern int FUN_0040b0a0();
extern int FUN_0040d760();
extern int FUN_004417d0();
extern int FUN_0044d760();
extern int FUN_0044d8a0();
extern int FUN_0044ead0();
extern int FUN_00450010();
extern int FUN_00451620();
extern int FUN_00480000();
extern int FUN_004a3cf0();
extern int FUN_004a3d20();
extern int FUN_004a5ce0();
extern int FUN_004a7350();
extern int FUN_004a7600();
extern int FUN_004a8310();
extern int FUN_005022a0();
extern int FUN_00506c40();
extern int FUN_00507f90();
extern int FUN_00530970();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memcpy();
extern int rand();

void FUN_004a68a0(void)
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
        unsigned char local_20;
        char pad_1[3];
        short local_1c;
        char local_1a[14];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (DAT_00717610) {
    case 1:
    case 4:
    case 7:
    case 0xa:
    case 0xd:
    case 0x10:
        _f.local_8 = (DAT_00717610 - 1) / 3;
        if (*(short *)(DAT_006515bc + DAT_0069c994 * 0x62 + _f.local_8 * 2) > *(short *)(DAT_006515b0 + DAT_0069c994 * 0x62 + _f.local_8 * 2)) {
            (*(short *)(DAT_006515b0 + DAT_0069c994 * 0x62 + _f.local_8 * 2))++;
            FUN_004a5ce0(_f.local_8, 1);
        }
        return;
    case 2:
    case 5:
    case 8:
    case 0xb:
    case 0xe:
    case 0x11:
        _f.local_8 = (DAT_00717610 - 2) / 3;
        if (*(short *)(DAT_006515b0 + DAT_0069c994 * 0x62 + _f.local_8 * 2) > 0) {
            (*(short *)(DAT_006515b0 + DAT_0069c994 * 0x62 + _f.local_8 * 2))--;
            FUN_004a5ce0(_f.local_8, 1);
        }
        return;
    case 3:
    case 6:
    case 9:
    case 0xc:
    case 0xf:
    case 0x12:
        _f.local_8 = (DAT_00717610 - 3) / 3;
        _f.local_4 = *(short *)(DAT_006515bc + DAT_0069c994 * 0x62 + _f.local_8 * 2) * (DAT_006be730 - 0x78) / 0x64;
        _f.local_4 = (*(short *)(DAT_006515bc + DAT_0069c994 * 0x62 + _f.local_8 * 2) < _f.local_4 + 1 ? *(short *)(DAT_006515bc + DAT_0069c994 * 0x62 + _f.local_8 * 2) : _f.local_4 + 1) > 0 ? (*(short *)(DAT_006515bc + DAT_0069c994 * 0x62 + _f.local_8 * 2) < _f.local_4 + 1 ? *(short *)(DAT_006515bc + DAT_0069c994 * 0x62 + _f.local_8 * 2) : _f.local_4 + 1) : 0;
        *(short *)(DAT_006515b0 + DAT_0069c994 * 0x62 + _f.local_8 * 2) = _f.local_4;
        FUN_004a5ce0(_f.local_8, 1);
        return;
    case 0x13:
        (*(char *)(DAT_00651610 + DAT_0069c994 * 0x62))++;
        if (*(unsigned char *)(DAT_00651610 + DAT_0069c994 * 0x62) >= 5) {
            *(char *)(DAT_00651610 + DAT_0069c994 * 0x62) = 4;
        }
        FUN_004a5ce0(6, 1);
        return;
    case 0x14:
        _f.local_20 = *(char *)(DAT_00651610 + DAT_0069c994 * 0x62);
        (*(char *)(DAT_00651610 + DAT_0069c994 * 0x62))--;
        if (_f.local_20 == 0) {
            *(char *)(DAT_00651610 + DAT_0069c994 * 0x62) = 0;
        }
        FUN_004a5ce0(6, 1);
        return;
    case 0x15:
        _f.local_4 = ((DAT_006be730 - 0x78) * 5) / 0x64;
        *(char *)(DAT_00651610 + DAT_0069c994 * 0x62) = (_f.local_4 < 4 ? _f.local_4 : 4) > 0 ? (_f.local_4 < 4 ? _f.local_4 : 4) : 0;
        FUN_004a5ce0(6, 1);
        return;
    case 0x17:
        FUN_0040d760();
        FUN_004a3cf0();
        FUN_004a3d20();
        DAT_0066dc37 = 0;
        FUN_0040b0a0();
        return;
    case 0x16:
        if (*(short *)(DAT_006515b8 + DAT_0069c994 * 0x62) < 2 && *(short *)(DAT_006515c4 + DAT_0069c994 * 0x62) >= 2) {
            LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006e8a00, 0xff);
            _f.local_24 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2401, (int)DAT_006dace0, 0xff);
            _f.local_28 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_28, _f.local_24, 0);
            return;
        }
        if (*(short *)(DAT_006515b6 + DAT_0069c994 * 0x62) < 2 && *(short *)(DAT_006515c2 + DAT_0069c994 * 0x62) >= 2) {
            LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006e8a00, 0xff);
            _f.local_2c = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2402, (int)DAT_006dace0, 0xff);
            _f.local_30 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_30, _f.local_2c, 0);
            return;
        }
        if (((short (*)[49])DAT_006515be)[DAT_0069c994][0] + *(short *)(DAT_006515c0 + DAT_0069c994 * 0x62) + *(short *)(DAT_006515bc + DAT_0069c994 * 0x62) <= 0xb) {
        }
        else {
            if (((short (*)[49])DAT_006515b2)[DAT_0069c994][0] + *(short *)(DAT_006515b4 + DAT_0069c994 * 0x62) + *(short *)(DAT_006515b0 + DAT_0069c994 * 0x62) < 0xb) {
                LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006e8a00, 0xff);
                _f.local_34 = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x2403, (int)DAT_006dace0, 0xff);
                _f.local_38 = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_38, _f.local_34, 0);
                return;
            }
        }
        DAT_006b3d28 = 1;
        if ((unsigned int)*(int *)(DAT_0069f4ec + ((&DAT_0069c994)[0] + 0) * 0xe78) < FUN_004a7600(DAT_0069c994)) {
            LoadStringA(DAT_006f7348, 0x1c5a, (int)DAT_006e8a00, 0xff);
            _f.local_3c = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x1c59, (int)DAT_006dace0, 0xff);
            _f.local_40 = (int)DAT_006dace0;
            FUN_0044d8a0(DAT_006e932c, _f.local_40, _f.local_3c, 0x30);
            *(short *)(DAT_006515d4 + DAT_0069c994 * 0x62) = *(short *)(DAT_006515d4 + DAT_0069c994 * 0x62) | 1;
        }
        FUN_004a7350();
        *(int *)(DAT_0069f512 + DAT_0069c994 * 0xe78) = FUN_004a7600(DAT_0069c994);
        for (_f.local_8 = 0; _f.local_8 < 0x1a; _f.local_8++) {
            if (*(short *)(DAT_006b2e34 + _f.local_8 * 0x1a) == DAT_0069c994) {
                _f.local_c = ((unsigned short *)(DAT_0069eccc + DAT_0069c994 * 0xe78))[_f.local_8];
                if (*(unsigned char *)(DAT_00651610 + ((&DAT_0069c994)[0] + 0) * 0x62) >= *(short *)(DAT_006b2e40 + _f.local_8 * 0x1a)) {
                    _f.local_c = _f.local_c * 0x69;
                }
                else {
                    if (*(unsigned char *)(DAT_00651610 + ((&DAT_0069c994)[0] + 0) * 0x62) < *(short *)(DAT_006b2e40 + _f.local_8 * 0x1a)) {
                        _f.local_c = _f.local_c * 0x5a;
                    }
                    else {
                        _f.local_c = _f.local_c * 0x64;
                    }
                }
                _f.local_c = (unsigned int)_f.local_c / 0x64;
                ((short *)(DAT_0069eccc + DAT_0069c994 * 0xe78))[_f.local_8] = _f.local_c;
            }
        }
        for (_f.local_8 = 0; _f.local_8 < 6; _f.local_8++) {
            *(short *)(DAT_006514e0 + DAT_0069c994 * 0xe + _f.local_8 * 2) = *(short *)(DAT_006515b0 + DAT_0069c994 * 0x62 + _f.local_8 * 2);
        }
        *(short *)(DAT_006514ec + DAT_0069c994 * 0xe) = *(unsigned char *)(DAT_00651610 + DAT_0069c994 * 0x62);
        if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
            _f.local_1c = DAT_0069c994;
            memcpy((int)_f.local_1a, (int)(DAT_006514e0 + DAT_0069c994 * 0xe), 0xe);
            FUN_00506c40(0x8b, 0, 0xfc, 0, (int)&_f.local_1c, 0x10);
            FUN_00507f90(0x5dc);
        }
        if (*(short *)(DAT_006515b6 + DAT_0069c994 * 0x62) == 3 && rand() * 7 / 0x7fff == 0) {
            _f.local_8 = FUN_004417d0(DAT_0069c994, 2);
            if (_f.local_8 != 0) {
                if (*(char *)(DAT_006adb34 + _f.local_8 * 0xae) < 1) {
                    (*(char *)(DAT_006adb34 + _f.local_8 * 0xae))++;
                }
                if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                }
                FUN_005022a0(_f.local_8, 9, 1);
                FUN_00507f90(0x5dc);
            }
        }
        if (DAT_0057b2ee != 0) {
            FUN_004a8310();
            FUN_00450010(DAT_00717610);
            FUN_00451620(DAT_00717610, 1);
            FUN_00530970();
            return;
        }
        do {
            DAT_0069c994++;
            if (DAT_0069c994 == 0xd) {
                FUN_004a8310();
                FUN_00480000(4);
                return;
            }
        } while (*(unsigned char *)(DAT_0069eb3b + DAT_0069c994 * 0xe78) != 1);
        _f.local_8 = DAT_006dc7e0;
        DAT_006dc7e0 = DAT_0069c994;
        FUN_0040d760();
        FUN_0044ead0(0);
        DAT_006dc7e0 = _f.local_8;
        return;
    }
}
