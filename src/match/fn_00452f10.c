// MATCH: exact
// Oracle function at virtual address 0x00452f10.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern unsigned char team_names;
extern unsigned char engine_names;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern short player_team;
extern char text_colour;
extern unsigned int page_subject;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern char s________0071766c[];
extern char s_________00717664[];
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int sprintf();
int strcpy();

void draw_engine_row(unsigned int engine, int redraw)
{
    int row_2;
    char this_text[200];
    int this_format;
    int selected_8;
    int the_row_y;
    int text_2;

    the_row_y = engine * 0x12 + 0x32;
    if (redraw != 0) {
        shade_area(panel_x + 0x14, the_row_y * 1 + panel_y, 100, 0x10, 0x700);
    }
    if (engine == page_subject) {
        text_colour = -0x24;
    }
    else {
        text_colour = 11;
    }
    selected_8 = -1;
    draw_panel_text(&engine_names + engine * 0x14, 0x14, engine * 0x12 + 0x32, 0, text_colour);
    if (teams[player_team].engine == engine) {
        selected_8 = (int)player_team;
    }
    else {
        for (row_2 = 0; row_2 < 0xd; row_2 = row_2 + 1) {
            if ((teams[row_2].engine == engine) &&
                (teams[row_2].control != 2)) {
                selected_8 = row_2;
                break;
            }
        }
    }
    if (selected_8 == -1) {
        draw_panel_text(s_________00717664, 0x87, engine * 0x12 + 0x32, 0, text_colour);
    }
    else {
        draw_panel_text(&team_names + (unsigned int)teams[selected_8].name * 0x14, 0x87,
            engine * 0x12 + 0x32, 0, text_colour);
    }
    if (selected_8 == -1) {
        strcpy(this_text, s________0071766c);
    }
    else {
        if (teams[selected_8].control != 2) {
            LoadStringA(app_instance, 0x17a4, &text_buffer, 0xff);
            this_format = (int)&text_buffer;
            sprintf(this_text, this_format, teams[selected_8].position + 1);
        }
        else {
            LoadStringA(app_instance, 0x17a5, &text_buffer, 0xff);
            text_2 = (int)&text_buffer;
            strcpy(this_text, text_2);
        }
    }
    draw_panel_text(this_text, 0xf5, engine * 0x12 + 0x32, 0, text_colour);
    if (redraw != 0) {
        show_area(panel_x + 0x14, the_row_y * 1 + panel_y, 0x11d, 0x10);
    }
}
