// MATCH: exact
// Oracle function at virtual address 0x00465ab0.

#include "part.h"
#include "chassis.h"
#include "team.h"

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
extern int FUN_0045c0a0();
extern int FUN_004654a0();
extern int FUN_00467c90();
extern int FUN_0049d120();
extern int FUN_0049d1f0();
extern int FUN_0049d290();
extern int FUN_004ce400();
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
        int local_8e8;
        int local_8e4;
        int local_8e0;
        int local_8dc;
        int local_8d8;
        int local_8d4;
        int local_8d0;
        int local_8cc;
        int local_8c8;
        int local_8c4;
        int local_8c0;
        int local_8bc;
        int local_8b8;
        int local_8b4;
        int local_8b0;
        int local_8ac;
        int local_8a8;
        int local_8a4;
        int local_8a0;
        int local_89c;
        int local_898;
        int local_894;
        int local_890;
        int local_88c;
        int local_888;
        int local_884;
        int local_880;
        int local_87c;
        int local_878;
        int local_874;
        int local_870;
        int local_86c;
        int local_868;
        int local_864;
        int local_860;
        int local_85c;
        int local_858;
        int local_854;
        int local_850;
        int local_84c;
        int local_848;
        int local_844;
        int local_840;
        int local_83c;
        int local_838;
        int local_834;
        int local_830;
        int local_82c;
        int local_828;
        int local_824;
        int local_820;
        int local_81c;
        int local_818;
        int local_814;
        int local_810;
        int local_80c;
        int local_808;
        int local_804;
        int local_800;
        int local_7fc;
        int local_7f8;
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
        char local_748[4];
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
        int local_664;
        char pad_15[8];
        int local_658;
        char pad_16[8];
        int local_64c;
        char pad_17[8];
        int local_640;
        char pad_18[8];
        int local_634;
        char pad_19[8];
        int local_628;
        char pad_20[8];
        int local_61c;
        char pad_21[8];
        int local_610;
        char pad_22[8];
        int local_604;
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
        int local_5bc;
        int local_5b8;
        char pad_27[4];
        int local_5b0;
        int local_5ac;
        char pad_28[64];
        int local_568;
        int local_564;
        int local_560;
        int local_55c;
        int local_558;
        int local_554;
        int local_550;
        int local_54c;
        char local_548[100];
        char local_4e4[100];
        char local_480[100];
        char local_41c[500];
        int local_228;
        int local_224;
        int local_220;
        int local_21c;
        int local_218;
        int local_214;
        int local_210;
        int local_20c;
        int local_208;
        int local_204;
        char local_200;
        char pad_29[499];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_228 = 0xaa;
    _f.local_208 = 0x190;
    _f.local_550 = 0x6e;
    _f.local_224 = 0x10;
    _f.local_218 = 0xc;
    _f.local_214 = 0xb;
    _f.local_210 = 1;
    _f.local_20c = 0x11;
    FUN_0045c0a0(0);
    memset((int)_f.local_748, 0, 0x1e0);
    for (_f.local_7f4 = 0; _f.local_7f4 < 0x28; _f.local_7f4++) {
        *(int *)(_f.local_744 + _f.local_7f4 * 0xc) = 0x7fff;
    }
    _f.local_220 = (int)(chassis[page_choice_1][page_choice_2].part);
    for (_f.local_7f8 = 0; _f.local_7f8 < 0xd; _f.local_7f8++) {
        if (teams[_f.local_7f8].control != 2) {
            for (_f.local_804 = 0; _f.local_804 < 3; _f.local_804++) {
                _f.local_564 = (int)(chassis[(&_f.local_7f8)[0]][_f.local_804].part);
                for (_f.local_7fc = 0; _f.local_7fc < 0x13; _f.local_7fc++) {
                    part_name(_f.local_7f8, _f.local_804, _f.local_7fc, 0, (int)&_f.local_54c);
                    if (*(int *)(_f.local_748 + _f.local_7fc * 0xc) < _f.local_54c) {
                        *(int *)(_f.local_748 + _f.local_7fc * 0xc) = _f.local_54c;
                    }
                    if (*(int *)(_f.local_744 + _f.local_7fc * 0xc) > _f.local_54c) {
                        *(int *)(_f.local_744 + _f.local_7fc * 0xc) = _f.local_54c;
                    }
                }
                for (_f.local_7fc = 0; _f.local_7fc < 9; _f.local_7fc++) {
                    _f.local_54c = teams[_f.local_7f8].line_progress[_f.local_7fc];
                    if (*(int *)(_f.local_748 + (_f.local_7fc + 0x13) * 0xc) < _f.local_54c) {
                        *(int *)(_f.local_748 + (_f.local_7fc + 0x13) * 0xc) = _f.local_54c;
                    }
                    if (*(int *)(_f.local_744 + (_f.local_7fc + 0x13) * 0xc) > _f.local_54c) {
                        *(int *)(_f.local_744 + (_f.local_7fc + 0x13) * 0xc) = _f.local_54c;
                    }
                }
                if (*(short *)(_f.local_564 + 0x80) > _f.local_5d4) {
                    _f.local_5d4 = *(short *)(_f.local_564 + 0x80);
                }
                if (*(short *)(_f.local_564 + 0x80) < _f.local_5d0) {
                    _f.local_5d0 = *(short *)(_f.local_564 + 0x80);
                }
                if (*(short *)(_f.local_564 + 0x82) > _f.local_5e0) {
                    _f.local_5e0 = *(short *)(_f.local_564 + 0x82);
                }
                if (*(short *)(_f.local_564 + 0x82) < _f.local_5dc) {
                    _f.local_5dc = *(short *)(_f.local_564 + 0x82);
                }
                if (*(short *)(_f.local_564 + 0x7c) > _f.local_5c8) {
                    _f.local_5c8 = *(short *)(_f.local_564 + 0x7c);
                }
                if (*(short *)(_f.local_564 + 0x7c) < _f.local_5c4) {
                    _f.local_5c4 = *(short *)(_f.local_564 + 0x7c);
                }
                if (*(short *)(_f.local_564 + 0x7e) > _f.local_5b0) {
                    _f.local_5b0 = *(short *)(_f.local_564 + 0x7e);
                }
                if (*(short *)(_f.local_564 + 0x7e) < _f.local_5ac) {
                    _f.local_5ac = *(short *)(_f.local_564 + 0x7e);
                }
                if (*(short *)(DAT_0069def2 + (teams[_f.local_7f8].engine << 5)) > _f.local_5bc) {
                    _f.local_5bc = *(short *)(DAT_0069def2 + (teams[_f.local_7f8].engine << 5));
                }
                if (*(short *)(DAT_0069def2 + (teams[_f.local_7f8].engine << 5)) < _f.local_5b8) {
                    _f.local_5b8 = *(short *)(DAT_0069def2 + (teams[_f.local_7f8].engine << 5));
                }
            }
        }
    }
    draw_page_background(0x5b);
    FUN_004654a0();
    text_colour = 0xb;
    LoadStringA(app_instance, 0x264e, (int)text_buffer, 0xff);
    _f.local_808 = (int)text_buffer;
    draw_text(_f.local_808, 0x1e, 0x4a, 4);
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
            _f.local_80c = (int)text_buffer;
            LoadStringA(app_instance, 0x19e8, (int)text_buffer, 0xff);
            _f.local_810 = (int)text_buffer;
            draw_text(_f.local_810, 0x212 - text_width(_f.local_80c, 0), 0x2d, 0);
        }
    }
    text_colour = 0xdc;
    for (_f.local_558 = 0; _f.local_558 < 6; _f.local_558++) {
        _f.local_200 = 0;
        _f.local_c = 0;
        switch (_f.local_558) {
        case 0:
            _f.local_568 = *(short *)(_f.local_220 + 0x82);
            _f.local_204 = _f.local_5e0;
            _f.local_4 = 0;
            if (*(short *)(DAT_0069def2 + (teams[page_choice_1].engine << 5)) != _f.local_5bc) {
                LoadStringA(app_instance, 0x265a, (int)text_buffer, 0xff);
                _f.local_814 = (int)text_buffer;
                _f.local_818 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_818 * 0x64 + 0x3a0]), _f.local_814);
            }
            if ((banned_driver_aids & 4) == 0 && teams[page_choice_1].line_progress[2] != _f.local_64c) {
                _f.local_81c = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_81c * 0x64 + 0x3a0]), DAT_0071d384);
            }
            if (*(unsigned char *)(_f.local_220 + 5) != _f.local_70c) {
                _f.local_820 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_820 * 0x64 + 0x3a0]), DAT_0071d344);
            }
            if (*(unsigned char *)(_f.local_220 + 6) != _f.local_700) {
                _f.local_824 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_824 * 0x64 + 0x3a0]), DAT_0071d348);
            }
            if (_f.local_c > 3) {
                _f.local_c = 3;
            }
            if (_f.local_c == 0) {
                LoadStringA(app_instance, 0x2658, (int)text_buffer, 0xff);
                _f.local_828 = (int)text_buffer;
                strcpy((int)&_f.local_200, _f.local_828);
                _f.local_568 = _f.local_204;
            }
            else {
                LoadStringA(app_instance, _f.local_c + 0x264f, (int)text_buffer, 0xff);
                _f.local_82c = (int)text_buffer;
                sprintf((int)&_f.local_200, _f.local_82c, (int)_f.local_548, (int)_f.local_4e4, (int)_f.local_480, (int)_f.local_41c);
            }
            if (FUN_0049d1f0(page_choice_1, page_choice_2, *(short *)(DAT_0069def2 + (teams[page_choice_1].engine << 5))) == 0) {
                strcat((int)&_f.local_200, (int)DAT_00717b30);
                LoadStringA(app_instance, 0x2657, (int)text_buffer, 0xff);
                _f.local_830 = (int)text_buffer;
                strcat(strchr((int)&_f.local_200, 0), _f.local_830);
            }
            if (FUN_0049d290(page_choice_1, page_choice_2) == 0) {
                strcat((int)&_f.local_200, (int)DAT_00717b34);
                LoadStringA(app_instance, 0x265b, (int)text_buffer, 0xff);
                _f.local_834 = (int)text_buffer;
                strcat(strchr((int)&_f.local_200, 0), _f.local_834);
                for (_f.local_800 = 0; _f.local_800 < 4; _f.local_800++) {
                    _f.local_7fc = *(int *)((char *)&_f.local_218 + _f.local_800 * 4);
                    if (FUN_004ce400(page_choice_1, page_choice_2, _f.local_7fc) != 0) {
                        part_name(page_choice_1, page_choice_2, _f.local_7fc, 0, (int)&_f.local_55c);
                        if (((unsigned char (*)[16])(DAT_0069f16c + (int)((unsigned int)_f.local_55c + 1) + player_team * 0xe78))[_f.local_7fc][0] < 0x10) {
                            LoadStringA(app_instance, 0x265e, (int)text_buffer, 0xff);
                            _f.local_838 = (int)text_buffer;
                            sprintf(strchr((int)&_f.local_200, 0), _f.local_838, *(int *)(component_names + _f.local_7fc * 4));
                            _f.local_7f4 = 0;
                            _f.local_800 = 0x64;
                        }
                    }
                }
                if (_f.local_800 < 0x64) {
                    for (_f.local_800 = 0; _f.local_800 < 4; _f.local_800++) {
                        _f.local_7fc = *(int *)((char *)&_f.local_218 + _f.local_800 * 4);
                        if (*(unsigned char *)(DAT_0069f16c + (int)((unsigned int)*(unsigned char *)(part_count + _f.local_7fc) - 1 + player_team * 0xe78) + _f.local_7fc * 0x10) != *(unsigned char *)(part_count + _f.local_7fc) - 1) {
                            LoadStringA(app_instance, 0x265f, (int)text_buffer, 0xff);
                            _f.local_83c = (int)text_buffer;
                            sprintf(strchr((int)&_f.local_200, 0), _f.local_83c, *(int *)(component_names + _f.local_7fc * 4));
                            _f.local_7f4 = 0;
                            _f.local_800 = 0x64;
                        }
                    }
                }
            }
            break;
        case 1:
            _f.local_568 = *(short *)(_f.local_220 + 0x80);
            _f.local_204 = _f.local_5d4;
            _f.local_4 = 0;
            if ((banned_driver_aids & 4) == 0 && teams[page_choice_1].line_progress[2] != _f.local_64c) {
                _f.local_840 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_840 * 0x64 + 0x3a0]), DAT_0071d384);
            }
            if ((banned_driver_aids & 0x40) == 0 && teams[page_choice_1].line_progress[6] != _f.local_61c) {
                _f.local_844 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_844 * 0x64 + 0x3a0]), DAT_0071d394);
            }
            if ((banned_driver_aids & 0x20) == 0 && teams[page_choice_1].line_progress[5] != _f.local_628) {
                _f.local_848 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_848 * 0x64 + 0x3a0]), DAT_0071d390);
            }
            if (*(unsigned char *)(_f.local_220 + 6) != _f.local_700) {
                _f.local_84c = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_84c * 0x64 + 0x3a0]), DAT_0071d348);
            }
            if (_f.local_c == 0) {
                LoadStringA(app_instance, 0x2659, (int)text_buffer, 0xff);
                _f.local_850 = (int)text_buffer;
                strcpy((int)&_f.local_200, _f.local_850);
                _f.local_568 = _f.local_204;
            }
            else {
                if (_f.local_c > 3) {
                    _f.local_c = 3;
                }
                LoadStringA(app_instance, _f.local_c + 0x264f, (int)text_buffer, 0xff);
                _f.local_854 = (int)text_buffer;
                sprintf((int)&_f.local_200, _f.local_854, (int)_f.local_548, (int)_f.local_4e4, (int)_f.local_480, (int)_f.local_41c);
            }
            break;
        case 2:
            _f.local_568 = ((&_f.local_5ac)[0] + 0) + _f.local_5b0 - *(short *)(_f.local_220 + 0x7e);
            _f.local_204 = _f.local_5b0;
            _f.local_4 = _f.local_5ac;
            _f.local_c = 0;
            if (*(short *)(_f.local_220 + 0x7a) < season_number) {
                LoadStringA(app_instance, 0x265d, (int)text_buffer, 0xff);
                _f.local_858 = (int)text_buffer;
                _f.local_85c = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_85c * 0x64 + 0x3a0]), _f.local_858);
            }
            if (*(unsigned char *)(_f.local_220 + 0xe) != _f.local_6a0) {
                _f.local_860 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_860 * 0x64 + 0x3a0]), DAT_0071d368);
            }
            if (*(unsigned char *)(_f.local_220 + 0xd) != _f.local_6ac) {
                _f.local_864 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_864 * 0x64 + 0x3a0]), DAT_0071d364);
            }
            if (*(unsigned char *)(_f.local_220 + 0xb) != _f.local_6c4) {
                _f.local_868 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_868 * 0x64 + 0x3a0]), DAT_0071d35c);
            }
            if ((banned_driver_aids & 0x10) == 0 && teams[page_choice_1].line_progress[4] != _f.local_634) {
                _f.local_86c = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_86c * 0x64 + 0x3a0]), DAT_0071d38c);
            }
            if (*(unsigned char *)(_f.local_220 + 0x11) != _f.local_67c) {
                _f.local_870 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_870 * 0x64 + 0x3a0]), DAT_0071d374);
            }
            if (*(unsigned char *)(_f.local_220 + 0xc) != _f.local_6b8) {
                _f.local_874 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_874 * 0x64 + 0x3a0]), DAT_0071d360);
            }
            if (*(unsigned char *)(_f.local_220 + 0x12) != _f.local_670) {
                _f.local_878 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_878 * 0x64 + 0x3a0]), DAT_0071d378);
            }
            if (_f.local_c == 0) {
                LoadStringA(app_instance, 0x2660, (int)text_buffer, 0xff);
                _f.local_87c = (int)text_buffer;
                strcpy((int)&_f.local_200, _f.local_87c);
                _f.local_568 = _f.local_204;
            }
            else {
                if (_f.local_c > 3) {
                    _f.local_c = 3;
                }
                LoadStringA(app_instance, _f.local_c + 0x264f, (int)text_buffer, 0xff);
                _f.local_880 = (int)text_buffer;
                sprintf((int)&_f.local_200, _f.local_880, (int)_f.local_548, (int)_f.local_4e4, (int)_f.local_480, (int)_f.local_41c);
            }
            break;
        case 3:
            _f.local_568 = _f.local_5c8 + _f.local_5c4 - *(short *)(_f.local_220 + 0x7c);
            _f.local_204 = _f.local_5c8;
            _f.local_4 = _f.local_5c4;
            if ((banned_driver_aids & 0x100) == 0 && teams[page_choice_1].line_progress[8] != _f.local_604) {
                _f.local_884 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_884 * 0x64 + 0x3a0]), DAT_0071d39c);
            }
            if ((banned_driver_aids & 0x80) == 0 && teams[page_choice_1].line_progress[7] != _f.local_610) {
                _f.local_888 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_888 * 0x64 + 0x3a0]), DAT_0071d398);
            }
            if ((banned_driver_aids & 8) == 0 && teams[page_choice_1].line_progress[3] != _f.local_640) {
                _f.local_88c = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_88c * 0x64 + 0x3a0]), DAT_0071d388);
            }
            if ((banned_driver_aids & 1) == 0 && teams[page_choice_1].line_progress[0] != _f.local_664) {
                _f.local_890 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_890 * 0x64 + 0x3a0]), DAT_0071d37c);
            }
            if (FUN_0049d120(page_choice_1, page_choice_2) != 0) {
                _f.local_894 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_894 * 0x64 + 0x3a0]), DAT_0071d348);
            }
            if (*(unsigned char *)(_f.local_220 + 4) != _f.local_718) {
                _f.local_898 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_898 * 0x64 + 0x3a0]), DAT_0071d340);
            }
            if (*(unsigned char *)(_f.local_220 + 3) != _f.local_724) {
                _f.local_89c = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_89c * 0x64 + 0x3a0]), DAT_0071d33c);
            }
            if (*(unsigned char *)(_f.local_220 + 8) != _f.local_6f4) {
                _f.local_8a0 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_8a0 * 0x64 + 0x3a0]), DAT_0071d34c);
            }
            if ((banned_driver_aids & 2) == 0 && teams[page_choice_1].line_progress[1] != _f.local_658) {
                _f.local_8a4 = _f.local_c;
                _f.local_c++;
                strcpy((int)(&((char *)&_f)[_f.local_8a4 * 0x64 + 0x3a0]), DAT_0071d380);
            }
            if (_f.local_c == 0) {
                LoadStringA(app_instance, 0x265c, (int)text_buffer, 0xff);
                _f.local_8a8 = (int)text_buffer;
                strcpy((int)&_f.local_200, _f.local_8a8);
                _f.local_568 = _f.local_204;
            }
            else {
                if (_f.local_c > 3) {
                    _f.local_c = 3;
                }
                do {
                    LoadStringA(app_instance, _f.local_c + 0x264f, (int)text_buffer, 0xff);
                    _f.local_8ac = (int)text_buffer;
                    sprintf((int)&_f.local_200, _f.local_8ac, (int)_f.local_548, (int)_f.local_4e4, (int)_f.local_480, (int)_f.local_41c);
                    _f.local_c--;
                } while (text_width((int)&_f.local_200, 0) > 0x1ae);
            }
            for (_f.local_7f4 = 0; _f.local_7f4 < 0x13; _f.local_7f4++) {
                if (*(unsigned char *)(_f.local_7f4 + _f.local_220 + 0x56) == 0 && FUN_004ce400(_f.local_7f8, _f.local_804, _f.local_7f4) != 0) {
                    LoadStringA(app_instance, 0x2709, (int)text_buffer, 0xff);
                    _f.local_8b0 = (int)text_buffer;
                    sprintf((int)&_f.local_200, _f.local_8b0, *(int *)(component_names + _f.local_7f4 * 4));
                    break;
                }
            }
            if (teams[page_choice_1].chassis_test_laps < 0x12c) {
                LoadStringA(app_instance, 0x2710, (int)text_buffer, 0xff);
                _f.local_8b4 = (int)text_buffer;
                strcpy((int)&_f.local_200, _f.local_8b4);
            }
            if (teams[page_choice_1].engine_test_laps < 0x64) {
                LoadStringA(app_instance, 0x2710, (int)text_buffer, 0xff);
                _f.local_8b8 = (int)text_buffer;
                strcpy((int)&_f.local_200, _f.local_8b8);
            }
            break;
        case 5:
            _f.local_568 = *(short *)(_f.local_220 + 0x74);
            _f.local_204 = minimum_weight;
            _f.local_4 = 0;
            if ((_f.local_204 + 0) > _f.local_568) {
                LoadStringA(app_instance, 0x2648, (int)text_buffer, 0xff);
                _f.local_8bc = (int)text_buffer;
                sprintf((int)&_f.local_200, _f.local_8bc, _f.local_204 - _f.local_568);
            }
            else {
                if ((_f.local_204 + 0) == _f.local_568) {
                    LoadStringA(app_instance, 0x2649, (int)text_buffer, 0xff);
                    _f.local_8c0 = (int)text_buffer;
                    sprintf((int)&_f.local_200, _f.local_8c0);
                }
                else {
                    LoadStringA(app_instance, 0x264a, (int)text_buffer, 0xff);
                    _f.local_8c4 = (int)text_buffer;
                    sprintf((int)&_f.local_200, _f.local_8c4, _f.local_568 - _f.local_204);
                    strcat((int)&_f.local_200, (int)DAT_00717b38);
                    for (_f.local_7fc = 0; _f.local_7fc < 0x13 && _f.local_c < 3; _f.local_7fc++) {
                        if (FUN_004ce400(page_choice_1, page_choice_2, _f.local_7fc) != 0) {
                            part_name(page_choice_1, page_choice_2, _f.local_7fc, 0, (int)&_f.local_55c);
                            for (_f.local_7f4 = 0xf; _f.local_7f4 >= 0; _f.local_7f4--) {
                                if (((unsigned char (*)[16])(&teams[player_team].part_owned[0][_f.local_7f4]))[_f.local_7fc][0] < *(unsigned char *)(part_count + _f.local_7fc) && ((short (*)[3])DAT_006b2254)[(_f.local_7fc << 4) + _f.local_7f4][0] < parts[(_f.local_7fc << 4) + _f.local_55c].score) {
                                    _f.local_8c8 = _f.local_c;
                                    _f.local_c++;
                                    strcpy((int)(&((char *)&_f)[_f.local_8c8 * 0x64 + 0x3a0]), *(int *)(component_names + _f.local_7fc * 4));
                                    _f.local_7f4 = 0;
                                }
                            }
                        }
                    }
                    if (_f.local_c > 3) {
                        _f.local_c = 3;
                    }
                    if (_f.local_c != 0) {
                        LoadStringA(app_instance, _f.local_c + 0x2661, (int)text_buffer, 0xff);
                        _f.local_8cc = (int)text_buffer;
                        sprintf(strchr((int)&_f.local_200, 0), _f.local_8cc, (int)_f.local_548, (int)_f.local_4e4, (int)_f.local_480, (int)_f.local_41c);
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
            _f.local_7fc = 0;
            _f.local_204 = 0;
            for (_f.local_7f4 = 0; _f.local_7f4 < 0x13; _f.local_7f4++) {
                if (FUN_004ce400(page_choice_1, page_choice_2, _f.local_7f4) != 0) {
                    _f.local_204 += 0x64;
                    _f.local_568 += *(short *)(_f.local_220 + _f.local_7f4 * 2 + 0x2e);
                    *(int *)((char *)&_f.local_7f0 + _f.local_7fc * 6) = *(short *)(_f.local_220 + _f.local_7f4 * 2 + 0x2e);
                    *(char *)((char *)&_f.local_7ec + _f.local_7fc * 6) = (char)_f.local_7f4;
                    _f.local_7fc++;
                }
            }
            qsort((int)&_f.local_7f0, _f.local_7fc, 6, (int)compare_unsigned);
            if (_f.local_7f0 == 0x64) {
                LoadStringA(app_instance, 0x264b, (int)text_buffer, 0xff);
                _f.local_8d0 = (int)text_buffer;
                strcpy((int)&_f.local_200, _f.local_8d0);
            }
            else {
                if ((unsigned int)_f.local_7f0 >= 0x5a) {
                    LoadStringA(app_instance, 0x3b88, (int)text_buffer, 0xff);
                    _f.local_8d4 = (int)text_buffer;
                    strcpy((int)&_f.local_200, _f.local_8d4);
                }
                else {
                    if (_f.local_7f0 == 0) {
                        LoadStringA(app_instance, 0x264c, (int)text_buffer, 0xff);
                        _f.local_8d8 = (int)text_buffer;
                        sprintf((int)&_f.local_200, _f.local_8d8, *(int *)(component_names + _f.local_7ec * 4));
                    }
                    else {
                        LoadStringA(app_instance, 0x264d, (int)text_buffer, 0xff);
                        _f.local_8dc = (int)text_buffer;
                        sprintf((int)&_f.local_200, _f.local_8dc, *(int *)(component_names + _f.local_7ec * 4), *(short *)(_f.local_220 + _f.local_7ec * 2 + 0x2e), *(int *)(component_names + _f.local_7e6 * 4), *(short *)(_f.local_220 + _f.local_7e6 * 2 + 0x2e), *(int *)(component_names + _f.local_7e0 * 4), *(short *)(_f.local_220 + _f.local_7e0 * 2 + 0x2e));
                        if (text_width((int)&_f.local_200, 0) > 0x1ae || _f.local_7e4 == 0x64) {
                            LoadStringA(app_instance, 0x2653, (int)text_buffer, 0xff);
                            _f.local_8e0 = (int)text_buffer;
                            sprintf((int)&_f.local_200, _f.local_8e0, *(int *)(component_names + _f.local_7ec * 4), *(short *)(_f.local_220 + _f.local_7ec * 2 + 0x2e), *(int *)(component_names + _f.local_7e6 * 4), *(short *)(_f.local_220 + _f.local_7e6 * 2 + 0x2e));
                            if (text_width((int)&_f.local_200, 0) > 0x1ae || _f.local_7ea == 0x64) {
                                LoadStringA(app_instance, 0x26fe, (int)text_buffer, 0xff);
                                _f.local_8e4 = (int)text_buffer;
                                sprintf((int)&_f.local_200, _f.local_8e4, *(int *)(component_names + _f.local_7ec * 4), *(short *)(_f.local_220 + _f.local_7ec * 2 + 0x2e));
                            }
                        }
                    }
                }
            }
            break;
        }
        _f.local_21c = _f.local_550;
        text_colour = 0xdc;
        LoadStringA(app_instance, _f.local_558 + 0x25f8, (int)text_buffer, 0xff);
        _f.local_8e8 = (int)text_buffer;
        draw_text(_f.local_8e8, 0x1e, _f.local_550 + 2, 0);
        if (_f.local_558 == 5) {
            FUN_00467c90(_f.local_228, _f.local_550, _f.local_208, _f.local_224, 0xdc, 0x19, _f.local_4, _f.local_568, _f.local_204, 0);
            draw_line((_f.local_208 >> 1) + _f.local_228, _f.local_550 - 2, (_f.local_208 >> 1) + _f.local_228, _f.local_224 + _f.local_550 + 2, 0xa);
        }
        else {
            FUN_00467c90(_f.local_228, _f.local_550, _f.local_208, _f.local_224, 0x5b, 0xe0, _f.local_4, _f.local_568, _f.local_204, 0);
        }
        text_colour = 0xb;
        draw_text((int)&_f.local_200, _f.local_228, _f.local_550 + 0x13, 0);
        _f.local_554 = (int)&_f.local_200;
        while ((_f.local_554 = strchr(_f.local_554, 0x7e)) != 0) {
            _f.local_550 += 0x10;
            _f.local_554++;
        }
        _f.local_550 += 0x28;
        draw_bevel(0x19, _f.local_21c - 5, 0x262, _f.local_550 - 5, 0xa, 0xa, 0);
        draw_line(_f.local_228 - 5, _f.local_21c - 5, _f.local_228 - 5, _f.local_550 - 5, 0xa);
    }
}
