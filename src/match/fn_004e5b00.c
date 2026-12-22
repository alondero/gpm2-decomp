// MATCH: exact
// Oracle function at virtual address 0x004e5b00.

#include "news.h"
#include "engine.h"
#include "driver.h"
#include "team.h"

extern char DAT_005b7980[];
extern char DAT_005b7981[];
extern int page_choice_1;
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
extern int add_story();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcpy();

void write_news_story(int list, int story, int driver, int team)
{
#pragma pack(push, 1)
    struct {
        int format;
        int format_2;
        int format_3;
        int format_4;
        int format_5;
        int format_6;
        int format_7;
        int format_8;
        int format_9;
        int format_10;
        int format_11;
        int format_12;
        int format_13;
        int format_14;
        int format_15;
        int format_16;
        int format_17;
        int format_18;
        int format_19;
        int format_20;
        int format_21;
        int format_22;
        int format_23;
        int format_24;
        int format_25;
        int format_26;
        int format_27;
        int format_28;
        int format_29;
        int format_30;
        int format_31;
        int format_32;
        int format_33;
        int format_34;
        int format_35;
        int format_36;
        int format_37;
        int format_38;
        int format_39;
        int format_40;
        int format_41;
        int format_42;
        int format_43;
        int format_44;
        int format_45;
        int format_46;
        int format_47;
        int format_48;
        int format_49;
        int format_50;
        int format_51;
        int format_52;
        int format_53;
        int format_54;
        int format_55;
        int format_56;
        int format_57;
        int format_58;
        int format_59;
        int local_310;
        int local_30c;
        int local_308;
        int trimmed;
        int trimmed_2;
        char trimmed_3[92];
        int team;
        int local_29c;
        int trimmed_4;
        int local_294;
        char trimmed_5[72];
        struct news_story new_story;
        char trimmed_6[60];
        char trimmed_7[72];
        char picture[32];
        struct news_story *story;
        char text_3[92];
        char trimmed_8[72];
        int flags;
        int other_team;
        int amount;
    } _f;
#pragma pack(pop)

    _f.team = driver;
    _f.other_team = team;
    _f.flags = 0;
    if (_f.team < 0xd) {
        trim_name((int)(team_names + teams[_f.team].name * 0x14), (int)_f.trimmed_8);
        _f.trimmed = (int)_f.trimmed_8;
        trim_name(*(int *)(manager_names + teams[_f.team].manager * 4), (int)_f.trimmed_6);
    }
    if (team < 0xd) {
        trim_name((int)(team_names + teams[team].name * 0x14), (int)_f.trimmed_7);
        _f.trimmed_4 = (int)_f.trimmed_7;
    }
    trim_name(driver_name(_f.team), (int)_f.trimmed_5);
    _f.trimmed_2 = (int)_f.trimmed_5;
    switch (story) {
    case 0x1a:
        LoadStringA(app_instance, 0x10cc, (int)text_buffer, 0xff);
        _f.local_308 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.local_308);
        if (rand() * 2 / 0x7fff == 0) {
            strcpy((int)_f.picture, "imgd355.pcx");
        }
        else {
            strcpy((int)_f.picture, "imgd361.pcx");
        }
        break;
    case 0x36:
        LoadStringA(app_instance, 0x276d, (int)text_buffer, 0xff);
        _f.local_30c = (int)text_buffer;
        sprintf((int)_f.text_3, _f.local_30c);
        strcpy((int)_f.picture, "img28.pcx");
        break;
    case 1:
        LoadStringA(app_instance, 0x10cd, (int)text_buffer, 0xff);
        _f.local_310 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.local_310, current_year);
        strcpy((int)_f.picture, "img87.pcx");
        break;
    case 2:
        LoadStringA(app_instance, 0x10ce, (int)text_buffer, 0xff);
        _f.format_59 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_59, _f.trimmed_2);
        strcpy((int)_f.picture, "img72.pcx");
        _f.flags = 3;
        break;
    case 3:
        LoadStringA(app_instance, 0x10cf, (int)text_buffer, 0xff);
        _f.format_58 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_58, _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, (int)DAT_0071acb4);
        break;
    case 4:
        LoadStringA(app_instance, 0x10d0, (int)text_buffer, 0xff);
        _f.format_57 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_57, _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, "img24.pcx");
        break;
    case 5:
        LoadStringA(app_instance, 0x10d1, (int)text_buffer, 0xff);
        _f.format_56 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_56, _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, "img77.pcx");
        break;
    case 6:
        LoadStringA(app_instance, 0x10d2, (int)text_buffer, 0xff);
        _f.format_55 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_55, _f.trimmed_2, team);
        _f.flags = 3;
        strcpy((int)_f.picture, (int)DAT_0071acd8);
        break;
    case 0x30:
        LoadStringA(app_instance, 0x273e, (int)text_buffer, 0xff);
        _f.format_54 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_54, _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, (int)DAT_0071ace4);
        break;
    case 0x31:
        LoadStringA(app_instance, 0x273f, (int)text_buffer, 0xff);
        _f.format_53 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_53, _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, (int)DAT_0071acf0);
        break;
    case 0x32:
        LoadStringA(app_instance, 0x2740, (int)text_buffer, 0xff);
        _f.format_52 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_52, _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, (int)DAT_0071acfc);
        break;
    case 0x33:
        LoadStringA(app_instance, 0x2741, (int)text_buffer, 0xff);
        _f.format_51 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_51, _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, (int)DAT_0071ad08);
        break;
    case 7:
        LoadStringA(app_instance, 0x10d3, (int)text_buffer, 0xff);
        _f.format_50 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_50, _f.trimmed);
        strcpy((int)_f.picture, (int)DAT_0071ad14);
        break;
    case 8:
        LoadStringA(app_instance, 0x10d4, (int)text_buffer, 0xff);
        _f.format_49 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_49, _f.trimmed);
        strcpy((int)_f.picture, (int)DAT_0071ad20);
        break;
    case 9:
        LoadStringA(app_instance, 0x10d5, (int)text_buffer, 0xff);
        _f.format_48 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_48, _f.trimmed_2);
        strcpy((int)_f.picture, (int)DAT_0071ad2c);
        _f.flags = 3;
        break;
    case 0x34:
        LoadStringA(app_instance, 0x2743, (int)text_buffer, 0xff);
        _f.format_47 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_47, _f.trimmed_2, (int)_f.trimmed_7);
        strcpy((int)_f.picture, "img25.pcx");
        _f.flags = 3;
        break;
    case 0x35:
        LoadStringA(app_instance, 0x2744, (int)text_buffer, 0xff);
        _f.format_46 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_46, _f.trimmed_2, (int)_f.trimmed_7);
        strcpy((int)_f.picture, (int)DAT_0071ad44);
        _f.flags = 3;
        break;
    case 0xa:
        LoadStringA(app_instance, 0x10d6, (int)text_buffer, 0xff);
        _f.format_45 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_45, _f.trimmed_2);
        strcpy((int)_f.picture, (int)DAT_0071ad50);
        _f.flags = 3;
        break;
    case 0xb:
        LoadStringA(app_instance, 0x10d7, (int)text_buffer, 0xff);
        _f.format_44 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_44, _f.trimmed);
        _f.flags = 1;
        strcpy((int)_f.picture, (int)DAT_0071ad5c);
        break;
    case 0xc:
        LoadStringA(app_instance, 0x10d8, (int)text_buffer, 0xff);
        _f.format_43 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_43, _f.trimmed);
        strcpy((int)_f.picture, (int)DAT_0071ad68);
        _f.flags = 1;
        break;
    case 0xd:
        trim_name((int)(manufacturer_names + engines[*(unsigned char *)(DAT_005b7981 + page_choice_1 * 3)].name * 0x14), (int)_f.trimmed_3);
        LoadStringA(app_instance, 0x10d9, (int)text_buffer, 0xff);
        _f.format_42 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_42, (int)_f.trimmed_3);
        strcpy((int)_f.picture, (int)DAT_0071ad74);
        break;
    case 0xe:
        LoadStringA(app_instance, 0x10da, (int)text_buffer, 0xff);
        _f.format_41 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_41, _f.trimmed);
        strcpy((int)_f.picture, "img78.pcx");
        break;
    case 0xf:
        LoadStringA(app_instance, 0x10db, (int)text_buffer, 0xff);
        _f.format_40 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_40, _f.trimmed);
        strcpy((int)_f.picture, "img74.pcx");
        break;
    case 0x10:
        switch (_f.other_team & 3) {
        case 0:
            LoadStringA(app_instance, 0x10dc, (int)text_buffer, 0xff);
            _f.format_39 = (int)text_buffer;
            sprintf((int)_f.text_3, _f.format_39, _f.trimmed);
            break;
        case 1:
            LoadStringA(app_instance, 0x10dd, (int)text_buffer, 0xff);
            _f.format_38 = (int)text_buffer;
            sprintf((int)_f.text_3, _f.format_38, _f.trimmed);
            break;
        default:
            LoadStringA(app_instance, 0x10de, (int)text_buffer, 0xff);
            _f.format_37 = (int)text_buffer;
            sprintf((int)_f.text_3, _f.format_37, _f.trimmed);
            break;
        }
        sprintf((int)_f.picture, "13%c.pcx", teams[driver].livery + 0x41);
        break;
    case 0x11:
        LoadStringA(app_instance, 0x10df, (int)text_buffer, 0xff);
        _f.format_36 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_36, _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, (int)DAT_0071ada4);
        break;
    case 0x12:
        LoadStringA(app_instance, 0x10e0, (int)text_buffer, 0xff);
        _f.format_35 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_35, _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, (int)DAT_0071adb0);
        break;
    case 0x37:
        LoadStringA(app_instance, 0x2774, (int)text_buffer, 0xff);
        _f.format_34 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_34);
        strcpy((int)_f.picture, "img31.pcx");
        break;
    case 0x38:
        LoadStringA(app_instance, 0x2781, (int)text_buffer, 0xff);
        _f.format_33 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_33, _f.trimmed_2);
        _f.flags = 3;
        strcpy((int)_f.picture, (int)DAT_0071adc8);
        break;
    case 0x13:
        LoadStringA(app_instance, 0x10e1, (int)text_buffer, 0xff);
        _f.format_32 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_32, _f.trimmed);
        sprintf((int)_f.picture, (int)DAT_0071add4, teams[driver].livery + 0x41, teams[driver].livery + 0x61);
        break;
    case 0x14:
        LoadStringA(app_instance, 0x10e2, (int)text_buffer, 0xff);
        _f.format_31 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_31, _f.trimmed_2);
        strcpy((int)_f.picture, (int)DAT_0071ade0);
        _f.flags = 3;
        break;
    case 0x15:
        if ((char)drivers[driver].absence_races <= 1 || (char)drivers[driver].absence_races > 0xc8) {
            drivers[driver].absence_races = 2;
        }
        if (_f.other_team == 0) {
            LoadStringA(app_instance, 0x23b4, (int)text_buffer, 0xff);
            _f.format_30 = (int)text_buffer;
            sprintf((int)_f.text_3, _f.format_30, _f.trimmed_2, (char)drivers[driver].absence_races);
        }
        else {
            if (_f.other_team == 0x64) {
                LoadStringA(app_instance, 0xc84, (int)text_buffer, 0xff);
                _f.format_29 = (int)text_buffer;
                sprintf((int)_f.text_3, _f.format_29, _f.trimmed_2);
            }
            else {
                LoadStringA(app_instance, 0x10e3, (int)text_buffer, 0xff);
                _f.format_28 = (int)text_buffer;
                sprintf((int)_f.text_3, _f.format_28, _f.trimmed_2, (char)drivers[driver].absence_races - 1);
            }
        }
        strcpy((int)_f.picture, (int)DAT_0071adec);
        _f.flags = 3;
        break;
    case 0x16:
        LoadStringA(app_instance, 0x10f4, (int)text_buffer, 0xff);
        _f.format_27 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_27, (int)_f.trimmed_6, _f.trimmed);
        strcpy((int)_f.picture, "imgd317.pcx");
        break;
    case 0x17:
        LoadStringA(app_instance, 0x10f5, (int)text_buffer, 0xff);
        _f.format_26 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_26, _f.trimmed, (int)_f.trimmed_6);
        strcpy((int)_f.picture, "img16.pcx");
        break;
    case 0x18:
        LoadStringA(app_instance, 0x10f6, (int)text_buffer, 0xff);
        _f.format_25 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_25, _f.trimmed);
        strcpy((int)_f.picture, (int)DAT_0071ae10);
        break;
    case 0x19:
        LoadStringA(app_instance, 0x10f7, (int)text_buffer, 0xff);
        _f.format_24 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_24, (int)_f.trimmed_6);
        strcpy((int)_f.picture, (int)DAT_0071ae1c);
        break;
    case 0x1f:
        LoadStringA(app_instance, 0x10f7, (int)text_buffer, 0xff);
        _f.format_23 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_23, _f.trimmed_2);
        strcpy((int)_f.picture, (int)DAT_0071ae28);
        _f.flags = 3;
        break;
    case 0x1b:
        LoadStringA(app_instance, 0x10f8, (int)text_buffer, 0xff);
        _f.format_22 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_22, _f.trimmed);
        strcpy((int)_f.picture, (int)DAT_0071ae34);
        break;
    case 0x1c:
        LoadStringA(app_instance, 0x10f9, (int)text_buffer, 0xff);
        _f.format_21 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_21, _f.trimmed);
        strcpy((int)_f.picture, (int)DAT_0071ae40);
        break;
    case 0x1d:
        LoadStringA(app_instance, 0x10fa, (int)text_buffer, 0xff);
        _f.format_20 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_20, _f.trimmed);
        strcpy((int)_f.picture, (int)DAT_0071ae4c);
        break;
    case 0x20:
        LoadStringA(app_instance, 0x10fc, (int)text_buffer, 0xff);
        _f.format_19 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_19);
        strcpy((int)_f.picture, "img12519.pcx");
        break;
    case 0x2a:
        LoadStringA(app_instance, 0x271c, (int)text_buffer, 0xff);
        _f.format_18 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_18);
        strcpy((int)_f.picture, (int)DAT_0071ae68);
        break;
    case 0x2b:
        LoadStringA(app_instance, 0x271d, (int)text_buffer, 0xff);
        _f.format_17 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_17);
        strcpy((int)_f.picture, (int)DAT_0071ae78);
        break;
    case 0x2c:
        LoadStringA(app_instance, 0x271e, (int)text_buffer, 0xff);
        _f.format_16 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_16, _f.trimmed, *(int *)(component_names + team * 4));
        strcpy((int)_f.picture, (int)DAT_0071ae88);
        break;
    case 0x21:
        LoadStringA(app_instance, 0x10fd, (int)text_buffer, 0xff);
        _f.format_15 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_15, _f.trimmed);
        strcpy((int)_f.picture, (int)DAT_0071ae98);
        break;
    case 0x1e:
        LoadStringA(app_instance, 0x2393, (int)text_buffer, 0xff);
        _f.format_14 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_14, _f.trimmed);
        strcpy((int)_f.picture, "imgd377.pcx");
        break;
    case 0x22:
        if (season_number == 0) {
            LoadStringA(app_instance, 0x1101, (int)text_buffer, 0xff);
            _f.format_13 = (int)text_buffer;
            sprintf((int)_f.text_3, _f.format_13, _f.trimmed);
            strcpy((int)_f.picture, "img12501.pcx");
        }
        else {
            if ((short)teams[_f.team].history[season_number - 1].position > (short)teams[_f.team].history[season_number].position) {
                LoadStringA(app_instance, 0x1100, (int)text_buffer, 0xff);
                _f.format_12 = (int)text_buffer;
                sprintf((int)_f.text_3, _f.format_12, _f.trimmed);
                strcpy((int)_f.picture, (int)DAT_0071aec4);
            }
            else {
                if ((short)teams[_f.team].history[season_number - 1].position == (short)teams[_f.team].history[season_number].position) {
                    LoadStringA(app_instance, 0x2745, (int)text_buffer, 0xff);
                    _f.format_11 = (int)text_buffer;
                    sprintf((int)_f.text_3, _f.format_11, _f.trimmed);
                    strcpy((int)_f.picture, (int)DAT_0071aed0);
                }
                else {
                    if ((short)teams[_f.team].history[season_number - 1].position < (short)teams[_f.team].history[season_number].position) {
                        LoadStringA(app_instance, 0x1102, (int)text_buffer, 0xff);
                        _f.format_10 = (int)text_buffer;
                        sprintf((int)_f.text_3, _f.format_10, _f.trimmed);
                        strcpy((int)_f.picture, "img88.pcx");
                    }
                }
            }
        }
        break;
    case 0x23:
        LoadStringA(app_instance, 0x2742, (int)text_buffer, 0xff);
        _f.format_9 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_9, _f.trimmed);
        sprintf((int)_f.picture, (int)DAT_0071aee8, teams[driver].livery + 0x41);
        break;
    case 0x24:
        LoadStringA(app_instance, 0x10f6, (int)text_buffer, 0xff);
        _f.format_8 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_8, _f.trimmed);
        sprintf((int)_f.picture, (int)DAT_0071aef4, teams[driver].livery + 0x41);
        break;
    case 0x25:
        LoadStringA(app_instance, 0x25f3, (int)text_buffer, 0xff);
        _f.format_7 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_7, _f.trimmed, _f.trimmed_4);
        strcpy((int)_f.picture, "img32.pcx");
        _f.flags = 1;
        break;
    case 0x26:
        LoadStringA(app_instance, 0x25f4, (int)text_buffer, 0xff);
        _f.format_6 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_6, _f.trimmed);
        strcpy((int)_f.picture, (int)DAT_0071af10);
        break;
    case 0x28:
        LoadStringA(app_instance, 0x25f5, (int)text_buffer, 0xff);
        _f.format_5 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_5, _f.trimmed, _f.trimmed_4);
        strcpy((int)_f.picture, (int)DAT_0071af20);
        break;
    case 0x27:
        _f.amount = team * 0x3e8;
        LoadStringA(app_instance, 0x25f6, (int)text_buffer, 0xff);
        _f.format_4 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_4, _f.trimmed, money_text(_f.amount));
        strcpy((int)_f.picture, (int)DAT_0071af30);
        break;
    case 0x2d:
        LoadStringA(app_instance, 0x273b, (int)text_buffer, 0xff);
        _f.format_3 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_3);
        strcpy((int)_f.picture, "imgd367.pcx");
        break;
    case 0x2e:
        LoadStringA(app_instance, 0x273d, (int)text_buffer, 0xff);
        _f.format_2 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_2, current_year + 1);
        strcpy((int)_f.picture, "img80.pcx");
        _f.flags = 1;
        break;
    case 0x2f:
        LoadStringA(app_instance, 0x273c, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format);
        strcpy((int)_f.picture, "imgd316.pcx");
        break;
    default:
        sprintf((int)_f.text_3, "Story %d not implemented!", *(unsigned char *)(DAT_005b7980 + page_choice_1 * 3));
    }
    _f.story = (struct news_story *)&_f.new_story;
    strcpy((int)_f.story->text, (int)_f.text_3);
    strcpy((int)_f.story->picture, (int)_f.picture);
    _f.story->field_dc = _f.local_294;
    _f.story->field_de = _f.local_29c;
    _f.story->kind = story;
    _f.story->subject = driver;
    _f.story->other_subject = team;
    _f.story->flags = _f.flags;
    add_story(list, _f.story);
}
