// MATCH: exact
// Oracle function at virtual address 0x00443a50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "track.h"

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char *country_names;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_page_background(char background);
int draw_chosen_circuit(int redraw);
int draw_calendar_row(int row, int redraw);
int draw_box(int x, int y, int width, int height, int style);
char * trim_name(char *name, char *trimmed);

void draw_race_calendar_page(void)
{
    char buf_2[32];
    int i;
    int the_ff1;
    int the_counter;
    int j;
    int the_ff2;

    draw_page_background(0x13);
    draw_box(0x1cc, 0x32, 0x98, 0x14a, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3af3, &text_buffer, 0xff);
    the_ff1 = (int)&text_buffer;
    draw_text(the_ff1, 0x1d1, 0x38, 0);
    LoadStringA(app_instance, 0x3af2, &text_buffer, 0xff);
    the_ff2 = (int)&text_buffer;
    draw_text(the_ff2, 0x21, 0x14, 4);
    text_colour = 0xb;
    for (the_counter = 0; the_counter < 0x14; the_counter = the_counter + 1) {
        i = (the_counter % 5) * 0x51 + 0x21;
        j = (the_counter / 5 & 3U) * 100 + 0x32;
        trim_name((&country_names)[tracks[the_counter].country], buf_2);
        draw_centred_text(buf_2, i + 0x22, j + 0x46, 0);
    }
    for (the_counter = 0; the_counter < 0x10; the_counter = the_counter + 2 - 1) {
        draw_calendar_row(the_counter, 0);
    }
    draw_chosen_circuit(1);
}
