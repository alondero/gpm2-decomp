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
int draw_negotiation_strip(void);
int draw_engine_details(int redraw);

void draw_engine_contract_page(void)
{
    int this_resourcetemp1;
    char *text_5;
    char *this_text;
    char *the_text;
    char *text_4;
    char *text_6;
    int this_resourcetemp2;
    int resourcetemp0_3;
    char *text_9;
    char *text_7;
    int resource_2;
    char *text_3;
    char *text_2;
    int width_9;

    resource_2 = 0x2213;
    draw_page_background(0x2b);
    draw_negotiation_strip();
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3af6, &text_buffer, 0xff);
    text_9 = &text_buffer;
    width_9 = draw_panel_text(text_9, 0x1e, 0x41, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x1775, &text_buffer, 0xff);
    this_text = &text_buffer;
    draw_panel_text(this_text, width_9, 0x41, 6, 0xb);
    text_colour = 0xdc;
    resourcetemp0_3 = resource_2;
    resource_2 = resource_2 + 1;
    LoadStringA(app_instance, resourcetemp0_3, &text_buffer, 0xff);
    text_2 = &text_buffer;
    draw_text(text_2, 0x23, 0x69, 0);
    LoadStringA(app_instance, 0x1779, &text_buffer, 0xff);
    the_text = &text_buffer;
    draw_text(the_text, 0x23, 0x7d, 0);
    LoadStringA(app_instance, 0x1776, &text_buffer, 0xff);
    text_3 = &text_buffer;
    draw_text(text_3, 0x23, 0x91, 0);
    LoadStringA(app_instance, 0x1777, &text_buffer, 0xff);
    text_4 = &text_buffer;
    draw_text(text_4, 0x23, 0xa5, 0);
    LoadStringA(app_instance, 0x177a, &text_buffer, 0xff);
    text_5 = &text_buffer;
    draw_text(text_5, 0x23, 0xb9, 0);
    this_resourcetemp1 = resource_2;
    resource_2 = resource_2 + 1;
    LoadStringA(app_instance, this_resourcetemp1, &text_buffer, 0xff);
    text_6 = &text_buffer;
    draw_text(text_6, 200, 0xb9, 0);
    this_resourcetemp2 = resource_2;
    resource_2 = resource_2 + 1;
    LoadStringA(app_instance, this_resourcetemp2, &text_buffer, 0xff);
    text_7 = &text_buffer;
    draw_text(text_7, 200, 0x69, 0);
    draw_engine_details(0);
}
