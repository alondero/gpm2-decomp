// MATCH: exact
// Oracle function at virtual address 0x004ec220.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
extern short current_year;
int draw_page_background(char background);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int sprintf();

void draw_season_end_page(void)
{
    int format;

    char this_text [92];

    draw_page_background(0x4a);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x22fb, &text_buffer, 0xff);
    format = (int)&text_buffer;
    sprintf(this_text, format, (int)current_year);
    draw_aligned_text(this_text, 0x140, 0x24, 0xb, 0, 4);
}
