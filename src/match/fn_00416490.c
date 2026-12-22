// MATCH: exact
// Oracle function at virtual address 0x00416490.

extern int DAT_0057b2ee;
extern char DAT_00692f9c[];
extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char DAT_006b7575;
extern unsigned char DAT_006b7588;
extern int DAT_006be730;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e574c[];
extern char DAT_006e8a00[];
extern int DAT_006e8b04;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
extern int FUN_00406e20();
extern int FUN_00407470();
extern int FUN_00416180();
extern int FUN_00416e90();
extern int FUN_00429720();
extern int FUN_0042a220();
extern int FUN_0042aa90();
extern int FUN_0042af30();
extern int FUN_004417d0();
extern int FUN_0044d760();
extern int FUN_0044ead0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00416490(void)
{
#pragma pack(push, 1)
    struct {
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

    _f.local_4 = DAT_006b7588;
    switch (DAT_00715090) {
    case 0:
        FUN_00406e20(0);
        DAT_006e8b04 = DAT_006dc7e0;
        if (DAT_0057b2ee != 0) {
            FUN_0044ead0(0);
        }
        return;
    case 1:
        _f.local_10 = FUN_004417d0(DAT_006e8b04, DAT_006b7575) - 1;
        if (DAT_006b7588 == 0xd) {
        }
        else {
            DAT_006e8b04 = DAT_006b7588;
            _f.local_10 = FUN_004417d0(DAT_006e8b04, DAT_006b7575) - 1;
            _f.local_c = FUN_004417d0(DAT_006dc7e0, DAT_0069c998) - 1;
            if (_f.local_c == -1 && _f.local_10 >= 0 && FUN_00429720(_f.local_10) == 0) {
                LoadStringA(DAT_006f7348, 0x2205, (int)DAT_006e8a00, 0xff);
                _f.local_18 = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x2204, (int)DAT_006dace0, 0xff);
                _f.local_1c = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_1c, _f.local_18, 0);
            }
            else {
                if (_f.local_10 >= 0 && FUN_0042af30(_f.local_10) == 1) {
                    LoadStringA(DAT_006f7348, 0x2205, (int)DAT_006e8a00, 0xff);
                    _f.local_20 = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x2204, (int)DAT_006dace0, 0xff);
                    _f.local_24 = (int)DAT_006dace0;
                    FUN_0044d760(DAT_006e932c, _f.local_24, _f.local_20, 0);
                }
                else {
                    if (_f.local_10 >= 0) {
                        FUN_00406e20(4);
                        DAT_0069c994 = _f.local_10;
                        FUN_00416e90();
                    }
                }
            }
        }
        return;
    case 2:
        FUN_00406e20(4);
        FUN_0042a220();
        return;
    case 3:
        FUN_00406e20(4);
        FUN_0042aa90();
        return;
    default:
        if (DAT_006e8ef0 == 0xa) {
            _f.local_14 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_14 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        if (DAT_006be730 < 0x12c) {
            _f.local_8 = 0;
        }
        else {
            if (DAT_006be730 < 0x1b8) {
                _f.local_8 = 1;
            }
            else {
                _f.local_8 = 2;
            }
        }
        _f.local_c = FUN_004417d0(DAT_006dc7e0, DAT_0069c998) - 1;
        _f.local_10 = FUN_004417d0(_f.local_14, _f.local_8);
        if (_f.local_10 != 0 || _f.local_14 == 0xd) {
            if (_f.local_10 > 0 && FUN_0042af30(_f.local_10 - 1) != 0) {
                LoadStringA(DAT_006f7348, 0x2205, (int)DAT_006e8a00, 0xff);
                _f.local_28 = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x2204, (int)DAT_006dace0, 0xff);
                _f.local_2c = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_2c, _f.local_28, 0);
            }
            else {
                DAT_006b7588 = (char)_f.local_14;
                DAT_006b7575 = (char)_f.local_8;
                FUN_00416180();
                FUN_00407470();
            }
        }
        return;
    }
}
