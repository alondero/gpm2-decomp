// MATCH: exact
// Oracle function at virtual address 0x0045d700.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int draw_wing_angles(int page_kind, int redraw);
int draw_wind_tunnel_speeds(char redraw);

void draw_wind_tunnel_page(void)
{
    unsigned char *the_first;
    unsigned char *the_second;
    unsigned char *this_third;

    draw_page_background(0x35);
    draw_wing_angles(1, 0);
    draw_wind_tunnel_speeds(0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b12, &text_buffer, 0xff);
    the_first = &text_buffer;
    draw_text(the_first, 0x1e, 0x47, 4);
    LoadStringA(app_instance, 0x1a90, &text_buffer, 0xff);
    the_second = &text_buffer;
    draw_text(the_second, 0x1e, 0x62, 0);
    LoadStringA(app_instance, 0x1a91, &text_buffer, 0xff);
    this_third = &text_buffer;
    draw_text(this_third, 0x1e, 0x7e, 0);
}
