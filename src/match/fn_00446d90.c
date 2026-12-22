// MATCH: exact
// Oracle function at virtual address 0x00446d90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int page_choice_1;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_box(int x, int y, int width, int height, int style);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void FUN_00446d90(int redraw)
{
    struct {
        int text;
        int i;
        int y;
        int x;
    } s;

    s.x = panel_x + 0xbe;
    s.y = panel_y + 0x37;
    draw_box(s.x, s.y, 0x10d, 0xaa, 0);
    text_colour = 0xdc;
    for (s.i = 0; s.i < 7; s.i = s.i + 1) {
        LoadStringA(app_instance, page_choice_1 * 7 + s.i + 7, &text_buffer, 0xff);
        s.text = (int)&text_buffer;
        draw_text(s.text, s.x + 5, s.i * 0x10 + s.y + 3, 0);
    }
    if (redraw != 0) {
        show_area(s.x, s.y, 0x10d, 0xaa);
    }
}
