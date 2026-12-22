// MATCH: exact
// Oracle function at virtual address 0x004442c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int page_button_pictures;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned char *country_names;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_00409430(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_panel_title(int param_1);
int FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5);

void FUN_004442c0(void)
{
    struct {
        int cache7;
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        int loop;
        int y;
    } f;

    draw_panel_title(0);
    for (f.loop = 0; f.loop < 0xd; f.loop = f.loop + 1) {
        f.y = f.loop * 0x12 + 0x57;
        FUN_0044af20(0x20c, f.y - 1, 0x11, 0x11, 1);
        FUN_0044af20(0x1da, f.y - 1, 0x11, 0x11, 1);
        FUN_0044af20(0x23e, f.y - 1, 0x11, 0x11, 1);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1236, &text_buffer, 0xff);
    f.cache1 = (int)&text_buffer;
    draw_text(f.cache1, 0x23, 0x46, 0);
    LoadStringA(app_instance, 0x1237, &text_buffer, 0xff);
    f.cache2 = (int)&text_buffer;
    draw_text(f.cache2, 0xf0, 0x46, 0);
    LoadStringA(app_instance, 0x1238, &text_buffer, 0xff);
    f.cache3 = (int)&text_buffer;
    draw_text(f.cache3, 0x181, 0x46, 0);
    LoadStringA(app_instance, 0x1239, &text_buffer, 0xff);
    f.cache4 = (int)&text_buffer;
    draw_text(f.cache4, 0x1d1, 0x46, 0);
    LoadStringA(app_instance, 0x123a, &text_buffer, 0xff);
    f.cache5 = (int)&text_buffer;
    draw_text(f.cache5, 0x209, 0x46, 0);
    LoadStringA(app_instance, 0x123b, &text_buffer, 0xff);
    f.cache6 = (int)&text_buffer;
    draw_text(f.cache6, 0x233, 0x46, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x123c, &text_buffer, 0xff);
    f.cache7 = (int)&text_buffer;
    draw_text(f.cache7, 0x29, 0x145, 0);
    text_colour = 0xb;
    for (f.loop = 0; f.loop < 0xd; f.loop = f.loop + 1) {
        f.y = f.loop * 0x12 + 0x57;
        FUN_00409430(teams[f.loop].logo, 0x20d, f.y, 0x20, 0x20, graphics_buffer);
        draw_picture(teams[f.loop].engine, 0x1db, f.y, 0x10, 0x10, graphics_buffer + 0xa000);
        draw_picture(teams[f.loop].control + 2, 0x23f, f.y, 0x10, 0x10, page_button_pictures);
        FUN_0044af20(0x181, f.y, 0x4f, 0x11, 1);
        draw_text((&country_names)[teams[f.loop].home_country], 0x184, f.y + 1, 0);
    }
}
