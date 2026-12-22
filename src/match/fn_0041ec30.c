// MATCH: exact
// Oracle function at virtual address 0x0041ec30.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "staff.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char mechanic_names;
extern char team_names;
extern char engineer_names;
extern char designer_names;
extern char commercial_manager_names;
extern int panel_y;
extern char text_buffer;
extern short player_team;
extern int panel_x;
extern char staff_kind;
extern int app_instance;
extern int panel_width;
extern char DAT_00715dfc;
extern unsigned char *PTR_s_Fair_0071cd30;
extern unsigned char *PTR_s_xxxxxxxxxx_007160f0;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int team_with_next_staff(int kind, unsigned int person);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int strcpy();

void FUN_0041ec30(int param_1, int redraw)
{
    int this_color;
    char this_text[52];
    int value_4;
    int the_cache;
    int a;
    int c;
    int dead8_7;
    int the_row;
    int the_rowtext;
    int the_y2;
    int this_name;

    c = 0x49;
    the_y2 = 0x99;
    a = 0xe6;
    LoadStringA(app_instance, 0x25e4, &text_buffer, 0xff);
    the_cache = (int)&text_buffer;
    strcpy(this_text, (char *)the_cache);
    c = c + (param_1 << 4);
    if ((param_1 == -1) && (page_choice_1 == 0)) {
        LoadStringA(app_instance, 0x1942, &text_buffer, 0xff);
        the_rowtext = (int)&text_buffer;
        this_name = &team_names + (unsigned int)teams[player_team].name * 0x14;
        value_4 = -1;
        if (page_choice_2 == -1) {
            this_color = 0xdc;
        }
        else {
            this_color = 0xb;
        }
    }
    else {
        if (page_choice_1 == 0) {
            dead8_7 = 0xf;
        }
        else {
            param_1 = param_1 + 0x10;
            dead8_7 = 0x20;
        }
        the_row = param_1;
        if (page_choice_2 + page_choice_1 == the_row) {
            this_color = 0xdc;
        }
        else {
            if (team_with_next_staff((int)staff_kind, the_row) != 0xe) {
                this_color = 100;
            }
            else {
                this_color = 0xb;
            }
        }
        switch(staff_kind) {
        case 4:
            the_rowtext = &designer_names + (char)designers[the_row].id * 0x14;
            this_name = &team_names +
                (unsigned int)teams[(char)designers[the_row].team].name * 0x14;
            value_4 = (int)(char)designers[the_row].ability;
            if (((unsigned int)teams[(char)designers[the_row].team].control == 2) ||
                ((char)designers[the_row].team == '\r')) {
                this_name = this_text;
            }
            break;
        case 5:
            the_rowtext = &engineer_names + (char)engineers[the_row].id * 0x14;
            this_name = &team_names +
                (unsigned int)teams[(char)engineers[the_row].team].name * 0x14;
            value_4 = (int)(char)engineers[the_row].ability;
            if (((unsigned int)teams[(char)engineers[the_row].team].control == 2) ||
                ((char)engineers[the_row].team == '\r')) {
                this_name = this_text;
            }
            break;
        case 6:
            the_rowtext = &mechanic_names + (char)mechanics[the_row].id * 0x14;
            this_name = &team_names +
                (unsigned int)teams[(char)mechanics[the_row].team].name * 0x14;
            value_4 = (int)(char)mechanics[the_row].ability;
            if (((unsigned int)teams[(char)mechanics[the_row].team].control == 2) ||
                ((char)mechanics[the_row].team == '\r')) {
                this_name = this_text;
            }
            break;
        case 7:
            the_rowtext = &commercial_manager_names + (char)commercial_managers[the_row].id * 0x14;
            this_name = &team_names +
                (unsigned int)teams[(char)commercial_managers[the_row].team].name * 0x14;
            value_4 = (int)(char)commercial_managers[the_row].ability;
            if (((unsigned int)teams[(char)commercial_managers[the_row].team].control == 2) ||
                ((char)commercial_managers[the_row].team == '\r')) {
                this_name = this_text;
            }
            break;
        }
    }
    draw_panel_text(the_rowtext, 0x14, c, 0, this_color);
    draw_panel_text(this_name, the_y2, c, 0, this_color);
    if (value_4 < 0) {
        draw_panel_text(&DAT_00715dfc, a, c, 0, this_color);
    }
    else if (this_color == 0xdc) {
        draw_panel_text((&PTR_s_xxxxxxxxxx_007160f0)[value_4], a, c, 0, this_color);
    }
    else {
        draw_panel_text((&PTR_s_Fair_0071cd30)[value_4], a, c, 0, this_color);
    }
    if (redraw != 0) {
        show_area(panel_x, c + panel_y, panel_width, 0x10);
    }
}
