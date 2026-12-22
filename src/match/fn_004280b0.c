// MATCH: exact
// Oracle function at virtual address 0x004280b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);

void FUN_004280b0(void)
{
    int ff;
    int cc;
    int ss;
    int kk;
    kk = 200;
    text_colour = 0xb;
    LoadStringA(app_instance, 0x19b4, &text_buffer, 0xff);
    ff = (int)&text_buffer;
    draw_text(ff, 0x15e, kk, 0);
    kk = kk + 0x10;
    LoadStringA(app_instance, 0x19b5, &text_buffer, 0xff);
    ss = (int)&text_buffer;
    draw_text(ss, 0x15e, kk, 0);
    kk = kk + 0x10;
    LoadStringA(app_instance, 0x19b6, &text_buffer, 0xff);
    cc = (int)&text_buffer;
    draw_text(cc, 0x15e, kk, 0);
}
