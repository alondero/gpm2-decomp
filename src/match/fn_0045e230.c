// MATCH: exact
// Oracle function at virtual address 0x0045e230.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int wind_tunnel_corner_speed;
extern unsigned int wind_tunnel_straight_speed;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int redraw_text(unsigned int text, int x, int y, unsigned int width, unsigned int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int restore_area(int x, int y, int width, int height);
int sprintf();

void draw_wind_tunnel_speeds(unsigned char redraw)
{
    int format_a;
    int format_2;
    unsigned int uVar1;
    char text [40];

    if (redraw != 0) {
        restore_area(0x50, 0x5a, 0xdc, 0x46);
    }
    draw_bar(0x50, 0x5d, 0x96, 0x14, wind_tunnel_straight_speed, 0xeb, 0xc);
    draw_bar(0x50, 0x79, 0x96, 0x14, wind_tunnel_corner_speed, 0xeb, 0xc);
    text_colour = 0xb;
    uVar1 = wind_tunnel_straight_speed;
    LoadStringA(app_instance, 0x1a94, &text_buffer, 0xff);
    format_a = (int)&text_buffer;
    sprintf(text, format_a, uVar1);
    redraw_text(text, 0xec, 0x62, 0x28, 0);
    uVar1 = wind_tunnel_corner_speed;
    LoadStringA(app_instance, 0x1a94, &text_buffer, 0xff);
    format_2 = (int)&text_buffer;
    sprintf(text, format_2, uVar1);
    redraw_text(text, 0xec, 0x7e, 0x28, 0);
    if (redraw != 0) {
        show_area(0x50, 0x5a, 0xdc, 0x46);
    }
}
