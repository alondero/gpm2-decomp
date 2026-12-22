// MATCH: exact
// Oracle function at virtual address 0x004733b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned int app_instance;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int draw_page_background(char param_1);
int FUN_00473450(void);

void draw_bank_loans_page(void)
{
    int iVar1;
    int ff;
    int ss;

    draw_page_background(0x18);
    LoadStringA(app_instance, 0x3afe, &text_buffer, 0xff);
    ff = (int)&text_buffer;
    iVar1 = draw_panel_text(ff, 0x1e, 0x40, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x3aff, &text_buffer, 0xff);
    ss = (int)&text_buffer;
    draw_panel_text(ss, iVar1, 0x40, 6, 0xb);
    FUN_00473450();
}
