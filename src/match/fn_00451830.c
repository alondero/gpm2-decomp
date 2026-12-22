// MATCH: exact
// Oracle function at virtual address 0x00451830.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int draw_page_background(char param_1);
int FUN_00429f90(void);
int FUN_00451a80(int param_1);

void draw_engine_contract_page(void)
{
    struct {
        int resourcetemp2;
        char *cache8;
        int resourcetemp1;
        char *cache7;
        char *cache6;
        char *cache5;
        char *cache4;
        char *cache3;
        int resourcetemp0;
        char *cache2;
        char *cache1;
        char *cache0;
        int resource;
        int width;
    } frame;

    frame.resource = 0x2213;
    draw_page_background(0x2b);
    FUN_00429f90();
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3af6, &text_buffer, 0xff);
    frame.cache0 = &text_buffer;
    frame.width = draw_panel_text(frame.cache0, 0x1e, 0x41, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x1775, &text_buffer, 0xff);
    frame.cache1 = &text_buffer;
    draw_panel_text(frame.cache1, frame.width, 0x41, 6, 0xb);
    text_colour = 0xdc;
    frame.resourcetemp0 = frame.resource;
    frame.resource = frame.resource + 1;
    LoadStringA(app_instance, frame.resourcetemp0, &text_buffer, 0xff);
    frame.cache2 = &text_buffer;
    draw_text(frame.cache2, 0x23, 0x69, 0);
    LoadStringA(app_instance, 0x1779, &text_buffer, 0xff);
    frame.cache3 = &text_buffer;
    draw_text(frame.cache3, 0x23, 0x7d, 0);
    LoadStringA(app_instance, 0x1776, &text_buffer, 0xff);
    frame.cache4 = &text_buffer;
    draw_text(frame.cache4, 0x23, 0x91, 0);
    LoadStringA(app_instance, 0x1777, &text_buffer, 0xff);
    frame.cache5 = &text_buffer;
    draw_text(frame.cache5, 0x23, 0xa5, 0);
    LoadStringA(app_instance, 0x177a, &text_buffer, 0xff);
    frame.cache6 = &text_buffer;
    draw_text(frame.cache6, 0x23, 0xb9, 0);
    frame.resourcetemp1 = frame.resource;
    frame.resource = frame.resource + 1;
    LoadStringA(app_instance, frame.resourcetemp1, &text_buffer, 0xff);
    frame.cache7 = &text_buffer;
    draw_text(frame.cache7, 200, 0xb9, 0);
    frame.resourcetemp2 = frame.resource;
    frame.resource = frame.resource + 1;
    LoadStringA(app_instance, frame.resourcetemp2, &text_buffer, 0xff);
    frame.cache8 = &text_buffer;
    draw_text(frame.cache8, 200, 0x69, 0);
    FUN_00451a80(0);
}
