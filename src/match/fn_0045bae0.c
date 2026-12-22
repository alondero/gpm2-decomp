// MATCH: exact
// Oracle function at virtual address 0x0045bae0.

extern char DAT_0069ced4[];
extern char DAT_0069eb3b[];
extern char DAT_0069f159[];
extern char DAT_0069f4ec[];
extern char DAT_006b2250[];
extern char DAT_006b47ae[];
extern char DAT_006b47d6[];
extern char DAT_006b47f4[];
extern char DAT_006dace0[];
extern int DAT_006dc704;
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_00715f80[];
extern char DAT_007179a0[];
extern char DAT_0071d330[];
extern int FUN_00403460();
extern int FUN_0044d760();
extern int FUN_0044d8a0();
extern int FUN_00456dc0();
extern int FUN_00459eb0();
extern int FUN_0045c000();
extern int FUN_00475390();
extern int FUN_004c17b0();
extern int FUN_004c9950();
extern int FUN_004ce4c0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

int FUN_0045bae0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
#pragma pack(push, 1)
    struct {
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
        char local_e8[232];
    } _f;
#pragma pack(pop)

    _f.local_ec = 0;
    if (FUN_004ce4c0(param_3) == 0) {
        return 0;
    }
    if (*(unsigned char *)(DAT_00715f80 + param_3) - 1 == param_4) {
        _f.local_f8 = FUN_004c9950(param_1, param_3);
    }
    else {
        _f.local_f8 = param_4;
    }
    if (_f.local_f8 >= 0x10) {
        return 0;
    }
    if (*(char *)(DAT_0069ced4 + param_3) < _f.local_f8 && *(unsigned char *)(DAT_0069eb3b + param_1 * 0xe78) == 1) {
        LoadStringA(DAT_006f7348, 0x1a50, (int)DAT_006dace0, 0xff);
        _f.local_fc = (int)DAT_006dace0;
        sprintf((int)_f.local_e8, _f.local_fc, *(int *)(DAT_0071d330 + param_3 * 4));
        LoadStringA(DAT_006f7348, 0x1a51, (int)DAT_006e8a00, 0xff);
        _f.local_100 = (int)DAT_006e8a00;
        if (FUN_0044d760(DAT_006e932c, (int)_f.local_e8, _f.local_100, 0x104) == 7) {
            return 0;
        }
    }
    if (FUN_0045c000(param_1, param_4) == 0) {
        LoadStringA(DAT_006f7348, 0x3bb1, (int)DAT_006dace0, 0xff);
        _f.local_104 = (int)DAT_006dace0;
        sprintf((int)_f.local_e8, _f.local_104, *(int *)(DAT_0071d330 + param_3 * 4));
        LoadStringA(DAT_006f7348, 0x1a51, (int)DAT_006e8a00, 0xff);
        _f.local_108 = (int)DAT_006e8a00;
        FUN_0044d8a0(DAT_006e932c, (int)_f.local_e8, _f.local_108, 0);
        return 0;
    }
    _f.local_f4 = *(int *)(DAT_006b2250 + ((param_3 << 4) + param_4) * 6);
    if ((unsigned int)*(int *)(DAT_0069f4ec + param_1 * 0xe78) >= _f.local_f4 && FUN_004c17b0(param_1, 0xa) == 1) {
        _f.local_ec = 1;
        FUN_00475390(param_1, 0xf, _f.local_f4);
        *(short *)(DAT_006b47ae + param_1 * 0x1b0 + param_3 * 2 + param_2 * 0x90) = 0x64;
        if (*(unsigned char *)(DAT_0069f159 + param_3 + param_1 * 0xe78) < _f.local_f8 && param_3 != 0xa) {
            *(char *)(DAT_006b47d6 + param_1 * 0x1b0 + param_2 * 0x90 + param_3) = 0;
        }
        *(short *)(DAT_006b47f4 + param_1 * 0x1b0 + param_2 * 0x90) = FUN_00459eb0(param_1, param_2);
        FUN_00456dc0(param_1, param_2, param_3, param_4, 1);
        *(char *)(DAT_0069f159 + param_3 + param_1 * 0xe78) = *(unsigned char *)(DAT_0069f159 + param_3 + param_1 * 0xe78) > _f.local_f8 ? *(unsigned char *)(DAT_0069f159 + param_3 + param_1 * 0xe78) : _f.local_f8;
        if (param_5 == 1 && *(unsigned char *)(DAT_0069eb3b + param_1 * 0xe78) == 1) {
            if (param_3 >= 0xb) {
                _f.local_f0 = param_3 - 0xb;
            }
            else {
                _f.local_f0 = param_3;
            }
            sprintf((int)_f.local_e8, (int)DAT_007179a0, param_3);
            FUN_00403460((int)_f.local_e8, _f.local_f0 * 0x14a0 + DAT_006dc704, 0x14a0, param_4);
        }
    }
    else {
        if (*(unsigned char *)(DAT_0069eb3b + param_1 * 0xe78) == 1) {
            _f.local_f4 = *(int *)(DAT_006b2250 + ((param_3 << 4) + param_4) * 6);
            if ((unsigned int)*(int *)(DAT_0069f4ec + param_1 * 0xe78) < _f.local_f4) {
                LoadStringA(DAT_006f7348, 0x1a53, (int)DAT_006e8a00, 0xff);
                _f.local_10c = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x1a52, (int)DAT_006dace0, 0xff);
                _f.local_110 = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_110, _f.local_10c, 0);
            }
        }
    }
    return _f.local_ec;
}
