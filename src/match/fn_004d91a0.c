// MATCH: exact
// Oracle function at virtual address 0x004d91a0.

extern char DAT_005beb92[];
extern char DAT_005beb96[];
extern char DAT_005beb9a[];
extern char DAT_005beba2[];
extern char DAT_005beba6[];
extern char DAT_005bebaa[];
extern char DAT_005bebae[];
extern int DAT_0069c99c;
extern char DAT_0069f050[];
extern char DAT_006aceb0[];
extern char DAT_006b10e0[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_006e8a00[];
extern int DAT_006f7348;
extern char DAT_0071d330[];
extern char DAT_0071e6f8[];
extern int FUN_004039a0();
extern int FUN_00427c40();
extern int FUN_00441650();
extern int FUN_004416b0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004d91a0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_284;
        int local_280;
        int local_27c;
        int local_278;
        int local_274;
        int local_270;
        int local_26c;
        int local_268;
        int local_264;
        int local_260;
        int local_25c;
        int local_258;
        int local_254;
        int local_250;
        int local_24c;
        int local_248;
        int local_244;
        int local_240;
        int local_23c;
        int local_238;
        int local_234;
        int local_230;
        int local_22c;
        int local_228;
        int local_224;
        int local_220;
        int local_21c;
        int local_218;
        int local_214;
        int local_210;
        char local_20c[252];
        int local_110;
        int local_10c;
        int local_108;
        int local_104;
        char local_100[252];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10c = 0x8c;
    if (*(int *)(DAT_005beb92 + param_1 * 0xb7c + DAT_0069c99c * 0x2a) == 5) {
        LoadStringA(DAT_006f7348, 0x3b7f, (int)DAT_006dace0, 0xff);
        _f.local_210 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_210, 0x78, 0x64, 0);
    }
    else {
        LoadStringA(DAT_006f7348, 0xbb8, (int)DAT_006dace0, 0xff);
        _f.local_214 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_214, 0x78, 0x64, 0);
    }
    _f.local_110 = (int)(DAT_006b10e0 + FUN_00441650(param_1) * 0x14);
    LoadStringA(DAT_006f7348, 0xbdc, (int)DAT_006dace0, 0xff);
    _f.local_218 = (int)DAT_006dace0;
    sprintf((int)_f.local_20c, _f.local_218, _f.local_110);
    switch (*(int *)(DAT_005beb92 + param_1 * 0xb7c + DAT_0069c99c * 0x2a)) {
    case 5:
        _f.local_108 = *(int *)(DAT_005beb9a + param_1 * 0xb7c + DAT_0069c99c * 0x2a);
        if (_f.local_108 != 0) {
            LoadStringA(DAT_006f7348, *(int *)(DAT_005beb96 + param_1 * 0xb7c + DAT_0069c99c * 0x2a) + 0x1cca, (int)DAT_006e8a00, 0xff);
            _f.local_21c = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x3b80, (int)DAT_006dace0, 0xff);
            _f.local_220 = (int)DAT_006dace0;
            sprintf((int)_f.local_100, _f.local_220, _f.local_21c, _f.local_108);
        }
        else {
            LoadStringA(DAT_006f7348, *(int *)(DAT_005beb96 + param_1 * 0xb7c + DAT_0069c99c * 0x2a) + 0x1cca, (int)DAT_006e8a00, 0xff);
            _f.local_224 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x3b7e, (int)DAT_006dace0, 0xff);
            _f.local_228 = (int)DAT_006dace0;
            sprintf((int)_f.local_100, _f.local_228, _f.local_224);
        }
        FUN_004039a0((int)_f.local_100, 0x78, _f.local_10c, 0);
        break;
    case 0:
        LoadStringA(DAT_006f7348, 0xbb9, (int)DAT_006dace0, 0xff);
        _f.local_22c = (int)DAT_006dace0;
        sprintf((int)_f.local_100, _f.local_22c, *(int *)(DAT_0071e6f8 + *(int *)(DAT_005beb96 + param_1 * 0xb7c + DAT_0069c99c * 0x2a) * 4));
        FUN_004039a0((int)_f.local_100, 0x78, _f.local_10c, 0);
        _f.local_10c += 0x10;
        _f.local_108 = *(int *)(DAT_005beb9a + param_1 * 0xb7c + DAT_0069c99c * 0x2a);
        if ((_f.local_108 & 0x20) != 0) {
            LoadStringA(DAT_006f7348, 0xbbc, (int)DAT_006dace0, 0xff);
            _f.local_230 = (int)DAT_006dace0;
            FUN_004039a0(_f.local_230, 0x78, _f.local_10c, 0);
            _f.local_10c += 0x14;
        }
        else {
            _f.local_4 = (unsigned int)(*(int *)(DAT_005beba2 + param_1 * 0xb7c + DAT_0069c99c * 0x2a) * 0x64) / *(int *)(DAT_005bebae + param_1 * 0xb7c + DAT_0069c99c * 0x2a);
            if ((unsigned int)_f.local_4 >= 0x64) {
                _f.local_4 = 0x63;
            }
            if ((_f.local_108 & 2) != 0) {
                LoadStringA(DAT_006f7348, 0xbbd, (int)DAT_006dace0, 0xff);
                _f.local_234 = (int)DAT_006dace0;
                sprintf((int)_f.local_100, _f.local_234, _f.local_4);
                _f.local_10c += 0x10;
                FUN_004039a0((int)_f.local_100, 0x78, _f.local_10c, 0);
            }
            else {
                _f.local_10c += 0x10;
                LoadStringA(DAT_006f7348, 0xbbe, (int)DAT_006dace0, 0xff);
                _f.local_238 = (int)DAT_006dace0;
                FUN_004039a0(_f.local_238, 0x78, _f.local_10c, 0);
            }
            if ((unsigned int)_f.local_4 > 0x32) {
                _f.local_4 = (unsigned int)(*(int *)(DAT_005beba6 + param_1 * 0xb7c + DAT_0069c99c * 0x2a) * 0x64) / *(int *)(DAT_005bebae + param_1 * 0xb7c + DAT_0069c99c * 0x2a);
                if ((unsigned int)_f.local_4 >= 0x64) {
                    _f.local_4 = 0x63;
                }
                if ((_f.local_108 & 4) != 0) {
                    _f.local_10c += 0x10;
                    LoadStringA(DAT_006f7348, 0xbbf, (int)DAT_006dace0, 0xff);
                    _f.local_23c = (int)DAT_006dace0;
                    FUN_004039a0(_f.local_23c, 0x78, _f.local_10c, 0);
                }
                else {
                    if ((_f.local_108 & 8) != 0) {
                        LoadStringA(DAT_006f7348, 0xbc0, (int)DAT_006dace0, 0xff);
                        _f.local_240 = (int)DAT_006dace0;
                        sprintf((int)_f.local_100, _f.local_240, _f.local_4);
                        _f.local_10c += 0x10;
                        FUN_004039a0((int)_f.local_100, 0x78, _f.local_10c, 0);
                    }
                }
                _f.local_4 = (unsigned int)(*(int *)(DAT_005beba6 + param_1 * 0xb7c + DAT_0069c99c * 0x2a) * 0x64) / *(int *)(DAT_005bebae + param_1 * 0xb7c + DAT_0069c99c * 0x2a);
                if ((_f.local_108 & 0x10) == 0 && (_f.local_108 & 0x40) != 0 && (unsigned int)_f.local_4 > 0x32) {
                    _f.local_4 = (unsigned int)(*(int *)(DAT_005bebaa + param_1 * 0xb7c + DAT_0069c99c * 0x2a) * 0x190) / *(int *)(DAT_005bebae + param_1 * 0xb7c + DAT_0069c99c * 0x2a);
                    if ((unsigned int)_f.local_4 >= 0x64) {
                        _f.local_4 = 0x63;
                    }
                    LoadStringA(DAT_006f7348, 0xbc2, (int)DAT_006dace0, 0xff);
                    _f.local_244 = (int)DAT_006dace0;
                    sprintf((int)_f.local_100, _f.local_244, _f.local_4);
                    _f.local_10c += 0x10;
                    FUN_004039a0((int)_f.local_100, 0x78, _f.local_10c, 0);
                    _f.local_110 = (int)(DAT_006aceb0 + FUN_004416b0(param_1) * 0x14);
                    LoadStringA(DAT_006f7348, 0xbdc, (int)DAT_006dace0, 0xff);
                    _f.local_248 = (int)DAT_006dace0;
                    sprintf((int)_f.local_20c, _f.local_248, _f.local_110);
                }
            }
        }
        _f.local_10c += 0x10;
        if ((_f.local_108 & 0x380) != 0) {
            LoadStringA(DAT_006f7348, 0xbc3, (int)DAT_006dace0, 0xff);
            _f.local_24c = (int)DAT_006dace0;
            FUN_004039a0(_f.local_24c, 0x78, _f.local_10c, 0);
            _f.local_104 = 0x78;
            _f.local_10c += 0x10;
            switch ((unsigned int)(_f.local_108 & 0x380) >> 7) {
            case 1:
                LoadStringA(DAT_006f7348, 0xbc4, (int)DAT_006dace0, 0xff);
                _f.local_250 = (int)DAT_006dace0;
                _f.local_104 = FUN_004039a0(_f.local_250, _f.local_104, _f.local_10c, 0);
                break;
            case 2:
                LoadStringA(DAT_006f7348, 0xbc5, (int)DAT_006dace0, 0xff);
                _f.local_254 = (int)DAT_006dace0;
                _f.local_104 = FUN_004039a0(_f.local_254, _f.local_104, _f.local_10c, 0);
                break;
            case 3:
                LoadStringA(DAT_006f7348, 0xbc6, (int)DAT_006dace0, 0xff);
                _f.local_258 = (int)DAT_006dace0;
                _f.local_104 = FUN_004039a0(_f.local_258, _f.local_104, _f.local_10c, 0);
                break;
            case 4:
                LoadStringA(DAT_006f7348, 0xbc7, (int)DAT_006dace0, 0xff);
                _f.local_25c = (int)DAT_006dace0;
                _f.local_104 = FUN_004039a0(_f.local_25c, _f.local_104, _f.local_10c, 0);
                break;
            case 5:
                LoadStringA(DAT_006f7348, 0xbc8, (int)DAT_006dace0, 0xff);
                _f.local_260 = (int)DAT_006dace0;
                _f.local_104 = FUN_004039a0(_f.local_260, _f.local_104, _f.local_10c, 0);
                break;
            case 6:
                LoadStringA(DAT_006f7348, 0xbc9, (int)DAT_006dace0, 0xff);
                _f.local_264 = (int)DAT_006dace0;
                _f.local_104 = FUN_004039a0(_f.local_264, _f.local_104, _f.local_10c, 0);
                break;
            case 7:
                LoadStringA(DAT_006f7348, 0xbca, (int)DAT_006dace0, 0xff);
                _f.local_268 = (int)DAT_006dace0;
                _f.local_104 = FUN_004039a0(_f.local_268, _f.local_104, _f.local_10c, 0);
                break;
            }
            LoadStringA(DAT_006f7348, 0xbcb, (int)DAT_006dace0, 0xff);
            _f.local_26c = (int)DAT_006dace0;
            FUN_004039a0(_f.local_26c, _f.local_104, _f.local_10c, 0);
            _f.local_10c += 0x10;
        }
        if (*(unsigned char *)(DAT_0069f050 + *(int *)(DAT_005beb96 + param_1 * 0xb7c + DAT_0069c99c * 0x2a) + DAT_006dc7e0 * 0xe78) >= 0xa) {
            LoadStringA(DAT_006f7348, 0xbdb, (int)DAT_006dace0, 0xff);
            _f.local_270 = (int)DAT_006dace0;
            sprintf((int)_f.local_100, _f.local_270, *(unsigned char *)(DAT_0069f050 + *(int *)(DAT_005beb96 + param_1 * 0xb7c + DAT_0069c99c * 0x2a) + DAT_006dc7e0 * 0xe78) / 0xa);
            _f.local_10c += 0x10;
            FUN_004039a0((int)_f.local_100, 0x78, _f.local_10c, 0);
        }
        break;
    case 3:
        _f.local_108 = 0x20d0;
        if (*(int *)(DAT_005beb96 + param_1 * 0xb7c + DAT_0069c99c * 0x2a) == 0) {
            _f.local_108++;
        }
        LoadStringA(DAT_006f7348, _f.local_108, (int)DAT_006dace0, 0xff);
        _f.local_274 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_274, 0x78, _f.local_10c, 0);
        _f.local_10c += 0x10;
        break;
    case 1:
        LoadStringA(DAT_006f7348, 0x20d2, (int)DAT_006dace0, 0xff);
        _f.local_278 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_278, 0x78, _f.local_10c, 0);
        _f.local_10c += 0x10;
        break;
    case 2:
        LoadStringA(DAT_006f7348, 0x20d3, (int)DAT_006dace0, 0xff);
        _f.local_27c = (int)DAT_006dace0;
        sprintf((int)_f.local_100, _f.local_27c, *(int *)(DAT_005beb96 + param_1 * 0xb7c + DAT_0069c99c * 0x2a));
        _f.local_104 = FUN_004039a0((int)_f.local_100, 0x78, _f.local_10c, 0);
        _f.local_10c += 0x1e;
        LoadStringA(DAT_006f7348, 0x20d4, (int)DAT_006dace0, 0xff);
        _f.local_280 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_280, 0x78, _f.local_10c, 0);
        break;
    case 4:
        LoadStringA(DAT_006f7348, 0x2359, (int)DAT_006dace0, 0xff);
        _f.local_284 = (int)DAT_006dace0;
        sprintf((int)_f.local_100, _f.local_284, *(int *)(DAT_0071d330 + *(int *)(DAT_005beb96 + param_1 * 0xb7c + DAT_0069c99c * 0x2a) * 4));
        FUN_004039a0((int)_f.local_100, 0x78, _f.local_10c, 0);
        break;
    }
    FUN_004039a0((int)_f.local_20c, 0x78, 0x57, 0);
    FUN_00427c40(_f.local_110, 0x122, _f.local_10c + 0x20, 0xb);
    DAT_006dd4f8 = 0xb;
    FUN_004039a0(_f.local_110, 0x122, _f.local_10c + 0x32, 0);
}
