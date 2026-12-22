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
    struct {
        int text_2;
        int text_3;
        int text_4;
        int format;
        int rows;
        int outer;
        int y;
        int seen;
        int x;
        char text[100];
        int inner;
    } frame;

    frame.outer = 0;
    frame.rows = 0;
    draw_page_background(0x24);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1bbd, &text_buffer, 0xff);
    frame.format = (int)&text_buffer;
    sprintf(frame.text, frame.format, (int)current_year);
    draw_aligned_text(frame.text, 0x27, 0x37, 10, 0, 0);
    draw_aligned_text(frame.text, 0x25, 0x35, 0xe0, 0, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1bbe, &text_buffer, 0xff);
    frame.text_4 = (int)&text_buffer;
    draw_text(frame.text_4, 0xa8, 0x78, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    frame.text_3 = (int)&text_buffer;
    draw_text(frame.text_3, 0xcf, 0x78, 0);
    LoadStringA(app_instance, 0x1197, &text_buffer, 0xff);
    frame.text_2 = (int)&text_buffer;
    draw_text(frame.text_2, 0x1b8, 0x78, 0);
    text_colour = 0xb;
    for (; (int)frame.outer < 0x10; frame.outer = frame.outer + 1) {
        frame.seen = 0;
        for (frame.inner = 0; frame.inner < 0xd; frame.inner = frame.inner + 1) {
            if ((teams[frame.inner].position == frame.outer) &&
                ((teams[frame.inner].control != 2 ||
                ((unsigned int)teams[frame.inner].points != 0)))) {
                frame.x = 0xac;
                frame.y = frame.rows * 0x10 + 0x88;
                if (frame.seen == 1) {
                    strcpy(frame.text, &DAT_0071b090);
                }
                else {
                    frame.seen = 1;
                    sprintf(frame.text, s___2d__0071b094, frame.outer + 1);
                }
                if (teams[frame.inner].control == 1) {
                    text_colour = 0xdc;
                }
                else {
                    text_colour = 0xb;
                }
                draw_text(frame.text, frame.x, frame.y, 0);
                draw_text(&team_names + (unsigned int)teams[frame.inner].name * 0x14, 0xcf, frame.y,
                    0);
                sprintf(frame.text, &DAT_0071b09c, (unsigned int)teams[frame.inner].points);
                draw_text(frame.text, 0x1d1 - text_width(frame.text, 0), frame.y, 0);
                frame.rows = frame.rows + 1;
            }
        }
    }
}
