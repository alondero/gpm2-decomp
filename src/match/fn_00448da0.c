// MATCH: exact
// Oracle function at virtual address 0x00448da0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern char menu_row;
extern unsigned short menu_left;
extern unsigned short menu_top;
extern unsigned char drop_down_menu;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char drop_down_menu_lines;
extern unsigned char drop_down_menu_strings;
extern unsigned char *short_rating_bars;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int shade_area(int x, int y, int width, int height, int shade);
int fill_area(int x, int y, int width, int height, int colour);

void draw_drop_down_panel(void)
{
    char *slot3_2;
    char *slot2_2;
    char *slot1_2;
    char *slot0_2;
    unsigned int this_height;
    int row_k;
    unsigned int j;
    unsigned int i;
    int the_width;
    UINT the_string_id;

    row_k = 0;
    the_string_id = *(UINT *)(&drop_down_menu_strings + (unsigned int)drop_down_menu * 4);
    i = (unsigned int)menu_left;
    j = (unsigned int)menu_top;
    the_width = panel_controls[0].right - i;
    this_height = j;
    for (; row_k < (int)(unsigned int)*(unsigned short *)(&drop_down_menu_lines + (unsigned int)drop_down_menu * 2);
        row_k = row_k + 1) {
        if (menu_row == row_k) {
            fill_area(i, j, the_width, 0x10, 0xb);
            text_colour = 10;
        }
        else {
            shade_area(i, j, the_width, 0x10, 0x600);
            text_colour = 0xb;
        }
        if (*(int *)(&drop_down_menu_strings + (unsigned int)drop_down_menu * 4) == 0) {
            draw_text((&short_rating_bars)[row_k], i + 0x2a, j, 0);
        }
        else if (drop_down_menu == 0xe) {
            LoadStringA(app_instance, the_string_id, &text_buffer, 0xff);
            slot0_2 = &text_buffer;
            draw_text(slot0_2, i + 0x16, j, 0);
        }
        else if (drop_down_menu == 0x14) {
            LoadStringA(app_instance, the_string_id, &text_buffer, 0xff);
            slot1_2 = &text_buffer;
            draw_text(slot1_2, i + 4, j, 0);
        }
        else if ((drop_down_menu >= 0x10) && (drop_down_menu <= 0x13)) {
            LoadStringA(app_instance, the_string_id, &text_buffer, 0xff);
            slot2_2 = &text_buffer;
            draw_text(slot2_2, i + 0x16, j, 0);
        }
        else {
            LoadStringA(app_instance, the_string_id, &text_buffer, 0xff);
            slot3_2 = &text_buffer;
            draw_text(slot3_2, i + 0x2a, j, 0);
        }
        the_string_id = the_string_id + 1;
        j = j + 0x10;
    }
    draw_bevel(i, this_height, the_width + i, j, 10, 10, 0);
}
