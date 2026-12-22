// MATCH: exact
// Oracle function at virtual address 0x00428990.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);

void FUN_00428990(void)
{
    int local_c[3];

    local_c[1] = 0x84;
    local_c[2] = 0x128;
    text_colour = 0xb;
    LoadStringA(app_instance, 0x267a, &text_buffer, 0xff);
    local_c[0] = (int)&text_buffer;
    draw_panel_text(local_c[0], 0x14, 0x23, 0, 0xb);
}
