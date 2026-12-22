// MATCH: exact
// Oracle function at virtual address 0x004a5ce0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "transport.h"

extern unsigned char DAT_006515b0;
extern unsigned char DAT_006515bc;
extern unsigned int page_choice_1;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_00718b38;
extern unsigned char DAT_00718b3c;
extern unsigned char DAT_00718b48;
extern unsigned char DAT_00718b4c;
extern unsigned char DAT_00718b50;
extern unsigned char DAT_00718b54;
extern unsigned char DAT_00718b58;
extern char s__d____00718b40[];
int redraw_text(unsigned int text, int x, int y, unsigned int width, unsigned int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int restore_area(int x, int y, int width, int height);
int redraw_money();
int cost_of_transport(int team);
int hospitality_cost(int team);
int sprintf();
int strcpy();

void draw_transport_row(int driver, int redraw)
{
    int this_maximum;
    unsigned int x_3;
    unsigned int value_4;
    char this_text[32];
    char *ptr;
    char *ptr_3c_2;
    char *ptr_40;
    int f;
    int e;

    e = 0x78;
    if (4 <= driver) {
        if (6 <= driver) {
            f = driver * 0x14 + 0xa0;
        }
        else {
            f = driver * 0x14 + 0x82;
        }
    }
    else {
        f = driver * 0x14 + 100;
    }
    restore_area(e + 0xa0, f, 0x36, 0x10);
    if (driver == 6) {
        value_4 = (unsigned int)team_transport[page_choice_1].hospitality;
        this_maximum = 4;
    }
    else {
        value_4 = (unsigned int)*(short *)(&DAT_006515b0 + driver * 2 + page_choice_1 * 0x62);
        this_maximum = (int)*(short *)(&DAT_006515bc + driver * 2 + page_choice_1 * 0x62);
    }
    draw_bar(e, f, 100, 0x10, value_4, this_maximum, 4);
    text_colour = 0xb;
    if (driver == 6) {
        LoadStringA(app_instance, value_4 + 600, &text_buffer, 0xff);
        ptr = &text_buffer;
        strcpy(this_text, ptr);
        redraw_text(this_text, e + 0x9b, f, 0x28, 0);
    }
    else if (driver < 5) {
        sprintf(this_text, &DAT_00718b38,
            (int)*(short *)(&DAT_006515b0 + driver * 2 + page_choice_1 * 0x62));
        x_3 = redraw_text(this_text, e + 0x9b, f, 0x28, 0);
        text_colour = 100;
        LoadStringA(app_instance, 0x1c1b, &text_buffer, 0xff);
        ptr_3c_2 = &text_buffer;
        x_3 = redraw_text(ptr_3c_2, x_3, f, 0x28, 0);
        text_colour = 0xb;
        sprintf(this_text, &DAT_00718b3c,
            (int)*(short *)(&DAT_006515bc + driver * 2 + page_choice_1 * 0x62));
        redraw_text(this_text, x_3, f, 0x28, 0);
    }
    else if (driver == 5) {
        sprintf(this_text, s__d____00718b40, (int)*(short *)(&DAT_006515b0 + driver * 2 + page_choice_1 * 0x62));
        redraw_text(this_text, e + 0x9b, f, 0x28, 0);
    }
    if (driver < 4) {
        redraw_money(&DAT_00718b48,
            (int)*(short *)(&DAT_006515b0 + driver * 2 + page_choice_1 * 0x62) *
            team_transport[page_choice_1].person_cost, e + 0xd7, f, 0x3c, 0);
    }
    else if (driver == 4) {
        redraw_money(&DAT_00718b4c,
            (int)*(short *)(&DAT_006515b0 + driver * 2 + page_choice_1 * 0x62) *
            team_transport[page_choice_1].car_cost, e + 0xd7, f, 0x3c, 0);
    }
    else if (driver == 5) {
        redraw_money(&DAT_00718b50,
            (int)*(short *)(&DAT_006515b0 + driver * 2 + page_choice_1 * 0x62) *
            team_transport[page_choice_1].parts_cost, e + 0xd7, f, 0x3c, 0);
    }
    else if (driver == 6) {
        redraw_money(&DAT_00718b54, hospitality_cost(page_choice_1), e + 0xd7, f, 0x3c, 0);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c1c, &text_buffer, 0xff);
    ptr_40 = &text_buffer;
    x_3 = redraw_text(ptr_40, 0x1e, 0x133, 0x82, 0);
    text_colour = 0xb;
    redraw_money(&DAT_00718b58, cost_of_transport(page_choice_1), x_3, 0x133, 0x3c, 0);
    if (redraw != 0) {
        show_area(e, f, 0x140, 0x11);
        show_area(e + 0x64, f, 0xdc, 0x28);
        show_area(0x1e, 0x136, 0x6e, 0x11);
    }
}
