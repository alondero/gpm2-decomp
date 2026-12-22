// MATCH: exact
// Oracle function at virtual address 0x0042a680.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "driver.h"

extern unsigned int DAT_006b7580;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern unsigned char DAT_00715f68;
extern unsigned char DAT_00715f6c;
extern unsigned char *country_names;
int draw_text();
unsigned char * driver_name_from_byte(int param_1);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int load_helmet(unsigned int driver);
int draw_box(int x, int y, int width, int height, int style);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();

void FUN_0042a680(int redraw)
{
    struct {
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int row;
        int temp;
        int base;
        char text[200];
        int y;
    } f;

    f.row = 0;
    draw_box(0x24, 0x143, 0x108, 0x5f, 0);
    f.row = panel_controls[DAT_006b7580].value;
    f.base = (int)&drivers[f.row];
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x268a, &text_buffer, 0xff);
    f.text_6 = (int)&text_buffer;
    draw_text(f.text_6, 0x2d, 0x14a, 6);
    f.y = 0x15e;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x268c, &text_buffer, 0xff);
    f.text_5 = (int)&text_buffer;
    f.temp = draw_text(f.text_5, 0x2d, f.y, 0);
    text_colour = 0xb;
    draw_text(driver_name_from_byte((int)*(char *)f.base), f.temp + 5, f.y, 0);
    f.y = f.y + 0x10;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x268d, &text_buffer, 0xff);
    f.text_4 = (int)&text_buffer;
    f.temp = draw_text(f.text_4, 0x2d, f.y, 0);
    sprintf(f.text, &DAT_00715f68, (unsigned int)*(unsigned char *)(f.base + 10));
    text_colour = 0xb;
    draw_text(f.text, f.temp + 5, f.y, 0);
    f.y = f.y + 0x10;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c13, &text_buffer, 0xff);
    f.text_3 = (int)&text_buffer;
    f.temp = draw_text(f.text_3, 0x2d, f.y, 0);
    text_colour = 0xb;
    draw_text((&country_names)[*(unsigned char *)(f.base + 0x69)], f.temp + 5, f.y, 0);
    f.y = f.y + 0x10;
    load_helmet(f.row);
    draw_picture(0, 0xde, 0x14d, 0x40, 0x40, scratch_buffer);
    if ((unsigned int)*(unsigned char *)(f.base + 0x30) != 0){
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x276a, &text_buffer, 0xff);
        f.text_2 = (int)&text_buffer;
        f.temp = draw_text(f.text_2, 0x2d, f.y, 0);
        text_colour = 0xb;
        draw_money(&DAT_00715f6c, *(unsigned int *)(f.base + 0x2c), f.temp + 5, f.y, 0);
        f.y = f.y + 0x10;
    }
    if (redraw != 0) {
        show_area(0x23, 0x143, 0x108, 0x5f);
    }
}
