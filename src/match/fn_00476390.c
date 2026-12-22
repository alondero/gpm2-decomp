// MATCH: exact
// Oracle function at virtual address 0x00476390.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_00717e48;
extern char DAT_00717e4c;
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int unshared_line_percent(int team, int role);
int restore_area(int x, int y, int width, int height);
int sprintf();

void draw_unallocated_research(int role, int redraw)
{
    int the_text;
    int text_2;
    int i;
    int the_width;
    char the_buffer[152];

    restore_area(0x28, role * 0x10 + 0x136, 0x14a, 0x10);
    text_colour = 0xdc;
    i = role * 0x10 + 0x136;
    LoadStringA(app_instance, role + 0x17fc, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    the_width = draw_text(text_2, 0x28, i, 0);
    text_colour = 0xb;
    sprintf(the_buffer, &DAT_00717e48, unshared_line_percent((int)player_team, role));
    the_width = draw_text(the_buffer, the_width + 6, i, 0);
    text_colour = 0xdc;
    the_width = draw_text(&DAT_00717e4c, the_width + 2, i, 0);
    LoadStringA(app_instance, 0x17ff, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    the_width = draw_text(the_text, the_width + 6, i, 0);
    if (redraw != 0) {
        show_area(0x28, i, 0x14a, 0x10);
    }
}
