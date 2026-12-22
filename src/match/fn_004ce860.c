// MATCH: exact
// Oracle function at virtual address 0x004ce860.

#include "team.h"

extern int network_players;
extern int page_choice_2;
extern int page_choice_3;
extern char team_names[];
extern short race_index;
extern unsigned char season_number;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern short current_year;
extern char DAT_00716260[];
extern char DAT_00716278[];
extern char DAT_00719958[];
extern char DAT_00719968[];
extern char DAT_00719970[];
extern char DAT_00719978[];
extern char DAT_0071999c[];
extern char DAT_007199a4[];
extern char DAT_007199ac[];
extern int draw_number();
extern int draw_text();
extern int draw_page_background();
extern int upper_case();
extern int load_page_picture();
extern int fill_area();
extern int FUN_00475400();
extern int draw_wrapped_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_career_end_page(void)
{
#pragma pack(push, 1)
    struct {
        int local_194;
        int local_190;
        int local_18c;
        int local_188;
        int local_184;
        int local_180;
        int local_17c;
        int local_178;
        int local_174;
        int local_170;
        int local_16c;
        int local_168;
        int local_164;
        int local_160;
        int local_15c;
        int local_158;
        int local_154;
        char local_150[32];
        char local_130[300];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_158 = 0x189;
    _f.local_15c = 0x101;
    _f.local_154 = 0x21c;
    _f.local_160 = 0;
    _f.local_178 = 0;
    _f.local_174 = 0;
    _f.local_170 = 0;
    _f.local_16c = 0;
    draw_page_background(0x36);
    text_colour = 0xa;
    switch (page_choice_3) {
    case 0x39:
        _f.local_160 = teams[page_choice_2].livery + 0x41;
        sprintf((int)_f.local_150, "news\\13%c%c.pcx", _f.local_160, _f.local_160);
        _f.local_160 = 0;
        for (_f.local_164 = 0; ((&network_players)[0] + 0) > _f.local_164; _f.local_164++) {
            if (teams[_f.local_164].control == 5) {
                *(int *)((char *)&_f.local_178 + _f.local_160 * 4) = _f.local_164;
                _f.local_160++;
            }
        }
        LoadStringA(app_instance, _f.local_160 + 0x3ba8, (int)text_buffer, 0xff);
        _f.local_17c = (int)text_buffer;
        sprintf((int)_f.local_130, _f.local_17c, (int)(team_names + teams[page_choice_2].name * 0x14), (int)(team_names + teams[_f.local_178].name * 0x14), (int)(team_names + teams[_f.local_174].name * 0x14), (int)(team_names + teams[_f.local_170].name * 0x14), (int)(team_names + teams[_f.local_16c].name * 0x14));
        break;
    case 0x16:
        _f.local_160 = teams[page_choice_2].livery + 0x41;
        sprintf((int)_f.local_150, (int)DAT_00719958, _f.local_160, _f.local_160);
        LoadStringA(app_instance, 0x22cb, (int)text_buffer, 0xff);
        _f.local_180 = (int)text_buffer;
        sprintf((int)_f.local_130, (int)DAT_00719968, (int)(team_names + teams[page_choice_2].name * 0x14), _f.local_180);
        break;
    case 0x18:
        LoadStringA(app_instance, 0x22cc, (int)text_buffer, 0xff);
        _f.local_184 = (int)text_buffer;
        sprintf((int)_f.local_130, (int)DAT_00719970, (int)(team_names + teams[page_choice_2].name * 0x14), _f.local_184);
        _f.local_160 = teams[page_choice_2].livery + 0x41;
        sprintf((int)_f.local_150, (int)DAT_00719978, _f.local_160, _f.local_160);
        break;
    case 0x19:
        sprintf((int)_f.local_150, "news\\leaves%c.pcx", teams[page_choice_2].livery + 0x41);
        LoadStringA(app_instance, 0x22cd, (int)text_buffer, 0xff);
        _f.local_188 = (int)text_buffer;
        sprintf((int)_f.local_130, (int)DAT_0071999c, (int)(team_names + teams[page_choice_2].name * 0x14), _f.local_188);
        break;
    default:
        LoadStringA(app_instance, 0x22ce, (int)text_buffer, 0xff);
        _f.local_18c = (int)text_buffer;
        sprintf((int)_f.local_130, (int)DAT_007199a4, (int)(team_names + teams[page_choice_2].name * 0x14), _f.local_18c);
        sprintf((int)_f.local_150, (int)DAT_007199ac, teams[page_choice_2].livery + 0x41);
        break;
    }
    upper_case((int)_f.local_130);
    draw_wrapped_text((int)_f.local_130, 0x141, 0x118, 0xa, 0xa, 0x24e);
    load_page_picture((int)_f.local_150, 0x1a, 0x40, 0x24e, 0xc8, 0x27);
    fill_area(0x19, 0x162, 0x1a4, 0x40, 0xb);
    _f.local_158 = 0x1e;
    _f.local_154 = 0xc8;
    text_colour = 0xa;
    LoadStringA(app_instance, 0x3b83, (int)text_buffer, 0xff);
    _f.local_190 = (int)text_buffer;
    draw_text(_f.local_190, _f.local_158, 0x151, 0);
    for (_f.local_160 = 0; _f.local_160 < 6; _f.local_160++) {
        if (_f.local_160 == 3) {
            _f.local_158 = 0xe6;
            _f.local_154 = 0x190;
        }
        _f.local_15c = (_f.local_160 % 3 << 4) + 0x165;
        LoadStringA(app_instance, _f.local_160 + 0x8c, (int)text_buffer, 0xff);
        _f.local_194 = (int)text_buffer;
        draw_text(_f.local_194, _f.local_158, _f.local_15c, 0);
        switch (_f.local_160) {
        case 0:
            draw_number(season_number, _f.local_154, _f.local_15c, 0);
            break;
        case 1:
            draw_number(teams[page_choice_2].championships, _f.local_154, _f.local_15c, 0);
            break;
        case 2:
            draw_number(teams[page_choice_2].races, _f.local_154, _f.local_15c, 0);
            break;
        case 3:
            draw_number(teams[page_choice_2].wins, _f.local_154, _f.local_15c, 0);
            break;
        case 4:
            draw_number(teams[page_choice_2].poles, _f.local_154, _f.local_15c, 0);
            break;
        case 5:
            draw_number(teams[page_choice_2].total_points, _f.local_154, _f.local_15c, 0);
            break;
        }
    }
    _f.local_4 = *(unsigned char *)(DAT_00716260 + race_index) - 3;
    _f.local_168 = *(unsigned char *)(DAT_00716278 + race_index);
    if (_f.local_4 < 0) {
        _f.local_4 += 0x1f;
        _f.local_168--;
    }
    FUN_00475400((int)_f.local_130, _f.local_4, _f.local_168, current_year);
    draw_text((int)_f.local_130, 0x19, 0x1b6, 7);
}
