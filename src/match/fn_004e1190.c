// MATCH: exact
// Oracle function at virtual address 0x004e1190.

#include "sponsor.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_0;
extern unsigned char advice_number;
extern char DAT_005c8100[];
extern char DAT_005c948a;
extern char DAT_005c948b;
extern int DAT_00680404;
extern int page_choice_1;
extern int page_choice_2;
extern char newest_legal_part[];
extern unsigned short banned_driver_aids;
extern unsigned short game_options;
extern char text_buffer[];
extern short player_team;
extern int app_instance;
extern int DAT_0071a7ec;
extern char DAT_0071aa7c[];
extern char DAT_0071aa80[];
extern char DAT_0071aa84[];
extern char DAT_0071aa88[];
extern char component_names[];
extern char sponsor_names[];
extern char research_line_names[];
extern int part_name();
extern int trim_name();
extern int sponsor_is_available();
extern int brake_balance_error();
extern int chassis_is_too_heavy();
extern int top_gear_is_wrong();
extern int gear_ratio_error();
extern int tyre_pressure_error();
extern int centre_of_gravity_error();
extern int wing_angle_for_weather();
extern int wing_reference_angle();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcat();
extern int strcpy();
extern int strrchr();

void FUN_004e1190(int format)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int format;
        int format_2;
        int text_3;
        int format_3;
        int text_4;
        int format_4;
        int format_5;
        int text_5;
        int format_6;
        int format_7;
        int text_6;
        int text_7;
        int text_8;
        int text_9;
        int text_10;
        int text_11;
        int text_12;
        int text_13;
        int text_14;
        int text_15;
        int text_16;
        int text_17;
        int text_18;
        int text_19;
        int text_20;
        int text_21;
        int i;
        int local_18c4;
        int j;
        int component;
        int part;
        int local_18b4;
        int local_18b0;
        int local_18ac;
        int local_18a8;
        int local_18a4;
        int local_18a0;
        int local_189c;
        int local_1898;
        int local_1894;
        int local_1890;
        int local_188c;
        int local_1888;
        int local_1884;
        int local_1880;
        int local_187c;
        int local_1878;
        int local_1874;
        int local_1870;
        char text_23;
        char pad_1[299];
        int local_1740;
        int local_173c;
        int other_component;
        int local_1734;
        char text_24;
        char pad_2[299];
        int roll;
        int other_part;
        int name;
        char trimmed;
        char pad_3[299];
        char text_25;
        char pad_4[299];
        int local_13a0;
        int condition;
        int local_1398;
        char text_22[5000];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_1734 = 0;
    _f.local_1890 = 0x3e8;
    _f.local_188c = 0x3e8;
    _f.local_1888 = 0x7d0;
    _f.local_1884 = 0x32;
    _f.local_1880 = 0xa;
    _f.local_187c = 0xc8;
    _f.local_1878 = 0x15e;
    _f.local_1874 = 0x64;
    _f.local_1870 = 0x1f4;
    _f.local_18b4 = 0x1f4;
    _f.local_18b0 = 0x1f4;
    _f.local_18ac = 0x1f4;
    _f.local_18a8 = 0xa;
    _f.local_18a4 = 5;
    _f.local_18a0 = 0x32;
    _f.local_189c = 0x32;
    _f.local_1898 = 0xa;
    _f.local_1894 = 0x19;
    _f.name = 0;
    _f.local_173c = 0;
    switch (advice_number) {
    case 0x26:
    case 0x27:
        DAT_005c948b = 0;
        DAT_005c948a = 0;
        if (DAT_0071a7ec == 0 && (game_options & 8) == 0) {
            LoadStringA(app_instance, 0x22ba, (int)text_buffer, 0xff);
            _f.text_21 = (int)text_buffer;
            strcpy((int)DAT_005c8100, _f.text_21);
            return;
        }
        if (advice_number == 0x26) {
            switch (brake_balance_error(player_team, DAT_00680404)) {
            case 1:
                LoadStringA(app_instance, 0x23b6, (int)text_buffer, 0xff);
                _f.text_20 = (int)text_buffer;
                strcpy((int)&_f.text_25, _f.text_20);
                strcat((int)DAT_005c8100, (int)&_f.text_25);
                DAT_005c948b = 1;
                break;
            case 2:
                LoadStringA(app_instance, 0x23b7, (int)text_buffer, 0xff);
                _f.text_19 = (int)text_buffer;
                strcpy((int)&_f.text_25, _f.text_19);
                strcat((int)DAT_005c8100, (int)&_f.text_25);
                DAT_005c948b = 1;
                break;
            }
            if (top_gear_is_wrong(player_team, DAT_00680404) > 0) {
                switch (gear_ratio_error(player_team, DAT_00680404)) {
                case 1:
                    LoadStringA(app_instance, 0x3b5a, (int)text_buffer, 0xff);
                    _f.text_18 = (int)text_buffer;
                    strcpy((int)&_f.text_25, _f.text_18);
                    break;
                case 2:
                    LoadStringA(app_instance, 0x3b59, (int)text_buffer, 0xff);
                    _f.text_17 = (int)text_buffer;
                    strcpy((int)&_f.text_25, _f.text_17);
                    break;
                case 3:
                    LoadStringA(app_instance, 0x3b5b, (int)text_buffer, 0xff);
                    _f.text_16 = (int)text_buffer;
                    strcpy((int)&_f.text_25, _f.text_16);
                    break;
                default:
                    LoadStringA(app_instance, 0x242e, (int)text_buffer, 0xff);
                    _f.text_15 = (int)text_buffer;
                    strcpy((int)&_f.text_25, _f.text_15);
                    break;
                }
                strcat((int)DAT_005c8100, (int)&_f.text_25);
                DAT_005c948b = 1;
            }
        }
        else {
            switch (tyre_pressure_error(player_team, DAT_00680404)) {
            case 1:
                LoadStringA(app_instance, 0x2435, (int)text_buffer, 0xff);
                _f.text_14 = (int)text_buffer;
                strcat((int)DAT_005c8100, _f.text_14);
                DAT_005c948b = 1;
                break;
            case 2:
                LoadStringA(app_instance, 0x2434, (int)text_buffer, 0xff);
                _f.text_13 = (int)text_buffer;
                strcat((int)DAT_005c8100, _f.text_13);
                DAT_005c948b = 1;
                break;
            }
            if (chassis_is_too_heavy(player_team, DAT_00680404) == 1) {
                LoadStringA(app_instance, 0x23b5, (int)text_buffer, 0xff);
                _f.text_12 = (int)text_buffer;
                strcpy((int)&_f.text_25, _f.text_12);
                strcat((int)DAT_005c8100, (int)&_f.text_25);
                DAT_005c948b = 1;
            }
            else {
                switch (centre_of_gravity_error(player_team, DAT_00680404)) {
                case 1:
                    LoadStringA(app_instance, 0x23b8, (int)text_buffer, 0xff);
                    _f.text_11 = (int)text_buffer;
                    strcpy((int)&_f.text_25, _f.text_11);
                    strcat((int)DAT_005c8100, (int)&_f.text_25);
                    DAT_005c948b = 1;
                    break;
                case 2:
                    LoadStringA(app_instance, 0x23b9, (int)text_buffer, 0xff);
                    _f.text_10 = (int)text_buffer;
                    strcpy((int)&_f.text_25, _f.text_10);
                    strcat((int)DAT_005c8100, (int)&_f.text_25);
                    DAT_005c948b = 1;
                    break;
                }
            }
            _f.roll = wing_reference_angle();
            if (chassis[player_team][DAT_00680404].rear_wing < _f.roll) {
                LoadStringA(app_instance, 0x2426, (int)text_buffer, 0xff);
                _f.text_9 = (int)text_buffer;
                strcpy((int)&_f.text_25, _f.text_9);
                strcat((int)DAT_005c8100, (int)&_f.text_25);
                DAT_005c948b = 1;
                _f.local_173c = 1;
            }
            if (chassis[player_team][DAT_00680404].rear_wing > _f.roll) {
                LoadStringA(app_instance, 0x23bb, (int)text_buffer, 0xff);
                _f.text_8 = (int)text_buffer;
                strcpy((int)&_f.text_25, _f.text_8);
                strcat((int)DAT_005c8100, (int)&_f.text_25);
                _f.local_173c = 1;
                DAT_005c948b = 1;
            }
            _f.roll = wing_angle_for_weather();
            if (chassis[player_team][DAT_00680404].front_wing < _f.roll) {
                LoadStringA(app_instance, 0x2427, (int)text_buffer, 0xff);
                _f.text_7 = (int)text_buffer;
                strcpy((int)&_f.text_25, _f.text_7);
                DAT_005c948b = 1;
                strcat((int)DAT_005c8100, (int)&_f.text_25);
                _f.local_173c = 1;
            }
            if (chassis[player_team][DAT_00680404].front_wing > _f.roll) {
                LoadStringA(app_instance, 0x23ba, (int)text_buffer, 0xff);
                _f.text_6 = (int)text_buffer;
                strcpy((int)&_f.text_25, _f.text_6);
                strcat((int)DAT_005c8100, (int)&_f.text_25);
                DAT_005c948b = 1;
                _f.local_173c = 1;
            }
        }
        _f.roll = rand() * 0x14 / 0x7fff;
        if (advice_number == 0x26) {
            _f.local_1398 = 0;
            _f.local_4 = 7;
        }
        else {
            if (advice_number == 0x27) {
                _f.local_1398 = 0xb;
                _f.local_4 = 0x12;
            }
        }
        _f.condition = 0x64;
        for (_f.component = _f.local_1398; _f.component <= _f.local_4; _f.component++) {
            if (chassis[page_choice_1][page_choice_2].condition[_f.component] < _f.condition) {
                _f.condition = chassis[page_choice_1][page_choice_2].condition[_f.component];
                _f.other_component = _f.component;
            }
        }
        if (_f.condition < 0x14) {
            LoadStringA(app_instance, 0x23bc, (int)text_buffer, 0xff);
            _f.format_7 = (int)text_buffer;
            sprintf((int)&_f.text_25, _f.format_7, *(int *)(component_names + _f.other_component * 4));
            strcat((int)DAT_005c8100, (int)&_f.text_25);
            DAT_005c948b = 1;
        }
        else {
            if (_f.roll > 5 && _f.roll < 0xc) {
                for (_f.component = _f.local_1398; _f.component < _f.local_4; _f.component++) {
                    part_name(player_team, DAT_00680404, _f.component, 0, (int)&_f.other_part);
                    for (_f.part = *(char *)(newest_legal_part + _f.component) - 1; _f.part >= 0; _f.part--) {
                        _f.local_1740 = ((unsigned char (*)[16])(&teams[player_team].part_owned[0][_f.part]))[_f.component][0];
                        if (_f.local_1740 != 0x10 && (_f.local_1740 + 0) > _f.other_part && *(char *)(newest_legal_part + _f.component) >= _f.local_1740) {
                            _f.name = part_name(player_team, DAT_00680404, _f.component, _f.local_1740, (int)&_f.other_part);
                            _f.local_8 = *(int *)(component_names + _f.component * 4);
                            _f.part = 0;
                        }
                    }
                }
                if (_f.local_8 != 0 && _f.name != 0) {
                    LoadStringA(app_instance, 0x22bc, (int)text_buffer, 0xff);
                    _f.format_6 = (int)text_buffer;
                    sprintf((int)&_f.text_25, _f.format_6, _f.local_8, _f.name);
                    strcat((int)DAT_005c8100, (int)&_f.text_25);
                    DAT_005c948b = 1;
                }
            }
        }
        if (DAT_005c948a == 0 && DAT_005c948b == 0) {
            LoadStringA(app_instance, 0x22bb, (int)text_buffer, 0xff);
            _f.text_5 = (int)text_buffer;
            strcat((int)DAT_005c8100, _f.text_5);
        }
        if (rand() * 0x19 / 0x7fff < 1) {
            DAT_0071a7ec = 0;
        }
        else {
            DAT_0071a7ec = 1;
        }
        return;
    case 0x25:
        _f.local_18c4 = -1;
        for (_f.component = 0; _f.component < 0x1a; _f.component++) {
            if (sponsor_is_available(player_team, _f.component, 0x10) != 0) {
                if (sponsors[_f.component].team != player_team) {
                    LoadStringA(app_instance, 0x22bd, (int)text_buffer, 0xff);
                    _f.format_5 = (int)text_buffer;
                    sprintf((int)&_f.text_25, _f.format_5, *(int *)(sponsor_names + _f.component * 4));
                    strcpy((int)DAT_005c8100, (int)&_f.text_25);
                    break;
                }
            }
            else {
                if (sponsors[_f.component].team == player_team) {
                    LoadStringA(app_instance, 0x22be, (int)text_buffer, 0xff);
                    _f.format_4 = (int)text_buffer;
                    sprintf((int)&_f.text_25, _f.format_4, *(int *)(sponsor_names + _f.component * 4));
                    strcpy((int)DAT_005c8100, (int)&_f.text_25);
                    break;
                }
            }
        }
        if (_f.component == 0x1a) {
            if ((unsigned int)teams[player_team].cash < 0xf4240) {
                LoadStringA(app_instance, 0x22bf, (int)text_buffer, 0xff);
                _f.text_4 = (int)text_buffer;
                strcpy((int)DAT_005c8100, _f.text_4);
            }
            else {
                for (_f.i = 0; _f.i < 0x1a; _f.i++) {
                    if ((_f.local_18c4 == -1 || sponsors[_f.i].money_left > sponsors[_f.local_18c4].money_left) && (int)((unsigned int)sponsors[_f.i].budget >> 1) <= sponsors[_f.i].money_left) {
                        _f.local_18c4 = _f.i;
                    }
                }
                if (_f.local_18c4 > -1) {
                    LoadStringA(app_instance, 0x22c0, (int)text_buffer, 0xff);
                    _f.format_3 = (int)text_buffer;
                    sprintf((int)&_f.text_25, _f.format_3, trim_name(*(int *)(sponsor_names + _f.local_18c4 * 4), (int)&_f.trimmed));
                    strcpy((int)DAT_005c8100, (int)&_f.text_25);
                    return;
                }
                else {
                    LoadStringA(app_instance, 0x22c1, (int)text_buffer, 0xff);
                    _f.text_3 = (int)text_buffer;
                    strcpy((int)DAT_005c8100, _f.text_3);
                    return;
                }
            }
        }
        return;
    case 0x21:
        _f.text_25 = 0;
        _f.trimmed = 0;
        _f.text_24 = 0;
        _f.roll = 0;
        for (_f.component = 0; _f.component < 9; _f.component++) {
            if ((1 << _f.component & ((&banned_driver_aids)[0] + 0)) != 0) {
                _f.roll++;
                strcat((int)&_f.text_25, *(int *)(research_line_names + _f.component * 4));
                strcat((int)&_f.text_25, (int)DAT_0071aa7c);
                if (_f.roll % 3 == 0) {
                    strcat((int)&_f.text_25, (int)DAT_0071aa80);
                }
            }
        }
        _f.local_13a0 = strrchr((int)&_f.text_25, 0x2c);
        *(char *)(_f.local_13a0) = 0x2e;
        _f.local_13a0++;
        *(char *)(_f.local_13a0) = 0;
        _f.text_23 = 0;
        for (_f.j = 0; _f.j < 9; _f.j++) {
            _f.local_c = teams[player_team].line_progress[_f.j] / 0xa * *(int *)((char *)&_f.local_18b4 + _f.j * 4) + *(int *)((char *)&_f.local_1890 + _f.j * 4);
            if ((unsigned int)teams[player_team].line_done[_f.j].design >= _f.local_c >> 1) {
                strcat((int)&_f.text_23, *(int *)(research_line_names + _f.j * 4));
                strcat((int)&_f.text_23, (int)DAT_0071aa84);
                if ((unsigned int)teams[player_team].line_done[_f.j].engineering >= _f.local_c >> 1) {
                    strcat((int)&_f.text_24, *(int *)(research_line_names + _f.j * 4));
                    strcat((int)&_f.text_24, (int)DAT_0071aa88);
                }
            }
            if (teams[player_team].line_progress[_f.j] != 0) {
                _f.local_1734 = 1;
            }
        }
        if (_f.text_23 != 0) {
            _f.local_13a0 = strrchr((int)&_f.text_23, 0x2c);
            *(char *)(_f.local_13a0) = 0x2e;
            _f.local_13a0++;
            *(char *)(_f.local_13a0) = 0;
            LoadStringA(app_instance, 0x239a, (int)text_buffer, 0xff);
            _f.format_2 = (int)text_buffer;
            sprintf((int)&_f.trimmed, _f.format_2, (int)&_f.text_23);
            if (_f.text_24 != 0) {
                _f.local_13a0 = strrchr((int)&_f.text_24, 0x2c);
                *(char *)(_f.local_13a0) = 0x2e;
                _f.local_13a0++;
                *(char *)(_f.local_13a0) = 0;
                strcpy((int)&_f.text_23, (int)&_f.text_24);
                LoadStringA(app_instance, 0x239b, (int)text_buffer, 0xff);
                _f.format = (int)text_buffer;
                sprintf((int)&_f.text_24, _f.format, (int)&_f.text_23);
            }
            else {
                _f.text_24 = 0;
            }
        }
        else {
            LoadStringA(app_instance, 0x22c1, (int)text_buffer, 0xff);
            _f.text_2 = (int)text_buffer;
            strcpy((int)&_f.trimmed, _f.text_2);
            _f.text_24 = 0;
        }
        if (_f.local_1734 == 0) {
        }
        LoadStringA(app_instance, 0x239e, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        strcpy((int)&_f.trimmed, _f.text);
        sprintf((int)_f.text_22, format, (int)&_f.text_25, (int)&_f.trimmed, (int)&_f.text_24);
        strcpy(format, (int)_f.text_22);
        return;
    default:
        return;
    }
}
