// MATCH: exact
// Oracle function at virtual address 0x004c47e0.

#include "track.h"

extern unsigned char DAT_005ca094;
extern char DAT_005ca184[];
extern char DAT_005ca188[];
extern char DAT_005ca18c[];
extern char DAT_005ca190[];
extern char DAT_005ca194[];
extern char DAT_005ca198[];
extern short DAT_0069ced0;
extern short DAT_0069ced2;
extern char DAT_0069cede[];
extern short DAT_0069cefa;
extern unsigned short DAT_0069cefc;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_00719900[];
extern char DAT_00719904[];
extern char DAT_0071d30c[];
extern char DAT_0071e6f8[];
extern int draw_text();
extern int draw_page_background();
extern int part_name();
extern int trim_name();
extern int prefixed_money_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void FUN_004c47e0(void)
{
#pragma pack(push, 1)
    struct {
        int local_154;
        int local_150;
        int local_14c;
        int local_148;
        int local_144;
        int local_140;
        int local_13c;
        int local_138;
        int local_134;
        int local_130;
        int local_12c;
        int local_128;
        int local_124;
        int local_120;
        int local_11c;
        int local_118;
        int local_114;
        int local_110;
        int local_10c;
        int local_108;
        int local_104;
        int local_100;
        int local_fc;
        int local_f8;
        int local_f4;
        char local_f0[3];
        char local_ed[1];
        int local_ec;
        int local_e8;
        unsigned char local_e4;
        char pad_1[3];
        char local_e0[4];
        int local_dc;
        int local_d8;
        int local_d4;
        unsigned char local_d0;
        char pad_2[3];
        int local_cc;
        char local_c8[192];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_d8 = 0x4b;
    _f.local_4 = 0x3c;
    _f.local_8 = 0x55;
    _f.local_d0 = *(char *)(DAT_005ca184 + DAT_005ca094 * 0x2c);
    *(int *)_f.local_f0 = *(int *)(DAT_005ca188 + DAT_005ca094 * 0x2c);
    _f.local_dc = *(int *)(DAT_005ca18c + DAT_005ca094 * 0x2c);
    _f.local_e8 = *(int *)(DAT_005ca190 + DAT_005ca094 * 0x2c);
    _f.local_cc = *(int *)(DAT_005ca194 + DAT_005ca094 * 0x2c);
    _f.local_ec = *(int *)(DAT_005ca198 + DAT_005ca094 * 0x2c);
    switch (_f.local_d0) {
    case 4:
        draw_page_background(0x2f);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x3b2f, (int)text_buffer, 0xff);
        _f.local_f4 = (int)text_buffer;
        draw_text(_f.local_f4, _f.local_4, 0x28, 4);
        text_colour = 0xdc;
        _f.local_d8 += 0x10;
        LoadStringA(app_instance, 0x1b26, (int)text_buffer, 0xff);
        _f.local_f8 = (int)text_buffer;
        draw_text(_f.local_f8, _f.local_4, _f.local_d8, 0);
        *(int *)_f.local_f0 = *(int *)(DAT_005ca188 + DAT_005ca094 * 0x2c);
        *(int *)_f.local_f0 = *(int *)(DAT_005ca18c + DAT_005ca094 * 0x2c);
        *(int *)_f.local_f0 = *(int *)(DAT_005ca190 + DAT_005ca094 * 0x2c);
        *(int *)_f.local_f0 = *(int *)(DAT_005ca194 + DAT_005ca094 * 0x2c);
        trim_name((int)(tracks[*(int *)(DAT_005ca18c + DAT_005ca094 * 0x2c)].name), (int)_f.local_c8);
        text_colour = 0xb;
        _f.local_d8 += 6;
        _f.local_d8 += 0x10;
        _f.local_d4 = draw_text((int)_f.local_c8, _f.local_8, _f.local_d8, 0);
        if (*(int *)(DAT_005ca194 + DAT_005ca094 * 0x2c) != -2) {
            text_colour = 0xdc;
            LoadStringA(app_instance, 0x22e0, (int)text_buffer, 0xff);
            _f.local_fc = (int)text_buffer;
            _f.local_d4 = draw_text(_f.local_fc, _f.local_d4, _f.local_d8, 0);
            text_colour = 0xb;
            draw_text((int)(tracks[*(int *)(DAT_005ca194 + DAT_005ca094 * 0x2c)].name), _f.local_d4, _f.local_d8, 0);
        }
        _f.local_d8 += 0x10;
        text_colour = 0xdc;
        _f.local_d8 += 0x10;
        LoadStringA(app_instance, 0x1b27, (int)text_buffer, 0xff);
        _f.local_100 = (int)text_buffer;
        draw_text(_f.local_100, _f.local_4, _f.local_d8, 0);
        trim_name((int)(tracks[*(int *)(DAT_005ca188 + DAT_005ca094 * 0x2c)].name), (int)_f.local_c8);
        text_colour = 0xb;
        _f.local_d8 += 0x10;
        _f.local_d4 = draw_text((int)_f.local_c8, _f.local_8, _f.local_d8, 0);
        if (*(int *)(DAT_005ca190 + DAT_005ca094 * 0x2c) != -2) {
            text_colour = 0xdc;
            LoadStringA(app_instance, 0x22e0, (int)text_buffer, 0xff);
            _f.local_104 = (int)text_buffer;
            _f.local_d4 = draw_text(_f.local_104, _f.local_d4, _f.local_d8, 0);
            text_colour = 0xb;
            draw_text((int)(tracks[*(int *)(DAT_005ca190 + DAT_005ca094 * 0x2c)].name), _f.local_d4, _f.local_d8, 0);
        }
        return;
    case 2:
        draw_page_background(0x2e);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x3b30, (int)text_buffer, 0xff);
        _f.local_108 = (int)text_buffer;
        draw_text(_f.local_108, _f.local_4, 0x28, 4);
        text_colour = 0xdc;
        _f.local_d8 += 0x10;
        LoadStringA(app_instance, 0x1b28, (int)text_buffer, 0xff);
        _f.local_10c = (int)text_buffer;
        draw_text(_f.local_10c, _f.local_4, _f.local_d8, 0);
        _f.local_d8 += 0x10;
        LoadStringA(app_instance, 0x1b2a, (int)text_buffer, 0xff);
        _f.local_110 = (int)text_buffer;
        draw_text(_f.local_110, _f.local_4, _f.local_d8, 0);
        if (_f.local_cc != 0 && _f.local_ec != 0 && _f.local_e8 != 0) {
            LoadStringA(app_instance, 0x1b2e, (int)text_buffer, 0xff);
            _f.local_114 = (int)text_buffer;
            sprintf((int)_f.local_c8, _f.local_114, prefixed_money_text((int)DAT_00719900, _f.local_e8));
        }
        else {
            if (_f.local_ec != 0 && _f.local_e8 != 0) {
                LoadStringA(app_instance, 0x1b2d, (int)text_buffer, 0xff);
                _f.local_118 = (int)text_buffer;
                sprintf((int)_f.local_c8, _f.local_118, prefixed_money_text((int)DAT_00719904, _f.local_e8));
            }
            else {
                if (_f.local_cc != 0) {
                    LoadStringA(app_instance, 0x1b2c, (int)text_buffer, 0xff);
                    _f.local_11c = (int)text_buffer;
                    strcpy((int)_f.local_c8, _f.local_11c);
                }
                else {
                    LoadStringA(app_instance, 0x1b2b, (int)text_buffer, 0xff);
                    _f.local_120 = (int)text_buffer;
                    strcpy((int)_f.local_c8, _f.local_120);
                }
            }
        }
        _f.local_d8 += 0x10;
        draw_text((int)_f.local_c8, _f.local_4, _f.local_d8, 0);
        return;
    case 1:
    case 3:
        draw_page_background(0x2f);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x3b2f, (int)text_buffer, 0xff);
        _f.local_124 = (int)text_buffer;
        draw_text(_f.local_124, _f.local_4, 0x28, 4);
        text_colour = 0xdc;
        if (_f.local_d0 == 3) {
            _f.local_d8 += 0x10;
            LoadStringA(app_instance, 0x1b2f, (int)text_buffer, 0xff);
            _f.local_128 = (int)text_buffer;
            draw_text(_f.local_128, _f.local_4, _f.local_d8, 0);
            _f.local_d8 += 0x10;
            LoadStringA(app_instance, 0x1b30, (int)text_buffer, 0xff);
            _f.local_12c = (int)text_buffer;
            draw_text(_f.local_12c, _f.local_4, _f.local_d8, 0);
        }
        else {
            if (_f.local_d0 == 1) {
                _f.local_d8 += 0x10;
                LoadStringA(app_instance, 0x1b2f, (int)text_buffer, 0xff);
                _f.local_130 = (int)text_buffer;
                draw_text(_f.local_130, _f.local_4, _f.local_d8, 0);
                _f.local_d8 += 0x10;
                LoadStringA(app_instance, 0x1b31, (int)text_buffer, 0xff);
                _f.local_134 = (int)text_buffer;
                draw_text(_f.local_134, _f.local_4, _f.local_d8, 0);
            }
        }
        _f.local_d8 += 6;
        text_colour = 0xb;
        if ((*(int *)_f.local_ed & 0x20) != 0) {
            if (DAT_0069ced2 > DAT_0069ced0) {
                _f.local_d8 += 0x10;
                LoadStringA(app_instance, 0x1b32, (int)text_buffer, 0xff);
                _f.local_138 = (int)text_buffer;
                draw_text(_f.local_138, _f.local_8, _f.local_d8, 0);
            }
            else {
                _f.local_d8 += 0x10;
                LoadStringA(app_instance, 0x1b33, (int)text_buffer, 0xff);
                _f.local_13c = (int)text_buffer;
                draw_text(_f.local_13c, _f.local_8, _f.local_d8, 0);
            }
        }
        if ((*(int *)_f.local_ed & 0x10) != 0) {
            LoadStringA(app_instance, 0x1b34, (int)text_buffer, 0xff);
            _f.local_140 = (int)text_buffer;
            sprintf((int)_f.local_c8, _f.local_140, DAT_0069cefa);
            _f.local_d8 += 0x10;
            draw_text((int)_f.local_c8, _f.local_8, _f.local_d8, 0);
        }
        for (_f.local_e4 = 0; _f.local_e4 < 0x1c; _f.local_e4++) {
            if ((*(int *)_f.local_f0 & 1 << (char)_f.local_e4) != 0) {
                if (_f.local_e4 < 9) {
                    if ((DAT_0069cefc & 1 << (char)_f.local_e4) != 0) {
                        LoadStringA(app_instance, 0x1b35, (int)text_buffer, 0xff);
                        _f.local_144 = (int)text_buffer;
                        sprintf((int)_f.local_c8, _f.local_144, *(int *)(DAT_0071e6f8 + _f.local_e4 * 4));
                    }
                    else {
                        LoadStringA(app_instance, 0x1b36, (int)text_buffer, 0xff);
                        _f.local_148 = (int)text_buffer;
                        sprintf((int)_f.local_c8, _f.local_148, *(int *)(DAT_0071e6f8 + _f.local_e4 * 4));
                    }
                    _f.local_d8 += 0x10;
                    draw_text((int)_f.local_c8, _f.local_8, _f.local_d8, 0);
                }
                else {
                    if (_f.local_e4 != 0x14 && _f.local_e4 != 0x19) {
                        if (*(char *)(DAT_0069cede + _f.local_e4) == 0) {
                            LoadStringA(app_instance, 0x1b37, (int)text_buffer, 0xff);
                            _f.local_14c = (int)text_buffer;
                            sprintf((int)_f.local_c8, _f.local_14c, *(int *)(DAT_0071d30c + _f.local_e4 * 4));
                        }
                        else {
                            if (*(char *)(DAT_0069cede + _f.local_e4) == 0xf) {
                                LoadStringA(app_instance, 0x1b38, (int)text_buffer, 0xff);
                                _f.local_150 = (int)text_buffer;
                                sprintf((int)_f.local_c8, _f.local_150, *(int *)(DAT_0071d30c + _f.local_e4 * 4));
                            }
                            else {
                                LoadStringA(app_instance, 0x1b39, (int)text_buffer, 0xff);
                                _f.local_154 = (int)text_buffer;
                                sprintf((int)_f.local_c8, _f.local_154, *(int *)(DAT_0071d30c + _f.local_e4 * 4), part_name(0, 0, _f.local_e4 - 9, *(char *)(DAT_0069cede + _f.local_e4), (int)_f.local_e0));
                            }
                        }
                        _f.local_d8 += 0x10;
                        draw_text((int)_f.local_c8, _f.local_8, _f.local_d8, 0);
                    }
                }
            }
        }
        return;
    }
}
