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
    int text_5;
    int text_4;
    int text_3;
    int text_2;
    int the_text;
    int text;
    int this_format;
    int the_team;
    int other_team_2;
    int team_index;
    int team_4;
    int this_month;
    int team;
    int c;
    int r;
    int b;
    int x_2;
    char other_name[32];
    char text_9[300];
    int the_day;

    b = 0x189;
    r = 0x101;
    x_2 = 0x21c;
    c = 0;
    the_team = 0;
    other_team_2 = 0;
    team_index = 0;
    team_4 = 0;
    draw_page_background(0x36);
    text_colour = 0xa;
    switch (page_choice_3) {
    case 0x39:
        c = teams[page_choice_2].livery + 0x41;
        sprintf((int)other_name, "news\\13%c%c.pcx", c, c);
        c = 0;
        for (team = 0; (network_players + 0) > team; team++) {
            if (teams[team].control == 5) {
                *(int *)((char *)&the_team + c * 4) = team;
                c++;
            }
        }
        LoadStringA(app_instance, c + 0x3ba8, (int)text_buffer, 0xff);
        this_format = (int)text_buffer;
        sprintf((int)text_9, this_format, (int)(team_names + teams[page_choice_2].name * 0x14), (int)(team_names + teams[the_team].name * 0x14), (int)(team_names + teams[other_team_2].name * 0x14), (int)(team_names + teams[team_index].name * 0x14), (int)(team_names + teams[team_4].name * 0x14));
        break;
    case 0x16:
        c = teams[page_choice_2].livery + 0x41;
        sprintf((int)other_name, (int)DAT_00719958, c, c);
        LoadStringA(app_instance, 0x22cb, (int)text_buffer, 0xff);
        text = (int)text_buffer;
        sprintf((int)text_9, (int)DAT_00719968, (int)(team_names + teams[page_choice_2].name * 0x14), text);
        break;
    case 0x18:
        LoadStringA(app_instance, 0x22cc, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        sprintf((int)text_9, (int)DAT_00719970, (int)(team_names + teams[page_choice_2].name * 0x14), the_text);
        c = teams[page_choice_2].livery + 0x41;
        sprintf((int)other_name, (int)DAT_00719978, c, c);
        break;
    case 0x19:
        sprintf((int)other_name, "news\\leaves%c.pcx", teams[page_choice_2].livery + 0x41);
        LoadStringA(app_instance, 0x22cd, (int)text_buffer, 0xff);
        text_2 = (int)text_buffer;
        sprintf((int)text_9, (int)DAT_0071999c, (int)(team_names + teams[page_choice_2].name * 0x14), text_2);
        break;
    default:
        LoadStringA(app_instance, 0x22ce, (int)text_buffer, 0xff);
        text_3 = (int)text_buffer;
        sprintf((int)text_9, (int)DAT_007199a4, (int)(team_names + teams[page_choice_2].name * 0x14), text_3);
        sprintf((int)other_name, (int)DAT_007199ac, teams[page_choice_2].livery + 0x41);
        break;
    }
    upper_case((int)text_9);
    draw_wrapped_text((int)text_9, 0x141, 0x118, 0xa, 0xa, 0x24e);
    load_page_picture((int)other_name, 0x1a, 0x40, 0x24e, 0xc8, 0x27);
    fill_area(0x19, 0x162, 0x1a4, 0x40, 0xb);
    b = 0x1e;
    x_2 = 0xc8;
    text_colour = 0xa;
    LoadStringA(app_instance, 0x3b83, (int)text_buffer, 0xff);
    text_4 = (int)text_buffer;
    draw_text(text_4, b, 0x151, 0);
    for (c = 0; c < 6; c++) {
        if (c == 3) {
            b = 0xe6;
            x_2 = 0x190;
        }
        r = (c % 3 << 4) + 0x165;
        LoadStringA(app_instance, c + 0x8c, (int)text_buffer, 0xff);
        text_5 = (int)text_buffer;
        draw_text(text_5, b, r, 0);
        switch (c) {
        case 0:
            draw_number(season_number, x_2, r, 0);
            break;
        case 1:
            draw_number(teams[page_choice_2].championships, x_2, r, 0);
            break;
        case 2:
            draw_number(teams[page_choice_2].races, x_2, r, 0);
            break;
        case 3:
            draw_number(teams[page_choice_2].wins, x_2, r, 0);
            break;
        case 4:
            draw_number(teams[page_choice_2].poles, x_2, r, 0);
            break;
        case 5:
            draw_number(teams[page_choice_2].total_points, x_2, r, 0);
            break;
        }
    }
    the_day = *(unsigned char *)(DAT_00716260 + race_index) - 3;
    this_month = *(unsigned char *)(DAT_00716278 + race_index);
    if (the_day < 0) {
        the_day += 0x1f;
        this_month--;
    }
    date_text((int)text_9, the_day, this_month, current_year);
    draw_text((int)text_9, 0x19, 0x1b6, 7);
}
