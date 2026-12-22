// MATCH: exact
// Oracle function at virtual address 0x00525ae0.

extern char DAT_00407550[];
extern char DAT_00525f40[];
extern char DAT_00526520[];
extern unsigned short DAT_00645fe0;
extern unsigned short DAT_00645fe4;
extern short DAT_0066d264;
extern char DAT_0066e4e0[];
extern char DAT_0069eb3b[];
extern char DAT_0069f621[];
extern char DAT_0069f622[];
extern char DAT_006dace0[];
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_0071760c;
extern char DAT_0071c4b0[];
extern char DAT_0071c4cc[];
extern char DAT_0071c4d8[];
extern char DAT_0071c4dc[];
extern char DAT_0071c4e0[];
extern char DAT_0071c4e4[];
extern char DAT_0071c4e8[];
extern char DAT_0071c4ec[];
extern int FUN_00403340();
extern int FUN_004112e0();
extern int FUN_00411d80();
extern int FUN_0044e0e0();
extern int FUN_0044e240();
extern int FUN_0044ead0();
extern int FUN_00450010();
extern int FUN_004a2050();
extern int FUN_004f8bf0();
extern int FUN_0050ac70();
extern int FUN_00526e60();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00525ae0(void)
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

    FUN_0050ac70();
    FUN_00526e60();
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340((int)DAT_0071c4b0, DAT_006f7344, 0xa000);
    FUN_00403340("tv_key.edy", DAT_006f7344 + 0xa000, 0x4b0);
    if (FUN_004112e0() != 0) {
        FUN_004a2050((int)DAT_00407550, 0);
        FUN_00411d80((int)DAT_0071c4cc, 0x104);
    }
    FUN_004f8bf0();
    FUN_0044e0e0((int)DAT_00525f40, (int)DAT_00526520, (int)DAT_00407550);
    FUN_0044e240(2, (int)DAT_0071c4d8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    FUN_0044e240(-1, (int)DAT_0071c4dc, 0xaa, 0x188, 1, 0, 0, (DAT_0066d264 == 0 ? 0 : 2) + 0xb, 0x8000);
    FUN_00450010(DAT_0071760c - 1);
    FUN_0044e240(-2, (int)DAT_0071c4e0, 0xaa, 0x1a6, 1, 0, 0, (DAT_00645fe0 == 0 ? 0 : 2) + 0xb, 0x8000);
    FUN_0044e240(-3, (int)DAT_0071c4e4, 0x10e, 0x1a6, 1, 0, 0, DAT_00645fe0 == 0 ? 0xd : 0xb, 0x8000);
    LoadStringA(DAT_006f7348, 0x2684, (int)DAT_006dace0, 0xff);
    _f.local_28 = (int)DAT_006dace0;
    FUN_0044e240(-4, _f.local_28, 0x168, 0x1a4, 2, 1, 1, 0, 0);
    FUN_0044e240(-5, (int)DAT_0071c4e8, 0xaa, 0x16a, 1, 0, 0, (DAT_00645fe4 == 0 ? 0 : 2) + 0xb, 0x8000);
    FUN_00450010(DAT_0071760c - 1);
    _f.local_1c = 0xd;
    _f.local_20 = 0;
    _f.local_18 = 0;
    for (_f.local_14 = 0; _f.local_14 < 0xd; _f.local_14++) {
        if (*(unsigned char *)(DAT_0069eb3b + _f.local_14 * 0xe78) != 2) {
            if (*(char *)(DAT_0069f621 + _f.local_14 * 0xe78) >= 0) {
                _f.local_18++;
            }
            if (*(char *)(DAT_0069f622 + _f.local_14 * 0xe78) >= 0) {
                _f.local_18++;
            }
        }
    }
    _f.local_18 = _f.local_1c & -2;
    for (_f.local_14 = 0; _f.local_1c * 2 > _f.local_14; _f.local_14++) {
        if (*(unsigned char *)(DAT_0069eb3b + (_f.local_14 >> 1) * 0xe78) != 2) {
            _f.local_24 = *(char *)(DAT_0069f621 + (_f.local_14 & 1) + (_f.local_14 >> 1) * 0xe78);
            if (_f.local_24 >= 0) {
                _f.local_10 = 0;
                for (_f.local_4 = 0; _f.local_4 < 4; _f.local_4++) {
                    _f.local_c = ((_f.local_20 + 0) < _f.local_18 ? 0x14 : 0x14a) + _f.local_4 * 0x14 + 0x82;
                    if (_f.local_4 == 3) {
                        _f.local_c += 0xa;
                        _f.local_8 = 0x63 - (_f.local_10 == 0 ? 2 : 0);
                    }
                    else {
                        _f.local_8 = 0xb;
                        if ((1 << _f.local_4 & *(unsigned char *)(DAT_0066e4e0 + _f.local_24)) != 0) {
                            _f.local_8 += 2;
                            _f.local_10 = 1;
                        }
                    }
                    if ((_f.local_20 + 0) >= _f.local_18) {
                        _f.local_2c = (_f.local_20 - _f.local_18) * 0x14;
                    }
                    else {
                        _f.local_2c = _f.local_20 * 0x14;
                    }
                    FUN_0044e240((_f.local_24 << 8) + _f.local_4, (int)DAT_0071c4ec, _f.local_c, _f.local_2c + 0x57, 1, 0, 0, _f.local_8, 0x8000);
                }
                _f.local_20++;
            }
        }
    }
    FUN_0044ead0(0);
}
