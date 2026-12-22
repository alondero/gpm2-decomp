// MATCH: exact
// Oracle function at virtual address 0x0041f5c0.

extern char DAT_00502670[];
extern int DAT_0057b2ee;
extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006dace0[];
extern char DAT_006dd500[];
extern int DAT_006e5778;
extern int DAT_006e5790;
extern int DAT_006e5794;
extern char DAT_006e8a00[];
extern char DAT_006e9328;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern short DAT_00716120;
extern int FUN_00406770();
extern int FUN_00406e20();
extern int FUN_0041d4d0();
extern int FUN_0041ec30();
extern int FUN_0041fa00();
extern int FUN_0041fd80();
extern int FUN_0044d760();
extern int FUN_004cf8e0();
extern int FUN_00506b90();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void FUN_0041f5c0(void)
{
#pragma pack(push, 1)
    struct {
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        char pad_1[4];
        int local_e0;
        char pad_2[4];
        int local_d8;
        char pad_3[4];
        char local_d0[200];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (DAT_00715090) {
    case 0:
        FUN_00406e20(0);
        if (DAT_00645d02 == 0xa) {
            FUN_004cf8e0();
        }
        return;
    case 1:
        DAT_006e5778 = 0x70;
        if (DAT_0069c994 == 0) {
            LoadStringA(DAT_006f7348, 0x23fa, (int)DAT_006dace0, 0xff);
            _f.local_ec = (int)DAT_006dace0;
            strcpy((int)(DAT_006dd500 + 0x32), _f.local_ec);
            DAT_006e5790 = 7;
            DAT_006e5794 = 0;
        }
        else {
            LoadStringA(DAT_006f7348, 0x12f3, (int)DAT_006dace0, 0xff);
            _f.local_f0 = (int)DAT_006dace0;
            strcpy((int)(DAT_006dd500 + 0x32), _f.local_f0);
            DAT_006e5778 = 0x6e;
            DAT_006e5790 = 7;
            DAT_006e5794 = 0;
        }
        DAT_0069c994 = 0x10 - DAT_0069c994;
        if (DAT_0069c994 != 0) {
            DAT_0069c998 = -1;
        }
        else {
            DAT_0069c998 = 0;
        }
        FUN_00406770(0);
        return;
    case 2:
        if (DAT_0069c998 == -1 && DAT_0069c994 == 0) {
            FUN_0041fa00();
            _f.local_8 = 0x20;
        }
        else {
            _f.local_8 = DAT_0069c998 + DAT_0069c994;
        }
        if (FUN_0041d4d0(DAT_006e9328, _f.local_8) != 0xe) {
            _f.local_8 = DAT_00716120;
            if (DAT_00645d02 != 0xa) {
                _f.local_8++;
            }
            LoadStringA(DAT_006f7348, 0x2009, (int)DAT_006dace0, 0xff);
            _f.local_f4 = (int)DAT_006dace0;
            sprintf((int)_f.local_d0, _f.local_f4, _f.local_8);
            LoadStringA(DAT_006f7348, 0x850, (int)DAT_006e8a00, 0xff);
            _f.local_f8 = (int)DAT_006e8a00;
            FUN_0044d760(DAT_006e932c, (int)_f.local_d0, _f.local_f8, 0);
            return;
        }
        if (DAT_0057b2ee != 0 && _f.local_8 < 0x20) {
            _f.local_d8 = 0x47;
            _f.local_e8 = DAT_006e9328;
            _f.local_e0 = _f.local_8;
            FUN_00506b90(0xfe, 0, (int)&_f.local_e8, (int)DAT_00502670);
            return;
        }
        if (_f.local_8 <= 0x20) {
            DAT_0069c994 = _f.local_8;
            FUN_00406e20(4);
            FUN_0041fd80();
        }
        return;
    default:
        _f.local_4 = DAT_0069c998 - DAT_0069c994;
        _f.local_4 = DAT_0069c998;
        DAT_0069c998 = DAT_00715090 - 4 + DAT_0069c994;
        DAT_0069c998 = DAT_00715090 - 4;
        if (((&DAT_0069c998)[0] + 0) != _f.local_4) {
            FUN_0041ec30(_f.local_4, 1);
            FUN_0041ec30(DAT_0069c998, 1);
        }
        return;
    }
}
