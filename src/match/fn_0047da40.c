// MATCH: exact
// Oracle function at virtual address 0x0047da40.

extern char DAT_00680380[];
extern char DAT_0069ee10[];
extern char DAT_0069ee24[];
extern char DAT_0069ee74[];
extern char DAT_0069ee88[];
extern char DAT_0069f2a6[];
extern char DAT_006dace0[];
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_00718480[];
extern int FUN_0044d760();
extern int FUN_0047de60();
extern int FUN_004a6370();
extern int FUN_004de2e0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

int FUN_0047da40(int param_1, int param_2, int param_3, char param_4)
{
#pragma pack(push, 1)
    struct {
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

    _f.local_d0 = 1;
    _f.local_cc = *(unsigned char *)(DAT_0069f2a6 + param_1 * 0xe78);
    if (*(unsigned char *)(DAT_00680380 + param_2) == 0) {
        LoadStringA(DAT_006f7348, 0x1fa5, (int)DAT_006e8a00, 0xff);
        _f.local_d4 = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1fa4, (int)DAT_006dace0, 0xff);
        _f.local_d8 = (int)DAT_006dace0;
        FUN_0044d760(DAT_006e932c, _f.local_d8, _f.local_d4, 0);
        return 0;
    }
    if ((*(unsigned char *)(DAT_00718480 + param_2) & 8) != 0) {
        LoadStringA(DAT_006f7348, 0x1fa6, (int)DAT_006dace0, 0xff);
        _f.local_dc = (int)DAT_006dace0;
        sprintf((int)_f.local_c8, _f.local_dc, FUN_004a6370(param_3), (unsigned char)param_4);
        LoadStringA(DAT_006f7348, 0x1fa5, (int)DAT_006e8a00, 0xff);
        _f.local_e0 = (int)DAT_006e8a00;
        if (FUN_0044d760(DAT_006e932c, (int)_f.local_c8, _f.local_e0, 4) == 6) {
            *(char *)(DAT_0069ee10 + param_2 + param_1 * 0xe78) = 0x1a;
            *(int *)(DAT_0069ee24 + (param_2 << 2) + param_1 * 0xe78) = param_3;
            *(char *)(DAT_0069ee74 + param_2 + param_1 * 0xe78) = param_4;
            *(char *)(DAT_0069ee88 + param_2 + param_1 * 0xe78) = param_4;
            FUN_004de2e0(param_1, 0, 6, 0, param_2, param_3, (unsigned char)param_4);
            return 1;
        }
        else {
            return 0;
        }
    }
    _f.local_d0 = FUN_0047de60(param_1, param_2);
    if (_f.local_d0 == 0) {
        LoadStringA(DAT_006f7348, 0x1fa7, (int)DAT_006dace0, 0xff);
        _f.local_e4 = (int)DAT_006dace0;
        sprintf((int)_f.local_c8, _f.local_e4, FUN_004a6370(param_3), (unsigned char)param_4);
        LoadStringA(DAT_006f7348, 0x1fa5, (int)DAT_006e8a00, 0xff);
        _f.local_e8 = (int)DAT_006e8a00;
        if (FUN_0044d760(DAT_006e932c, (int)_f.local_c8, _f.local_e8, 4) == 6) {
            *(char *)(DAT_0069ee10 + param_2 + param_1 * 0xe78) = 0;
            *(int *)(DAT_0069ee24 + (param_2 << 2) + param_1 * 0xe78) = param_3;
            *(char *)(DAT_0069ee74 + param_2 + param_1 * 0xe78) = param_4;
            *(char *)(DAT_0069ee88 + param_2 + param_1 * 0xe78) = param_4;
            FUN_004de2e0(param_1, 0, 6, 1, param_2, param_3, (unsigned char)param_4);
            _f.local_d0 = 1;
        }
        else {
            _f.local_d0 = 0;
        }
    }
    else {
        LoadStringA(DAT_006f7348, 0x1fa5, (int)DAT_006e8a00, 0xff);
        _f.local_ec = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1fa4, (int)DAT_006dace0, 0xff);
        _f.local_f0 = (int)DAT_006dace0;
        FUN_0044d760(DAT_006e932c, _f.local_f0, _f.local_ec, 0);
    }
    return _f.local_d0;
}
