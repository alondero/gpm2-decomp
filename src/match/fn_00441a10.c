// MATCH: exact
// Oracle function at virtual address 0x00441a10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_title(int as_heading);
int draw_quality_rating_row(int row, int redraw);
int frame_controls(int first, int last, unsigned int flags);

void draw_quality_ratings_panel(void)
{
    int the_text;

    int i;

    draw_panel_title(0);
    frame_controls(2, 0xb, 1);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1203, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_text(the_text, 200, 0x4e, 0);
    for (i = 0; i < 10; i = i + 1) {
        draw_quality_rating_row(i, 0);
    }
}
