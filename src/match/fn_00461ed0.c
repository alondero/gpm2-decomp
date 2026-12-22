// MATCH: exact
// Oracle function at virtual address 0x00461ed0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int page_choice_1;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_number(int number, int x, int y, int font);
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int FUN_00461fe0(int team);
int restore_area(int x, int y, int width, int height);

void FUN_00461ed0(int redraw)
{
    struct {
        unsigned int address2;
        unsigned int address1;
        unsigned int y;
        unsigned int x;
    } f;

    if (page_choice_1 != 0) {
        f.y = 300;
    }
    else {
        f.y = 0x14a;
    }
    restore_area(0x1e, f.y, 300, 0x12);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2228, &text_buffer, 0xff);
    f.address1 = (unsigned int)&text_buffer;
    f.x = draw_text((unsigned char *)f.address1, 0x1e, f.y, 6);
    text_colour = 0xb;
    f.x = draw_number(FUN_00461fe0((int)player_team), f.x, f.y, 6);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2229, &text_buffer, 0xff);
    f.address2 = (unsigned int)&text_buffer;
    draw_text((unsigned char *)f.address2, f.x, f.y, 6);
    if (redraw != 0) {
        show_area(0x1e, f.y, 0x212, 0x12);
    }
}
