// MATCH: exact
// Oracle function at virtual address 0x004e5b00.

extern char DAT_005b7980[];
extern char DAT_005b7981[];
extern int DAT_0069c994;
extern char DAT_0069def0[];
extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern char DAT_0069eb31[];
extern char DAT_0069eb33[];
extern char DAT_0069f3e2[];
extern unsigned char DAT_006adb1e;
extern char DAT_006adb8b[];
extern char DAT_006b60d0[];
extern char DAT_006dace0[];
extern int DAT_006f7348;
extern short DAT_00716120;
extern char DAT_0071acb4[];
extern char DAT_0071acd8[];
extern char DAT_0071ace4[];
extern char DAT_0071acf0[];
extern char DAT_0071acfc[];
extern char DAT_0071ad08[];
extern char DAT_0071ad14[];
extern char DAT_0071ad20[];
extern char DAT_0071ad2c[];
extern char DAT_0071ad44[];
extern char DAT_0071ad50[];
extern char DAT_0071ad5c[];
extern char DAT_0071ad68[];
extern char DAT_0071ad74[];
extern char DAT_0071ada4[];
extern char DAT_0071adb0[];
extern char DAT_0071adc8[];
extern char DAT_0071add4[];
extern char DAT_0071ade0[];
extern char DAT_0071adec[];
extern char DAT_0071ae10[];
extern char DAT_0071ae1c[];
extern char DAT_0071ae28[];
extern char DAT_0071ae34[];
extern char DAT_0071ae40[];
extern char DAT_0071ae4c[];
extern char DAT_0071ae68[];
extern char DAT_0071ae78[];
extern char DAT_0071ae88[];
extern char DAT_0071ae98[];
extern char DAT_0071aec4[];
extern char DAT_0071aed0[];
extern char DAT_0071aee8[];
extern char DAT_0071aef4[];
extern char DAT_0071af10[];
extern char DAT_0071af20[];
extern char DAT_0071af30[];
extern char DAT_0071d168[];
extern char DAT_0071d330[];
extern int FUN_004087b0();
extern int FUN_00477ad0();
extern int FUN_004a6370();
extern int FUN_004e77e0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcpy();

void FUN_004e5b00(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_3fc;
        int local_3f8;
        int local_3f4;
        int local_3f0;
        int local_3ec;
        int local_3e8;
        int local_3e4;
        int local_3e0;
        int local_3dc;
        int local_3d8;
        int local_3d4;
        int local_3d0;
        int local_3cc;
        int local_3c8;
        int local_3c4;
        int local_3c0;
        int local_3bc;
        int local_3b8;
        int local_3b4;
        int local_3b0;
        int local_3ac;
        int local_3a8;
        int local_3a4;
        int local_3a0;
        int local_39c;
        int local_398;
        int local_394;
        int local_390;
        int local_38c;
        int local_388;
        int local_384;
        int local_380;
        int local_37c;
        int local_378;
        int local_374;
        int local_370;
        int local_36c;
        int local_368;
        int local_364;
        int local_360;
        int local_35c;
        int local_358;
        int local_354;
        int local_350;
        int local_34c;
        int local_348;
        int local_344;
        int local_340;
        int local_33c;
        int local_338;
        int local_334;
        int local_330;
        int local_32c;
        int local_328;
        int local_324;
        int local_320;
        int local_31c;
        int local_318;
        int local_314;
        int local_310;
        int local_30c;
        int local_308;
        int local_304;
        int local_300;
        char local_2fc[92];
        int local_2a0;
        int local_29c;
        int local_298;
        int local_294;
        char local_290[72];
        char local_248[240];
        char local_158[60];
        char local_11c[72];
        char local_d4[32];
        int local_b4;
        char local_b0[92];
        char local_54[72];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_2a0 = param_3;
    _f.local_8 = param_4;
    _f.local_c = 0;
    if (_f.local_2a0 < 0xd) {
        FUN_00477ad0((int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + _f.local_2a0 * 0xe78) * 0x14), (int)_f.local_54);
        _f.local_304 = (int)_f.local_54;
        FUN_00477ad0(*(int *)(DAT_0071d168 + *(unsigned char *)(DAT_0069eb31 + _f.local_2a0 * 0xe78) * 4), (int)_f.local_158);
    }
    if (param_4 < 0xd) {
        FUN_00477ad0((int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + param_4 * 0xe78) * 0x14), (int)_f.local_11c);
        _f.local_298 = (int)_f.local_11c;
    }
    FUN_00477ad0(FUN_004087b0(_f.local_2a0), (int)_f.local_290);
    _f.local_300 = (int)_f.local_290;
    switch (param_2) {
    case 0x1a:
        LoadStringA(DAT_006f7348, 0x10cc, (int)DAT_006dace0, 0xff);
        _f.local_308 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_308);
        if (rand() * 2 / 0x7fff == 0) {
            strcpy((int)_f.local_d4, "imgd355.pcx");
        }
        else {
            strcpy((int)_f.local_d4, "imgd361.pcx");
        }
        break;
    case 0x36:
        LoadStringA(DAT_006f7348, 0x276d, (int)DAT_006dace0, 0xff);
        _f.local_30c = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_30c);
        strcpy((int)_f.local_d4, "img28.pcx");
        break;
    case 1:
        LoadStringA(DAT_006f7348, 0x10cd, (int)DAT_006dace0, 0xff);
        _f.local_310 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_310, DAT_00716120);
        strcpy((int)_f.local_d4, "img87.pcx");
        break;
    case 2:
        LoadStringA(DAT_006f7348, 0x10ce, (int)DAT_006dace0, 0xff);
        _f.local_314 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_314, _f.local_300);
        strcpy((int)_f.local_d4, "img72.pcx");
        _f.local_c = 3;
        break;
    case 3:
        LoadStringA(DAT_006f7348, 0x10cf, (int)DAT_006dace0, 0xff);
        _f.local_318 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_318, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071acb4);
        break;
    case 4:
        LoadStringA(DAT_006f7348, 0x10d0, (int)DAT_006dace0, 0xff);
        _f.local_31c = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_31c, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, "img24.pcx");
        break;
    case 5:
        LoadStringA(DAT_006f7348, 0x10d1, (int)DAT_006dace0, 0xff);
        _f.local_320 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_320, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, "img77.pcx");
        break;
    case 6:
        LoadStringA(DAT_006f7348, 0x10d2, (int)DAT_006dace0, 0xff);
        _f.local_324 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_324, _f.local_300, param_4);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071acd8);
        break;
    case 0x30:
        LoadStringA(DAT_006f7348, 0x273e, (int)DAT_006dace0, 0xff);
        _f.local_328 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_328, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071ace4);
        break;
    case 0x31:
        LoadStringA(DAT_006f7348, 0x273f, (int)DAT_006dace0, 0xff);
        _f.local_32c = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_32c, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071acf0);
        break;
    case 0x32:
        LoadStringA(DAT_006f7348, 0x2740, (int)DAT_006dace0, 0xff);
        _f.local_330 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_330, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071acfc);
        break;
    case 0x33:
        LoadStringA(DAT_006f7348, 0x2741, (int)DAT_006dace0, 0xff);
        _f.local_334 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_334, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071ad08);
        break;
    case 7:
        LoadStringA(DAT_006f7348, 0x10d3, (int)DAT_006dace0, 0xff);
        _f.local_338 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_338, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ad14);
        break;
    case 8:
        LoadStringA(DAT_006f7348, 0x10d4, (int)DAT_006dace0, 0xff);
        _f.local_33c = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_33c, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ad20);
        break;
    case 9:
        LoadStringA(DAT_006f7348, 0x10d5, (int)DAT_006dace0, 0xff);
        _f.local_340 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_340, _f.local_300);
        strcpy((int)_f.local_d4, (int)DAT_0071ad2c);
        _f.local_c = 3;
        break;
    case 0x34:
        LoadStringA(DAT_006f7348, 0x2743, (int)DAT_006dace0, 0xff);
        _f.local_344 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_344, _f.local_300, (int)_f.local_11c);
        strcpy((int)_f.local_d4, "img25.pcx");
        _f.local_c = 3;
        break;
    case 0x35:
        LoadStringA(DAT_006f7348, 0x2744, (int)DAT_006dace0, 0xff);
        _f.local_348 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_348, _f.local_300, (int)_f.local_11c);
        strcpy((int)_f.local_d4, (int)DAT_0071ad44);
        _f.local_c = 3;
        break;
    case 0xa:
        LoadStringA(DAT_006f7348, 0x10d6, (int)DAT_006dace0, 0xff);
        _f.local_34c = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_34c, _f.local_300);
        strcpy((int)_f.local_d4, (int)DAT_0071ad50);
        _f.local_c = 3;
        break;
    case 0xb:
        LoadStringA(DAT_006f7348, 0x10d7, (int)DAT_006dace0, 0xff);
        _f.local_350 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_350, _f.local_304);
        _f.local_c = 1;
        strcpy((int)_f.local_d4, (int)DAT_0071ad5c);
        break;
    case 0xc:
        LoadStringA(DAT_006f7348, 0x10d8, (int)DAT_006dace0, 0xff);
        _f.local_354 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_354, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ad68);
        _f.local_c = 1;
        break;
    case 0xd:
        FUN_00477ad0((int)(DAT_006b60d0 + *(char *)(DAT_0069def0 + (*(unsigned char *)(DAT_005b7981 + DAT_0069c994 * 3) << 5)) * 0x14), (int)_f.local_2fc);
        LoadStringA(DAT_006f7348, 0x10d9, (int)DAT_006dace0, 0xff);
        _f.local_358 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_358, (int)_f.local_2fc);
        strcpy((int)_f.local_d4, (int)DAT_0071ad74);
        break;
    case 0xe:
        LoadStringA(DAT_006f7348, 0x10da, (int)DAT_006dace0, 0xff);
        _f.local_35c = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_35c, _f.local_304);
        strcpy((int)_f.local_d4, "img78.pcx");
        break;
    case 0xf:
        LoadStringA(DAT_006f7348, 0x10db, (int)DAT_006dace0, 0xff);
        _f.local_360 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_360, _f.local_304);
        strcpy((int)_f.local_d4, "img74.pcx");
        break;
    case 0x10:
        switch (_f.local_8 & 3) {
        case 0:
            LoadStringA(DAT_006f7348, 0x10dc, (int)DAT_006dace0, 0xff);
            _f.local_364 = (int)DAT_006dace0;
            sprintf((int)_f.local_b0, _f.local_364, _f.local_304);
            break;
        case 1:
            LoadStringA(DAT_006f7348, 0x10dd, (int)DAT_006dace0, 0xff);
            _f.local_368 = (int)DAT_006dace0;
            sprintf((int)_f.local_b0, _f.local_368, _f.local_304);
            break;
        default:
            LoadStringA(DAT_006f7348, 0x10de, (int)DAT_006dace0, 0xff);
            _f.local_36c = (int)DAT_006dace0;
            sprintf((int)_f.local_b0, _f.local_36c, _f.local_304);
            break;
        }
        sprintf((int)_f.local_d4, "13%c.pcx", *(unsigned char *)(DAT_0069eb33 + param_3 * 0xe78) + 0x41);
        break;
    case 0x11:
        LoadStringA(DAT_006f7348, 0x10df, (int)DAT_006dace0, 0xff);
        _f.local_370 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_370, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071ada4);
        break;
    case 0x12:
        LoadStringA(DAT_006f7348, 0x10e0, (int)DAT_006dace0, 0xff);
        _f.local_374 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_374, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071adb0);
        break;
    case 0x37:
        LoadStringA(DAT_006f7348, 0x2774, (int)DAT_006dace0, 0xff);
        _f.local_378 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_378);
        strcpy((int)_f.local_d4, "img31.pcx");
        break;
    case 0x38:
        LoadStringA(DAT_006f7348, 0x2781, (int)DAT_006dace0, 0xff);
        _f.local_37c = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_37c, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071adc8);
        break;
    case 0x13:
        LoadStringA(DAT_006f7348, 0x10e1, (int)DAT_006dace0, 0xff);
        _f.local_380 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_380, _f.local_304);
        sprintf((int)_f.local_d4, (int)DAT_0071add4, *(unsigned char *)(DAT_0069eb33 + param_3 * 0xe78) + 0x41, *(unsigned char *)(DAT_0069eb33 + param_3 * 0xe78) + 0x61);
        break;
    case 0x14:
        LoadStringA(DAT_006f7348, 0x10e2, (int)DAT_006dace0, 0xff);
        _f.local_384 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_384, _f.local_300);
        strcpy((int)_f.local_d4, (int)DAT_0071ade0);
        _f.local_c = 3;
        break;
    case 0x15:
        if (*(char *)(DAT_006adb8b + param_3 * 0xae) <= 1 || *(char *)(DAT_006adb8b + param_3 * 0xae) > 0xc8) {
            *(char *)(DAT_006adb8b + param_3 * 0xae) = 2;
        }
        if (_f.local_8 == 0) {
            LoadStringA(DAT_006f7348, 0x23b4, (int)DAT_006dace0, 0xff);
            _f.local_388 = (int)DAT_006dace0;
            sprintf((int)_f.local_b0, _f.local_388, _f.local_300, *(char *)(DAT_006adb8b + param_3 * 0xae));
        }
        else {
            if (_f.local_8 == 0x64) {
                LoadStringA(DAT_006f7348, 0xc84, (int)DAT_006dace0, 0xff);
                _f.local_38c = (int)DAT_006dace0;
                sprintf((int)_f.local_b0, _f.local_38c, _f.local_300);
            }
            else {
                LoadStringA(DAT_006f7348, 0x10e3, (int)DAT_006dace0, 0xff);
                _f.local_390 = (int)DAT_006dace0;
                sprintf((int)_f.local_b0, _f.local_390, _f.local_300, *(char *)(DAT_006adb8b + param_3 * 0xae) - 1);
            }
        }
        strcpy((int)_f.local_d4, (int)DAT_0071adec);
        _f.local_c = 3;
        break;
    case 0x16:
        LoadStringA(DAT_006f7348, 0x10f4, (int)DAT_006dace0, 0xff);
        _f.local_394 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_394, (int)_f.local_158, _f.local_304);
        strcpy((int)_f.local_d4, "imgd317.pcx");
        break;
    case 0x17:
        LoadStringA(DAT_006f7348, 0x10f5, (int)DAT_006dace0, 0xff);
        _f.local_398 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_398, _f.local_304, (int)_f.local_158);
        strcpy((int)_f.local_d4, "img16.pcx");
        break;
    case 0x18:
        LoadStringA(DAT_006f7348, 0x10f6, (int)DAT_006dace0, 0xff);
        _f.local_39c = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_39c, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ae10);
        break;
    case 0x19:
        LoadStringA(DAT_006f7348, 0x10f7, (int)DAT_006dace0, 0xff);
        _f.local_3a0 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3a0, (int)_f.local_158);
        strcpy((int)_f.local_d4, (int)DAT_0071ae1c);
        break;
    case 0x1f:
        LoadStringA(DAT_006f7348, 0x10f7, (int)DAT_006dace0, 0xff);
        _f.local_3a4 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3a4, _f.local_300);
        strcpy((int)_f.local_d4, (int)DAT_0071ae28);
        _f.local_c = 3;
        break;
    case 0x1b:
        LoadStringA(DAT_006f7348, 0x10f8, (int)DAT_006dace0, 0xff);
        _f.local_3a8 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3a8, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ae34);
        break;
    case 0x1c:
        LoadStringA(DAT_006f7348, 0x10f9, (int)DAT_006dace0, 0xff);
        _f.local_3ac = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3ac, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ae40);
        break;
    case 0x1d:
        LoadStringA(DAT_006f7348, 0x10fa, (int)DAT_006dace0, 0xff);
        _f.local_3b0 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3b0, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ae4c);
        break;
    case 0x20:
        LoadStringA(DAT_006f7348, 0x10fc, (int)DAT_006dace0, 0xff);
        _f.local_3b4 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3b4);
        strcpy((int)_f.local_d4, "img12519.pcx");
        break;
    case 0x2a:
        LoadStringA(DAT_006f7348, 0x271c, (int)DAT_006dace0, 0xff);
        _f.local_3b8 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3b8);
        strcpy((int)_f.local_d4, (int)DAT_0071ae68);
        break;
    case 0x2b:
        LoadStringA(DAT_006f7348, 0x271d, (int)DAT_006dace0, 0xff);
        _f.local_3bc = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3bc);
        strcpy((int)_f.local_d4, (int)DAT_0071ae78);
        break;
    case 0x2c:
        LoadStringA(DAT_006f7348, 0x271e, (int)DAT_006dace0, 0xff);
        _f.local_3c0 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3c0, _f.local_304, *(int *)(DAT_0071d330 + param_4 * 4));
        strcpy((int)_f.local_d4, (int)DAT_0071ae88);
        break;
    case 0x21:
        LoadStringA(DAT_006f7348, 0x10fd, (int)DAT_006dace0, 0xff);
        _f.local_3c4 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3c4, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ae98);
        break;
    case 0x1e:
        LoadStringA(DAT_006f7348, 0x2393, (int)DAT_006dace0, 0xff);
        _f.local_3c8 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3c8, _f.local_304);
        strcpy((int)_f.local_d4, "imgd377.pcx");
        break;
    case 0x22:
        if (DAT_006adb1e == 0) {
            LoadStringA(DAT_006f7348, 0x1101, (int)DAT_006dace0, 0xff);
            _f.local_3cc = (int)DAT_006dace0;
            sprintf((int)_f.local_b0, _f.local_3cc, _f.local_304);
            strcpy((int)_f.local_d4, "img12501.pcx");
        }
        else {
            if (*(short *)(DAT_0069f3e2 + _f.local_2a0 * 0xe78 + (DAT_006adb1e - 1) * 0x1c) > *(short *)(DAT_0069f3e2 + _f.local_2a0 * 0xe78 + DAT_006adb1e * 0x1c)) {
                LoadStringA(DAT_006f7348, 0x1100, (int)DAT_006dace0, 0xff);
                _f.local_3d0 = (int)DAT_006dace0;
                sprintf((int)_f.local_b0, _f.local_3d0, _f.local_304);
                strcpy((int)_f.local_d4, (int)DAT_0071aec4);
            }
            else {
                if (*(short *)(DAT_0069f3e2 + _f.local_2a0 * 0xe78 + (DAT_006adb1e - 1) * 0x1c) == *(short *)(DAT_0069f3e2 + _f.local_2a0 * 0xe78 + DAT_006adb1e * 0x1c)) {
                    LoadStringA(DAT_006f7348, 0x2745, (int)DAT_006dace0, 0xff);
                    _f.local_3d4 = (int)DAT_006dace0;
                    sprintf((int)_f.local_b0, _f.local_3d4, _f.local_304);
                    strcpy((int)_f.local_d4, (int)DAT_0071aed0);
                }
                else {
                    if (*(short *)(DAT_0069f3e2 + _f.local_2a0 * 0xe78 + (DAT_006adb1e - 1) * 0x1c) < *(short *)(DAT_0069f3e2 + _f.local_2a0 * 0xe78 + DAT_006adb1e * 0x1c)) {
                        LoadStringA(DAT_006f7348, 0x1102, (int)DAT_006dace0, 0xff);
                        _f.local_3d8 = (int)DAT_006dace0;
                        sprintf((int)_f.local_b0, _f.local_3d8, _f.local_304);
                        strcpy((int)_f.local_d4, "img88.pcx");
                    }
                }
            }
        }
        break;
    case 0x23:
        LoadStringA(DAT_006f7348, 0x2742, (int)DAT_006dace0, 0xff);
        _f.local_3dc = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3dc, _f.local_304);
        sprintf((int)_f.local_d4, (int)DAT_0071aee8, *(unsigned char *)(DAT_0069eb33 + param_3 * 0xe78) + 0x41);
        break;
    case 0x24:
        LoadStringA(DAT_006f7348, 0x10f6, (int)DAT_006dace0, 0xff);
        _f.local_3e0 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3e0, _f.local_304);
        sprintf((int)_f.local_d4, (int)DAT_0071aef4, *(unsigned char *)(DAT_0069eb33 + param_3 * 0xe78) + 0x41);
        break;
    case 0x25:
        LoadStringA(DAT_006f7348, 0x25f3, (int)DAT_006dace0, 0xff);
        _f.local_3e4 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3e4, _f.local_304, _f.local_298);
        strcpy((int)_f.local_d4, "img32.pcx");
        _f.local_c = 1;
        break;
    case 0x26:
        LoadStringA(DAT_006f7348, 0x25f4, (int)DAT_006dace0, 0xff);
        _f.local_3e8 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3e8, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071af10);
        break;
    case 0x28:
        LoadStringA(DAT_006f7348, 0x25f5, (int)DAT_006dace0, 0xff);
        _f.local_3ec = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3ec, _f.local_304, _f.local_298);
        strcpy((int)_f.local_d4, (int)DAT_0071af20);
        break;
    case 0x27:
        _f.local_4 = param_4 * 0x3e8;
        LoadStringA(DAT_006f7348, 0x25f6, (int)DAT_006dace0, 0xff);
        _f.local_3f0 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3f0, _f.local_304, FUN_004a6370(_f.local_4));
        strcpy((int)_f.local_d4, (int)DAT_0071af30);
        break;
    case 0x2d:
        LoadStringA(DAT_006f7348, 0x273b, (int)DAT_006dace0, 0xff);
        _f.local_3f4 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3f4);
        strcpy((int)_f.local_d4, "imgd367.pcx");
        break;
    case 0x2e:
        LoadStringA(DAT_006f7348, 0x273d, (int)DAT_006dace0, 0xff);
        _f.local_3f8 = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3f8, DAT_00716120 + 1);
        strcpy((int)_f.local_d4, "img80.pcx");
        _f.local_c = 1;
        break;
    case 0x2f:
        LoadStringA(DAT_006f7348, 0x273c, (int)DAT_006dace0, 0xff);
        _f.local_3fc = (int)DAT_006dace0;
        sprintf((int)_f.local_b0, _f.local_3fc);
        strcpy((int)_f.local_d4, "imgd316.pcx");
        break;
    default:
        sprintf((int)_f.local_b0, "Story %d not implemented!", *(unsigned char *)(DAT_005b7980 + DAT_0069c994 * 3));
    }
    _f.local_b4 = (int)_f.local_248;
    strcpy(_f.local_b4, (int)_f.local_b0);
    strcpy(_f.local_b4 + 0xc8, (int)_f.local_d4);
    *(short *)(_f.local_b4 + 0xdc) = _f.local_294;
    *(short *)(_f.local_b4 + 0xde) = _f.local_29c;
    *(short *)(_f.local_b4 + 0xe6) = param_2;
    *(short *)(_f.local_b4 + 0xe8) = param_3;
    *(short *)(_f.local_b4 + 0xea) = param_4;
    *(int *)(_f.local_b4 + 0xec) = _f.local_c;
    FUN_004e77e0(param_1, _f.local_b4);
}
