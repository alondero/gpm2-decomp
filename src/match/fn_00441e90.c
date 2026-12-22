// MATCH: exact
// Oracle function at virtual address 0x00441e90.

#include "control.h"
#include "engine.h"

extern unsigned char engine_names;
extern unsigned char text_colour;
extern unsigned int graphics_buffer;
extern unsigned char *PTR_s_xxxxxxxxxx_00716050;
extern unsigned char *PTR_s_xxxxxxxxxx_007160f0;
extern unsigned int _DAT_0069c8c8;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void FUN_00441e90(int engine, int redraw)
{
    struct {
        int y;
        int x;
    } f;

    f.x = panel_controls[2].left + 3;
    f.y = engine * 0x12 + 0x4e;
    if (redraw != 0) {
        shade_area(f.x, f.y, 0xd7, 0x10, 0x700);
    }
    if (_DAT_0069c8c8 == (engine + 0)) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    draw_text(&engine_names + engine * 0x14, f.x + 0x1e, f.y, 0);
    if (_DAT_0069c8c8 == (engine + 0)) {
        draw_text((&PTR_s_xxxxxxxxxx_007160f0)[(char)engines[engine].quality], f.x + 0x8c,
            f.y, 0);
    }
    else {
        draw_text((&PTR_s_xxxxxxxxxx_00716050)[(char)engines[engine].quality], f.x + 0x8c,
            f.y, 0);
    }
    draw_line(panel_controls[2].left, f.y + 0x10, panel_controls[2].right, f.y + 0x10, 0xe);
    draw_picture(engine, f.x, f.y, 0x10, 0x10, graphics_buffer + 0xa000);
    if (redraw != 0) {
        show_area(f.x, f.y, 0xd7, 0x10);
    }
}
