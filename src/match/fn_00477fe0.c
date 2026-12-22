// MATCH: exact
// Oracle function at virtual address 0x00477fe0.

#include "team.h"

extern char DAT_0069eea0[];
extern char DAT_0069eeb8[];
extern char DAT_0069eed0[];
extern char DAT_0069f05a[];
extern char DAT_0069f0c6[];
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int page_button_pictures;
extern int app_instance;
extern char DAT_00715fa8[];
extern char DAT_00715fbc[];
extern int DAT_00715fd0;
extern int draw_text();
extern int draw_picture();
extern int draw_page_background();
extern int FUN_004555d0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_research_projects_page(void)
{
#pragma pack(push, 1)
    struct {
        int local_54;
        int local_50;
        int local_4c;
        int local_48;
        int local_44;
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_18 = 0x6b;
    draw_page_background(0x62);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x17ed, (int)text_buffer, 0xff);
    _f.local_28 = (int)text_buffer;
    _f.local_14 = draw_text(_f.local_28, 0x28, 0x32, 4) + 0xa;
    LoadStringA(app_instance, 0x3afd, (int)text_buffer, 0xff);
    _f.local_2c = (int)text_buffer;
    draw_text(_f.local_2c, _f.local_14, 0x32, 6);
    text_colour = 0x64;
    LoadStringA(app_instance, 0x26c6, (int)text_buffer, 0xff);
    _f.local_30 = (int)text_buffer;
    draw_text(_f.local_30, 0xad, 0x56, 0);
    LoadStringA(app_instance, 0x26c7, (int)text_buffer, 0xff);
    _f.local_34 = (int)text_buffer;
    draw_text(_f.local_34, 0x10e, 0x56, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x26be, (int)text_buffer, 0xff);
    _f.local_38 = (int)text_buffer;
    draw_text(_f.local_38, 0x28, 0x46, 0);
    for (_f.local_24 = 0; _f.local_24 < 9; _f.local_24++) {
        _f.local_c = teams[player_team].line_progress[_f.local_24] / 0xa;
        if (_f.local_c != 0) {
            if (_f.local_c > 5) {
                draw_text(DAT_00715fd0, 0xae, _f.local_18, 0);
                draw_text(*(int *)(DAT_00715fa8 + _f.local_c * 4), 0xae, _f.local_18 + 0xe, 0);
            }
            else {
                draw_text(*(int *)(DAT_00715fbc + _f.local_c * 4), 0xae, _f.local_18, 0);
            }
        }
        else {
            text_colour = 0xb;
            if (((short *)(DAT_0069eea0 + player_team * 0xe78))[_f.local_24] != 0 || ((short *)(DAT_0069eeb8 + player_team * 0xe78))[_f.local_24] != 0 || ((short *)(DAT_0069eed0 + player_team * 0xe78))[_f.local_24] != 0) {
                LoadStringA(app_instance, 0x3b67, (int)text_buffer, 0xff);
                _f.local_3c = (int)text_buffer;
                draw_text(_f.local_3c, 0xae, _f.local_18 - 3, 0);
            }
            else {
                LoadStringA(app_instance, 0x26cc, (int)text_buffer, 0xff);
                _f.local_40 = (int)text_buffer;
                draw_text(_f.local_40, 0xae, _f.local_18 + 2, 0);
            }
        }
        _f.local_14 = 0x10e;
        for (_f.local_4 = 0; _f.local_4 < 3; _f.local_4++) {
            _f.local_14 = _f.local_4 * 0x67 + 0x109;
            _f.local_8 = *(int *)(DAT_0069f0c6 + _f.local_24 * 0xc + ((&player_team)[0] + 0) * 0xe78 + _f.local_4 * 4);
            _f.local_10 = *(int *)(DAT_0069f05a + _f.local_24 * 0xc + ((&player_team)[0] + 0) * 0xe78 + _f.local_4 * 4);
            if (_f.local_8 == 0) {
                _f.local_20 = 0;
            }
            else {
                _f.local_20 = (unsigned int)(_f.local_10 * 0x64) / _f.local_8;
            }
            _f.local_20 = *(unsigned int *)&_f.local_20 < 0x64 ? *(unsigned int *)&_f.local_20 : 0x64;
            if (_f.local_4 == 0) {
                text_colour = 0xb;
                if (_f.local_20 == 0) {
                    LoadStringA(app_instance, 0x26c8, (int)text_buffer, 0xff);
                    _f.local_44 = (int)text_buffer;
                    draw_text(_f.local_44, _f.local_14 + 2, _f.local_18 + 2, 0);
                }
                else {
                    if ((unsigned int)_f.local_20 <= 0) {
                        LoadStringA(app_instance, 0x26c9, (int)text_buffer, 0xff);
                        _f.local_48 = (int)text_buffer;
                        draw_text(_f.local_48, _f.local_14 + 2, _f.local_18 + 2, 0);
                    }
                    else {
                        _f.local_20 = (unsigned int)_f.local_20 / 0xa;
                    }
                }
            }
            else {
                _f.local_20 = (unsigned int)_f.local_20 / 0xa;
            }
            for (_f.local_1c = 0; _f.local_20 / 2 > _f.local_1c; _f.local_1c++) {
                draw_picture(_f.local_4 + 1, _f.local_14, _f.local_18, 0x14, 0x14, page_button_pictures);
                _f.local_14 += 0x14;
            }
            if ((_f.local_20 & 1) != 0) {
                draw_picture(_f.local_4 + 4, _f.local_14, _f.local_18, 0x14, 0x14, page_button_pictures);
            }
        }
        _f.local_18 += 0x20;
    }
    FUN_004555d0(0, 0xc3, 0x1ab, 0, 0);
    FUN_004555d0(2, 0x13b, 0x1ab, 0, 0);
    FUN_004555d0(1, 0x1b3, 0x1ab, 0, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1c53, (int)text_buffer, 0xff);
    _f.local_4c = (int)text_buffer;
    draw_text(_f.local_4c, 0xc3, 0x19b, 0);
    LoadStringA(app_instance, 0x1c55, (int)text_buffer, 0xff);
    _f.local_50 = (int)text_buffer;
    draw_text(_f.local_50, 0x13b, 0x19b, 0);
    LoadStringA(app_instance, 0x1c54, (int)text_buffer, 0xff);
    _f.local_54 = (int)text_buffer;
    draw_text(_f.local_54, 0x1b3, 0x19b, 0);
}
