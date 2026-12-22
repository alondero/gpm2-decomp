// MATCH: exact
// Oracle function at virtual address 0x0045f690.

extern char DAT_004544d0[];
extern char DAT_00457870[];
extern int DAT_0057b2ee;
extern short DAT_00645d02;
extern int DAT_00695f00;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006b3d28;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern char DAT_007179f8[];
extern char DAT_007179fc[];
extern int FUN_00406e20();
extern int FUN_0040d630();
extern int FUN_0044d760();
extern int FUN_00454370();
extern int FUN_004555a0();
extern int FUN_0045fc30();
extern int FUN_0046d070();
extern int FUN_0046ec20();
extern int FUN_004ac150();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_0045f690(void)
{
#pragma pack(push, 1)
    struct {
        int local_44;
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

    _f.local_8 = DAT_00715090;
    _f.local_c = DAT_0069c998;
    _f.local_14 = 0;
    FUN_00406e20(0);
    if (DAT_00645d02 == 6) {
        _f.local_4 = DAT_006dc7e0;
        _f.local_c = 2;
    }
    else {
        _f.local_4 = DAT_0069c994;
    }
    if (_f.local_8 != 0) {
        DAT_006b3d28 = 1;
    }
    switch (_f.local_8) {
    case 0:
        FUN_00454370(1);
        break;
    case 1:
        _f.local_1c = 0;
        _f.local_10 = _f.local_1c;
        if (DAT_00645d02 == 6) {
            for (_f.local_18 = 0; _f.local_18 < 3; _f.local_18++) {
                _f.local_10++;
                if (FUN_0045fc30(DAT_0069c994, DAT_0069c998, _f.local_4, _f.local_18) != 0) {
                    _f.local_1c++;
                }
            }
        }
        else {
            for (_f.local_18 = 0; _f.local_18 < 3; _f.local_18++) {
                if (_f.local_18 != DAT_0069c998) {
                    _f.local_10++;
                    if (FUN_0045fc30(DAT_0069c994, DAT_0069c998, _f.local_4, _f.local_18) != 0) {
                        _f.local_1c++;
                    }
                }
            }
        }
        if (_f.local_1c == _f.local_10) {
            LoadStringA(DAT_006f7348, 0x1af8, (int)DAT_006e8a00, 0xff);
            _f.local_20 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x3bac, (int)DAT_006dace0, 0xff);
            _f.local_24 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_24, _f.local_20, 0);
        }
        else {
            if (_f.local_1c != 0) {
                LoadStringA(DAT_006f7348, 0x1af8, (int)DAT_006e8a00, 0xff);
                _f.local_28 = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x3bb0, (int)DAT_006dace0, 0xff);
                _f.local_2c = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_2c, _f.local_28, 0);
                goto LAB_0045f8ab;
            }
        }
    LAB_0045f8ab:
        ;
        FUN_004555a0(0x56, 0x3a, 1);
        break;
    case 2:
        switch (_f.local_c) {
        case 0:
            _f.local_18 = 1;
            break;
        case 1:
            _f.local_18 = 0;
            break;
        case 2:
            _f.local_18 = 0;
            break;
        }
        if (FUN_0045fc30(DAT_0069c994, DAT_0069c998, _f.local_4, _f.local_18) != 0) {
            LoadStringA(DAT_006f7348, 0x1af8, (int)DAT_006e8a00, 0xff);
            _f.local_30 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x3bac, (int)DAT_006dace0, 0xff);
            _f.local_34 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_34, _f.local_30, 0);
        }
        FUN_004555a0(0x56, 0x3a, 1);
        break;
    case 3:
        switch (_f.local_c) {
        case 0:
            _f.local_18 = 2;
            break;
        case 1:
            _f.local_18 = 2;
            break;
        case 2:
            _f.local_18 = 1;
            break;
        }
        if (FUN_0045fc30(DAT_0069c994, DAT_0069c998, _f.local_4, _f.local_18) != 0) {
            LoadStringA(DAT_006f7348, 0x1af8, (int)DAT_006e8a00, 0xff);
            _f.local_38 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x3bac, (int)DAT_006dace0, 0xff);
            _f.local_3c = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_3c, _f.local_38, 0);
        }
        _f.local_14 = 1;
        break;
    case 4:
        if (DAT_00645d02 == 6) {
            if (FUN_0045fc30(DAT_0069c994, DAT_0069c998, _f.local_4, 2) != 0) {
                LoadStringA(DAT_006f7348, 0x1af8, (int)DAT_006e8a00, 0xff);
                _f.local_40 = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x3bac, (int)DAT_006dace0, 0xff);
                _f.local_44 = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_44, _f.local_40, 0);
            }
        }
        else {
            FUN_004ac150(0x100, (int)DAT_007179f8);
        }
        FUN_004555a0(0x56, 0x3a, 1);
        break;
    case 5:
        if (FUN_004ac150(0x200, (int)DAT_007179fc) != 0) {
            return;
        }
        else {
            if (DAT_0057b2ee != 0) {
                FUN_0046d070(0xfe, DAT_0069c994, DAT_0069c998);
            }
            _f.local_14 = 1;
        }
        break;
    }
    if (_f.local_14 != 0) {
        FUN_0046ec20();
    }
    else {
        if (DAT_00695f00 == (int)DAT_004544d0) {
            FUN_004555a0(0x56, 0x3a, 1);
        }
        else {
            if (DAT_00695f00 == (int)DAT_00457870) {
                FUN_004555a0(0x56, 0x3a, 1);
            }
        }
        FUN_0040d630(1);
    }
}
