// MATCH: exact
// Oracle function at virtual address 0x00462050.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int page_choice_1;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int draw_text();
extern int draw_centred_text();
extern int show_area();
extern int draw_bar();
extern int restore_area();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_manufacturing_row(int row, int redraw)
{
    int the_text;
    int y;
    int i;
    int the_value;
    char text_2[12];

    i = 0x91;
    y = row * 0x14 + 0x90;
    if (row == 5 && page_choice_1 != 0) {
        row++;
    }
    else {
        if (row == 6 && page_choice_1 != 0) {
            y = (row - 1) * 0x14 + 0x90;
        }
    }
    the_value = teams[player_team].part_allocation[row + page_choice_1];
    restore_area(i, y, 0x64, 0x10);
    restore_area(i + 0x96, y, 0x28, 0x10);
    draw_bar(i, y, 0x64, 0xf, the_value, 0x64, 4);
    text_colour = 0xb;
    sprintf((int)text_2, "%d %%", the_value);
    draw_text((int)text_2, i + 0x96, y, 0);
    if (teams[player_team].part_stage[row + page_choice_1] >= 0xa) {
        text_colour = 0xb;
        LoadStringA(app_instance, 0x23a5, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        draw_centred_text(the_text, i + 0x32, y + 1, 0);
    }
    if (redraw != 0) {
        show_area(i, y, 0xc8, 0x11);
    }
}
