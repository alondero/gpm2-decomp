// MATCH: exact
// Oracle function at virtual address 0x004f3110.

extern int DAT_005b0220;
extern int DAT_0069c998;
extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern char DAT_0069eb3b[];
extern char DAT_0069eb3c[];
extern char DAT_0069eb44[];
extern char DAT_0069eb48[];
extern char DAT_0069eb50[];
extern char DAT_006be750[];
extern char DAT_006bec10[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern char DAT_006dfa30[];
extern char DAT_006e8b10[];
extern int DAT_006f7348;
extern int FUN_00406de0();
extern int FUN_0044af20();
extern int FUN_004f3660();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004f3110(void)
{
#pragma pack(push, 1)
    struct {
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
        char local_a4[152];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_b0 = 0;
    _f.local_c = 0x32;
    _f.local_4 = 0;
    _f.local_8 = 0x28;
    FUN_0044af20(0xd4, 0xa6, 0x125, 0x59, 3);
    DAT_006dd4f8 = 0xdc;
    switch (DAT_005b0220) {
    case 1:
        LoadStringA(DAT_006f7348, 0x22ec, (int)DAT_006dace0, 0xff);
        _f.local_b4 = (int)DAT_006dace0;
        sprintf((int)_f.local_a4, _f.local_b4, (int)(DAT_006bec10 + DAT_0069c998 * 0x24));
        _f.local_ac = *(unsigned char *)(DAT_0069eb3c + _f.local_b0 * 0xe78);
        break;
    case 2:
        LoadStringA(DAT_006f7348, 0x22ec, (int)DAT_006dace0, 0xff);
        _f.local_b8 = (int)DAT_006dace0;
        sprintf((int)_f.local_a4, _f.local_b8, (int)(DAT_006e8b10 + DAT_0069c998 * 0x24));
        _f.local_ac = *(unsigned char *)(DAT_0069eb48 + _f.local_b0 * 0xe78);
        break;
    case 3:
        LoadStringA(DAT_006f7348, 0x22ec, (int)DAT_006dace0, 0xff);
        _f.local_bc = (int)DAT_006dace0;
        sprintf((int)_f.local_a4, _f.local_bc, (int)(DAT_006be750 + DAT_0069c998 * 0x24));
        _f.local_ac = *(unsigned char *)(DAT_0069eb44 + _f.local_b0 * 0xe78);
        break;
    case 4:
        LoadStringA(DAT_006f7348, 0x22ec, (int)DAT_006dace0, 0xff);
        _f.local_c0 = (int)DAT_006dace0;
        sprintf((int)_f.local_a4, _f.local_c0, (int)(DAT_006dfa30 + DAT_0069c998 * 0x24));
        _f.local_ac = *(unsigned char *)(DAT_0069eb50 + _f.local_b0 * 0xe78);
        break;
    }
    FUN_00406de0((int)_f.local_a4, 0xf, 0x1e, 0, 0xdc);
    DAT_006dd4f8 = 0xb;
    _f.local_a8 = 0;
    for (; _f.local_b0 < 0xd; _f.local_b0++) {
        if (*(unsigned char *)(DAT_0069eb3b + _f.local_b0 * 0xe78) != 2) {
            if (_f.local_4 == 3) {
                _f.local_4 = 0;
                _f.local_c += 0x14;
            }
            switch (DAT_005b0220) {
            case 1:
                _f.local_ac = *(unsigned char *)(DAT_0069eb3c + _f.local_b0 * 0xe78);
                break;
            case 2:
                _f.local_ac = *(unsigned char *)(DAT_0069eb48 + _f.local_b0 * 0xe78);
                break;
            case 3:
                _f.local_ac = *(unsigned char *)(DAT_0069eb44 + _f.local_b0 * 0xe78);
                break;
            case 4:
                _f.local_ac = *(unsigned char *)(DAT_0069eb50 + _f.local_b0 * 0xe78);
                break;
            }
            if (_f.local_ac == DAT_0069c998) {
                FUN_00406de0((int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + _f.local_b0 * 0xe78) * 0x14), _f.local_4 * 0x5a + _f.local_8, _f.local_c, 0, DAT_006dd4f8);
                _f.local_4++;
                _f.local_a8++;
            }
        }
    }
    if (_f.local_a8 == 0) {
        LoadStringA(DAT_006f7348, 0x3b7d, (int)DAT_006dace0, 0xff);
        _f.local_c4 = (int)DAT_006dace0;
        FUN_00406de0(_f.local_c4, _f.local_8, _f.local_c, 0, 0xb);
    }
    LoadStringA(DAT_006f7348, 0x270e, (int)DAT_006dace0, 0xff);
    _f.local_c8 = (int)DAT_006dace0;
    FUN_00406de0(_f.local_c8, 0x12, 0x78, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x3aa6, (int)DAT_006dace0, 0xff);
    _f.local_cc = (int)DAT_006dace0;
    FUN_00406de0(_f.local_cc, 0x12, 0x9b, 0, 0xdc);
    FUN_004f3660(0);
}
