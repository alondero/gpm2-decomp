// MATCH: exact
// Oracle function at virtual address 0x004e5b00.

#include "driver.h"
#include "team.h"

extern char DAT_005b7980[];
extern char DAT_005b7981[];
extern int page_choice_1;
extern char DAT_0069def0[];
extern char team_names[];
extern unsigned char season_number;
extern char manufacturer_names[];
extern char text_buffer[];
extern int app_instance;
extern short current_year;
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
extern char manager_names[];
extern char component_names[];
extern int driver_name();
extern int trim_name();
extern int money_text();
extern int FUN_004e77e0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcpy();

void write_news_story(int param_1, int param_2, int param_3, int param_4)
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
        trim_name((int)(team_names + teams[_f.local_2a0].name * 0x14), (int)_f.local_54);
        _f.local_304 = (int)_f.local_54;
        trim_name(*(int *)(manager_names + teams[_f.local_2a0].manager * 4), (int)_f.local_158);
    }
    if (param_4 < 0xd) {
        trim_name((int)(team_names + teams[param_4].name * 0x14), (int)_f.local_11c);
        _f.local_298 = (int)_f.local_11c;
    }
    trim_name(driver_name(_f.local_2a0), (int)_f.local_290);
    _f.local_300 = (int)_f.local_290;
    switch (param_2) {
    case 0x1a:
        LoadStringA(app_instance, 0x10cc, (int)text_buffer, 0xff);
        _f.local_308 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_308);
        if (rand() * 2 / 0x7fff == 0) {
            strcpy((int)_f.local_d4, "imgd355.pcx");
        }
        else {
            strcpy((int)_f.local_d4, "imgd361.pcx");
        }
        break;
    case 0x36:
        LoadStringA(app_instance, 0x276d, (int)text_buffer, 0xff);
        _f.local_30c = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_30c);
        strcpy((int)_f.local_d4, "img28.pcx");
        break;
    case 1:
        LoadStringA(app_instance, 0x10cd, (int)text_buffer, 0xff);
        _f.local_310 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_310, current_year);
        strcpy((int)_f.local_d4, "img87.pcx");
        break;
    case 2:
        LoadStringA(app_instance, 0x10ce, (int)text_buffer, 0xff);
        _f.local_314 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_314, _f.local_300);
        strcpy((int)_f.local_d4, "img72.pcx");
        _f.local_c = 3;
        break;
    case 3:
        LoadStringA(app_instance, 0x10cf, (int)text_buffer, 0xff);
        _f.local_318 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_318, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071acb4);
        break;
    case 4:
        LoadStringA(app_instance, 0x10d0, (int)text_buffer, 0xff);
        _f.local_31c = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_31c, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, "img24.pcx");
        break;
    case 5:
        LoadStringA(app_instance, 0x10d1, (int)text_buffer, 0xff);
        _f.local_320 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_320, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, "img77.pcx");
        break;
    case 6:
        LoadStringA(app_instance, 0x10d2, (int)text_buffer, 0xff);
        _f.local_324 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_324, _f.local_300, param_4);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071acd8);
        break;
    case 0x30:
        LoadStringA(app_instance, 0x273e, (int)text_buffer, 0xff);
        _f.local_328 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_328, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071ace4);
        break;
    case 0x31:
        LoadStringA(app_instance, 0x273f, (int)text_buffer, 0xff);
        _f.local_32c = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_32c, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071acf0);
        break;
    case 0x32:
        LoadStringA(app_instance, 0x2740, (int)text_buffer, 0xff);
        _f.local_330 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_330, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071acfc);
        break;
    case 0x33:
        LoadStringA(app_instance, 0x2741, (int)text_buffer, 0xff);
        _f.local_334 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_334, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071ad08);
        break;
    case 7:
        LoadStringA(app_instance, 0x10d3, (int)text_buffer, 0xff);
        _f.local_338 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_338, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ad14);
        break;
    case 8:
        LoadStringA(app_instance, 0x10d4, (int)text_buffer, 0xff);
        _f.local_33c = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_33c, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ad20);
        break;
    case 9:
        LoadStringA(app_instance, 0x10d5, (int)text_buffer, 0xff);
        _f.local_340 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_340, _f.local_300);
        strcpy((int)_f.local_d4, (int)DAT_0071ad2c);
        _f.local_c = 3;
        break;
    case 0x34:
        LoadStringA(app_instance, 0x2743, (int)text_buffer, 0xff);
        _f.local_344 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_344, _f.local_300, (int)_f.local_11c);
        strcpy((int)_f.local_d4, "img25.pcx");
        _f.local_c = 3;
        break;
    case 0x35:
        LoadStringA(app_instance, 0x2744, (int)text_buffer, 0xff);
        _f.local_348 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_348, _f.local_300, (int)_f.local_11c);
        strcpy((int)_f.local_d4, (int)DAT_0071ad44);
        _f.local_c = 3;
        break;
    case 0xa:
        LoadStringA(app_instance, 0x10d6, (int)text_buffer, 0xff);
        _f.local_34c = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_34c, _f.local_300);
        strcpy((int)_f.local_d4, (int)DAT_0071ad50);
        _f.local_c = 3;
        break;
    case 0xb:
        LoadStringA(app_instance, 0x10d7, (int)text_buffer, 0xff);
        _f.local_350 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_350, _f.local_304);
        _f.local_c = 1;
        strcpy((int)_f.local_d4, (int)DAT_0071ad5c);
        break;
    case 0xc:
        LoadStringA(app_instance, 0x10d8, (int)text_buffer, 0xff);
        _f.local_354 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_354, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ad68);
        _f.local_c = 1;
        break;
    case 0xd:
        trim_name((int)(manufacturer_names + *(char *)(DAT_0069def0 + (*(unsigned char *)(DAT_005b7981 + page_choice_1 * 3) << 5)) * 0x14), (int)_f.local_2fc);
        LoadStringA(app_instance, 0x10d9, (int)text_buffer, 0xff);
        _f.local_358 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_358, (int)_f.local_2fc);
        strcpy((int)_f.local_d4, (int)DAT_0071ad74);
        break;
    case 0xe:
        LoadStringA(app_instance, 0x10da, (int)text_buffer, 0xff);
        _f.local_35c = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_35c, _f.local_304);
        strcpy((int)_f.local_d4, "img78.pcx");
        break;
    case 0xf:
        LoadStringA(app_instance, 0x10db, (int)text_buffer, 0xff);
        _f.local_360 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_360, _f.local_304);
        strcpy((int)_f.local_d4, "img74.pcx");
        break;
    case 0x10:
        switch (_f.local_8 & 3) {
        case 0:
            LoadStringA(app_instance, 0x10dc, (int)text_buffer, 0xff);
            _f.local_364 = (int)text_buffer;
            sprintf((int)_f.local_b0, _f.local_364, _f.local_304);
            break;
        case 1:
            LoadStringA(app_instance, 0x10dd, (int)text_buffer, 0xff);
            _f.local_368 = (int)text_buffer;
            sprintf((int)_f.local_b0, _f.local_368, _f.local_304);
            break;
        default:
            LoadStringA(app_instance, 0x10de, (int)text_buffer, 0xff);
            _f.local_36c = (int)text_buffer;
            sprintf((int)_f.local_b0, _f.local_36c, _f.local_304);
            break;
        }
        sprintf((int)_f.local_d4, "13%c.pcx", teams[param_3].livery + 0x41);
        break;
    case 0x11:
        LoadStringA(app_instance, 0x10df, (int)text_buffer, 0xff);
        _f.local_370 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_370, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071ada4);
        break;
    case 0x12:
        LoadStringA(app_instance, 0x10e0, (int)text_buffer, 0xff);
        _f.local_374 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_374, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071adb0);
        break;
    case 0x37:
        LoadStringA(app_instance, 0x2774, (int)text_buffer, 0xff);
        _f.local_378 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_378);
        strcpy((int)_f.local_d4, "img31.pcx");
        break;
    case 0x38:
        LoadStringA(app_instance, 0x2781, (int)text_buffer, 0xff);
        _f.local_37c = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_37c, _f.local_300);
        _f.local_c = 3;
        strcpy((int)_f.local_d4, (int)DAT_0071adc8);
        break;
    case 0x13:
        LoadStringA(app_instance, 0x10e1, (int)text_buffer, 0xff);
        _f.local_380 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_380, _f.local_304);
        sprintf((int)_f.local_d4, (int)DAT_0071add4, teams[param_3].livery + 0x41, teams[param_3].livery + 0x61);
        break;
    case 0x14:
        LoadStringA(app_instance, 0x10e2, (int)text_buffer, 0xff);
        _f.local_384 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_384, _f.local_300);
        strcpy((int)_f.local_d4, (int)DAT_0071ade0);
        _f.local_c = 3;
        break;
    case 0x15:
        if ((char)drivers[param_3].absence_races <= 1 || (char)drivers[param_3].absence_races > 0xc8) {
            drivers[param_3].absence_races = 2;
        }
        if (_f.local_8 == 0) {
            LoadStringA(app_instance, 0x23b4, (int)text_buffer, 0xff);
            _f.local_388 = (int)text_buffer;
            sprintf((int)_f.local_b0, _f.local_388, _f.local_300, (char)drivers[param_3].absence_races);
        }
        else {
            if (_f.local_8 == 0x64) {
                LoadStringA(app_instance, 0xc84, (int)text_buffer, 0xff);
                _f.local_38c = (int)text_buffer;
                sprintf((int)_f.local_b0, _f.local_38c, _f.local_300);
            }
            else {
                LoadStringA(app_instance, 0x10e3, (int)text_buffer, 0xff);
                _f.local_390 = (int)text_buffer;
                sprintf((int)_f.local_b0, _f.local_390, _f.local_300, (char)drivers[param_3].absence_races - 1);
            }
        }
        strcpy((int)_f.local_d4, (int)DAT_0071adec);
        _f.local_c = 3;
        break;
    case 0x16:
        LoadStringA(app_instance, 0x10f4, (int)text_buffer, 0xff);
        _f.local_394 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_394, (int)_f.local_158, _f.local_304);
        strcpy((int)_f.local_d4, "imgd317.pcx");
        break;
    case 0x17:
        LoadStringA(app_instance, 0x10f5, (int)text_buffer, 0xff);
        _f.local_398 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_398, _f.local_304, (int)_f.local_158);
        strcpy((int)_f.local_d4, "img16.pcx");
        break;
    case 0x18:
        LoadStringA(app_instance, 0x10f6, (int)text_buffer, 0xff);
        _f.local_39c = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_39c, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ae10);
        break;
    case 0x19:
        LoadStringA(app_instance, 0x10f7, (int)text_buffer, 0xff);
        _f.local_3a0 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3a0, (int)_f.local_158);
        strcpy((int)_f.local_d4, (int)DAT_0071ae1c);
        break;
    case 0x1f:
        LoadStringA(app_instance, 0x10f7, (int)text_buffer, 0xff);
        _f.local_3a4 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3a4, _f.local_300);
        strcpy((int)_f.local_d4, (int)DAT_0071ae28);
        _f.local_c = 3;
        break;
    case 0x1b:
        LoadStringA(app_instance, 0x10f8, (int)text_buffer, 0xff);
        _f.local_3a8 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3a8, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ae34);
        break;
    case 0x1c:
        LoadStringA(app_instance, 0x10f9, (int)text_buffer, 0xff);
        _f.local_3ac = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3ac, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ae40);
        break;
    case 0x1d:
        LoadStringA(app_instance, 0x10fa, (int)text_buffer, 0xff);
        _f.local_3b0 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3b0, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ae4c);
        break;
    case 0x20:
        LoadStringA(app_instance, 0x10fc, (int)text_buffer, 0xff);
        _f.local_3b4 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3b4);
        strcpy((int)_f.local_d4, "img12519.pcx");
        break;
    case 0x2a:
        LoadStringA(app_instance, 0x271c, (int)text_buffer, 0xff);
        _f.local_3b8 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3b8);
        strcpy((int)_f.local_d4, (int)DAT_0071ae68);
        break;
    case 0x2b:
        LoadStringA(app_instance, 0x271d, (int)text_buffer, 0xff);
        _f.local_3bc = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3bc);
        strcpy((int)_f.local_d4, (int)DAT_0071ae78);
        break;
    case 0x2c:
        LoadStringA(app_instance, 0x271e, (int)text_buffer, 0xff);
        _f.local_3c0 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3c0, _f.local_304, *(int *)(component_names + param_4 * 4));
        strcpy((int)_f.local_d4, (int)DAT_0071ae88);
        break;
    case 0x21:
        LoadStringA(app_instance, 0x10fd, (int)text_buffer, 0xff);
        _f.local_3c4 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3c4, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071ae98);
        break;
    case 0x1e:
        LoadStringA(app_instance, 0x2393, (int)text_buffer, 0xff);
        _f.local_3c8 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3c8, _f.local_304);
        strcpy((int)_f.local_d4, "imgd377.pcx");
        break;
    case 0x22:
        if (season_number == 0) {
            LoadStringA(app_instance, 0x1101, (int)text_buffer, 0xff);
            _f.local_3cc = (int)text_buffer;
            sprintf((int)_f.local_b0, _f.local_3cc, _f.local_304);
            strcpy((int)_f.local_d4, "img12501.pcx");
        }
        else {
            if ((short)teams[_f.local_2a0].history[season_number - 1].position > (short)teams[_f.local_2a0].history[season_number].position) {
                LoadStringA(app_instance, 0x1100, (int)text_buffer, 0xff);
                _f.local_3d0 = (int)text_buffer;
                sprintf((int)_f.local_b0, _f.local_3d0, _f.local_304);
                strcpy((int)_f.local_d4, (int)DAT_0071aec4);
            }
            else {
                if ((short)teams[_f.local_2a0].history[season_number - 1].position == (short)teams[_f.local_2a0].history[season_number].position) {
                    LoadStringA(app_instance, 0x2745, (int)text_buffer, 0xff);
                    _f.local_3d4 = (int)text_buffer;
                    sprintf((int)_f.local_b0, _f.local_3d4, _f.local_304);
                    strcpy((int)_f.local_d4, (int)DAT_0071aed0);
                }
                else {
                    if ((short)teams[_f.local_2a0].history[season_number - 1].position < (short)teams[_f.local_2a0].history[season_number].position) {
                        LoadStringA(app_instance, 0x1102, (int)text_buffer, 0xff);
                        _f.local_3d8 = (int)text_buffer;
                        sprintf((int)_f.local_b0, _f.local_3d8, _f.local_304);
                        strcpy((int)_f.local_d4, "img88.pcx");
                    }
                }
            }
        }
        break;
    case 0x23:
        LoadStringA(app_instance, 0x2742, (int)text_buffer, 0xff);
        _f.local_3dc = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3dc, _f.local_304);
        sprintf((int)_f.local_d4, (int)DAT_0071aee8, teams[param_3].livery + 0x41);
        break;
    case 0x24:
        LoadStringA(app_instance, 0x10f6, (int)text_buffer, 0xff);
        _f.local_3e0 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3e0, _f.local_304);
        sprintf((int)_f.local_d4, (int)DAT_0071aef4, teams[param_3].livery + 0x41);
        break;
    case 0x25:
        LoadStringA(app_instance, 0x25f3, (int)text_buffer, 0xff);
        _f.local_3e4 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3e4, _f.local_304, _f.local_298);
        strcpy((int)_f.local_d4, "img32.pcx");
        _f.local_c = 1;
        break;
    case 0x26:
        LoadStringA(app_instance, 0x25f4, (int)text_buffer, 0xff);
        _f.local_3e8 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3e8, _f.local_304);
        strcpy((int)_f.local_d4, (int)DAT_0071af10);
        break;
    case 0x28:
        LoadStringA(app_instance, 0x25f5, (int)text_buffer, 0xff);
        _f.local_3ec = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3ec, _f.local_304, _f.local_298);
        strcpy((int)_f.local_d4, (int)DAT_0071af20);
        break;
    case 0x27:
        _f.local_4 = param_4 * 0x3e8;
        LoadStringA(app_instance, 0x25f6, (int)text_buffer, 0xff);
        _f.local_3f0 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3f0, _f.local_304, money_text(_f.local_4));
        strcpy((int)_f.local_d4, (int)DAT_0071af30);
        break;
    case 0x2d:
        LoadStringA(app_instance, 0x273b, (int)text_buffer, 0xff);
        _f.local_3f4 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3f4);
        strcpy((int)_f.local_d4, "imgd367.pcx");
        break;
    case 0x2e:
        LoadStringA(app_instance, 0x273d, (int)text_buffer, 0xff);
        _f.local_3f8 = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3f8, current_year + 1);
        strcpy((int)_f.local_d4, "img80.pcx");
        _f.local_c = 1;
        break;
    case 0x2f:
        LoadStringA(app_instance, 0x273c, (int)text_buffer, 0xff);
        _f.local_3fc = (int)text_buffer;
        sprintf((int)_f.local_b0, _f.local_3fc);
        strcpy((int)_f.local_d4, "imgd316.pcx");
        break;
    default:
        sprintf((int)_f.local_b0, "Story %d not implemented!", *(unsigned char *)(DAT_005b7980 + page_choice_1 * 3));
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
