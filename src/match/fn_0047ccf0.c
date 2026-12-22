// MATCH: exact
// Oracle function at virtual address 0x0047ccf0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char goods_wanted;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
unsigned char * money_text(unsigned int amount);
int sprintf();

void draw_goods_row(int row, int highlighted, int redraw)
{
    char this_text[100];
    int the_drawn_width;
    int format_b;
    int this_twenty;
    int text_2;
    int this_row_y;
    int format_2;

    this_twenty = 0x14;
    this_row_y = row * 0x10 + 0x50;
    if (row == -1) {
    }
    else {
        if (redraw != 0) {
            restore_area(this_twenty, this_row_y, 0xe1, 0x10);
        }
        if (highlighted != 0) {
            text_colour = 0xdc;
        }
        else {
            if ((&goods_wanted)[row] == 0) {
                text_colour = 0xb;
            }
            else {
                text_colour = 0xb;
            }
        }
        the_drawn_width = draw_number(row + 1, this_twenty, this_row_y, 0);
        LoadStringA(app_instance, row + 0x901, &text_buffer, 0xff);
        text_2 = (int)&text_buffer;
        draw_text(text_2, 0x23, this_row_y, 0);
        if ((&goods_wanted)[row] == 0) {
        }
        else {
            if (teams[player_team].goods_state[row] == 0xff) {
            }
            else {
                if (teams[player_team].goods_state[row] == 26) {
                    LoadStringA(app_instance, 0x3b31, &text_buffer, 0xff);
                    format_2 = (int)&text_buffer;
                    sprintf(this_text, format_2, money_text(teams[player_team].goods_value[row]),
                        teams[player_team].goods_races[row]);
                }
                else {
                    LoadStringA(app_instance, 0x3b2a, &text_buffer, 0xff);
                    format_b = (int)&text_buffer;
                    sprintf(this_text, format_b, money_text(teams[player_team].goods_value[row]),
                        teams[player_team].goods_races[row]);
                }
                draw_text(this_text, 0x82, this_row_y, 0);
            }
        }
        if (redraw != 0) {
            show_area(this_twenty, this_row_y, 0xe1, 0x10);
        }
    }
}
