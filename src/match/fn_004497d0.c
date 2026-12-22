// MATCH: exact
// Oracle function at virtual address 0x004497d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned char * driver_name(int param_1);
int find_driver(unsigned int param_1, unsigned int param_2);
int FUN_0044b000(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_004497d0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4,
    unsigned char param_5, int param_6)
{
    struct {
        int cache;
        int result;
        int saved;
    } f;

    f.saved = (int)(char)text_colour;
    FUN_0044b000(param_3, param_4, 0x6a, 0xf, 0x700);
    text_colour = param_5;
    f.result = find_driver(param_1, param_2) - 1;
    if (f.result == -1) {
        LoadStringA(app_instance, 0x125c, &text_buffer, 0xff);
        f.cache = (int)&text_buffer;
        draw_text(f.cache, param_3, param_4, 0);
    }
    else {
        draw_text((int)driver_name(f.result), param_3, param_4, 0);
    }
    text_colour = (unsigned char)f.saved;
    if (param_6 != 0) {
        show_area(param_3, param_4, 0x7e, 0x10);
    }
}
