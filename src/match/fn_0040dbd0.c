// MATCH: exact
// Oracle function at virtual address 0x0040dbd0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern char text_colour;
extern unsigned int app_instance;
extern char s_td_winp2_pcx_0071595c[];
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int palette_is_black(void);
int load_backdrop(char *name, unsigned int flags);

void draw_race_stages_panel(void)
{
    int e;
    int text;
    int the_text;
    int text_3;

    e = 0;
    load_backdrop(s_td_winp2_pcx_0071595c, 0x34);
    for (; e < 5; e = e + 1) {
        LoadStringA(app_instance, e + 0x262, &text_buffer, 0xff);
        text = (int)&text_buffer;
        draw_panel_text(text, 0x14, e * 0x30 + 0x28, 0, 0xdc);
    }
    if (palette_is_black() != 0) {
        text_colour = -0x24;
    }
    else {
        text_colour = -0x24;
    }
    LoadStringA(app_instance, 0x12a3, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_panel_text(the_text, 0xfa, 0x28, 0, (int)text_colour);
    LoadStringA(app_instance, 0x12a4, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_panel_text(text_3, 0xfa, 0x38, 0, (int)text_colour);
}
