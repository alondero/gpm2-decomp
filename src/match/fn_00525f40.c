// MATCH: exact
// Oracle function at virtual address 0x00525f40.

extern int DAT_00638ba8;
extern int DAT_00693034;
extern int DAT_00693038;
extern int DAT_00693074;
extern int DAT_00693078;
extern char DAT_0069eb32[];
extern char DAT_0069eb3b[];
extern char DAT_0069f621[];
extern char DAT_0069f622[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int FUN_004039a0();
extern int FUN_004087b0();
extern int FUN_004091c0();
extern int FUN_00409430();
extern int FUN_0040bd30();
extern int FUN_0040d810();
extern int FUN_00526450();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00525f40(void)
{
#pragma pack(push, 1)
    struct {
        int local_50;
        int local_4c;
        int local_48;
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

    FUN_0040bd30(0x65);
    LoadStringA(DAT_006f7348, 0x233f, (int)DAT_006dace0, 0xff);
    _f.local_30 = (int)DAT_006dace0;
    FUN_0040d810(_f.local_30, 0xb, 0x16, 0xa, 0, 0);
    LoadStringA(DAT_006f7348, 0x233f, (int)DAT_006dace0, 0xff);
    _f.local_34 = (int)DAT_006dace0;
    FUN_0040d810(_f.local_34, 9, 0x14, 0xdc, 0, 0);
    _f.local_24 = 0xd;
    _f.local_20 = 0;
    for (_f.local_1c = 0; (_f.local_1c + 0) < _f.local_24; _f.local_1c++) {
        if (*(unsigned char *)(DAT_0069eb3b + _f.local_1c * 0xe78) != 2) {
            if (*(char *)(DAT_0069f621 + _f.local_1c * 0xe78) >= 0) {
                _f.local_20++;
            }
            if (*(char *)(DAT_0069f622 + _f.local_1c * 0xe78) >= 0) {
                _f.local_20++;
            }
        }
    }
    _f.local_20 = _f.local_24 & -2;
    _f.local_10 = _f.local_24 * 2;
    _f.local_28 = 0;
    DAT_006dd4f8 = 0xb;
    for (_f.local_1c = 0; _f.local_10 > _f.local_1c; _f.local_1c++) {
        if (*(unsigned char *)(DAT_0069eb3b + (_f.local_1c >> 1) * 0xe78) != 2) {
            _f.local_2c = *(char *)(DAT_0069f621 + (_f.local_1c & 1) + (_f.local_1c >> 1) * 0xe78);
            if (_f.local_2c >= 0) {
                _f.local_8 = *(short *)(_f.local_2c * 0x606 + DAT_00638ba8 + 0x22);
                _f.local_24 = *(short *)(_f.local_2c * 0x606 + DAT_00638ba8 + 0x24);
                _f.local_c = FUN_004087b0(_f.local_8);
                if (_f.local_28 >= _f.local_20) {
                    _f.local_14 = 0x14a;
                }
                else {
                    _f.local_14 = 0x14;
                }
                if (_f.local_28 >= _f.local_20) {
                    _f.local_38 = (_f.local_28 - _f.local_20) * 0x14;
                }
                else {
                    _f.local_38 = _f.local_28 * 0x14;
                }
                FUN_00409430(*(unsigned char *)(DAT_0069eb32 + (_f.local_1c >> 1) * 0xe78), _f.local_14, _f.local_38 + 0x57, 0x20, 0x20, DAT_006f7344);
                if (_f.local_28 >= _f.local_20) {
                    _f.local_3c = (_f.local_28 - _f.local_20) * 0x14;
                }
                else {
                    _f.local_3c = _f.local_28 * 0x14;
                }
                FUN_004039a0(_f.local_c, _f.local_14 + 0x14, _f.local_3c + 0x57, 0);
                _f.local_28++;
            }
        }
    }
    LoadStringA(DAT_006f7348, 0x2749, (int)DAT_006dace0, 0xff);
    _f.local_40 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_40, 0x14, 0x159, 0);
    for (_f.local_4 = 0; _f.local_4 < 3; _f.local_4++) {
        _f.local_14 = _f.local_4 * 0x14 + 0x96;
        FUN_004091c0(_f.local_4, _f.local_14, 0x3e, 0x14, 0x14, DAT_006f7344 + 0xa000);
        _f.local_14 = _f.local_4 * 0x14 + 0x1cc;
        FUN_004091c0(_f.local_4, _f.local_14, 0x3e, 0x14, 0x14, DAT_006f7344 + 0xa000);
        if (_f.local_4 < 3) {
            _f.local_18 = _f.local_4 * 0x15 + 0x16b;
            _f.local_14 = 0x14;
            FUN_004091c0(_f.local_4, _f.local_14, _f.local_18, 0x14, 0x14, DAT_006f7344 + 0xa000);
        }
        LoadStringA(DAT_006f7348, _f.local_4 + 0x206c, (int)DAT_006dace0, 0xff);
        _f.local_44 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_44, _f.local_14 + 0x19, _f.local_18 + 2, 0);
    }
    LoadStringA(DAT_006f7348, 0x2521, (int)DAT_006dace0, 0xff);
    _f.local_48 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_48, DAT_00693034 + 0x1c, DAT_00693038 - 0x14, 0);
    LoadStringA(DAT_006f7348, 0x2685, (int)DAT_006dace0, 0xff);
    _f.local_4c = (int)DAT_006dace0;
    FUN_004039a0(_f.local_4c, DAT_00693034 + 0x1c, DAT_00693038 + 4, 0);
    LoadStringA(DAT_006f7348, 0x2686, (int)DAT_006dace0, 0xff);
    _f.local_50 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_50, DAT_00693074 + 0x1c, DAT_00693078 + 4, 0);
    FUN_00526450(0);
}
