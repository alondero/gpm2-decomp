// MATCH: exact
// Oracle function at virtual address 0x0044a590.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned int DAT_0069743c;
extern int DAT_00697450;
extern char DAT_0069c93e;
extern unsigned short DAT_0069c944;
extern unsigned short DAT_0069c946;
extern unsigned char DAT_0069c990;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
extern unsigned char DAT_00716fd0;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int shade_area(int x, int y, int width, int height, int shade);
int fill_area(int x, int y, int width, int height, int colour);
int show_area(int x, int y, int width, int height);

void FUN_0044a590(int param_1, int redraw)
{
    struct {
        int text;
        int picture;
        int copy;
        int y;
        int x;
        int width;
        int string_id;
    } s;

    s.string_id = *(int *)(&DAT_00716fd0 + (unsigned int)DAT_0069c990 * 4) + param_1;
    s.x = (unsigned int)DAT_0069c944 + 1;
    s.y = (param_1 * 0x10 + 0) + (unsigned int)DAT_0069c946 + 1;
    s.width = (panel_controls[0].right - s.x) - 2;
    s.copy = s.y;
    s.picture = param_1 * 2 + DAT_0069743c;
    if (DAT_0069c93e != param_1) {
        shade_area(s.x, s.y, s.width, 0x10, 0x600);
        draw_shadowed_picture(s.picture + 1, s.x, s.y, 0x10, 0x10, &DAT_00697450);
        text_colour = 0xb;
    }
    else {
        fill_area(s.x, s.y, s.width, 0x10, 0xb);
        draw_shadowed_picture(s.picture, s.x, s.y, 0x10, 0x10, &DAT_00697450);
        text_colour = 10;
    }
    LoadStringA(app_instance, s.string_id, &text_buffer, 0xff);
    s.text = (int)&text_buffer;
    draw_text(s.text, s.x + 0x15, s.y, 0);
    if (redraw != 0) {
        show_area(s.x, s.y, s.width, 0x10);
    }
}
