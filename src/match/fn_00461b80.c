// MATCH: exact
// Oracle function at virtual address 0x00461b80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
extern unsigned char *component_names;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int draw_engineers_split(int redraw);
int draw_engineers_free_time(int redraw);
int draw_manufacturing_row(int row, int redraw);

void draw_manufacturing_page(void)
{
    int this_page_choice_1;
    int local_1;
    int i;
    char *slot4_3;
    char *slot3_3;
    char *slot2_3;
    char *slot1_3;
    char *slot0_3;
    int page_choice_2_4;
    int the_count;

    this_page_choice_1 = page_choice_1;
    page_choice_2_4 = page_choice_2;
    the_count = 0;
    if (page_choice_1 == 0) {
        draw_page_background(0x45);
    }
    else {
        draw_page_background(0x41);
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b0d, &text_buffer, 0xff);
    slot0_3 = &text_buffer;
    i = draw_text(slot0_3, 0x1e, 0x41, 4);
    LoadStringA(app_instance, 0x1d66, &text_buffer, 0xff);
    slot1_3 = &text_buffer;
    draw_text(slot1_3, i + 8, 0x41, 6);
    for (local_1 = 0; local_1 < page_choice_2_4; local_1 = local_1 + 1, this_page_choice_1 = this_page_choice_1 + 1) {
        if ((((this_page_choice_1 != 8) && (this_page_choice_1 != 9)) && (this_page_choice_1 != 10)) && (this_page_choice_1 != 0x10)) {
            draw_manufacturing_row(the_count, 0);
            text_colour = 100;
            draw_text((&component_names)[this_page_choice_1], 0x32, the_count * 0x14 + 0x91, 0);
            draw_picture(min(teams[player_team].part_stage[this_page_choice_1], 9), 0x1e, the_count * 0x14 + 0x8f, 0x10, 0x10, graphics_buffer);
            the_count = the_count + 1;
        }
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1d63, &text_buffer, 0xff);
    slot2_3 = &text_buffer;
    draw_text(slot2_3, 0x1e, 0x55, 0);
    LoadStringA(app_instance, 0x1d64, &text_buffer, 0xff);
    slot3_3 = &text_buffer;
    draw_text(slot3_3, 0x1e, 0x65, 0);
    LoadStringA(app_instance, 0x1d65, &text_buffer, 0xff);
    slot4_3 = &text_buffer;
    draw_text(slot4_3, 0x1e, 0x75, 0);
    draw_engineers_split(0);
    draw_engineers_free_time(0);
}
