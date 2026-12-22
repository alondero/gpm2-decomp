// MATCH: exact
// Oracle function at virtual addreframe.ss 0x004e97d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern short current_year;
extern unsigned char DAT_0071b090;
extern unsigned char DAT_0071b09c;
extern char s___2d__0071b094[];
int draw_text();
int text_width(int text, unsigned int font);
int draw_page_background(char background);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int sprintf();
int strcpy();

void draw_constructors_championship_page(void)
{
    int this_inner;
    int text_4;
    int the_text;
    int the_rows;
    int outer_3;
    int seen_5;
    int d;
    int c;
    int this_format;
    int text_3;
    char this_text[100];

    outer_3 = 0;
    the_rows = 0;
    draw_page_background(0x24);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1bbd, &text_buffer, 0xff);
    this_format = (int)&text_buffer;
    sprintf(this_text, this_format, (int)current_year);
    draw_aligned_text(this_text, 0x27, 0x37, 10, 0, 0);
    draw_aligned_text(this_text, 0x25, 0x35, 0xe0, 0, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1bbe, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_text(the_text, 0xa8, 0x78, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_text(text_3, 0xcf, 0x78, 0);
    LoadStringA(app_instance, 0x1197, &text_buffer, 0xff);
    text_4 = (int)&text_buffer;
    draw_text(text_4, 0x1b8, 0x78, 0);
    text_colour = 0xb;
    for (; (int)outer_3 < 0x10; outer_3 = outer_3 + 1) {
        seen_5 = 0;
        for (this_inner = 0; this_inner < 0xd; this_inner = this_inner + 1) {
            if ((teams[this_inner].position == outer_3) &&
                ((teams[this_inner].control != 2 ||
                ((unsigned int)teams[this_inner].points != 0)))) {
                c = 0xac;
                d = the_rows * 0x10 + 0x88;
                if (seen_5 == 1) {
                    strcpy(this_text, &DAT_0071b090);
                }
                else {
                    seen_5 = 1;
                    sprintf(this_text, s___2d__0071b094, outer_3 + 1);
                }
                if (teams[this_inner].control == 1) {
                    text_colour = 0xdc;
                }
                else {
                    text_colour = 0xb;
                }
                draw_text(this_text, c, d, 0);
                draw_text(&team_names + (unsigned int)teams[this_inner].name * 0x14, 0xcf, d,
                    0);
                sprintf(this_text, &DAT_0071b09c, (unsigned int)teams[this_inner].points);
                draw_text(this_text, 0x1d1 - text_width(this_text, 0), d, 0);
                the_rows = the_rows + 1;
            }
        }
    }
}
