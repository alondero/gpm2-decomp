// MATCH: exact
// Oracle function at virtual address 0x0043bc80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_page_background(char param_1);
int FUN_00411410(int param_1, int param_2);

void draw_career_options_page(void)
{
    int iVar1;

    draw_page_background(99);
    FUN_00411410(0x16, 0xd8, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x113a, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_text(iVar1, 0x22, 0x22, 4);
}
