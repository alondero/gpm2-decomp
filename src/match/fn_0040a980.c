// MATCH: exact
// Oracle function at virtual address 0x0040a980.

#include "popup.h"

extern unsigned int menu_last_line;
extern unsigned char text_colour;
extern unsigned int highlighted_line;
int draw_text(unsigned char *text, int x, int y, int font);
int label_letter_width(unsigned char letter);
int draw_menu_box(int x, int y, int tiles, int param_4);
int draw_menu_separator(int x, unsigned int y, int tiles);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int save_menu_area(int x, int y, int right, int bottom);
int highlight_menu_line(int line);

void draw_menu(int x, int y, int tiles, unsigned int param_4, char *param_5)
{
    int width_9;
    char *this_cursor;
    int the_ybase;
    int the_box;
    int length_7;
    char the_text[52];
    int xbase_3;
    char current_2;
    int this_xcursor;

    this_cursor = param_5;
    xbase_3 = x + 10;
    the_ybase = y + 8;
    length_7 = 0;
    save_menu_area(x, y, tiles * 0x10 + x + 0x14, y + 200);
    text_colour = 10;
    menu_last_line = 0;
    for (the_box = 0; the_box < 0xf; the_box = the_box + 1) {
        menu_lines[the_box].left = 0;
        menu_lines[the_box].top = 0;
        menu_lines[the_box].right = 0;
        menu_lines[the_box].bottom = 0;
    }
    draw_menu_box(x, y, tiles, param_4);
    y = the_ybase;
    the_box = 0;
    while (1) {
        if (*this_cursor == '@') break;
        if (*this_cursor == '~') {
            y = y - 1;
            draw_menu_separator(x, y, tiles);
            y = y + 0xb;
            this_cursor = this_cursor + 2;
        }
        else {
            if (*this_cursor != 0) {
                menu_lines[the_box].left = xbase_3 - 10;
                menu_lines[the_box].top = y;
                menu_lines[the_box].right = (xbase_3 - 10) + tiles * 0x10;
                menu_lines[the_box].bottom = y + 0xf;
                the_box = the_box + 1;
                length_7 = 0;
                this_xcursor = xbase_3;
                current_2 = *this_cursor;
                this_cursor = this_cursor + 1;
                while (current_2 != 0) {
                    if (current_2 == '&') {
                        width_9 = label_letter_width((unsigned int)(unsigned char)*this_cursor);
                        draw_line(this_xcursor, y + 0xc, width_9 + this_xcursor, y + 0xc, 10);
                    }
                    else {
                        the_text[length_7] = current_2;
                        length_7 = length_7 + 1;
                        this_xcursor = this_xcursor + label_letter_width((int)current_2) + 1;
                    }
                    current_2 = *this_cursor;
                    this_cursor = this_cursor + 1;
                }
                the_text[length_7] = 0;
                draw_text(the_text, xbase_3, y, 7);
                y = y + 0x10;
            }
            else {
                this_cursor = this_cursor + 1;
            }
        }
    }
outer_done:
    menu_last_line = the_box - 1;
    highlight_menu_line(highlighted_line);
}
