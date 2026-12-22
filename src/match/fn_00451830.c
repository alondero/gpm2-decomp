// MATCH: exact
// Oracle function at virtual address 0x00451830.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_page_background(char background);
int FUN_00429f90(void);
int FUN_00451a80(int redraw);

void draw_engine_contract_page(void)
{
    struct {
        int resourcetemp2;
        char *text;
        int resourcetemp1;
        char *text_2;
        char *text_3;
        char *text_4;
        char *text_5;
        char *text_6;
        int resourcetemp0;
        char *text_7;
        char *text_8;
        char *text_9;
        int resource;
        int width;
    } frame;

    frame.resource = 0x2213;
    draw_page_background(0x2b);
    FUN_00429f90();
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3af6, &text_buffer, 0xff);
    frame.text_9 = &text_buffer;
    frame.width = draw_panel_text(frame.text_9, 0x1e, 0x41, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x1775, &text_buffer, 0xff);
    frame.text_8 = &text_buffer;
    draw_panel_text(frame.text_8, frame.width, 0x41, 6, 0xb);
    text_colour = 0xdc;
    frame.resourcetemp0 = frame.resource;
    frame.resource = frame.resource + 1;
    LoadStringA(app_instance, frame.resourcetemp0, &text_buffer, 0xff);
    frame.text_7 = &text_buffer;
    draw_text(frame.text_7, 0x23, 0x69, 0);
    LoadStringA(app_instance, 0x1779, &text_buffer, 0xff);
    frame.text_6 = &text_buffer;
    draw_text(frame.text_6, 0x23, 0x7d, 0);
    LoadStringA(app_instance, 0x1776, &text_buffer, 0xff);
    frame.text_5 = &text_buffer;
    draw_text(frame.text_5, 0x23, 0x91, 0);
    LoadStringA(app_instance, 0x1777, &text_buffer, 0xff);
    frame.text_4 = &text_buffer;
    draw_text(frame.text_4, 0x23, 0xa5, 0);
    LoadStringA(app_instance, 0x177a, &text_buffer, 0xff);
    frame.text_3 = &text_buffer;
    draw_text(frame.text_3, 0x23, 0xb9, 0);
    frame.resourcetemp1 = frame.resource;
    frame.resource = frame.resource + 1;
    LoadStringA(app_instance, frame.resourcetemp1, &text_buffer, 0xff);
    frame.text_2 = &text_buffer;
    draw_text(frame.text_2, 200, 0xb9, 0);
    frame.resourcetemp2 = frame.resource;
    frame.resource = frame.resource + 1;
    LoadStringA(app_instance, frame.resourcetemp2, &text_buffer, 0xff);
    frame.text = &text_buffer;
    draw_text(frame.text, 200, 0x69, 0);
    FUN_00451a80(0);
}
