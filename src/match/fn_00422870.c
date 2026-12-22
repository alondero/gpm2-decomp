// MATCH: exact
// Oracle function at virtual address 0x00422870.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void FUN_00422870(void)
{
    struct {
        char *second;
        char *first;
        int x;
        int original;
    } s;

    s.original = (int)(char)text_colour;
    s.x = 0x49;
    restore_area(0x49, 0xb1, 0x87, 0x26);
    restore_area(0xcf, 0xc6, 0x50, 0x15);
    text_colour = 100;
    LoadStringA(app_instance, 0x196e, &text_buffer, 0xff);
    s.first = &text_buffer;
    draw_text(s.first, s.x, 0xb5, 0);
    LoadStringA(app_instance, 0x196f, &text_buffer, 0xff);
    s.second = &text_buffer;
    draw_text(s.second, s.x, 0xc4, 0);
    text_colour = (unsigned char)s.original;
}
