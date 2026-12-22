// MATCH: exact
// Oracle function at virtual address 0x0045d7e0.

extern char DAT_0045e370[];
extern int DAT_0057b2ee;
extern char DAT_00680600[];
extern char DAT_00680602[];
extern char DAT_00680f90[];
extern short DAT_00681192;
extern char DAT_006907de[];
extern char DAT_006907e0[];
extern unsigned char DAT_006909d8;
extern char DAT_006909d9;
extern int DAT_006909dc;
extern unsigned short DAT_006909e4;
extern unsigned char DAT_006909e6;
extern char DAT_00692f9c[];
extern int DAT_006973c0;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069eb5d[];
extern char DAT_006ac4d1;
extern char DAT_006b4796[];
extern char DAT_006b4798[];
extern char DAT_006b47fc[];
extern char DAT_006b4802[];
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
extern int DAT_00715090;
extern int DAT_00715094;
extern int DAT_00717610;
extern char DAT_007179e8[];
extern int FUN_00407790();
extern int FUN_004078d0();
extern int FUN_00407920();
extern int FUN_00409dc0();
extern int FUN_0044d760();
extern int FUN_0044ead0();
extern int FUN_00450ad0();
extern int FUN_004572b0();
extern int FUN_00457ed0();
extern int FUN_0045c0a0();
extern int FUN_0046a260();
extern int FUN_0046f080();
extern int FUN_00475390();
extern int FUN_004e2bd0();
extern int FUN_004e2c10();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lcreat(int, int);
__declspec(dllimport) int __stdcall _lwrite(int, int, int);
extern double atan2();

void FUN_0045d7e0(void)
{
#pragma pack(push, 1)
    struct {
        int local_58;
        int local_54;
        int local_50;
        char local_4c[4];
        int local_48;
        char local_44[4];
        int local_40;
        char local_3c[4];
        int local_38;
        char local_34[4];
        int local_30;
        char local_2c[4];
        int local_28;
        char local_24[4];
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        char local_c;
        char pad_1[3];
        short local_8;
        short local_6;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (DAT_00717610) {
    case 0:
        FUN_00409dc0(0);
        break;
    case 1:
        if (DAT_006909e6 != 0 && *(unsigned char *)(DAT_0069eb5d + DAT_006dc7e0 * 0xe78) != 2) {
            FUN_00475390(DAT_006dc7e0, 0x15, 0xc350);
        }
        if (DAT_006909d8 == 0) {
            FUN_004572b0();
        }
        else {
            FUN_0046a260();
        }
        break;
    case 2:
        if (DAT_006909dc == 0) {
            DAT_006909e6 = 1;
            _f.local_c = DAT_006ac4d1;
            DAT_006ac4d1 = 1;
            _f.local_4 = FUN_004e2bd0();
            _f.local_10 = FUN_004e2c10();
            _f.local_8 = *(short *)(DAT_006b4796 + DAT_006dc7e0 * 0x1b0 + DAT_0069c998 * 0x90);
            _f.local_6 = *(short *)(DAT_006b4798 + DAT_006dc7e0 * 0x1b0 + DAT_0069c998 * 0x90);
            *(short *)(DAT_006b4796 + DAT_006dc7e0 * 0x1b0 + DAT_0069c998 * 0x90) = 0;
            *(short *)(DAT_006b4798 + DAT_006dc7e0 * 0x1b0 + DAT_0069c998 * 0x90) = 0;
            FUN_0045c0a0(0);
            *(short *)(DAT_006b4796 + DAT_006dc7e0 * 0x1b0 + DAT_0069c998 * 0x90) = _f.local_8;
            *(short *)(DAT_006b4798 + DAT_006dc7e0 * 0x1b0 + DAT_0069c998 * 0x90) = _f.local_6;
            DAT_006ac4d1 = _f.local_c;
            _f.local_14 = (*(short *)(DAT_006b4802 + DAT_006dc7e0 * 0x1b0 + DAT_0069c998 * 0x90) / 0x64 + 0x32) * 0x64;
            if (_f.local_8 != _f.local_4) {
                if (_f.local_8 > _f.local_4) {
                    _f.local_8 = _f.local_8 - _f.local_4 >> 1;
                }
                else {
                    _f.local_8 = _f.local_4 - _f.local_8 >> 1;
                }
            }
            if (_f.local_6 != _f.local_10) {
                if (_f.local_6 > _f.local_10) {
                    _f.local_6 = _f.local_6 - _f.local_10 >> 1;
                }
                else {
                    _f.local_6 = _f.local_10 - _f.local_6 >> 1;
                }
                _f.local_8 = ((&_f.local_6)[0] + 0) + _f.local_8;
            }
            if (_f.local_8 < 0xa) {
                _f.local_14 -= _f.local_8 * 0x50;
            }
            else {
                _f.local_14 -= _f.local_8 * 0x3c;
            }
            *(short *)(DAT_006907e0 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc) = _f.local_14 / 0x64;
            *(short *)(DAT_00680f90 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc) = ((0xb4 - *(short *)(DAT_006b4796 + DAT_006dc7e0 * 0x1b0 + DAT_0069c998 * 0x90)) + *(short *)(DAT_006b4798 + DAT_006dc7e0 * 0x1b0 + DAT_0069c998 * 0x90) >> 1) + *(short *)(DAT_006b47fc + DAT_006dc7e0 * 0x1b0 + DAT_0069c998 * 0x90) / 0x64 + 0x28;
            if (*(short *)(DAT_006907e0 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc) - 0xa <= *(short *)(DAT_00680f90 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc)) {
                *(short *)(DAT_00680f90 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc) = *(short *)(DAT_006907e0 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc) - 0xa;
            }
            DAT_006909dc = 1;
            DAT_006909e4 = 0;
            DAT_00681192 = 0x18;
            DAT_006909d9 = 0;
            FUN_00407790((int)DAT_0045e370, 0xa);
        }
        break;
    case 3:
        FUN_00407920();
        DAT_006909dc = 0;
        FUN_0044ead0(0);
        break;
    case 6:
        *(short *)(DAT_00680600 + DAT_006909e4 * 4) = DAT_006be730;
        *(short *)(DAT_00680602 + DAT_006909e4 * 4) = DAT_006be734;
        DAT_006909e4++;
        *(short *)DAT_006907de = (short)DAT_006909e4;
        break;
    case 7:
        _f.local_18 = _lcreat((int)DAT_007179e8, 0);
        _lwrite(_f.local_18, (int)DAT_006907de, 2);
        _lwrite(_f.local_18, (int)DAT_00680600, 0x960);
        _lclose(_f.local_18);
        break;
    default:
        if (DAT_006e8ef0 == 0xa) {
            _f.local_1c = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_1c = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        if (_f.local_1c >= 0x64) {
            FUN_00450ad0();
            return;
        }
    }
    if (DAT_006909dc == 0) {
        switch (DAT_00717610) {
        case 4:
            if (atan2((double)(DAT_006be734 - 0x5c), (double)(DAT_006be730 - 0x1ea)) * DAT_007140a0 >= DAT_007140a8) {
                *(int *)_f.local_2c = 0;
                _f.local_28 = 0x40568000;
            }
            else {
                *(double *)_f.local_2c = atan2((double)(DAT_006be734 - 0x5c), (double)(DAT_006be730 - 0x1ea)) * DAT_007140a0;
            }
            if (*(double *)_f.local_2c > DAT_00714078) {
                if (atan2((double)(DAT_006be734 - 0x5c), (double)(DAT_006be730 - 0x1ea)) * DAT_007140a0 >= DAT_007140a8) {
                    *(int *)_f.local_34 = 0;
                    _f.local_30 = 0x40568000;
                }
                else {
                    *(double *)_f.local_34 = atan2((double)(DAT_006be734 - 0x5c), (double)(DAT_006be730 - 0x1ea)) * DAT_007140a0;
                }
                _f.local_20 = _f.local_30;
                *(int *)_f.local_24 = *(int *)_f.local_34;
            }
            else {
                *(int *)_f.local_24 = 0;
                _f.local_20 = 0;
            }
            *(short *)(DAT_006b4796 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) = (int)*(double *)_f.local_24;
            FUN_00457ed0(1, 1);
            break;
        case 5:
            if (atan2((double)(DAT_006be734 - 0x5c), (double)(DAT_006be730 - 0x230)) * DAT_007140a0 >= DAT_007140a8) {
                *(int *)_f.local_44 = 0;
                _f.local_40 = 0x40568000;
            }
            else {
                *(double *)_f.local_44 = atan2((double)(DAT_006be734 - 0x5c), (double)(DAT_006be730 - 0x230)) * DAT_007140a0;
            }
            if (*(double *)_f.local_44 > DAT_00714078) {
                if (atan2((double)(DAT_006be734 - 0x5c), (double)(DAT_006be730 - 0x230)) * DAT_007140a0 >= DAT_007140a8) {
                    *(int *)_f.local_4c = 0;
                    _f.local_48 = 0x40568000;
                }
                else {
                    *(double *)_f.local_4c = atan2((double)(DAT_006be734 - 0x5c), (double)(DAT_006be730 - 0x230)) * DAT_007140a0;
                }
                _f.local_38 = _f.local_48;
                *(int *)_f.local_3c = *(int *)_f.local_4c;
            }
            else {
                *(int *)_f.local_3c = 0;
                _f.local_38 = 0;
            }
            *(short *)(DAT_006b4798 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) = (int)*(double *)_f.local_3c;
            FUN_00457ed0(1, 1);
            break;
        }
        if ((DAT_00717610 == 4 || DAT_00717610 == 5) && (DAT_0057b2ee == 2 || (_f.local_50 = DAT_006e8ef0 == 0xa ? DAT_00715094 == 4 : DAT_006973c0 == 4) != 0)) {
            FUN_0046f080(DAT_0069c994, DAT_0069c998);
        }
    }
    else {
        if (DAT_00717610 >= 4 && DAT_00717610 <= 5) {
            LoadStringA(DAT_006f7348, 0x1a93, (int)DAT_006e8a00, 0xff);
            _f.local_54 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x1a92, (int)DAT_006dace0, 0xff);
            _f.local_58 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_58, _f.local_54, 0x10);
            DAT_00717610 = 0x270f;
            FUN_004078d0();
        }
    }
}
