// MATCH: exact
// Oracle function at virtual address 0x00463140.

extern char DAT_00459110[];
extern unsigned char DAT_00681188;
extern unsigned char DAT_00681194;
extern unsigned char DAT_006909da;
extern int DAT_00695f00;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_0069f03d[];
extern char DAT_0069f050[];
extern char DAT_0069f16c[];
extern char DAT_006b2250[];
extern int DAT_006be744;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern int DAT_006e8ed0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_00715088;
extern char DAT_00715f80[];
extern char DAT_00717ad0[];
extern char DAT_00717ad4[];
extern char DAT_0071d330[];
extern int FUN_00406de0();
extern int FUN_004097f0();
extern int FUN_0044ad40();
extern int FUN_0045b510();
extern int FUN_0045b630();
extern int FUN_00476d50();
extern int FUN_004a63f0();
extern int FUN_004c9950();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_00463140(void)
{
#pragma pack(push, 1)
    struct {
        int local_d8;
        int local_d4;
        int local_d0;
        int local_cc;
        int local_c8;
        int local_c4;
        int local_c0;
        int local_bc;
        int local_b8;
        int local_b4;
        int local_b0;
        int local_ac;
        int local_a8;
        char local_a4[4];
        int local_a0;
        int local_9c;
        int local_98;
        int local_94;
        char local_90[140];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_ac = DAT_00681188;
    _f.local_a0 = 0;
    _f.local_94 = 0x14;
    _f.local_9c = 0x56;
    _f.local_4 = 0;
    for (_f.local_ac = DAT_00681188; DAT_00681194 + DAT_00681188 > _f.local_ac; _f.local_ac++) {
        if (DAT_00681188 != 0x13 || *(unsigned char *)(DAT_0069f050 + (_f.local_ac - DAT_00681188) + DAT_0069c994 * 0xe78) != 0) {
            FUN_0044ad40(2, DAT_00715088 - 1, 1);
            break;
        }
    }
    if (DAT_0069c99c != -1) {
        if (DAT_0069c99c >= 0x13) {
            LoadStringA(DAT_006f7348, 0x1f3e, (int)DAT_006dace0, 0xff);
            _f.local_b4 = (int)DAT_006dace0;
            sprintf((int)_f.local_90, _f.local_b4, *(int *)(DAT_0071d330 + DAT_0069c99c * 4), ((unsigned char (*)[3704])(DAT_0069f03d + DAT_0069c99c))[DAT_0069c994][0] / 0xa);
            FUN_00406de0((int)_f.local_90, _f.local_94, 0xe6, 0, 0x64);
        }
        else {
            LoadStringA(DAT_006f7348, 0x1f36, (int)DAT_006dace0, 0xff);
            _f.local_b8 = (int)DAT_006dace0;
            sprintf((int)_f.local_90, _f.local_b8, *(int *)(DAT_0071d330 + DAT_0069c99c * 4));
            FUN_00406de0((int)_f.local_90, _f.local_9c, 0xe6, 0, 0x64);
            _f.local_a0 = FUN_004c9950(DAT_0069c994, DAT_0069c99c);
            FUN_004097f0((DAT_0069c99c - DAT_00681188) * 2 + 1, _f.local_94 + DAT_006e8eec, DAT_006be744 + 0xe8, 0x3c, 0x2c, DAT_006e8ed0);
            _f.local_b0 = FUN_0045b510(DAT_0069c994, DAT_0069c99c, _f.local_a0);
            if (*(unsigned char *)(DAT_0069f16c + DAT_0069c994 * 0xe78 + _f.local_a0 + DAT_0069c99c * 0x10) == *(unsigned char *)(DAT_00715f80 + DAT_0069c99c) - 1) {
                _f.local_a0 = *(unsigned char *)(DAT_00715f80 + DAT_0069c99c) - 1;
            }
            LoadStringA(DAT_006f7348, 0x222a, (int)DAT_006dace0, 0xff);
            _f.local_bc = (int)DAT_006dace0;
            sprintf((int)_f.local_90, _f.local_bc, FUN_0045b630(DAT_0069c994, DAT_0069c998, DAT_0069c99c, _f.local_a0, (int)_f.local_a4), _f.local_b0);
            FUN_00406de0((int)_f.local_90, _f.local_9c, 0xf6, 0, 0xdc);
            _f.local_a0 = FUN_004c9950(DAT_006dc7e0, DAT_0069c99c);
            FUN_004097f0((DAT_0069c99c - DAT_00681188) * 2 + 1, _f.local_94 + DAT_006e8eec, DAT_006be744 + 0xe6, 0x3c, 0x2c, DAT_006e8ed0);
            _f.local_b0 = FUN_0045b510(DAT_006dc7e0, DAT_0069c99c, _f.local_a0);
            if (*(unsigned char *)(DAT_0069f16c + DAT_006dc7e0 * 0xe78 + _f.local_a0 + DAT_0069c99c * 0x10) == *(unsigned char *)(DAT_00715f80 + DAT_0069c99c) - 1) {
                _f.local_a0 = *(unsigned char *)(DAT_00715f80 + DAT_0069c99c) - 1;
            }
            LoadStringA(DAT_006f7348, 0x222b, (int)DAT_006dace0, 0xff);
            _f.local_c0 = (int)DAT_006dace0;
            sprintf((int)_f.local_90, _f.local_c0, FUN_0045b630(DAT_0069c994, DAT_0069c998, DAT_0069c99c, _f.local_a0, (int)_f.local_a4), _f.local_b0);
            FUN_00406de0((int)_f.local_90, _f.local_9c, 0x106, 0, 0xdc);
        }
    }
    _f.local_a0 = 0;
    LoadStringA(DAT_006f7348, 0x222c, (int)DAT_006dace0, 0xff);
    _f.local_c4 = (int)DAT_006dace0;
    FUN_00406de0(_f.local_c4, _f.local_94, 0x22, 0, 0x64);
    if (DAT_006909da == 1) {
        if (DAT_0069c99c < 0x13) {
            _f.local_9c = 0xc8;
            LoadStringA(DAT_006f7348, 0x222d, (int)DAT_006dace0, 0xff);
            _f.local_c8 = (int)DAT_006dace0;
            FUN_00406de0(_f.local_c8, _f.local_9c, 0x22, 0, 0x64);
        }
        else {
            _f.local_9c = 0xc8;
            LoadStringA(DAT_006f7348, 0x222d, (int)DAT_006dace0, 0xff);
            _f.local_cc = (int)DAT_006dace0;
            FUN_00406de0(_f.local_cc, _f.local_9c, 0x22, 0, 0x64);
        }
    }
    else {
        _f.local_9c = 0xc8;
        LoadStringA(DAT_006f7348, 0x222e, (int)DAT_006dace0, 0xff);
        _f.local_d0 = (int)DAT_006dace0;
        FUN_00406de0(_f.local_d0, _f.local_9c, 0x22, 0, 0x64);
    }
    _f.local_4 = 0;
    for (_f.local_ac = DAT_00681188; DAT_00681194 + DAT_00681188 > _f.local_ac; _f.local_ac++) {
        if (_f.local_ac == DAT_0069c99c) {
            _f.local_98 = 0xdc;
        }
        else {
            _f.local_98 = 0xb;
        }
        if (DAT_00695f00 == (int)DAT_00459110) {
            _f.local_a8 = FUN_00476d50(DAT_0069c994, _f.local_ac - DAT_00681188);
        }
        else {
            if (DAT_006909da == 1) {
                _f.local_a8 = *(int *)(DAT_006b2250 + (*(unsigned char *)(DAT_00715f80 + _f.local_ac) + (_f.local_ac << 4) - 1) * 6);
            }
            else {
                _f.local_a8 = *(int *)(DAT_006b2250 + (*(unsigned char *)(DAT_00715f80 + _f.local_ac) + (_f.local_ac << 4) - 1) * 6) >> 3;
            }
        }
        if (_f.local_ac == 0xf) {
            _f.local_a8 = *(int *)(DAT_006b2250 + (*(unsigned char *)(DAT_00715f80 + _f.local_ac) + (_f.local_ac << 4) - 2) * 6) >> 3;
        }
        if ((DAT_00681188 != 0x13 || *(unsigned char *)(DAT_0069f050 + (_f.local_ac - DAT_00681188) + DAT_0069c994 * 0xe78) != 0) && _f.local_ac != 0x12 && _f.local_ac != 0x10) {
            FUN_00406de0(*(int *)(DAT_0071d330 + _f.local_ac * 4), _f.local_94, _f.local_a0 * 0x12 + 0x32, 0, _f.local_98);
            _f.local_4++;
            if (DAT_006909da == 1) {
                LoadStringA(DAT_006f7348, 0x1f37, (int)DAT_006dace0, 0xff);
                _f.local_d4 = (int)DAT_006dace0;
                sprintf((int)_f.local_90, _f.local_d4, FUN_004a63f0((int)DAT_00717ad0, _f.local_a8));
                FUN_00406de0((int)_f.local_90, _f.local_9c, _f.local_a0 * 0x12 + 0x32, 0, _f.local_98);
            }
            else {
                FUN_00406de0(FUN_004a63f0((int)DAT_00717ad4, _f.local_a8), _f.local_9c, _f.local_a0 * 0x12 + 0x32, 0, _f.local_98);
            }
            _f.local_a0++;
        }
    }
    if (_f.local_4 == 0) {
        LoadStringA(DAT_006f7348, 0x240d, (int)DAT_006dace0, 0xff);
        _f.local_d8 = (int)DAT_006dace0;
        FUN_00406de0(_f.local_d8, _f.local_94, 0x40, 0, 0xdc);
    }
}
