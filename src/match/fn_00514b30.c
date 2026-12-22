// MATCH: exact
// Oracle function at virtual address 0x00514b30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "car.h"

extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_0071bf98;
extern char s__d____0071bf9c[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int restore_area(int x, int y, int width, int height);
int tyre_name_string(int compound);
int sprintf();

void draw_tyre_sets(int redraw)
{
    int text_8;
    int text_7;
    int format_a;
    int text_4;
    int this_loop;
    int f;
    int this_temp;
    int the_base;
    int uid_4;
    char this_text[100];
    int this_color;

    this_loop = 0;
    if (redraw != 0) {
        restore_area(0x9a, 0xdc, 0xbe, 0xb4);
        restore_area(0x32, 0xdc, 0x46, 0xb4);
    }
    f = 0x78;
    text_colour = 0xdc;
    the_base = (int)&cars[page_choice_3].tyres[(unsigned int)cars[page_choice_3].tyre_set];
    f = 0xe0;
    for (; this_loop < 8; this_loop = this_loop + 1) {
        draw_bevel(0x99, f - 2, 0x152, f + 0x12, 0xb, 10, 0);
        if (((unsigned int)cars[page_choice_3].tyre_set == this_loop) &&
            ((unsigned int)*(unsigned char *)the_base != 0)) {
            text_colour = 100;
            this_color = (int)text_colour;
        }
        else {
            text_colour = 0xb;
            this_color = (int)text_colour;
        }
        if (this_loop == 7) {
            LoadStringA(app_instance, 0x1ca5, &text_buffer, 0xff);
            text_4 = (int)&text_buffer;
            draw_text(text_4, 0x33, f, 0);
        }
        else {
            LoadStringA(app_instance, 0x1ca6, &text_buffer, 0xff);
            format_a = (int)&text_buffer;
            sprintf(this_text, format_a, this_loop + 1);
            this_temp = draw_text(this_text, 0x33, f, 0);
        }
        if ((unsigned int)cars[page_choice_3].tyres[this_loop].compound != 0) {
            if (this_loop == 7) {
                LoadStringA(app_instance, 0x1ca7, &text_buffer, 0xff);
                text_7 = (int)&text_buffer;
                draw_text(text_7, 0x9c, f, 0);
            }
            else {
                uid_4 = tyre_name_string((unsigned int)cars[page_choice_3].tyres[this_loop].compound);
                LoadStringA(app_instance, uid_4, &text_buffer, 0xff);
                text_8 = (int)&text_buffer;
                this_temp = draw_text(text_8, 0x9c, f, 0);
            }
            sprintf(this_text, &DAT_0071bf98,
                (unsigned int)cars[page_choice_3].tyres[this_loop].laps);
            this_temp = draw_centred_text(this_text, 0xfa, f, 0);
            draw_bar(0x11b, f, 0x32, 0x10,
                (int)(char)cars[page_choice_3].tyres[this_loop].condition, 100, 0x1c);
            sprintf(this_text, s__d____0071bf9c,
                (int)(char)cars[page_choice_3].tyres[this_loop].condition);
            text_colour = (unsigned char)this_color;
            this_temp = draw_centred_text(this_text, 0x139, f, 0);
        }
        f = f + 0x16;
    }
    if (redraw != 0) {
        show_area(0x99, 0xdc, 0xbe, 0xb4);
        show_area(0x32, 0xdc, 0x50, 0xb4);
    }
}
