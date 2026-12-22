// MATCH: exact
// Oracle function at virtual address 0x0042a680.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "driver.h"

extern unsigned int marked_driver_row;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern unsigned char DAT_00715f68;
extern unsigned char DAT_00715f6c;
extern unsigned char *country_names;
int draw_text();
unsigned char * driver_name_from_byte(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int load_helmet(unsigned int driver);
int draw_box(int x, int y, int width, int height, int style);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();

void draw_formula_one_driver_details(int redraw)
{
    int text_4;
    int text_3;
    int text_2;
    int the_text;
    int text;
    int the_row;
    int this_temp;
    int the_base;
    char this_text[200];
    int c;

    the_row = 0;
    draw_box(0x24, 0x143, 0x108, 0x5f, 0);
    the_row = panel_controls[marked_driver_row].value;
    the_base = (int)&drivers[the_row];
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x268a, &text_buffer, 0xff);
    text = (int)&text_buffer;
    draw_text(text, 0x2d, 0x14a, 6);
    c = 0x15e;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x268c, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    this_temp = draw_text(the_text, 0x2d, c, 0);
    text_colour = 0xb;
    draw_text(driver_name_from_byte((int)*(char *)the_base), this_temp + 5, c, 0);
    c = c + 0x10;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x268d, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    this_temp = draw_text(text_2, 0x2d, c, 0);
    sprintf(this_text, &DAT_00715f68, (unsigned int)*(unsigned char *)(the_base + 10));
    text_colour = 0xb;
    draw_text(this_text, this_temp + 5, c, 0);
    c = c + 0x10;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c13, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    this_temp = draw_text(text_3, 0x2d, c, 0);
    text_colour = 0xb;
    draw_text((&country_names)[*(unsigned char *)(the_base + 0x69)], this_temp + 5, c, 0);
    c = c + 0x10;
    load_helmet(the_row);
    draw_picture(0, 0xde, 0x14d, 0x40, 0x40, scratch_buffer);
    if ((unsigned int)*(unsigned char *)(the_base + 0x30) != 0){
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x276a, &text_buffer, 0xff);
        text_4 = (int)&text_buffer;
        this_temp = draw_text(text_4, 0x2d, c, 0);
        text_colour = 0xb;
        draw_money(&DAT_00715f6c, *(unsigned int *)(the_base + 0x2c), this_temp + 5, c, 0);
        c = c + 0x10;
    }
    if (redraw != 0) {
        show_area(0x23, 0x143, 0x108, 0x5f);
    }
}
