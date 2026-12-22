// MATCH: exact
// Oracle function at virtual address 0x00465ab0.

#include "engine.h"
#include "part.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern char compare_unsigned[];
extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern short minimum_weight;
extern unsigned short banned_driver_aids;
extern char DAT_0069def2[];
extern char DAT_0069f16c[];
extern unsigned char season_number;
extern char DAT_006b2254[];
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
extern char part_count[];
extern char DAT_00717b30[];
extern char DAT_00717b34[];
extern char DAT_00717b38[];
extern char component_names[];
extern int DAT_0071d33c;
extern int DAT_0071d340;
extern int DAT_0071d344;
extern int DAT_0071d348;
extern int DAT_0071d34c;
extern int DAT_0071d35c;
extern int DAT_0071d360;
extern int DAT_0071d364;
extern int DAT_0071d368;
extern int DAT_0071d374;
extern int DAT_0071d378;
extern int DAT_0071d37c;
extern int DAT_0071d380;
extern int DAT_0071d384;
extern int DAT_0071d388;
extern int DAT_0071d38c;
extern int DAT_0071d390;
extern int DAT_0071d394;
extern int DAT_0071d398;
extern int DAT_0071d39c;
extern int draw_text();
extern int draw_line();
extern int text_width();
extern int draw_bevel();
extern int driver_name();
extern int draw_picture();
extern int draw_page_background();
extern int load_helmet();
extern int find_driver();
extern int part_name();
extern int work_out_performance();
extern int draw_page_title();
extern int FUN_00467c90();
extern int FUN_0049d120();
extern int gearbox_is_strong_enough();
extern int cooling_is_good_enough();
extern int part_can_be_changed();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memset();
extern int qsort();
extern int sprintf();
extern int strcat();
extern int strchr();
extern int strcpy();

void draw_mechanics_report_page(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int format;
        int format_2;
        int format_3;
        int format_4;
        int text_2;
        int text_3;
        int format_5;
        int local_8c8;
        int format_6;
        int format_7;
        int format_8;
        int text_4;
        int text_5;
        int format_9;
        int format_10;
        int text_6;
        int local_8a4;
        int local_8a0;
        int local_89c;
        int local_898;
        int local_894;
        int local_890;
        int local_88c;
        int local_888;
        int local_884;
        int format_11;
        int text_7;
        int local_878;
        int local_874;
        int local_870;
        int local_86c;
        int local_868;
        int local_864;
        int local_860;
        int local_85c;
        int text_8;
        int format_12;
        int text_9;
        int local_84c;
        int local_848;
        int local_844;
        int local_840;
        int format_13;
        int format_14;
        int text_10;
        int text_11;
        int format_15;
        int text_12;
        int local_824;
        int local_820;
        int local_81c;
        int local_818;
        int text_13;
        int text_14;
        int text_15;
        int text_16;
        int seat;
        int i;
        int component;
        int team;
        int local_7f4;
        int local_7f0;
        unsigned char local_7ec;
        char pad_1[1];
        int local_7ea;
        unsigned char local_7e6;
        char pad_2[1];
        int local_7e4;
        unsigned char local_7e0;
        char pad_3[151];
        char buffer[4];
        char local_744[32];
        int local_724;
        char pad_4[8];
        int local_718;
        char pad_5[8];
        int local_70c;
        char pad_6[8];
        int local_700;
        char pad_7[8];
        int local_6f4;
        char pad_8[44];
        int local_6c4;
        char pad_9[8];
        int local_6b8;
        char pad_10[8];
        int local_6ac;
        char pad_11[8];
        int local_6a0;
        char pad_12[32];
        int local_67c;
        char pad_13[8];
        int local_670;
        char pad_14[8];
        int line_progress;
        char pad_15[8];
        int line_progress_2;
        char pad_16[8];
        int line_progress_3;
        char pad_17[8];
        int line_progress_4;
        char pad_18[8];
        int line_progress_5;
        char pad_19[8];
        int line_progress_6;
        char pad_20[8];
        int line_progress_7;
        char pad_21[8];
        int line_progress_8;
        char pad_22[8];
        int line_progress_9;
        char pad_23[32];
        int local_5e0;
        int local_5dc;
        char pad_24[4];
        int local_5d4;
        int local_5d0;
        char pad_25[4];
        int local_5c8;
        int local_5c4;
        char pad_26[4];
        int horsepower;
        int horsepower_2;
        char pad_27[4];
        int local_5b0;
        int local_5ac;
        char pad_28[64];
        int local_568;
        int part;
        int local_560;
        int part_3;
        int j;
        int text_17;
        int y;
        int line_progress_10;
        char local_548[100];
        char local_4e4[100];
        char local_480[100];
        char local_41c[500];
        int x;
        int height;
        int other_part;
        int y_2;
        int local_218;
        int local_214;
        int local_210;
        int local_20c;
        int width;
        int local_204;
        char text_18;
        char pad_29[499];
        int count;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.x = 0xaa;
    _f.width = 0x190;
    _f.y = 0x6e;
    _f.height = 0x10;
    _f.local_218 = 0xc;
    _f.local_214 = 0xb;
    _f.local_210 = 1;
    _f.local_20c = 0x11;
    work_out_performance(0);
    memset((int)_f.buffer, 0, 0x1e0);
    for (_f.local_7f4 = 0; _f.local_7f4 < 0x28; _f.local_7f4++) {
        *(int *)(_f.local_744 + _f.local_7f4 * 0xc) = 0x7fff;
    }
    _f.other_part = (int)(chassis[page_choice_1][page_choice_2].part);
    for (_f.team = 0; _f.team < 0xd; _f.team++) {
        if (teams[_f.team].control != 2) {
            for (_f.seat = 0; _f.seat < 3; _f.seat++) {
                _f.part = (int)(chassis[(&_f.team)[0]][_f.seat].part);
                for (_f.component = 0; _f.component < 0x13; _f.component++) {
                    part_name(_f.team, _f.seat, _f.component, 0, (int)&_f.line_progress_10);
                    if (*(int *)(_f.buffer + _f.component * 0xc) < _f.line_progress_10) {
                        *(int *)(_f.buffer + _f.component * 0xc) = _f.line_progress_10;
                    }
                    if (*(int *)(_f.local_744 + _f.component * 0xc) > _f.line_progress_10) {
                        *(int *)(_f.local_744 + _f.component * 0xc) = _f.line_progress_10;
                    }
                }
                for (_f.component = 0; _f.component < 9; _f.component++) {
                    _f.line_progress_10 = teams[_f.team].line_progress[_f.component];
                    if (*(int *)(_f.buffer + (_f.component + 0x13) * 0xc) < _f.line_progress_10) {
                        *(int *)(_f.buffer + (_f.component + 0x13) * 0xc) = _f.line_progress_10;
                    }
                    if (*(int *)(_f.local_744 + (_f.component + 0x13) * 0xc) > _f.line_progress_10) {
                        *(int *)(_f.local_744 + (_f.component + 0x13) * 0xc) = _f.line_progress_10;
                    }
                }
                if (*(short *)(_f.part + 0x80) > _f.local_5d4) {
                    _f.local_5d4 = *(short *)(_f.part + 0x80);
                }
                if (*(short *)(_f.part + 0x80) < _f.local_5d0) {
                    _f.local_5d0 = *(short *)(_f.part + 0x80);
                }
                if (*(short *)(_f.part + 0x82) > _f.local_5e0) {
                    _f.local_5e0 = *(short *)(_f.part + 0x82);
                }
                if (*(short *)(_f.part + 0x82) < _f.local_5dc) {
                    _f.local_5dc = *(short *)(_f.part + 0x82);
                }
                if (*(short *)(_f.part + 0x7c) > _f.local_5c8) {
                    _f.local_5c8 = *(short *)(_f.part + 0x7c);
                }
                if (*(short *)(_f.part + 0x7c) < _f.local_5c4) {
                    _f.local_5c4 = *(short *)(_f.part + 0x7c);
                }
                if (*(short *)(_f.part + 0x7e) > _f.local_5b0) {
                    _f.local_5b0 = *(short *)(_f.part + 0x7e);
                }
                if (*(short *)(_f.part + 0x7e) < _f.local_5ac) {
                    _f.local_5ac = *(short *)(_f.part + 0x7e);
                }
                if (engines[teams[_f.team].engine].horsepower > _f.horsepower) {
                    _f.horsepower = engines[teams[_f.team].engine].horsepower;
                }
                if (engines[teams[_f.team].engine].horsepower < _f.horsepower_2) {
                    _f.horsepower_2 = engines[teams[_f.team].engine].horsepower;
                }
            }
        }
    }
    draw_page_background(0x5b);
    draw_page_title();
    text_colour = 0xb;
    LoadStringA(app_instance, 0x264e, (int)text_buffer, 0xff);
    _f.text_16 = (int)text_buffer;
    draw_text(_f.text_16, 0x1e, 0x4a, 4);
    if (page_context == 7) {
        _f.local_7f4 = find_driver(page_choice_1, page_choice_2) - 1;
        if (_f.local_7f4 != -1) {
            load_helmet(_f.local_7f4);
            draw_picture(0, 0x21f, 0x20, 0x40, 0x40, scratch_buffer);
            text_colour = 0xb;
            draw_text(driver_name(_f.local_7f4), 0x212 - text_width(driver_name(_f.local_7f4), 0), 0x2d, 0);
        }
        else {
            LoadStringA(app_instance, 0x19e8, (int)text_buffer, 0xff);
            _f.text_15 = (int)text_buffer;
            LoadStringA(app_instance, 0x19e8, (int)text_buffer, 0xff);
            _f.text_14 = (int)text_buffer;
            draw_text(_f.text_14, 0x212 - text_width(_f.text_15, 0), 0x2d, 0);
        }
    }
    text_colour = 0xdc;
    for (_f.j = 0; _f.j < 6; _f.j++) {
        _f.text_18 = 0;
        _f.count = 0;
        switch (_f.j) {
        case 0:
            _f.local_568 = *(short *)(_f.other_part + 0x82);
            _f.local_204 = _f.local_5e0;
            _f.local_4 = 0;
            if (engines[teams[page_choice_1].engine].horsepower != _f.horsepower) {
                LoadStringA(app_instance, 0x265a, (int)text_buffer, 0xff);
                _f.text_13 = (int)text_buffer;
                _f.local_818 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_818 * 0x64 + 0x3a0]), _f.text_13);
            }
            if ((banned_driver_aids & 4) == 0 && teams[page_choice_1].line_progress[2] != _f.line_progress_3) {
                _f.local_81c = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_81c * 0x64 + 0x3a0]), DAT_0071d384);
            }
            if (*(unsigned char *)(_f.other_part + 5) != _f.local_70c) {
                _f.local_820 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_820 * 0x64 + 0x3a0]), DAT_0071d344);
            }
            if (*(unsigned char *)(_f.other_part + 6) != _f.local_700) {
                _f.local_824 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_824 * 0x64 + 0x3a0]), DAT_0071d348);
            }
            if (_f.count > 3) {
                _f.count = 3;
            }
            if (_f.count == 0) {
                LoadStringA(app_instance, 0x2658, (int)text_buffer, 0xff);
                _f.text_12 = (int)text_buffer;
                strcpy((int)&_f.text_18, _f.text_12);
                _f.local_568 = _f.local_204;
            }
            else {
                LoadStringA(app_instance, _f.count + 0x264f, (int)text_buffer, 0xff);
                _f.format_15 = (int)text_buffer;
                sprintf((int)&_f.text_18, _f.format_15, (int)_f.local_548, (int)_f.local_4e4, (int)_f.local_480, (int)_f.local_41c);
            }
            if (gearbox_is_strong_enough(page_choice_1, page_choice_2, engines[teams[page_choice_1].engine].horsepower) == 0) {
                strcat((int)&_f.text_18, (int)DAT_00717b30);
                LoadStringA(app_instance, 0x2657, (int)text_buffer, 0xff);
                _f.text_11 = (int)text_buffer;
                strcat(strchr((int)&_f.text_18, 0), _f.text_11);
            }
            if (cooling_is_good_enough(page_choice_1, page_choice_2) == 0) {
                strcat((int)&_f.text_18, (int)DAT_00717b34);
                LoadStringA(app_instance, 0x265b, (int)text_buffer, 0xff);
                _f.text_10 = (int)text_buffer;
                strcat(strchr((int)&_f.text_18, 0), _f.text_10);
                for (_f.i = 0; _f.i < 4; _f.i++) {
                    _f.component = *(int *)((char *)&_f.local_218 + _f.i * 4);
                    if (part_can_be_changed(page_choice_1, page_choice_2, _f.component) != 0) {
                        part_name(page_choice_1, page_choice_2, _f.component, 0, (int)&_f.part_3);
                        if (((unsigned char (*)[16])(DAT_0069f16c + (int)((unsigned int)_f.part_3 + 1) + player_team * 0xe78))[_f.component][0] < 0x10) {
                            LoadStringA(app_instance, 0x265e, (int)text_buffer, 0xff);
                            _f.format_14 = (int)text_buffer;
                            sprintf(strchr((int)&_f.text_18, 0), _f.format_14, *(int *)(component_names + _f.component * 4));
                            _f.local_7f4 = 0;
                            _f.i = 0x64;
                        }
                    }
                }
                if (_f.i < 0x64) {
                    for (_f.i = 0; _f.i < 4; _f.i++) {
                        _f.component = *(int *)((char *)&_f.local_218 + _f.i * 4);
                        if (*(unsigned char *)(DAT_0069f16c + (int)((unsigned int)*(unsigned char *)(part_count + _f.component) - 1 + player_team * 0xe78) + _f.component * 0x10) != *(unsigned char *)(part_count + _f.component) - 1) {
                            LoadStringA(app_instance, 0x265f, (int)text_buffer, 0xff);
                            _f.format_13 = (int)text_buffer;
                            sprintf(strchr((int)&_f.text_18, 0), _f.format_13, *(int *)(component_names + _f.component * 4));
                            _f.local_7f4 = 0;
                            _f.i = 0x64;
                        }
                    }
                }
            }
            break;
        case 1:
            _f.local_568 = *(short *)(_f.other_part + 0x80);
            _f.local_204 = _f.local_5d4;
            _f.local_4 = 0;
            if ((banned_driver_aids & 4) == 0 && teams[page_choice_1].line_progress[2] != _f.line_progress_3) {
                _f.local_840 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_840 * 0x64 + 0x3a0]), DAT_0071d384);
            }
            if ((banned_driver_aids & 0x40) == 0 && teams[page_choice_1].line_progress[6] != _f.line_progress_7) {
                _f.local_844 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_844 * 0x64 + 0x3a0]), DAT_0071d394);
            }
            if ((banned_driver_aids & 0x20) == 0 && teams[page_choice_1].line_progress[5] != _f.line_progress_6) {
                _f.local_848 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_848 * 0x64 + 0x3a0]), DAT_0071d390);
            }
            if (*(unsigned char *)(_f.other_part + 6) != _f.local_700) {
                _f.local_84c = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_84c * 0x64 + 0x3a0]), DAT_0071d348);
            }
            if (_f.count == 0) {
                LoadStringA(app_instance, 0x2659, (int)text_buffer, 0xff);
                _f.text_9 = (int)text_buffer;
                strcpy((int)&_f.text_18, _f.text_9);
                _f.local_568 = _f.local_204;
            }
            else {
                if (_f.count > 3) {
                    _f.count = 3;
                }
                LoadStringA(app_instance, _f.count + 0x264f, (int)text_buffer, 0xff);
                _f.format_12 = (int)text_buffer;
                sprintf((int)&_f.text_18, _f.format_12, (int)_f.local_548, (int)_f.local_4e4, (int)_f.local_480, (int)_f.local_41c);
            }
            break;
        case 2:
            _f.local_568 = ((&_f.local_5ac)[0] + 0) + _f.local_5b0 - *(short *)(_f.other_part + 0x7e);
            _f.local_204 = _f.local_5b0;
            _f.local_4 = _f.local_5ac;
            _f.count = 0;
            if (*(short *)(_f.other_part + 0x7a) < season_number) {
                LoadStringA(app_instance, 0x265d, (int)text_buffer, 0xff);
                _f.text_8 = (int)text_buffer;
                _f.local_85c = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_85c * 0x64 + 0x3a0]), _f.text_8);
            }
            if (*(unsigned char *)(_f.other_part + 0xe) != _f.local_6a0) {
                _f.local_860 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_860 * 0x64 + 0x3a0]), DAT_0071d368);
            }
            if (*(unsigned char *)(_f.other_part + 0xd) != _f.local_6ac) {
                _f.local_864 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_864 * 0x64 + 0x3a0]), DAT_0071d364);
            }
            if (*(unsigned char *)(_f.other_part + 0xb) != _f.local_6c4) {
                _f.local_868 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_868 * 0x64 + 0x3a0]), DAT_0071d35c);
            }
            if ((banned_driver_aids & 0x10) == 0 && teams[page_choice_1].line_progress[4] != _f.line_progress_5) {
                _f.local_86c = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_86c * 0x64 + 0x3a0]), DAT_0071d38c);
            }
            if (*(unsigned char *)(_f.other_part + 0x11) != _f.local_67c) {
                _f.local_870 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_870 * 0x64 + 0x3a0]), DAT_0071d374);
            }
            if (*(unsigned char *)(_f.other_part + 0xc) != _f.local_6b8) {
                _f.local_874 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_874 * 0x64 + 0x3a0]), DAT_0071d360);
            }
            if (*(unsigned char *)(_f.other_part + 0x12) != _f.local_670) {
                _f.local_878 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_878 * 0x64 + 0x3a0]), DAT_0071d378);
            }
            if (_f.count == 0) {
                LoadStringA(app_instance, 0x2660, (int)text_buffer, 0xff);
                _f.text_7 = (int)text_buffer;
                strcpy((int)&_f.text_18, _f.text_7);
                _f.local_568 = _f.local_204;
            }
            else {
                if (_f.count > 3) {
                    _f.count = 3;
                }
                LoadStringA(app_instance, _f.count + 0x264f, (int)text_buffer, 0xff);
                _f.format_11 = (int)text_buffer;
                sprintf((int)&_f.text_18, _f.format_11, (int)_f.local_548, (int)_f.local_4e4, (int)_f.local_480, (int)_f.local_41c);
            }
            break;
        case 3:
            _f.local_568 = _f.local_5c8 + _f.local_5c4 - *(short *)(_f.other_part + 0x7c);
            _f.local_204 = _f.local_5c8;
            _f.local_4 = _f.local_5c4;
            if ((banned_driver_aids & 0x100) == 0 && teams[page_choice_1].line_progress[8] != _f.line_progress_9) {
                _f.local_884 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_884 * 0x64 + 0x3a0]), DAT_0071d39c);
            }
            if ((banned_driver_aids & 0x80) == 0 && teams[page_choice_1].line_progress[7] != _f.line_progress_8) {
                _f.local_888 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_888 * 0x64 + 0x3a0]), DAT_0071d398);
            }
            if ((banned_driver_aids & 8) == 0 && teams[page_choice_1].line_progress[3] != _f.line_progress_4) {
                _f.local_88c = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_88c * 0x64 + 0x3a0]), DAT_0071d388);
            }
            if ((banned_driver_aids & 1) == 0 && teams[page_choice_1].line_progress[0] != _f.line_progress) {
                _f.local_890 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_890 * 0x64 + 0x3a0]), DAT_0071d37c);
            }
            if (FUN_0049d120(page_choice_1, page_choice_2) != 0) {
                _f.local_894 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_894 * 0x64 + 0x3a0]), DAT_0071d348);
            }
            if (*(unsigned char *)(_f.other_part + 4) != _f.local_718) {
                _f.local_898 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_898 * 0x64 + 0x3a0]), DAT_0071d340);
            }
            if (*(unsigned char *)(_f.other_part + 3) != _f.local_724) {
                _f.local_89c = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_89c * 0x64 + 0x3a0]), DAT_0071d33c);
            }
            if (*(unsigned char *)(_f.other_part + 8) != _f.local_6f4) {
                _f.local_8a0 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_8a0 * 0x64 + 0x3a0]), DAT_0071d34c);
            }
            if ((banned_driver_aids & 2) == 0 && teams[page_choice_1].line_progress[1] != _f.line_progress_2) {
                _f.local_8a4 = _f.count;
                _f.count++;
                strcpy((int)(&((char *)&_f)[_f.local_8a4 * 0x64 + 0x3a0]), DAT_0071d380);
            }
            if (_f.count == 0) {
                LoadStringA(app_instance, 0x265c, (int)text_buffer, 0xff);
                _f.text_6 = (int)text_buffer;
                strcpy((int)&_f.text_18, _f.text_6);
                _f.local_568 = _f.local_204;
            }
            else {
                if (_f.count > 3) {
                    _f.count = 3;
                }
                do {
                    LoadStringA(app_instance, _f.count + 0x264f, (int)text_buffer, 0xff);
                    _f.format_10 = (int)text_buffer;
                    sprintf((int)&_f.text_18, _f.format_10, (int)_f.local_548, (int)_f.local_4e4, (int)_f.local_480, (int)_f.local_41c);
                    _f.count--;
                } while (text_width((int)&_f.text_18, 0) > 0x1ae);
            }
            for (_f.local_7f4 = 0; _f.local_7f4 < 0x13; _f.local_7f4++) {
                if (*(unsigned char *)(_f.local_7f4 + _f.other_part + 0x56) == 0 && part_can_be_changed(_f.team, _f.seat, _f.local_7f4) != 0) {
                    LoadStringA(app_instance, 0x2709, (int)text_buffer, 0xff);
                    _f.format_9 = (int)text_buffer;
                    sprintf((int)&_f.text_18, _f.format_9, *(int *)(component_names + _f.local_7f4 * 4));
                    break;
                }
            }
            if (teams[page_choice_1].chassis_test_laps < 0x12c) {
                LoadStringA(app_instance, 0x2710, (int)text_buffer, 0xff);
                _f.text_5 = (int)text_buffer;
                strcpy((int)&_f.text_18, _f.text_5);
            }
            if (teams[page_choice_1].engine_test_laps < 0x64) {
                LoadStringA(app_instance, 0x2710, (int)text_buffer, 0xff);
                _f.text_4 = (int)text_buffer;
                strcpy((int)&_f.text_18, _f.text_4);
            }
            break;
        case 5:
            _f.local_568 = *(short *)(_f.other_part + 0x74);
            _f.local_204 = minimum_weight;
            _f.local_4 = 0;
            if ((_f.local_204 + 0) > _f.local_568) {
                LoadStringA(app_instance, 0x2648, (int)text_buffer, 0xff);
                _f.format_8 = (int)text_buffer;
                sprintf((int)&_f.text_18, _f.format_8, _f.local_204 - _f.local_568);
            }
            else {
                if ((_f.local_204 + 0) == _f.local_568) {
                    LoadStringA(app_instance, 0x2649, (int)text_buffer, 0xff);
                    _f.format_7 = (int)text_buffer;
                    sprintf((int)&_f.text_18, _f.format_7);
                }
                else {
                    LoadStringA(app_instance, 0x264a, (int)text_buffer, 0xff);
                    _f.format_6 = (int)text_buffer;
                    sprintf((int)&_f.text_18, _f.format_6, _f.local_568 - _f.local_204);
                    strcat((int)&_f.text_18, (int)DAT_00717b38);
                    for (_f.component = 0; _f.component < 0x13 && _f.count < 3; _f.component++) {
                        if (part_can_be_changed(page_choice_1, page_choice_2, _f.component) != 0) {
                            part_name(page_choice_1, page_choice_2, _f.component, 0, (int)&_f.part_3);
                            for (_f.local_7f4 = 0xf; _f.local_7f4 >= 0; _f.local_7f4--) {
                                if (((unsigned char (*)[16])(&teams[player_team].part_owned[0][_f.local_7f4]))[_f.component][0] < *(unsigned char *)(part_count + _f.component) && ((short (*)[3])DAT_006b2254)[(_f.component << 4) + _f.local_7f4][0] < parts[(_f.component << 4) + _f.part_3].score) {
                                    _f.local_8c8 = _f.count;
                                    _f.count++;
                                    strcpy((int)(&((char *)&_f)[_f.local_8c8 * 0x64 + 0x3a0]), *(int *)(component_names + _f.component * 4));
                                    _f.local_7f4 = 0;
                                }
                            }
                        }
                    }
                    if (_f.count > 3) {
                        _f.count = 3;
                    }
                    if (_f.count != 0) {
                        LoadStringA(app_instance, _f.count + 0x2661, (int)text_buffer, 0xff);
                        _f.format_5 = (int)text_buffer;
                        sprintf(strchr((int)&_f.text_18, 0), _f.format_5, (int)_f.local_548, (int)_f.local_4e4, (int)_f.local_480, (int)_f.local_41c);
                    }
                }
            }
            _f.local_204 <<= 1;
            break;
        case 4:
            _f.local_560 = 0;
            _f.local_8 = 0x7fff;
            _f.local_568 = 0;
            _f.local_4 = 0;
            _f.component = 0;
            _f.local_204 = 0;
            for (_f.local_7f4 = 0; _f.local_7f4 < 0x13; _f.local_7f4++) {
                if (part_can_be_changed(page_choice_1, page_choice_2, _f.local_7f4) != 0) {
                    _f.local_204 += 0x64;
                    _f.local_568 += *(short *)(_f.other_part + _f.local_7f4 * 2 + 0x2e);
                    *(int *)((char *)&_f.local_7f0 + _f.component * 6) = *(short *)(_f.other_part + _f.local_7f4 * 2 + 0x2e);
                    *(char *)((char *)&_f.local_7ec + _f.component * 6) = (char)_f.local_7f4;
                    _f.component++;
                }
            }
            qsort((int)&_f.local_7f0, _f.component, 6, (int)compare_unsigned);
            if (_f.local_7f0 == 0x64) {
                LoadStringA(app_instance, 0x264b, (int)text_buffer, 0xff);
                _f.text_3 = (int)text_buffer;
                strcpy((int)&_f.text_18, _f.text_3);
            }
            else {
                if ((unsigned int)_f.local_7f0 >= 0x5a) {
                    LoadStringA(app_instance, 0x3b88, (int)text_buffer, 0xff);
                    _f.text_2 = (int)text_buffer;
                    strcpy((int)&_f.text_18, _f.text_2);
                }
                else {
                    if (_f.local_7f0 == 0) {
                        LoadStringA(app_instance, 0x264c, (int)text_buffer, 0xff);
                        _f.format_4 = (int)text_buffer;
                        sprintf((int)&_f.text_18, _f.format_4, *(int *)(component_names + _f.local_7ec * 4));
                    }
                    else {
                        LoadStringA(app_instance, 0x264d, (int)text_buffer, 0xff);
                        _f.format_3 = (int)text_buffer;
                        sprintf((int)&_f.text_18, _f.format_3, *(int *)(component_names + _f.local_7ec * 4), *(short *)(_f.other_part + _f.local_7ec * 2 + 0x2e), *(int *)(component_names + _f.local_7e6 * 4), *(short *)(_f.other_part + _f.local_7e6 * 2 + 0x2e), *(int *)(component_names + _f.local_7e0 * 4), *(short *)(_f.other_part + _f.local_7e0 * 2 + 0x2e));
                        if (text_width((int)&_f.text_18, 0) > 0x1ae || _f.local_7e4 == 0x64) {
                            LoadStringA(app_instance, 0x2653, (int)text_buffer, 0xff);
                            _f.format_2 = (int)text_buffer;
                            sprintf((int)&_f.text_18, _f.format_2, *(int *)(component_names + _f.local_7ec * 4), *(short *)(_f.other_part + _f.local_7ec * 2 + 0x2e), *(int *)(component_names + _f.local_7e6 * 4), *(short *)(_f.other_part + _f.local_7e6 * 2 + 0x2e));
                            if (text_width((int)&_f.text_18, 0) > 0x1ae || _f.local_7ea == 0x64) {
                                LoadStringA(app_instance, 0x26fe, (int)text_buffer, 0xff);
                                _f.format = (int)text_buffer;
                                sprintf((int)&_f.text_18, _f.format, *(int *)(component_names + _f.local_7ec * 4), *(short *)(_f.other_part + _f.local_7ec * 2 + 0x2e));
                            }
                        }
                    }
                }
            }
            break;
        }
        _f.y_2 = _f.y;
        text_colour = 0xdc;
        LoadStringA(app_instance, _f.j + 0x25f8, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        draw_text(_f.text, 0x1e, _f.y + 2, 0);
        if (_f.j == 5) {
            FUN_00467c90(_f.x, _f.y, _f.width, _f.height, 0xdc, 0x19, _f.local_4, _f.local_568, _f.local_204, 0);
            draw_line((_f.width >> 1) + _f.x, _f.y - 2, (_f.width >> 1) + _f.x, _f.height + _f.y + 2, 0xa);
        }
        else {
            FUN_00467c90(_f.x, _f.y, _f.width, _f.height, 0x5b, 0xe0, _f.local_4, _f.local_568, _f.local_204, 0);
        }
        text_colour = 0xb;
        draw_text((int)&_f.text_18, _f.x, _f.y + 0x13, 0);
        _f.text_17 = (int)&_f.text_18;
        while ((_f.text_17 = strchr(_f.text_17, 0x7e)) != 0) {
            _f.y += 0x10;
            _f.text_17++;
        }
        _f.y += 0x28;
        draw_bevel(0x19, _f.y_2 - 5, 0x262, _f.y - 5, 0xa, 0xa, 0);
        draw_line(_f.x - 5, _f.y_2 - 5, _f.x - 5, _f.y - 5, 0xa);
    }
}
