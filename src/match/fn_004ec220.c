// MATCH: exact
// Oracle function at virtual address 0x004ec220.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
extern short current_year;
int draw_page_background(char param_1);
int draw_aligned_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int sprintf();

void draw_season_end_page(void)
{
    int iVar1;

    char local_60 [92];

    draw_page_background(0x4a);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x22fb, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    sprintf(local_60, iVar1, (int)current_year);
    draw_aligned_text(local_60, 0x140, 0x24, 0xb, 0, 4);
}
