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
extern int date_text();
extern int draw_wrapped_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_career_end_page(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int format;
        int team;
        int other_team;
        int team_3;
        int team_4;
        int month;
        int team_5;
        int i;
        int y;
        int x;
        int x_2;
        char name[32];
        char text_7[300];
        int day;
    } _f;
#pragma pack(pop)

    _f.x = 0x189;
    _f.y = 0x101;
    _f.x_2 = 0x21c;
    _f.i = 0;
    _f.team = 0;
    _f.other_team = 0;
    _f.team_3 = 0;
    _f.team_4 = 0;
    draw_page_background(0x36);
    text_colour = 0xa;
    switch (page_choice_3) {
    case 0x39:
        _f.i = teams[page_choice_2].livery + 0x41;
        sprintf((int)_f.name, "news\\13%c%c.pcx", _f.i, _f.i);
        _f.i = 0;
        for (_f.team_5 = 0; ((&network_players)[0] + 0) > _f.team_5; _f.team_5++) {
            if (teams[_f.team_5].control == 5) {
                *(int *)((char *)&_f.team + _f.i * 4) = _f.team_5;
                _f.i++;
            }
        }
        LoadStringA(app_instance, _f.i + 0x3ba8, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.text_7, _f.format, (int)(team_names + teams[page_choice_2].name * 0x14), (int)(team_names + teams[_f.team].name * 0x14), (int)(team_names + teams[_f.other_team].name * 0x14), (int)(team_names + teams[_f.team_3].name * 0x14), (int)(team_names + teams[_f.team_4].name * 0x14));
        break;
    case 0x16:
        _f.i = teams[page_choice_2].livery + 0x41;
        sprintf((int)_f.name, (int)DAT_00719958, _f.i, _f.i);
        LoadStringA(app_instance, 0x22cb, (int)text_buffer, 0xff);
        _f.text_6 = (int)text_buffer;
        sprintf((int)_f.text_7, (int)DAT_00719968, (int)(team_names + teams[page_choice_2].name * 0x14), _f.text_6);
        break;
    case 0x18:
        LoadStringA(app_instance, 0x22cc, (int)text_buffer, 0xff);
        _f.text_5 = (int)text_buffer;
        sprintf((int)_f.text_7, (int)DAT_00719970, (int)(team_names + teams[page_choice_2].name * 0x14), _f.text_5);
        _f.i = teams[page_choice_2].livery + 0x41;
        sprintf((int)_f.name, (int)DAT_00719978, _f.i, _f.i);
        break;
    case 0x19:
        sprintf((int)_f.name, "news\\leaves%c.pcx", teams[page_choice_2].livery + 0x41);
        LoadStringA(app_instance, 0x22cd, (int)text_buffer, 0xff);
        _f.text_4 = (int)text_buffer;
        sprintf((int)_f.text_7, (int)DAT_0071999c, (int)(team_names + teams[page_choice_2].name * 0x14), _f.text_4);
        break;
    default:
        LoadStringA(app_instance, 0x22ce, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        sprintf((int)_f.text_7, (int)DAT_007199a4, (int)(team_names + teams[page_choice_2].name * 0x14), _f.text_3);
        sprintf((int)_f.name, (int)DAT_007199ac, teams[page_choice_2].livery + 0x41);
        break;
    }
    upper_case((int)_f.text_7);
    draw_wrapped_text((int)_f.text_7, 0x141, 0x118, 0xa, 0xa, 0x24e);
    load_page_picture((int)_f.name, 0x1a, 0x40, 0x24e, 0xc8, 0x27);
    fill_area(0x19, 0x162, 0x1a4, 0x40, 0xb);
    _f.x = 0x1e;
    _f.x_2 = 0xc8;
    text_colour = 0xa;
    LoadStringA(app_instance, 0x3b83, (int)text_buffer, 0xff);
    _f.text_2 = (int)text_buffer;
    draw_text(_f.text_2, _f.x, 0x151, 0);
    for (_f.i = 0; _f.i < 6; _f.i++) {
        if (_f.i == 3) {
            _f.x = 0xe6;
            _f.x_2 = 0x190;
        }
        _f.y = (_f.i % 3 << 4) + 0x165;
        LoadStringA(app_instance, _f.i + 0x8c, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        draw_text(_f.text, _f.x, _f.y, 0);
        switch (_f.i) {
        case 0:
            draw_number(season_number, _f.x_2, _f.y, 0);
            break;
        case 1:
            draw_number(teams[page_choice_2].championships, _f.x_2, _f.y, 0);
            break;
        case 2:
            draw_number(teams[page_choice_2].races, _f.x_2, _f.y, 0);
            break;
        case 3:
            draw_number(teams[page_choice_2].wins, _f.x_2, _f.y, 0);
            break;
        case 4:
            draw_number(teams[page_choice_2].poles, _f.x_2, _f.y, 0);
            break;
        case 5:
            draw_number(teams[page_choice_2].total_points, _f.x_2, _f.y, 0);
            break;
        }
    }
    _f.day = *(unsigned char *)(DAT_00716260 + race_index) - 3;
    _f.month = *(unsigned char *)(DAT_00716278 + race_index);
    if (_f.day < 0) {
        _f.day += 0x1f;
        _f.month--;
    }
    date_text((int)_f.text_7, _f.day, _f.month, current_year);
    draw_text((int)_f.text_7, 0x19, 0x1b6, 7);
}
