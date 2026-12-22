// MATCH: exact
// Oracle function at virtual address 0x00445cf0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text();
unsigned char * driver_name();
int find_driver(unsigned int param_1, unsigned int param_2);
int FUN_0044b000(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044b050(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00445cf0(unsigned int param_1, int param_2, int param_3, unsigned char param_4, int param_5, unsigned char param_6)
{
    struct frame {
        char *string;
        int x;
        int width;
        int index;
    } f;

    f.x = param_2 * 0x10 + param_5 + 0x7f;
    switch (param_3) {
    case 0:
        f.width = 0xb4;
        break;
    case 1:
        f.width = 0x140;
        break;
    case 2:
        f.width = 0x1cc;
        break;
    }
    text_colour = param_4;
    FUN_0044b050(f.width + panel_x, f.x, 0x6a, 0xf, 0x13, 0x12);
    FUN_0044b000(f.width + panel_x, f.x, 0x6a, 0xf, 0x700);
    f.index = find_driver(param_1, param_3) - 1;
    if (f.index == -1) {
        LoadStringA(app_instance, 0x125c, &text_buffer, 0xff);
        f.string = &text_buffer;
        draw_text(f.string, f.width + panel_x, f.x, 0);
    }
    else {
        draw_text(driver_name(f.index), f.width + panel_x, f.x, 0);
    }
    if (param_6 != 0) {
        show_area(f.width + panel_x, f.x, 0x7e, 0x10);
    }
}
