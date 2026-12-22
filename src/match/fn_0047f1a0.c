// MATCH: exact
// Oracle function at virtual address 0x0047f1a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_number(int number, int x, int y, int font);
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int FUN_0047f2a0(int team);
int restore_area(int x, int y, int width, int height);

void FUN_0047f1a0(int redraw)
{
    struct {
        unsigned int address2;
        unsigned int address1;
        unsigned int x;
    } f;

    restore_area(0x1e, 0x16d, 0x15e, 0x12);
    text_colour = 100;
    LoadStringA(app_instance, 0x2271, &text_buffer, 0xff);
    f.address1 = (unsigned int)&text_buffer;
    f.x = draw_text((unsigned char *)f.address1, 0x1e, 0x16d, 6);
    text_colour = 0xb;
    f.x = draw_number(FUN_0047f2a0((int)player_team), f.x, 0x16d, 6);
    text_colour = 100;
    LoadStringA(app_instance, 0x2272, &text_buffer, 0xff);
    f.address2 = (unsigned int)&text_buffer;
    draw_text((unsigned char *)f.address2, f.x, 0x16d, 6);
    if (redraw != 0) {
        show_area(0x1e, 0x16d, 0x212, 0x12);
    }
}
