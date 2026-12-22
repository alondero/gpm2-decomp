// MATCH: exact
// Oracle function at virtual address 0x004192f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int panel_y;
extern unsigned char text_buffer;
extern unsigned int panel_x;
extern unsigned int panel_height;
extern unsigned int app_instance;
extern unsigned int panel_width;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int fill_area(int x, int y, int width, int height, int colour);

void draw_choose_seat_panel(void)
{
    int the_text;

    int i;

    i = 0;
    fill_area(panel_x, panel_y, panel_width, panel_height, 0x1e);
    draw_bevel(panel_x, panel_y, panel_width + panel_x, panel_height + panel_y, 10,
        10, 0);
    for (; i < 3; i = i + 1) {
        LoadStringA(app_instance, i + 0x134, &text_buffer, 0xff);
        the_text = (int)&text_buffer;
        draw_panel_text(the_text, 8, i * 0x10 + 5, 0, 0xdc);
    }
}
