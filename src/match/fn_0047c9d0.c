// MATCH: exact
// Oracle function at virtual address 0x0047c9d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned char title_buffer;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_page_background(char param_1);
int FUN_0047c8c0(int param_1);
int FUN_0047cad0(int param_1);
int FUN_0047ccf0(int param_1, int param_2, int param_3);
unsigned int FUN_004e4810(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void draw_merchandise_page(void)
{
    int local_c;
    int ff;
    int cc;
    int ss;
    int dd;

    local_c = 0;
    dd = 0;
    draw_page_background(0x33);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b29, &title_buffer, 0xff);
    ff = (int)&title_buffer;
    LoadStringA(app_instance, 0x3b3c, &text_buffer, 0xff);
    ss = (int)&text_buffer;
    FUN_004e4810(ss, ff, 0x14, 0x34);
    LoadStringA(app_instance, 0x3b2b, &text_buffer, 0xff);
    cc = (int)&text_buffer;
    draw_text(cc, 0xfa, 0xed, 4);
    FUN_0047c8c0(0);
    for (; local_c < 0x14; local_c = local_c + 1) {
        FUN_0047ccf0(local_c, 0, 0);
    }
    FUN_0047cad0(0);
}
