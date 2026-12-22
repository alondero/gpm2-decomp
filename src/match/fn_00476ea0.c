// MATCH: exact
// Oracle function at virtual address 0x00476ea0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_page_background(char param_1);
int frame_controls(int param_1, int param_2, unsigned int param_3);
int FUN_00477030(void);

void draw_acquire_technology_page(void)
{
    int iVar1;
    int ii;
    int vv;
    int ff;
    int ss;
    int cc;
    int cccc;

    draw_page_background(0x27);
    frame_controls(3, page_controls[1].value + 2, 1);
    text_colour = 100;
    FUN_00477030();
    text_colour = 0xb;
    LoadStringA(app_instance, 0x17ed, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    cccc = draw_text(iVar1, 0x25, 0x41, 4) + 10;
    LoadStringA(app_instance, 0x1806, &text_buffer, 0xff);
    ii = (int)&text_buffer;
    draw_text(ii, cccc, 0x41, 6);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1807, &text_buffer, 0xff);
    ff = (int)&text_buffer;
    draw_text(ff, 0x32, 0x5a, 0);
    LoadStringA(app_instance, 0x1808, &text_buffer, 0xff);
    vv = (int)&text_buffer;
    draw_text(vv, 0xa0, 0x5a, 0);
    LoadStringA(app_instance, 0x1809, &text_buffer, 0xff);
    cc = (int)&text_buffer;
    draw_text(cc, 0x125, 0x5a, 0);
    LoadStringA(app_instance, 0x180a, &text_buffer, 0xff);
    ss = (int)&text_buffer;
    draw_text(ss, 0x32, 0x172, 0);
}
