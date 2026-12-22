// MATCH: exact
// Oracle function at virtual address 0x00445cf0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text();
unsigned char * driver_name();
int find_driver(unsigned int team, unsigned int seat);
int shade_box(unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int shade);
int FUN_0044b050(int x, int y, int width, int height, int param_5, int param_6);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void FUN_00445cf0(unsigned int team, int param_2, int seat, unsigned char param_4, int param_5, unsigned char redraw)
{
    struct frame {
        char *string;
        int x;
        int width;
        int index;
    } f;

    f.x = param_2 * 0x10 + param_5 + 0x7f;
    switch (seat) {
    case 0:
        f.width = 0xb4;
        break;
    case 1:
        f.width = 0x140;
        break;
    case 2:
        f.width = 0x1cc;
        break;
    }
    text_colour = param_4;
    FUN_0044b050(f.width + panel_x, f.x, 0x6a, 0xf, 0x13, 0x12);
    shade_box(f.width + panel_x, f.x, 0x6a, 0xf, 0x700);
    f.index = find_driver(team, seat) - 1;
    if (f.index == -1) {
        LoadStringA(app_instance, 0x125c, &text_buffer, 0xff);
        f.string = &text_buffer;
        draw_text(f.string, f.width + panel_x, f.x, 0);
    }
    else {
        draw_text(driver_name(f.index), f.width + panel_x, f.x, 0);
    }
    if (redraw != 0) {
        show_area(f.width + panel_x, f.x, 0x7e, 0x10);
    }
}
