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
extern int draw_department_bar();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_research_projects_page(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int text_9;
        int text_10;
        int text_11;
        int text_12;
        int i;
        int local_20;
        int j;
        int y;
        int x;
        int local_10;
        int local_c;
        int local_8;
        int k;
    } _f;
#pragma pack(pop)

    _f.y = 0x6b;
    draw_page_background(0x62);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x17ed, (int)text_buffer, 0xff);
    _f.text_12 = (int)text_buffer;
    _f.x = draw_text(_f.text_12, 0x28, 0x32, 4) + 0xa;
    LoadStringA(app_instance, 0x3afd, (int)text_buffer, 0xff);
    _f.text_11 = (int)text_buffer;
    draw_text(_f.text_11, _f.x, 0x32, 6);
    text_colour = 0x64;
    LoadStringA(app_instance, 0x26c6, (int)text_buffer, 0xff);
    _f.text_10 = (int)text_buffer;
    draw_text(_f.text_10, 0xad, 0x56, 0);
    LoadStringA(app_instance, 0x26c7, (int)text_buffer, 0xff);
    _f.text_9 = (int)text_buffer;
    draw_text(_f.text_9, 0x10e, 0x56, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x26be, (int)text_buffer, 0xff);
    _f.text_8 = (int)text_buffer;
    draw_text(_f.text_8, 0x28, 0x46, 0);
    for (_f.i = 0; _f.i < 9; _f.i++) {
        _f.local_c = teams[player_team].line_progress[_f.i] / 0xa;
        if (_f.local_c != 0) {
            if (_f.local_c > 5) {
                draw_text(DAT_00715fd0, 0xae, _f.y, 0);
                draw_text(*(int *)(DAT_00715fa8 + _f.local_c * 4), 0xae, _f.y + 0xe, 0);
            }
            else {
                draw_text(*(int *)(DAT_00715fbc + _f.local_c * 4), 0xae, _f.y, 0);
            }
        }
        else {
            text_colour = 0xb;
            if (((short *)(DAT_0069eea0 + player_team * 0xe78))[_f.i] != 0 || ((short *)(DAT_0069eeb8 + player_team * 0xe78))[_f.i] != 0 || ((short *)(DAT_0069eed0 + player_team * 0xe78))[_f.i] != 0) {
                LoadStringA(app_instance, 0x3b67, (int)text_buffer, 0xff);
                _f.text_7 = (int)text_buffer;
                draw_text(_f.text_7, 0xae, _f.y - 3, 0);
            }
            else {
                LoadStringA(app_instance, 0x26cc, (int)text_buffer, 0xff);
                _f.text_6 = (int)text_buffer;
                draw_text(_f.text_6, 0xae, _f.y + 2, 0);
            }
        }
        _f.x = 0x10e;
        for (_f.k = 0; _f.k < 3; _f.k++) {
            _f.x = _f.k * 0x67 + 0x109;
            _f.local_8 = *(int *)(DAT_0069f0c6 + _f.i * 0xc + ((&player_team)[0] + 0) * 0xe78 + _f.k * 4);
            _f.local_10 = *(int *)(DAT_0069f05a + _f.i * 0xc + ((&player_team)[0] + 0) * 0xe78 + _f.k * 4);
            if (_f.local_8 == 0) {
                _f.local_20 = 0;
            }
            else {
                _f.local_20 = (unsigned int)(_f.local_10 * 0x64) / _f.local_8;
            }
            _f.local_20 = *(unsigned int *)&_f.local_20 < 0x64 ? *(unsigned int *)&_f.local_20 : 0x64;
            if (_f.k == 0) {
                text_colour = 0xb;
                if (_f.local_20 == 0) {
                    LoadStringA(app_instance, 0x26c8, (int)text_buffer, 0xff);
                    _f.text_5 = (int)text_buffer;
                    draw_text(_f.text_5, _f.x + 2, _f.y + 2, 0);
                }
                else {
                    if ((unsigned int)_f.local_20 <= 0) {
                        LoadStringA(app_instance, 0x26c9, (int)text_buffer, 0xff);
                        _f.text_4 = (int)text_buffer;
                        draw_text(_f.text_4, _f.x + 2, _f.y + 2, 0);
                    }
                    else {
                        _f.local_20 = (unsigned int)_f.local_20 / 0xa;
                    }
                }
            }
            else {
                _f.local_20 = (unsigned int)_f.local_20 / 0xa;
            }
            for (_f.j = 0; _f.local_20 / 2 > _f.j; _f.j++) {
                draw_picture(_f.k + 1, _f.x, _f.y, 0x14, 0x14, page_button_pictures);
                _f.x += 0x14;
            }
            if ((_f.local_20 & 1) != 0) {
                draw_picture(_f.k + 4, _f.x, _f.y, 0x14, 0x14, page_button_pictures);
            }
        }
        _f.y += 0x20;
    }
    draw_department_bar(0, 0xc3, 0x1ab, 0, 0);
    draw_department_bar(2, 0x13b, 0x1ab, 0, 0);
    draw_department_bar(1, 0x1b3, 0x1ab, 0, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1c53, (int)text_buffer, 0xff);
    _f.text_3 = (int)text_buffer;
    draw_text(_f.text_3, 0xc3, 0x19b, 0);
    LoadStringA(app_instance, 0x1c55, (int)text_buffer, 0xff);
    _f.text_2 = (int)text_buffer;
    draw_text(_f.text_2, 0x13b, 0x19b, 0);
    LoadStringA(app_instance, 0x1c54, (int)text_buffer, 0xff);
    _f.text = (int)text_buffer;
    draw_text(_f.text, 0x1b3, 0x19b, 0);
}
