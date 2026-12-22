// MATCH: exact
// Oracle function at virtual address 0x004497d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(int text, unsigned int x, unsigned int y, unsigned int font);
unsigned char * driver_name(int driver);
int find_driver(unsigned int team, unsigned int seat);
int shade_box(unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void FUN_004497d0(unsigned int team, unsigned int seat, unsigned int x, unsigned int y,
    unsigned char param_5, int redraw)
{
    struct {
        int cache;
        int result;
        int saved;
    } f;

    f.saved = (int)(char)text_colour;
    shade_box(x, y, 0x6a, 0xf, 0x700);
    text_colour = param_5;
    f.result = find_driver(team, seat) - 1;
    if (f.result == -1) {
        LoadStringA(app_instance, 0x125c, &text_buffer, 0xff);
        f.cache = (int)&text_buffer;
        draw_text(f.cache, x, y, 0);
    }
    else {
        draw_text((int)driver_name(f.result), x, y, 0);
    }
    text_colour = (unsigned char)f.saved;
    if (redraw != 0) {
        show_area(x, y, 0x7e, 0x10);
    }
}
