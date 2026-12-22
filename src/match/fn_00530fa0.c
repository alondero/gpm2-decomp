// MATCH: exact
// Oracle function at virtual address 0x00530fa0.

extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern short DAT_006b1fac;
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071c7d0[];
extern char DAT_0071c7e0[];
extern int FUN_004039a0();
extern int FUN_004087b0();
extern int FUN_0040bd30();
extern int FUN_0044d6a0();
extern int FUN_004aa220();
extern int FUN_004aae80();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_00530fa0(int param_1)
{
#pragma pack(push, 1)
    struct {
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
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_ec = param_1;
    _f.local_e4 = _f.local_ec;
    _f.local_dc = 0;
    _f.local_4 = 0x32;
    _f.local_8 = 0x9b;
    _f.local_c = 0xdc;
    _f.local_d8 = 0x122;
    FUN_004aa220();
    FUN_004aae80();
    FUN_0044d6a0(0, 0, 0x280, 0x1cc);
    return;
    FUN_0040bd30(0x5e);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x26ce, (int)DAT_006dace0, 0xff);
    _f.local_f8 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_f8, 0x32, 0x32, 6);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x26cf, (int)DAT_006dace0, 0xff);
    _f.local_fc = (int)DAT_006dace0;
    FUN_004039a0(_f.local_fc, 0x32, 0x46, 0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x26d0, (int)DAT_006dace0, 0xff);
    _f.local_100 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_100, _f.local_4, 0x78, 0);
    LoadStringA(DAT_006f7348, 0x26d1, (int)DAT_006dace0, 0xff);
    _f.local_104 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_104, _f.local_8, 0x78, 0);
    LoadStringA(DAT_006f7348, 0x26d2, (int)DAT_006dace0, 0xff);
    _f.local_108 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_108, _f.local_c, 0x78, 0);
    LoadStringA(DAT_006f7348, 0x26d3, (int)DAT_006dace0, 0xff);
    _f.local_10c = (int)DAT_006dace0;
    FUN_004039a0(_f.local_10c, _f.local_d8, 0x78, 0);
    _f.local_e8 = 0;
    _f.local_e0 = *(unsigned char *)(_f.local_ec);
    DAT_006b1fac = DAT_006b1fac - _f.local_e0;
    _f.local_ec += 8;
    _f.local_ec += 8;
    for (_f.local_f4 = 0; _f.local_f4 < _f.local_e0; _f.local_f4++) {
        if (_f.local_f4 < 0x10) {
            _f.local_f0 = (_f.local_f4 << 4) + 0x8a;
            DAT_006dd4f8 = *(char *)(_f.local_ec + 3);
            FUN_004039a0(FUN_004087b0(*(unsigned char *)(_f.local_ec)), _f.local_4, _f.local_f0, 0);
            FUN_004039a0((int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + *(unsigned char *)(_f.local_ec + 1) * 0xe78) * 0x14), _f.local_8, _f.local_f0, 0);
            if (*(unsigned char *)(_f.local_ec + 4) < 0 || *(unsigned char *)(_f.local_ec + 4) > 3) {
                LoadStringA(DAT_006f7348, 0x26d4, (int)DAT_006dace0, 0xff);
                _f.local_110 = (int)DAT_006dace0;
                FUN_004039a0(_f.local_110, _f.local_d8, _f.local_f0, 0);
            }
            else {
                sprintf((int)_f.local_d4, (int)DAT_0071c7d0, *(unsigned char *)(_f.local_ec + 4), *(unsigned char *)(_f.local_ec + 5), *(short *)(_f.local_ec + 6));
                FUN_004039a0((int)_f.local_d4, _f.local_d8, _f.local_f0, 0);
            }
            _f.local_ec += 8;
            sprintf((int)_f.local_d4, (int)DAT_0071c7e0, *(unsigned char *)(_f.local_ec + 4), *(unsigned char *)(_f.local_ec + 5), *(short *)(_f.local_ec + 6));
            FUN_004039a0((int)_f.local_d4, _f.local_c, _f.local_f0, 0);
            _f.local_ec += 8;
        }
    }
    _f.local_ec = _f.local_e4;
    DAT_006dd4f8 = 0x64;
    LoadStringA(DAT_006f7348, 0x2670, (int)DAT_006dace0, 0xff);
    _f.local_114 = (int)DAT_006dace0;
    sprintf((int)_f.local_d4, _f.local_114, *(unsigned char *)(_f.local_ec + 4), *(unsigned char *)(_f.local_ec + 5), *(short *)(_f.local_ec + 6));
    FUN_004039a0((int)_f.local_d4, 0x32, _f.local_f0 + 0x20, 0);
    _f.local_ec += 8;
    LoadStringA(DAT_006f7348, 0x26d5, (int)DAT_006dace0, 0xff);
    _f.local_118 = (int)DAT_006dace0;
    sprintf((int)_f.local_d4, _f.local_118, *(unsigned char *)(_f.local_ec + 4), *(unsigned char *)(_f.local_ec + 5), *(short *)(_f.local_ec + 6));
    FUN_004039a0((int)_f.local_d4, 0x32, _f.local_f0 + 0x30, 0);
    FUN_0044d6a0(0, 0, 0x280, 0x1cc);
}
